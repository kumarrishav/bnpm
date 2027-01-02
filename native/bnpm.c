// bnpm native layer: the only C in bnpm. Everything that decides anything
// (resolution, semver, integrity policy, tar safety, layout, lockfile) is Blood.
//
// 1. HTTP engine: libcurl multi (HTTP/2 multiplexing, gzip, TLS from the OS
//    stack) on one background thread. Blood submits (id, url) and waits for
//    completions; bodies are copied out once.
// 2. SHA-512 / SHA-1 (CommonCrypto on macOS, OpenSSL libcrypto on Linux).
// 3. Filesystem fast paths: clonefile (APFS copy-on-write directory clone),
//    symlink, write-file-with-mode, hard link.
#define _GNU_SOURCE
#define CURL_DISABLE_TYPECHECK
#include <ctype.h>
#include <curl/curl.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#ifdef __APPLE__
#include <CommonCrypto/CommonDigest.h>
#include <copyfile.h>
#include <sys/clonefile.h>
#else
#include <dirent.h>
#include <linux/fs.h>
#include <sys/statfs.h>
#include <ftw.h>
#include <openssl/sha.h>
#include <sys/ioctl.h>
#endif
#include <sys/utsname.h>
#include "version.h"

// ---------------------------------------------------------------- utilities

static int cpath(char *dst, const uint8_t *p, size_t n) {
    if (n == 0 || n >= PATH_MAX) return -1;
    memcpy(dst, p, n);
    dst[n] = 0;
    if (memchr(dst, 0, n)) return -1;
    return 0;
}

// ---------------------------------------------------------------- libcurl binding
//
// libcurl drags in many shared libraries (Linux: LDAP, Kerberos, SSH, GnuTLS, ...; macOS: the
// Security, Kerberos and LDAP frameworks). Loading them costs milliseconds at every process
// start (macOS: about 3.5 ms, an empty program linked with and without -lcurl), so libcurl is
// opened with dlopen the first time the network is actually needed; `run`, `exec`, `ls`,
// `why` and repeat installs never load it.
#include <dlfcn.h>
#define CURL_FNS(X) X(curl_global_init) X(curl_multi_init) X(curl_share_init) X(curl_share_setopt) \
    X(curl_multi_setopt) X(curl_multi_add_handle) X(curl_multi_perform) X(curl_multi_info_read) \
    X(curl_easy_getinfo) X(curl_multi_remove_handle) X(curl_easy_cleanup) X(curl_multi_poll) \
    X(curl_easy_init) X(curl_easy_setopt) X(curl_slist_append) X(curl_multi_wakeup) \
    X(curl_easy_perform) X(curl_slist_free_all)
#define DECL(f) static __typeof__(f) *p_##f;
CURL_FNS(DECL)
#undef DECL
static int load_curl(void) {
#ifdef __APPLE__
    void *h = dlopen("/usr/lib/libcurl.4.dylib", RTLD_NOW | RTLD_LOCAL);
#else
    void *h = dlopen("libcurl.so.4", RTLD_NOW | RTLD_LOCAL);
    if (!h) h = dlopen("libcurl.so", RTLD_NOW | RTLD_LOCAL);
#endif
    if (!h) return -1;
#define LOAD(f) if (!(p_##f = (__typeof__(f) *)dlsym(h, #f))) return -1;
    CURL_FNS(LOAD)
#undef LOAD
    return 0;
}
#define curl_global_init (*p_curl_global_init)
#define curl_multi_init (*p_curl_multi_init)
#define curl_share_init (*p_curl_share_init)
#define curl_share_setopt (*p_curl_share_setopt)
#define curl_multi_setopt (*p_curl_multi_setopt)
#define curl_multi_add_handle (*p_curl_multi_add_handle)
#define curl_multi_perform (*p_curl_multi_perform)
#define curl_multi_info_read (*p_curl_multi_info_read)
#define curl_easy_getinfo (*p_curl_easy_getinfo)
#define curl_easy_perform (*p_curl_easy_perform)
#define curl_multi_remove_handle (*p_curl_multi_remove_handle)
#define curl_easy_cleanup (*p_curl_easy_cleanup)
#define curl_multi_poll (*p_curl_multi_poll)
#define curl_easy_init (*p_curl_easy_init)
#define curl_easy_setopt (*p_curl_easy_setopt)
#define curl_slist_append (*p_curl_slist_append)
#define curl_multi_wakeup (*p_curl_multi_wakeup)
#define curl_slist_free_all (*p_curl_slist_free_all)

// Loads libcurl and initializes it once per process, for the install engine and the one-shot
// requests alike (audit, publish, view, login, ...: on macOS these crashed when no install
// had started the engine first, since libcurl became lazily loaded in 0.4.0).
static int curl_state = 0; // 0 not tried, 1 ready, -1 failed
static int ensure_curl(void) {
    if (curl_state == 0) curl_state = (load_curl() == 0 && curl_global_init(CURL_GLOBAL_DEFAULT) == 0) ? 1 : -1;
    return curl_state == 1 ? 0 : -1;
}

// ---------------------------------------------------------------- HTTP engine

typedef struct Req {
    uint64_t id;
    uint32_t kind;
    CURL *easy;
    char *buf;
    size_t len, cap;
    char *payload;         // tarballs: opaque job description handed back with the completion;
    size_t payload_len;    // metadata: the ETag to revalidate, replaced by the response's ETag
    char etag[256];
    struct Req *next;
    // hedging stalled requests (#8)
    char *url;
    struct Req *twin;      // the other copy of a hedged request, while both run
    int hedge;             // this is the second copy
    double last_change;    // ms clock of the last body byte (or of the start)
    size_t last_len;
} Req;

typedef struct Done {
    uint64_t id;
    uint32_t kind;
    int64_t status; // HTTP status, or -(curl error code)
    char *buf;
    size_t len;
    char *payload;
    size_t payload_len;
    struct Done *next;
} Done;

// Completion classes: 0 = registry metadata (the resolver waits on these), 1 = tarballs (the
// extraction workers wait on these). Kind 3 is a fire-and-forget warm-up request.
#define CLS(kind) ((kind) == 1 ? 1 : 0)

static struct {
    int started, configured;
    int max_conns;
    CURLM *multi;
    CURLSH *share;
    pthread_t thread;
    pthread_mutex_t mu;
    pthread_cond_t cv;
    // FIFO queues. Metadata requests always go straight to libcurl; tarballs pass through a
    // window so finished-but-unprocessed bodies can't pile up in memory (flow control).
    Req *meta_head, *meta_tail;
    Req *tar_head, *tar_tail;
    uint64_t tar_active;   // tarballs in libcurl or finished but not yet taken
    uint64_t tar_window;
    uint64_t tar_window_resolving;
    Done *done_head[2], *done_tail[2];
    Done *taken;           // completions handed to Blood, awaiting take
    uint64_t inflight[2];
    int tar_sealed;        // the resolver will submit no more tarballs
    char user_agent[64];
    int http1;
    int trace_net;         // BNPM_NET_TRACE=1: per-request phase timings on stderr
    struct timespec t0;    // engine start, for trace timestamps
    int ca_path;           // Linux: verify with /etc/ssl/certs' hashed links (see ca_dir_usable)
    int stop;              // exit: the engine thread must stop calling libcurl (see engine_park)
    int parked;            // the engine thread has stopped and will not touch libcurl again
} G = { .mu = PTHREAD_MUTEX_INITIALIZER, .cv = PTHREAD_COND_INITIALIZER };

static double ms_since(const struct timespec *a) {
    struct timespec b;
    clock_gettime(CLOCK_MONOTONIC, &b);
    return (double)(b.tv_sec - a->tv_sec) * 1e3 + (double)(b.tv_nsec - a->tv_nsec) / 1e6;
}


// Captures the ETag of metadata responses so the cache can revalidate with If-None-Match.
static size_t on_header(char *data, size_t sz, size_t nm, void *ud) {
    Req *r = (Req *)ud;
    size_t n = sz * nm;
    if (n > 5 && strncasecmp(data, "etag:", 5) == 0) {
        size_t i = 5;
        while (i < n && (data[i] == ' ' || data[i] == '\t')) i++;
        size_t j = n;
        while (j > i && (data[j - 1] == '\r' || data[j - 1] == '\n' || data[j - 1] == ' ')) j--;
        if (j > i && j - i < sizeof r->etag) {
            memcpy(r->etag, data + i, j - i);
            r->etag[j - i] = 0;
        }
    }
    return n;
}

// Largest response body accepted (metadata or tarball). The biggest npm packuments and
// tarballs are a few hundred MB; anything past this is a broken or hostile server.
#define MAX_BODY ((size_t)2 << 30)

static size_t on_body(char *data, size_t sz, size_t nm, void *ud) {
    Req *r = (Req *)ud;
    size_t n = sz * nm;
    if (n > MAX_BODY - r->len) return 0; // aborts the transfer (CURLE_WRITE_ERROR)
    if (r->cap == 0) {
        // size the buffer once from Content-Length when the server sends it
        curl_off_t cl = -1;
        curl_easy_getinfo(r->easy, CURLINFO_CONTENT_LENGTH_DOWNLOAD_T, &cl);
        if (cl > 0 && cl < (curl_off_t)1 << 31) {
            r->buf = malloc((size_t)cl + 1);
            if (r->buf) r->cap = (size_t)cl + 1;
        }
    }
    if (r->len + n > r->cap) {
        size_t c = r->cap ? r->cap * 2 : 65536;
        while (c < r->len + n) c *= 2;
        char *b = realloc(r->buf, c);
        if (!b) return 0;
        r->buf = b;
        r->cap = c;
    }
    memcpy(r->buf + r->len, data, n);
    r->len += n;
    return n;
}

static void push_done(Req *r, int64_t status) {
    if (r->kind == 3) { // warm-up: only the connection mattered
        free(r->buf);
        r->buf = NULL;
        pthread_mutex_lock(&G.mu);
        G.inflight[0]--;
        pthread_cond_broadcast(&G.cv);
        pthread_mutex_unlock(&G.mu);
        return;
    }
    Done *d = calloc(1, sizeof(Done));
    if (!d) abort(); // out of memory: no way to report this completion
    d->id = r->id;
    d->kind = r->kind;
    d->status = status;
    d->buf = r->buf;
    d->len = r->len;
    if (r->kind != 1) {
        free(r->payload);
        r->payload = NULL;
        size_t el = strlen(r->etag);
        d->payload = el ? malloc(el) : NULL;
        if (d->payload) memcpy(d->payload, r->etag, el);
        d->payload_len = d->payload ? el : 0;
    } else {
        d->payload = r->payload;
        d->payload_len = r->payload_len;
    }
    r->buf = NULL;
    r->payload = NULL;
    int c = CLS(r->kind);
    pthread_mutex_lock(&G.mu);
    if (G.done_tail[c]) G.done_tail[c]->next = d; else G.done_head[c] = d;
    G.done_tail[c] = d;
    G.inflight[c]--;
    pthread_cond_broadcast(&G.cv);
    pthread_mutex_unlock(&G.mu);
}

// At exit, before libcurl's and OpenSSL's own exit-time cleanup (this handler is registered
// after them, so it runs first): park the engine thread outside libcurl. A request can still
// be in flight then, such as the warm-up connection when everything came from the cache, and
// a TLS handshake running while OpenSSL frees its state crashes the process.
static void engine_park(void) {
    pthread_mutex_lock(&G.mu);
    G.stop = 1;
    pthread_mutex_unlock(&G.mu);
    curl_multi_wakeup(G.multi);
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    ts.tv_nsec += 500000000L; // bounded: never hold up exit for long
    if (ts.tv_nsec >= 1000000000L) { ts.tv_sec++; ts.tv_nsec -= 1000000000L; }
    pthread_mutex_lock(&G.mu);
    while (!G.parked && pthread_cond_timedwait(&G.cv, &G.mu, &ts) != ETIMEDOUT) {}
    pthread_mutex_unlock(&G.mu);
}

// Requests in libcurl right now, for spotting stalled ones (#8).
static Req **act;
static size_t nact, cap_act;
static int hedges;

static void act_add(Req *r) {
    if (nact == cap_act) {
        size_t c = cap_act ? cap_act * 2 : 256;
        Req **a = realloc(act, c * sizeof *a);
        if (!a) return; // without tracking the request simply is never hedged
        act = a;
        cap_act = c;
    }
    act[nact++] = r;
}

static void act_del(Req *r) {
    for (size_t i = 0; i < nact; i++) if (act[i] == r) { act[i] = act[--nact]; return; }
}

static void free_req(Req *r) {
    free(r->buf);
    free(r->payload);
    free(r->url);
    free(r);
}

static CURL *setup_easy(Req *r, const char *u, uint32_t kind, const uint8_t *payload, size_t payload_len);

// A request whose body has not grown for BNPM_HEDGE_MS (default 1500; 0 turns hedging off) gets
// a second copy on a fresh connection; whichever completes first is delivered and the other is
// dropped (#8). At most 4 per run, so a slow network as a whole is not loaded further.
static void hedge_stalled(void) {
    static double limit = -1;
    if (limit < 0) { const char *e = getenv("BNPM_HEDGE_MS"); limit = e ? atof(e) : 1500; }
    if (limit <= 0) return;
    double now = ms_since(&G.t0);
    size_t n = nact;
    for (size_t i = 0; i < n && hedges < 4; i++) {
        Req *a = act[i];
        if (a->hedge || a->twin || a->kind == 3 || !a->url) continue;
        if (a->len != a->last_len) { a->last_len = a->len; a->last_change = now; continue; }
        if (now - a->last_change < limit) continue;
        Req *h = calloc(1, sizeof(Req));
        if (!h) return;
        h->id = a->id;
        h->hedge = 1;
        h->url = strdup(a->url);
        if (a->payload_len) {
            h->payload = malloc(a->payload_len);
            if (h->payload) { memcpy(h->payload, a->payload, a->payload_len); h->payload_len = a->payload_len; }
        }
        CURL *e = h->url ? setup_easy(h, h->url, a->kind | 0x100, (const uint8_t *)a->payload, a->payload_len) : NULL;
        if (!e) { free_req(h); return; }
        a->twin = h;
        h->twin = a;
        h->last_change = now;
        curl_multi_add_handle(G.multi, e);
        act_add(h);
        hedges++;
        if (G.trace_net) fprintf(stderr, "net: hedge@%.1fms no progress for %.0fms, second request on a new connection: %s\n", now, now - a->last_change, a->url);
    }
}

static void *engine(void *arg) {
    (void)arg;
    for (;;) {
        pthread_mutex_lock(&G.mu);
        if (G.stop) {
            G.parked = 1;
            pthread_cond_broadcast(&G.cv);
            for (;;) pthread_cond_wait(&G.cv, &G.mu); // until the process ends
        }
        Req *p = G.meta_head;
        G.meta_head = G.meta_tail = NULL;
        Req *t = NULL, **tt = &t;
        // While the resolver is still fetching metadata, tarballs get a small window so they
        // don't crowd out its latency-critical requests; once resolution is sealed, open it up.
        uint64_t window = G.tar_sealed ? G.tar_window : G.tar_window_resolving;
        while (G.tar_head && G.tar_active < window) {
            Req *x = G.tar_head;
            G.tar_head = x->next;
            if (!G.tar_head) G.tar_tail = NULL;
            x->next = NULL;
            *tt = x;
            tt = &x->next;
            G.tar_active++;
        }
        pthread_mutex_unlock(&G.mu);
        double started = ms_since(&G.t0);
        while (p) {
            Req *n = p->next;
            p->last_change = started;
            curl_multi_add_handle(G.multi, p->easy);
            act_add(p);
            p = n;
        }
        while (t) {
            Req *n = t->next;
            t->last_change = started;
            curl_multi_add_handle(G.multi, t->easy);
            act_add(t);
            t = n;
        }
        int running = 0;
        curl_multi_perform(G.multi, &running);
        CURLMsg *m;
        int q;
        while ((m = curl_multi_info_read(G.multi, &q))) {
            if (m->msg != CURLMSG_DONE) continue;
            Req *r = NULL;
            curl_easy_getinfo(m->easy_handle, CURLINFO_PRIVATE, (char **)&r);
            long code = 0;
            curl_easy_getinfo(m->easy_handle, CURLINFO_RESPONSE_CODE, &code);
            int64_t st = m->data.result == CURLE_OK ? (int64_t)code : -(int64_t)m->data.result;
            if (G.trace_net) {
                curl_off_t dns = 0, tcp = 0, tls = 0, ttfb = 0, total = 0, size = 0;
                curl_easy_getinfo(m->easy_handle, CURLINFO_NAMELOOKUP_TIME_T, &dns);
                curl_easy_getinfo(m->easy_handle, CURLINFO_CONNECT_TIME_T, &tcp);
                curl_easy_getinfo(m->easy_handle, CURLINFO_APPCONNECT_TIME_T, &tls);
                curl_easy_getinfo(m->easy_handle, CURLINFO_STARTTRANSFER_TIME_T, &ttfb);
                curl_easy_getinfo(m->easy_handle, CURLINFO_TOTAL_TIME_T, &total);
                curl_easy_getinfo(m->easy_handle, CURLINFO_SIZE_DOWNLOAD_T, &size);
                char *url = NULL;
                curl_easy_getinfo(m->easy_handle, CURLINFO_EFFECTIVE_URL, &url);
                fprintf(stderr, "net: done@%.1fms kind %u status %lld dns %.1f tcp %.1f tls %.1f ttfb %.1f total %.1f ms %lld B %s\n",
                        ms_since(&G.t0), r->kind, (long long)st, dns / 1e3, tcp / 1e3, tls / 1e3, ttfb / 1e3, total / 1e3, (long long)size, url ? url : "");
            }
            curl_multi_remove_handle(G.multi, m->easy_handle);
            curl_easy_cleanup(m->easy_handle);
            act_del(r);
            Req *tw = r->twin;
            if (tw) {
                if (st >= 200 && st < 400) {
                    // this copy won: the other one is no longer needed
                    act_del(tw);
                    curl_multi_remove_handle(G.multi, tw->easy);
                    curl_easy_cleanup(tw->easy);
                    free_req(tw);
                    r->twin = NULL;
                    if (G.trace_net) fprintf(stderr, "net: %s copy finished first: %s\n", r->hedge ? "second" : "first", r->url ? r->url : "");
                } else {
                    // this copy failed while the other still runs: let that one answer
                    tw->twin = NULL;
                    free_req(r);
                    continue;
                }
            }
            push_done(r, st);
            free(r->url);
            free(r);
        }
        hedge_stalled();
        curl_multi_poll(G.multi, NULL, 0, 200, NULL);
    }
    return NULL;
}

static pthread_mutex_t start_mu = PTHREAD_MUTEX_INITIALIZER;

static int engine_start(void);

#if defined(__linux__) && defined(__GLIBC__)
#include <malloc.h>
// glibc hands large blocks back to the kernel on free, so every tarball-sized buffer is
// faulted in (and zeroed by the kernel) again. Keep freed memory for reuse instead.
__attribute__((constructor)) static void bn_tune_malloc(void) {
    mallopt(M_MMAP_THRESHOLD, 64 << 20);
    mallopt(M_TRIM_THRESHOLD, 256 << 20);
    mallopt(M_TOP_PAD, 16 << 20);
}
#endif

// ---------------------------------------------------------------- plain-http policy
// bnpm fetches over https. Plain http is allowed only to this machine (localhost, 127.0.0.1,
// [::1]: local registries such as Verdaccio) and to hosts the user lists explicitly
// (.npmrc bnpm-allow-http / BNPM_ALLOW_HTTP), as Yarn's unsafeHttpWhitelist does.
#define MAX_HTTP_HOSTS 32
static char http_hosts[MAX_HTTP_HOSTS][256];
static int n_http_hosts;

// The host of an http:// URL ("[::1]" kept bracketed), lowercased into out; 0 if none.
static int http_host(const char *u, char *out, size_t cap) {
    if (strncmp(u, "http://", 7) != 0) return 0;
    const char *s = u + 7, *e = s;
    if (*s == '[') { while (*e && *e != ']') e++; if (*e) e++; }
    else while (*e && *e != ':' && *e != '/' && *e != '?' && *e != '#') e++;
    // userinfo (user@host) is refused outright: it can disguise the real host
    for (const char *p = s; *p && *p != '/'; p++) if (*p == '@') return 0;
    size_t n = (size_t)(e - s);
    if (n == 0 || n >= cap) return 0;
    for (size_t i = 0; i < n; i++) out[i] = (char)tolower((unsigned char)s[i]);
    out[n] = 0;
    return 1;
}

static int loopback_host(const char *h) {
    return !strcmp(h, "localhost") || !strcmp(h, "127.0.0.1") || !strcmp(h, "[::1]");
}

// --offline: every request fails at once (-9), so an install uses only the cache and store.
static int offline_mode;
void bn_net_offline(void) { offline_mode = 1; }

// 1 when a request to u may be made: any https URL, or http to an allowed host.
static int url_allowed(const char *u) {
    if (strncmp(u, "https://", 8) == 0) return 1;
    char h[256];
    if (!http_host(u, h, sizeof h)) return 0;
    if (loopback_host(h)) return 1;
    for (int i = 0; i < n_http_hosts; i++) if (!strcmp(h, http_hosts[i])) return 1;
    return 0;
}

// 1 when a token may be sent to u: https, or http to this machine only (never across a network).
static int token_allowed(const char *u) {
    if (strncmp(u, "https://", 8) == 0) return 1;
    char h[256];
    return http_host(u, h, sizeof h) && loopback_host(h);
}

// Sets the extra plain-http hosts: a comma- or space-separated list of host names.
int32_t bn_net_allow_http(const uint8_t *list, size_t n) {
    n_http_hosts = 0;
    size_t i = 0;
    while (i < n && n_http_hosts < MAX_HTTP_HOSTS) {
        while (i < n && (list[i] == ',' || list[i] == ' ')) i++;
        size_t s = i;
        while (i < n && list[i] != ',' && list[i] != ' ') i++;
        size_t len = i - s;
        if (len == 0 || len >= sizeof http_hosts[0]) continue;
        for (size_t k = 0; k < len; k++) http_hosts[n_http_hosts][k] = (char)tolower(list[s + k]);
        http_hosts[n_http_hosts][len] = 0;
        n_http_hosts++;
    }
    return n_http_hosts;
}

// 1 when bnpm would fetch from this URL (asked by the CLI before it starts resolving).
int32_t bn_url_allowed(const uint8_t *url, size_t n) {
    char u[4097];
    if (n == 0 || n > 4096) return 0;
    memcpy(u, url, n);
    u[n] = 0;
    return url_allowed(u);
}

// Per-registry credentials from .npmrc: the token goes only to URLs under its prefix.
#define MAX_AUTH 32
static struct { char prefix[512]; char *header; size_t plen; } auths[MAX_AUTH];
static int n_auth;

// "Authorization: Bearer <token>" sized to the token (registry tokens can be long JWTs), or
// NULL for an empty or oversized token or one with a CR, LF or NUL (no header injection).
#define MAX_TOKEN 65536
static char *bearer_header(const uint8_t *tok, size_t tn) {
    if (tn == 0 || tn > MAX_TOKEN) return NULL;
    for (size_t i = 0; i < tn; i++) if (tok[i] == 0 || tok[i] == 0x0d || tok[i] == 0x0a) return NULL;
    // .npmrc basic auth (`//host/:_auth`, or username + _password) arrives as "Basic <base64>"
    // (#45); a registry token never starts with "Basic "
    if (tn > 6 && memcmp(tok, "Basic ", 6) == 0) {
        static const char bpre[] = "Authorization: ";
        char *b = malloc(sizeof bpre + tn);
        if (!b) return NULL;
        memcpy(b, bpre, sizeof bpre - 1);
        memcpy(b + sizeof bpre - 1, tok, tn);
        b[sizeof bpre - 1 + tn] = 0;
        return b;
    }
    static const char pre[] = "Authorization: Bearer ";
    char *h = malloc(sizeof pre + tn);
    if (!h) return NULL;
    memcpy(h, pre, sizeof pre - 1);
    memcpy(h + sizeof pre - 1, tok, tn);
    h[sizeof pre - 1 + tn] = 0;
    return h;
}

int32_t bn_net_add_auth(const uint8_t *prefix, size_t pn, const uint8_t *token, size_t tn) {
    if (n_auth >= MAX_AUTH || pn == 0 || pn >= 512) return -1;
    char *hdr = bearer_header(token, tn);
    if (!hdr) return -1;
    memcpy(auths[n_auth].prefix, prefix, pn);
    auths[n_auth].prefix[pn] = 0;
    auths[n_auth].plen = pn;
    auths[n_auth].header = hdr;
    n_auth++;
    return 0;
}

// .npmrc network settings (#45), set once before any request: proxy, https-proxy, noproxy, a CA
// bundle replacing the system's (cafile, or ca written to a file), and hosts whose TLS
// certificate is not verified (//host/:strict-ssl=false).
static char *net_opt[5];
enum { OPT_PROXY, OPT_HTTPS_PROXY, OPT_NOPROXY, OPT_CAFILE, OPT_INSECURE };

int32_t bn_net_config(int32_t kind, const uint8_t *v, size_t n) {
    if (kind < 0 || kind > 4 || n > 8192) return -1;
    free(net_opt[kind]);
    net_opt[kind] = NULL;
    if (n == 0) return 0;
    for (size_t i = 0; i < n; i++) if (v[i] == 0 || v[i] == 0x0d || v[i] == 0x0a) return -1;
    char *s = malloc(n + 1);
    if (!s) return -1;
    memcpy(s, v, n);
    s[n] = 0;
    net_opt[kind] = s;
    return 0;
}

// The host of a URL ("https://h:443/x" -> "h"), into out.
static int url_host(const char *u, char *out, size_t on) {
    const char *p = strstr(u, "://");
    if (!p) return 0;
    p += 3;
    size_t i = 0;
    while (p[i] && p[i] != '/' && p[i] != ':' && i + 1 < on) { out[i] = (char)tolower((unsigned char)p[i]); i++; }
    out[i] = 0;
    return i > 0;
}

static int insecure_host(const char *u) {
    if (!net_opt[OPT_INSECURE]) return 0;
    char h[256];
    if (!url_host(u, h, sizeof h)) return 0;
    const char *list = net_opt[OPT_INSECURE];
    size_t hl = strlen(h);
    while (*list) {
        const char *end = strchr(list, ',');
        size_t l = end ? (size_t)(end - list) : strlen(list);
        if (l == hl && strncasecmp(list, h, l) == 0) return 1;
        list += l;
        if (*list == ',') list++;
    }
    return 0;
}

// Applies the .npmrc network settings to one request for URL u.
static void apply_net(CURL *e, const char *u) {
    const char *px = strncmp(u, "https:", 6) == 0 && net_opt[OPT_HTTPS_PROXY] ? net_opt[OPT_HTTPS_PROXY] : net_opt[OPT_PROXY];
    if (px) curl_easy_setopt(e, CURLOPT_PROXY, px);
    if (net_opt[OPT_NOPROXY]) curl_easy_setopt(e, CURLOPT_NOPROXY, net_opt[OPT_NOPROXY]);
    if (net_opt[OPT_CAFILE]) {
        curl_easy_setopt(e, CURLOPT_CAINFO, net_opt[OPT_CAFILE]);
        curl_easy_setopt(e, CURLOPT_CAPATH, (char *)NULL);
    }
    if (insecure_host(u)) {
        curl_easy_setopt(e, CURLOPT_SSL_VERIFYPEER, 0L);
        curl_easy_setopt(e, CURLOPT_SSL_VERIFYHOST, 0L);
    }
}

// "https://host/x" and "http://host/x" both as "//host/x": a registry's token applies over either
// scheme (whether it may be sent over plain http is token_allowed's decision).
static const char *no_scheme(const char *u) {
    if (strncmp(u, "https:", 6) == 0) return u + 6;
    if (strncmp(u, "http:", 5) == 0) return u + 5;
    return u;
}

static const char *auth_for(const char *url) {
    if (!token_allowed(url)) return NULL;
    const char *best = NULL;
    size_t best_len = 0;
    const char *rest = no_scheme(url);
    for (int i = 0; i < n_auth; i++) {
        const char *pre = no_scheme(auths[i].prefix);
        size_t plen = strlen(pre);
        // the prefix must end at a path boundary: "//npm.acme.dev" (from an .npmrc key with no
        // trailing slash) must not match "//npm.acme.dev.evil.example/" or "//npm.acme.dev:8443/"
        if (plen > best_len && strncmp(rest, pre, plen) == 0 &&
            (pre[plen - 1] == '/' || rest[plen] == '/' || rest[plen] == 0)) {
            best = auths[i].header;
            best_len = plen;
        }
    }
    return best;
}

// Records the engine configuration. The engine (and libcurl) starts on the first request,
// so installs that never touch the network never pay for it.
int32_t bn_net_start(int32_t max_conns, const uint8_t *auth, size_t auth_len) {
    pthread_mutex_lock(&start_mu);
    if (!G.configured) {
        G.max_conns = max_conns;
        (void)auth; (void)auth_len; // unused: every token is scoped with bn_net_add_auth
        G.configured = 1;
    }
    pthread_mutex_unlock(&start_mu);
    return 0;
}

static int ensure_started(void) {
    if (G.started) return 0;
    pthread_mutex_lock(&start_mu);
    int rc = 0;
    if (!G.started) rc = engine_start();
    pthread_mutex_unlock(&start_mu);
    return rc;
}

#ifndef __APPLE__
// Whether TLS should look certificates up in /etc/ssl/certs by hash instead of loading the
// whole bundle file: on AWS (Ubuntu 24.04, OpenSSL 3.0) this measured about 15 ms faster per
// add and 90 ms per clean install. Only when the folder really has OpenSSL's hash links
// (Debian, Ubuntu, Alpine; not Fedora's /etc/pki layout), and never when the user points
// OpenSSL elsewhere (SSL_CERT_FILE / SSL_CERT_DIR) or sets BNPM_CA=bundle.
static int ca_dir_usable(void) {
    const char *e = getenv("BNPM_CA");
    if (e && !strcmp(e, "bundle")) return 0;
    if (getenv("SSL_CERT_FILE") || getenv("SSL_CERT_DIR")) return 0;
    DIR *d = opendir("/etc/ssl/certs");
    if (!d) return 0;
    int found = 0;
    struct dirent *de;
    while (!found && (de = readdir(d))) {
        const char *n = de->d_name;
        size_t l = strlen(n);
        if (l < 10 || n[8] != '.') continue;
        int hex = 1;
        for (int i = 0; i < 8; i++) if (!isxdigit((unsigned char)n[i])) hex = 0;
        if (hex && isdigit((unsigned char)n[9])) found = 1;
    }
    closedir(d);
    return found;
}
#endif

static int engine_start(void) {
    int32_t max_conns = G.max_conns;
    if (!G.configured) return -5;
    clock_gettime(CLOCK_MONOTONIC, &G.t0);
    const char *et = getenv("BNPM_NET_TRACE");
    G.trace_net = et && et[0] == '1';
    if (ensure_curl() != 0) return -4;
    double t_load = ms_since(&G.t0);
    if (G.trace_net) fprintf(stderr, "net: load libcurl %.1fms, global init %.1fms\n", t_load, ms_since(&G.t0) - t_load);

#ifndef __APPLE__
    G.ca_path = ca_dir_usable();
#endif
    G.multi = curl_multi_init();
    G.share = curl_share_init();
    curl_share_setopt(G.share, CURLSHOPT_SHARE, CURL_LOCK_DATA_DNS);
    curl_share_setopt(G.share, CURLSHOPT_SHARE, CURL_LOCK_DATA_SSL_SESSION);
    const char *ec = getenv("BNPM_NETWORK_CONNECTIONS");
    const char *es = getenv("BNPM_STREAMS_PER_CONNECTION");
    const char *eh = getenv("BNPM_HTTP1");
    if (ec && atoi(ec) > 0) max_conns = atoi(ec);
    long streams = (es && atoi(es) > 0) ? atol(es) : 16L;
    G.http1 = eh && eh[0] == '1';
    curl_multi_setopt(G.multi, CURLMOPT_PIPELINING, G.http1 ? CURLPIPE_NOTHING : CURLPIPE_MULTIPLEX);
    curl_multi_setopt(G.multi, CURLMOPT_MAX_TOTAL_CONNECTIONS, (long)max_conns);
    curl_multi_setopt(G.multi, CURLMOPT_MAX_HOST_CONNECTIONS, (long)max_conns);
    curl_multi_setopt(G.multi, CURLMOPT_MAX_CONCURRENT_STREAMS, streams);
    snprintf(G.user_agent, sizeof G.user_agent, "bnpm/" BNPM_VERSION " (blood)");
    const char *ew = getenv("BNPM_TARBALL_WINDOW");
    G.tar_window = (ew && atoi(ew) > 0) ? (uint64_t)atoi(ew) : 64;
    const char *er = getenv("BNPM_TARBALL_WINDOW_RESOLVING");
    G.tar_window_resolving = (er && atoi(er) > 0) ? (uint64_t)atoi(er) : 12;
    if (pthread_create(&G.thread, NULL, engine, NULL) != 0) return -2;
    pthread_detach(G.thread);
    atexit(engine_park);
    G.started = 1;
    return 0;
}

// kind 0 = packument (abbreviated metadata, gzip), 1 = tarball, 2 = full version document.
static int32_t submit_job(uint64_t id, const uint8_t *url, size_t url_len, uint32_t kind, const uint8_t *payload, size_t payload_len);

int32_t bn_net_submit(uint64_t id, const uint8_t *url, size_t url_len, uint32_t kind) {
    return submit_job(id, url, url_len, kind, NULL, 0);
}

// A tarball request carrying the job description the extraction worker needs.
int32_t bn_net_submit_job(uint64_t id, const uint8_t *url, size_t url_len, uint32_t kind, const uint8_t *payload, size_t payload_len) {
    return submit_job(id, url, url_len, kind, payload, payload_len);
}

// Starts the engine and opens a registry connection before any real request exists.
int32_t bn_net_preconnect(const uint8_t *url, size_t url_len) {
    return submit_job(0, url, url_len, 3, NULL, 0);
}

// No more tarballs will be submitted by the resolver (workers may still retry their own).
void bn_net_seal(void) {
    pthread_mutex_lock(&G.mu);
    G.tar_sealed = 1;
    pthread_cond_broadcast(&G.cv);
    pthread_mutex_unlock(&G.mu);
    if (G.started) curl_multi_wakeup(G.multi);
}

// Encodings offered for metadata: everything curl supports by default (""), so the registry
// sends brotli, whose smaller transfers measured faster than gzip on AWS despite its slower
// decoding. BNPM_META_ENCODING overrides (e.g. "gzip").
static const char *meta_encoding(void) {
    static const char *enc;
    if (!enc) { const char *e = getenv("BNPM_META_ENCODING"); enc = e ? e : ""; }
    return enc;
}

static CURL *setup_easy(Req *r, const char *u, uint32_t kind, const uint8_t *payload, size_t payload_len);

static int32_t submit_job(uint64_t id, const uint8_t *url, size_t url_len, uint32_t kind, const uint8_t *payload, size_t payload_len) {
    if (url_len == 0 || url_len > 4096) return -1;
    if (ensure_started() != 0) return -2;
    char u[4097];
    memcpy(u, url, url_len);
    u[url_len] = 0;
    if (!url_allowed(u)) return -3; // https, or http to an allowed host
    Req *r = calloc(1, sizeof(Req));
    if (!r) return -2;
    r->id = id;
    r->kind = kind;
    if (payload_len > 0) {
        r->payload = malloc(payload_len);
        if (!r->payload) { free(r); return -2; }
        memcpy(r->payload, payload, payload_len);
        r->payload_len = payload_len;
    }
    if (offline_mode) {
        // --offline: fail through the normal completion path (status -9), so the resolver and
        // the extraction workers see an error instead of waiting for a reply
        pthread_mutex_lock(&G.mu);
        G.inflight[CLS(kind)]++;
        pthread_mutex_unlock(&G.mu);
        push_done(r, -9);
        free(r);
        return 0;
    }
    r->url = strdup(u);
    CURL *e = setup_easy(r, u, kind, payload, payload_len);
    if (!e) { free(r->url); free(r->payload); free(r); return -2; }
    int front = (kind & 0x200) != 0; // large tarball: start it before the queued small ones
    kind &= 0xff;
    pthread_mutex_lock(&G.mu);
    r->next = NULL;
    if (kind == 1 && front) {
        r->next = G.tar_head;
        G.tar_head = r;
        if (!G.tar_tail) G.tar_tail = r;
    } else if (kind == 1) {
        if (G.tar_tail) G.tar_tail->next = r; else G.tar_head = r;
        G.tar_tail = r;
    } else {
        if (G.meta_tail) G.meta_tail->next = r; else G.meta_head = r;
        G.meta_tail = r;
    }
    G.inflight[CLS(kind)]++;
    pthread_mutex_unlock(&G.mu);
    curl_multi_wakeup(G.multi);
    return 0;
}

// The configured libcurl handle for request r (kind may carry the 0x100 retry and 0x200 large
// flags), or NULL.
static CURL *setup_easy(Req *r, const char *u, uint32_t kind, const uint8_t *payload, size_t payload_len) {
    CURL *e = curl_easy_init();
    if (!e) return NULL;
    r->easy = e;
    curl_easy_setopt(e, CURLOPT_URL, u);
    curl_easy_setopt(e, CURLOPT_PRIVATE, r);
    curl_easy_setopt(e, CURLOPT_WRITEFUNCTION, on_body);
    curl_easy_setopt(e, CURLOPT_WRITEDATA, r);
    if ((kind & 0xff) != 1) {
        curl_easy_setopt(e, CURLOPT_HEADERFUNCTION, on_header);
        curl_easy_setopt(e, CURLOPT_HEADERDATA, r);
    }
    // HTTP/2 multiplexing (few TLS handshakes) for everything; a retry never reuses a
    // connection, so one stalled connection can't hold a download hostage. BNPM_HTTP1=1
    // switches to HTTP/1.1 over many connections.
    int h1 = G.http1;
    curl_easy_setopt(e, CURLOPT_HTTP_VERSION, h1 ? (long)CURL_HTTP_VERSION_1_1 : (long)CURL_HTTP_VERSION_2TLS);
    if (kind & 0x100) { // retry: never reuse a connection that may be the stalled one
        curl_easy_setopt(e, CURLOPT_FRESH_CONNECT, 1L);
        curl_easy_setopt(e, CURLOPT_FORBID_REUSE, 1L);
    }
    kind &= 0xff;
    r->kind = kind;
    curl_easy_setopt(e, CURLOPT_PIPEWAIT, h1 ? 0L : 1L);
    // HTTP/2 priorities: metadata (on the resolver's critical path) far above tarballs
    if (!h1 && getenv("BNPM_H2_PRIORITY")) curl_easy_setopt(e, CURLOPT_STREAM_WEIGHT, (kind & 0xff) == 1 ? 1L : 256L);
    curl_easy_setopt(e, CURLOPT_SHARE, G.share);
    curl_easy_setopt(e, CURLOPT_USERAGENT, G.user_agent);
    curl_easy_setopt(e, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(e, CURLOPT_MAXREDIRS, 5L);
    curl_easy_setopt(e, CURLOPT_REDIR_PROTOCOLS_STR, "https"); // redirects never downgrade to http
    curl_easy_setopt(e, CURLOPT_PROTOCOLS_STR, "https,http"); // URL checked above
    curl_easy_setopt(e, CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_setopt(e, CURLOPT_SSL_VERIFYHOST, 2L);
    if (G.ca_path) {
        curl_easy_setopt(e, CURLOPT_CAINFO, (char *)NULL);
        curl_easy_setopt(e, CURLOPT_CAPATH, "/etc/ssl/certs");
    }
    apply_net(e, u);
    curl_easy_setopt(e, CURLOPT_CONNECTTIMEOUT_MS, 10000L);
    curl_easy_setopt(e, CURLOPT_LOW_SPEED_LIMIT, 1L);
    curl_easy_setopt(e, CURLOPT_LOW_SPEED_TIME, 10L);
    curl_easy_setopt(e, CURLOPT_TCP_NODELAY, 1L);
    // Big receive buffer: fewer, larger reads and write callbacks for multi-MB tarballs.
    curl_easy_setopt(e, CURLOPT_BUFFERSIZE, 524288L);
    struct curl_slist *h = NULL;
    if (kind == 2) curl_easy_setopt(e, CURLOPT_ACCEPT_ENCODING, meta_encoding()); // full version document
    if (kind == 4) { // full packument with publish times (minimum release age)
        curl_easy_setopt(e, CURLOPT_ACCEPT_ENCODING, meta_encoding());
        h = curl_slist_append(h, "Accept: application/json");
    }
    if (kind == 0) {
        curl_easy_setopt(e, CURLOPT_ACCEPT_ENCODING, meta_encoding());
        h = curl_slist_append(h, "Accept: application/vnd.npm.install-v1+json; q=1.0, application/json; q=0.8, */*");
    }
    const char *ah = auth_for(u); // tokens are scoped to their registry prefix, never global
    if (ah) h = curl_slist_append(h, ah);
    if ((kind & 0xff) != 1 && payload_len > 0 && payload_len < 240) {
        char inm[300];
        snprintf(inm, sizeof inm, "If-None-Match: %.*s", (int)payload_len, (const char *)payload);
        h = curl_slist_append(h, inm);
    }
    if (h) curl_easy_setopt(e, CURLOPT_HTTPHEADER, h); // slist leaked per request: tiny, bounded by request count
    return e;
}

// Waits up to timeout_ms for one completion of class cls. out[0]=id out[1]=status (i64 bits)
// out[2]=body len out[3]=payload len. Returns 1 when a completion was written, 0 on timeout,
// 2 when the class is finished (metadata: nothing in flight; tarballs: sealed and drained).
int32_t bn_net_wait_kind(uint32_t cls, int32_t timeout_ms, uint64_t *out, size_t out_len) {
    if (out_len < 4 || cls > 1) return -1;
    if (!G.started && cls == 0) return 2;
    pthread_mutex_lock(&G.mu);
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    ts.tv_sec += timeout_ms / 1000;
    ts.tv_nsec += (long)(timeout_ms % 1000) * 1000000L;
    if (ts.tv_nsec >= 1000000000L) { ts.tv_sec++; ts.tv_nsec -= 1000000000L; }
    for (;;) {
        if (G.done_head[cls]) break;
        int finished = cls == 0 ? G.inflight[0] == 0 : (G.tar_sealed && G.inflight[1] == 0);
        if (finished) { pthread_mutex_unlock(&G.mu); return 2; }
        if (timeout_ms <= 0 || pthread_cond_timedwait(&G.cv, &G.mu, &ts) == ETIMEDOUT) { pthread_mutex_unlock(&G.mu); return 0; }
    }
    Done *d = G.done_head[cls];
    G.done_head[cls] = d->next;
    if (!G.done_head[cls]) G.done_tail[cls] = NULL;
    d->next = G.taken;
    G.taken = d;
    pthread_mutex_unlock(&G.mu);
    out[0] = d->id;
    out[1] = (uint64_t)d->status;
    out[2] = (uint64_t)d->len;
    out[3] = (uint64_t)d->payload_len;
    return 1;
}

// Metadata completions (the resolver's queue).
int32_t bn_net_wait(int32_t timeout_ms, uint64_t *out, size_t out_len) {
    uint64_t o[4];
    if (out_len < 3) return -1;
    int32_t rc = bn_net_wait_kind(0, timeout_ms, o, 4);
    if (rc == 1) { out[0] = o[0]; out[1] = o[1]; out[2] = o[2]; }
    return rc;
}

// Copies the job payload of a taken completion (call before bn_net_take, which frees it).
int32_t bn_net_payload(uint64_t id, uint8_t *dst, size_t dst_len) {
    pthread_mutex_lock(&G.mu);
    Done *d = G.taken;
    while (d && d->id != id) d = d->next;
    int32_t rc = -1;
    if (d && dst_len == d->payload_len) {
        if (d->payload_len) memcpy(dst, d->payload, d->payload_len);
        rc = 0;
    }
    pthread_mutex_unlock(&G.mu);
    return rc;
}

// Copies the body of completion `id` into dst (at least len bytes; callers reuse buffers) and frees it.
int32_t bn_net_take(uint64_t id, uint8_t *dst, size_t dst_len) {
    pthread_mutex_lock(&G.mu);
    Done **pp = &G.taken;
    while (*pp && (*pp)->id != id) pp = &(*pp)->next;
    Done *d = *pp;
    if (d) *pp = d->next;
    int freed_slot = d && d->kind == 1 && G.tar_active > 0;
    if (freed_slot) G.tar_active--;
    pthread_mutex_unlock(&G.mu);
    if (!d) return -1;
    if (freed_slot) curl_multi_wakeup(G.multi);
    int32_t rc = 0;
    if (dst_len < d->len) rc = -2;
    else if (d->len) memcpy(dst, d->buf, d->len);
    free(d->buf);
    free(d->payload);
    free(d);
    return rc;
}

// ---------------------------------------------------------------- hashing

int32_t bn_sha512(const uint8_t *p, size_t n, uint8_t *out, size_t out_len) {
    if (out_len != 64) return -1;
#ifdef __APPLE__
    CC_SHA512_CTX c;
    CC_SHA512_Init(&c);
    while (n > 0) {
        CC_LONG k = n > 0x40000000 ? 0x40000000 : (CC_LONG)n;
        CC_SHA512_Update(&c, p, k);
        p += k;
        n -= k;
    }
    CC_SHA512_Final(out, &c);
#else
    SHA512(p, n, out);
#endif
    return 0;
}

int32_t bn_sha1(const uint8_t *p, size_t n, uint8_t *out, size_t out_len) {
    if (out_len != 20) return -1;
#ifdef __APPLE__
    CC_SHA1_CTX c;
    CC_SHA1_Init(&c);
    while (n > 0) {
        CC_LONG k = n > 0x40000000 ? 0x40000000 : (CC_LONG)n;
        CC_SHA1_Update(&c, p, k);
        p += k;
        n -= k;
    }
    CC_SHA1_Final(out, &c);
#else
    SHA1(p, n, out);
#endif
    return 0;
}

// ---------------------------------------------------------------- filesystem

#ifndef __APPLE__
// Linux: copy one regular file, as a reflink (btrfs/XFS: instant, shares blocks) when the
// filesystem supports it, otherwise in-kernel with copy_file_range.
// Set once a reflink attempt fails on this filesystem: from then on every file is a single
// link() call instead of open/open/ioctl/close/unlink/link.
static int no_reflink;

// Decides no_reflink up front from the store's filesystem, before the first package is linked:
// ext2/3/4 and tmpfs never reflink. Without this, the first packages (the largest, such as
// next with 6,790 files) went through the per-file lstat + reflink attempt + path link()
// fallback on one thread before the first failed reflink flipped the flag; with a cold page
// cache that made warm installs about 2x slower than Bun on AWS (ext4).
static int reflink_probed;
static void probe_reflink(const char *store_path) {
    if (__atomic_exchange_n(&reflink_probed, 1, __ATOMIC_ACQ_REL)) return;
    struct statfs fs;
    if (statfs(store_path, &fs) != 0) return;
    if (fs.f_type == 0xEF53 /* ext2/3/4 */ || fs.f_type == 0x01021994 /* tmpfs */)
        __atomic_store_n(&no_reflink, 1, __ATOMIC_RELAXED);
}

// package-import-method (#49): 0 auto (clone, else hard link, else copy), 1 clone (fail
// without reflinks), 2 clone-or-copy, 3 hardlink, 4 copy. Set once before linking.
static int import_mode;

static int copy_bytes(int in, int out) {
    struct stat st;
    if (fstat(in, &st) != 0) return errno;
    off_t left = st.st_size;
    while (left > 0) {
        ssize_t n = copy_file_range(in, NULL, out, NULL, (size_t)left, 0);
        if (n < 0) { if (errno == EINTR) continue; return errno; }
        if (n == 0) break;
        left -= n;
    }
    return 0;
}

static int rm_entry(const char *p, const struct stat *sb, int flag, struct FTW *f) {
    (void)sb; (void)flag; (void)f;
    remove(p);
    return 0;
}

// Removes a half-made copy, so a failed import never looks like an installed package.
static void remove_tree(const char *p) { nftw(p, rm_entry, 16, FTW_DEPTH | FTW_PHYS); }

// The non-auto methods: exactly what was asked for.
static int import_one(const char *s, const char *d, mode_t mode) {
    if (import_mode == 3) return link(s, d) == 0 ? 0 : errno;
    int in = open(s, O_RDONLY | O_CLOEXEC);
    if (in < 0) return errno;
    int out = open(d, O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, mode & 0777);
    if (out < 0) { int e = errno; close(in); return e; }
    int rc = 0;
    if (import_mode == 4 || ioctl(out, FICLONE, in) != 0) {
        rc = import_mode == 1 ? (errno ? errno : EOPNOTSUPP) : copy_bytes(in, out);
    }
    close(in);
    close(out);
    if (rc != 0) unlink(d);
    return rc;
}

static int copy_one(const char *s, const char *d, mode_t mode) {
    if (import_mode != 0) return import_one(s, d, mode);
    if (__atomic_load_n(&no_reflink, __ATOMIC_RELAXED)) {
        if (link(s, d) == 0) return 0;
        if (errno != EXDEV && errno != EPERM && errno != EMLINK) return errno;
    }
    int in = open(s, O_RDONLY | O_CLOEXEC);
    if (in < 0) return errno;
    int out = open(d, O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, mode & 0777);
    if (out < 0) { int e = errno; close(in); return e; }
    if (ioctl(out, FICLONE, in) == 0) { close(in); close(out); return 0; }
    // no reflinks here (ext4): hard-link instead, as pnpm does, so nothing is copied
    __atomic_store_n(&no_reflink, 1, __ATOMIC_RELAXED);
    close(out);
    unlink(d);
    if (link(s, d) == 0) { close(in); return 0; }
    // different filesystem: copy the bytes in the kernel
    out = open(d, O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, mode & 0777);
    if (out < 0) { int e = errno; close(in); return e; }
    int rc = 0;
    struct stat st;
    fstat(in, &st);
    off_t left = st.st_size;
    while (left > 0) {
        ssize_t n = copy_file_range(in, NULL, out, NULL, (size_t)left, 0);
        if (n < 0) { if (errno == EINTR) continue; rc = errno; break; }
        if (n == 0) break;
        left -= n;
    }
    close(in);
    close(out);
    return rc;
}

static int copy_tree(const char *s, const char *d) {
    struct stat st;
    if (lstat(s, &st) != 0) return errno;
    if (S_ISLNK(st.st_mode)) {
        char t[PATH_MAX];
        ssize_t n = readlink(s, t, sizeof t - 1);
        if (n < 0) return errno;
        t[n] = 0;
        return symlink(t, d) == 0 ? 0 : errno;
    }
    if (S_ISREG(st.st_mode)) return copy_one(s, d, st.st_mode);
    if (!S_ISDIR(st.st_mode)) return 0;
    if (mkdir(d, st.st_mode & 0777) != 0) return errno;
    DIR *dir = opendir(s);
    if (!dir) return errno;
    struct dirent *e;
    int rc = 0;
    char cs[PATH_MAX], cd[PATH_MAX];
    while (!rc && (e = readdir(dir))) {
        if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) continue;
        if (snprintf(cs, sizeof cs, "%s/%s", s, e->d_name) >= (int)sizeof cs) { rc = ENAMETOOLONG; break; }
        if (snprintf(cd, sizeof cd, "%s/%s", d, e->d_name) >= (int)sizeof cd) { rc = ENAMETOOLONG; break; }
        rc = copy_tree(cs, cd);
    }
    closedir(dir);
    return rc;
}
#endif

#ifndef __APPLE__
// Hard-links a whole tree relative to open directory handles: one linkat per file and one
// mkdirat per directory, using the file type readdir already reports (no lstat per entry and
// no long absolute paths to resolve). Used when the filesystem has no reflinks.
static int link_tree_at(int sfd, int dfd) {
    int sfd2 = dup(sfd);
    if (sfd2 < 0) return errno;
    DIR *dir = fdopendir(sfd2);
    if (!dir) { int e = errno; close(sfd2); return e; }
    struct dirent *e;
    int rc = 0;
    while (!rc && (e = readdir(dir))) {
        const char *n = e->d_name;
        if (n[0] == '.' && (n[1] == 0 || (n[1] == '.' && n[2] == 0))) continue;
        unsigned char t = e->d_type;
        if (t == DT_UNKNOWN) {
            struct stat st;
            if (fstatat(sfd, n, &st, AT_SYMLINK_NOFOLLOW) != 0) { rc = errno; break; }
            t = S_ISDIR(st.st_mode) ? DT_DIR : S_ISLNK(st.st_mode) ? DT_LNK : S_ISREG(st.st_mode) ? DT_REG : DT_UNKNOWN;
        }
        if (t == DT_REG) {
            if (linkat(sfd, n, dfd, n, 0) != 0) rc = errno;
        } else if (t == DT_DIR) {
            if (mkdirat(dfd, n, 0755) != 0 && errno != EEXIST) { rc = errno; break; }
            int cs = openat(sfd, n, O_RDONLY | O_DIRECTORY | O_CLOEXEC | O_NOFOLLOW);
            int cd = openat(dfd, n, O_RDONLY | O_DIRECTORY | O_CLOEXEC | O_NOFOLLOW);
            if (cs < 0 || cd < 0) { rc = errno; if (cs >= 0) close(cs); if (cd >= 0) close(cd); break; }
            rc = link_tree_at(cs, cd);
            close(cs);
            close(cd);
        } else if (t == DT_LNK) {
            char tgt[PATH_MAX];
            ssize_t k = readlinkat(sfd, n, tgt, sizeof tgt - 1);
            if (k < 0) { rc = errno; break; }
            tgt[k] = 0;
            if (symlinkat(tgt, dfd, n) != 0) rc = errno;
        }
    }
    closedir(dir);
    return rc;
}
#endif

#ifndef __APPLE__
// Hard-links a store package into `d` from its sidecar listing (`<s>.files`: "d <dir>" and
// "f <file>" lines in creation order, written at extraction): one mkdirat per directory and
// one linkat per file through two root handles, with no directory scans. Returns -1 when
// there is no listing (packages unpacked by older versions), else 0 or an errno.
static int link_from_list(const char *s, const char *d) {
    char lp[PATH_MAX];
    if (snprintf(lp, sizeof lp, "%s.files", s) >= (int)sizeof lp) return -1;
    int lf = open(lp, O_RDONLY | O_CLOEXEC);
    if (lf < 0) return -1;
    struct stat st;
    if (fstat(lf, &st) != 0 || st.st_size <= 0 || st.st_size > (64 << 20)) { close(lf); return -1; }
    char *buf = malloc((size_t)st.st_size + 1);
    if (!buf) { close(lf); return -1; }
    size_t got = 0;
    while (got < (size_t)st.st_size) {
        ssize_t k = read(lf, buf + got, (size_t)st.st_size - got);
        if (k <= 0) break;
        got += (size_t)k;
    }
    close(lf);
    if (got != (size_t)st.st_size) { free(buf); return -1; }
    buf[got] = 0;
    if (mkdir(d, 0755) != 0 && errno != EEXIST) { int e = errno; free(buf); return e; }
    int sfd = open(s, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    int dfd = open(d, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    int rc = (sfd < 0 || dfd < 0) ? errno : 0;
    char *line = buf;
    while (!rc && *line) {
        char *nl = strchr(line, '\n');
        if (nl) *nl = 0;
        if (line[0] && line[1] == ' ') {
            const char *rel = line + 2;
            // the listing comes from bnpm's own validated extraction; still refuse anything
            // that could leave the package folder
            size_t rl = strlen(rel);
            int dotdot = (rl == 2 && rel[0] == '.' && rel[1] == '.') || strncmp(rel, "../", 3) == 0 || strstr(rel, "/../") != NULL || (rl >= 3 && strcmp(rel + rl - 3, "/..") == 0);
            if (rel[0] == '/' || dotdot) { rc = EINVAL; break; }
            if (line[0] == 'd') {
                if (mkdirat(dfd, rel, 0755) != 0 && errno != EEXIST) rc = errno;
            } else if (line[0] == 'f') {
                if (linkat(sfd, rel, dfd, rel, 0) != 0 && errno != EEXIST) rc = errno;
            }
        }
        if (!nl) break;
        line = nl + 1;
    }
    if (sfd >= 0) close(sfd);
    if (dfd >= 0) close(dfd);
    free(buf);
    return rc;
}
#endif

// Copy of a file or whole directory tree. macOS: one clonefile (APFS copy-on-write).
// Linux: per-file reflink, falling back to an in-kernel copy. Returns 0 or errno.
static int clone_paths(const char *s, const char *d);

int32_t bn_clone(const uint8_t *src, size_t sn, const uint8_t *dst, size_t dn) {
    char s[PATH_MAX], d[PATH_MAX];
    if (cpath(s, src, sn) || cpath(d, dst, dn)) return EINVAL;
    return clone_paths(s, d);
}

// Clones many store packages into the project at once. Linking is I/O-bound: with a cold page
// cache every link and directory read waits on the disk, and the disk serves many requests at
// once, so this uses more threads than cores (on AWS, 2 vCPUs: a warm Next.js install with a
// cold cache took 942 ms on 2 threads and 634 ms on 8; Bun 873 ms). `list` holds NUL-separated
// "src", "dst" pairs; errs[i] gets pair i's result (0, or an errno; EEXIST: already there).
typedef struct { char **src, **dst; uint64_t *errs; size_t n; size_t next; } CloneBatch;
static void *clone_batch_worker(void *arg) {
    CloneBatch *b = arg;
    for (;;) {
        size_t i = __atomic_fetch_add(&b->next, 1, __ATOMIC_RELAXED);
        if (i >= b->n) break;
        b->errs[i] = (uint64_t)clone_paths(b->src[i], b->dst[i]);
    }
    return NULL;
}
int32_t bn_clone_batch(const uint8_t *list, size_t ln, int32_t threads, uint64_t *errs, size_t ne) {
    char *buf = malloc(ln + 1);
    if (!buf) return ENOMEM;
    memcpy(buf, list, ln);
    buf[ln] = 0;
    size_t cap = ne, n = 0;
    char **src = calloc(cap ? cap : 1, sizeof(char *)), **dst = calloc(cap ? cap : 1, sizeof(char *));
    if (!src || !dst) { free(buf); free(src); free(dst); return ENOMEM; }
    size_t at = 0;
    while (at < ln && n < cap) {
        char *a = buf + at; at += strlen(a) + 1;
        if (at > ln) break;
        char *b = buf + at; at += strlen(b) + 1;
        src[n] = a; dst[n] = b; n++;
    }
    CloneBatch cb = { src, dst, errs, n, 0 };
#ifndef __APPLE__
    // decide reflink support before the threads start, so none of them races the probe
    if (n > 0) probe_reflink(src[0]);
#endif
    int t = threads < 1 ? 1 : threads > 64 ? 64 : threads;
    if ((size_t)t > n) t = (int)n;
    pthread_t th[64];
    int started = 0;
    for (int k = 1; k < t; k++) if (pthread_create(&th[started], NULL, clone_batch_worker, &cb) == 0) started++;
    clone_batch_worker(&cb);
    for (int k = 0; k < started; k++) pthread_join(th[k], NULL);
    free(buf); free(src); free(dst);
    return 0;
}

static int clone_paths(const char *s, const char *d) {
#ifdef __APPLE__
    if (clonefile(s, d, CLONE_NOFOLLOW | CLONE_NOOWNERCOPY) == 0) return 0;
    int e = errno;
    if (e == EEXIST) return e;
    if (copyfile(s, d, NULL, COPYFILE_ALL | COPYFILE_RECURSIVE | COPYFILE_CLONE | COPYFILE_NOFOLLOW) == 0) return 0;
    return errno ? errno : e;
#else
    struct stat st;
    if (lstat(d, &st) == 0) return EEXIST;
    // clone, clone-or-copy and copy (#49) never hard-link: each file goes through import_one
    if (import_mode == 1 || import_mode == 2 || import_mode == 4) {
        if (import_mode == 1) {
            // clone on a file system known not to clone (ext4, tmpfs): fail before copying
            probe_reflink(s);
            if (__atomic_load_n(&no_reflink, __ATOMIC_RELAXED)) return EOPNOTSUPP;
        }
        int rc = copy_tree(s, d);
        if (rc != 0) remove_tree(d);
        return rc;
    }
    probe_reflink(s);
    if (import_mode == 3) __atomic_store_n(&no_reflink, 1, __ATOMIC_RELAXED);
    if (__atomic_load_n(&no_reflink, __ATOMIC_RELAXED)) {
        int lr = link_from_list(s, d);
        if (lr == 0) return 0;
        if (lr > 0 && lr != EXDEV) return lr;
        if (lr == EXDEV) return copy_tree(s, d);
        // no listing: scan the directory below
    }
    if (__atomic_load_n(&no_reflink, __ATOMIC_RELAXED) && lstat(s, &st) == 0 && S_ISDIR(st.st_mode)) {
        // known reflink-less filesystem: hard-link the tree via directory handles
        if (mkdir(d, st.st_mode & 0777) != 0) return errno;
        int sfd = open(s, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
        int dfd = open(d, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
        int rc = (sfd < 0 || dfd < 0) ? errno : link_tree_at(sfd, dfd);
        if (sfd >= 0) close(sfd);
        if (dfd >= 0) close(dfd);
        if (rc != EXDEV) return rc;
        // across filesystems: fall through to copying
    }
    return copy_tree(s, d);
#endif
}

// The C library in npm's naming for the `libc` field: "glibc", "musl", or "" when the
// platform has no such distinction (macOS), in which case npm ignores the field.
int32_t bn_libc(uint8_t *out, size_t out_len) {
#ifdef __linux__
    char v[64];
    const char *name = "musl";
#ifdef _CS_GNU_LIBC_VERSION
    if (confstr(_CS_GNU_LIBC_VERSION, v, sizeof v) > 0) name = "glibc";
#endif
    size_t n = strlen(name);
    if (n > out_len) return -1;
    memcpy(out, name, n);
    return (int32_t)n;
#else
    (void)out; (void)out_len;
    return 0;
#endif
}

// The CPU in npm's naming (process.arch): arm64, x64, ia32, arm, ...
int32_t bn_arch(uint8_t *out, size_t out_len) {
    struct utsname u;
    if (uname(&u) != 0) return -1;
    const char *a = u.machine;
    if (!strcmp(a, "aarch64") || !strcmp(a, "arm64")) a = "arm64";
    else if (!strcmp(a, "x86_64") || !strcmp(a, "amd64")) a = "x64";
    else if (a[0] == 'i' && strstr(a, "86")) a = "ia32";
    else if (!strncmp(a, "arm", 3)) a = "arm";
    size_t n = strlen(a);
    if (n > out_len) return -1;
    memcpy(out, a, n);
    return (int32_t)n;
}

int32_t bn_symlink(const uint8_t *target, size_t tn, const uint8_t *link, size_t ln) {
    char t[PATH_MAX], l[PATH_MAX];
    if (cpath(t, target, tn) || cpath(l, link, ln)) return EINVAL;
    if (symlink(t, l) == 0) return 0;
    return errno;
}

// package-import-method (#49), see import_mode. macOS always clones with clonefile: an APFS
// clone is an independent copy, so the store cannot change through node_modules there.
void bn_set_import_mode(int32_t m) {
#ifndef __APPLE__
    import_mode = m;
#else
    (void)m;
#endif
}

int32_t bn_hardlink(const uint8_t *from, size_t fn, const uint8_t *to, size_t tn) {
    char f[PATH_MAX], t[PATH_MAX];
    if (cpath(f, from, fn) || cpath(t, to, tn)) return EINVAL;
    if (link(f, t) == 0) return 0;
    return errno;
}

// Creates a new file (O_EXCL, never follows symlinks) with the given mode.
int32_t bn_write_file(const uint8_t *path, size_t pn, const uint8_t *data, size_t n, uint32_t mode) {
    static int dry = -1;
    if (dry < 0) dry = getenv("BNPM_EXP_DRYWRITE") != NULL;
    if (dry) return 0;
    char p[PATH_MAX];
    if (cpath(p, path, pn)) return EINVAL;
    int fd = open(p, O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW | O_CLOEXEC, (mode_t)(mode & 0777));
    if (fd < 0) return errno;
    while (n > 0) {
        ssize_t w = write(fd, data, n);
        if (w < 0) {
            if (errno == EINTR) continue;
            int e = errno;
            close(fd);
            return e;
        }
        data += w;
        n -= (size_t)w;
    }
    close(fd);
    return 0;
}

int32_t bn_chmod(const uint8_t *path, size_t pn, uint32_t mode) {
    char p[PATH_MAX];
    if (cpath(p, path, pn)) return EINVAL;
    if (chmod(p, (mode_t)(mode & 07777)) == 0) return 0;
    return errno;
}

int32_t bn_mkdir(const uint8_t *path, size_t pn) {
    char p[PATH_MAX];
    if (cpath(p, path, pn)) return EINVAL;
    if (mkdir(p, 0755) == 0) return 0;
    return errno;
}

// 0 = missing, 1 = dir, 2 = file, 3 = symlink, 4 = other (lstat).
int32_t bn_kind(const uint8_t *path, size_t pn) {
    char p[PATH_MAX];
    struct stat st;
    if (cpath(p, path, pn)) return -1;
    if (lstat(p, &st) != 0) return 0;
    if (S_ISDIR(st.st_mode)) return 1;
    if (S_ISREG(st.st_mode)) return 2;
    if (S_ISLNK(st.st_mode)) return 3;
    return 4;
}

/* The process id, for temporary names no other bnpm process uses at the same time. */
int32_t bn_pid(void) {
    return (int32_t)getpid();
}

int64_t bn_now_ms(void) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (int64_t)tv.tv_sec * 1000 + tv.tv_usec / 1000;
}

// ---------------------------------------------------------------- scripts

#include <spawn.h>
#include <sys/wait.h>
extern char **environ;

// Runs `/bin/sh -c cmd` in cwd with PATH=path_prefix:$PATH. Returns the exit status,
// or -errno when it cannot start.
int32_t bn_run(const uint8_t *cwd, size_t cn, const uint8_t *cmd, size_t mn, const uint8_t *pre, size_t pn) {
    char c[PATH_MAX];
    if (cpath(c, cwd, cn)) return -EINVAL;
    char *script = malloc(mn + 1);
    memcpy(script, cmd, mn);
    script[mn] = 0;
    const char *old = getenv("PATH");
    size_t plen = pn + 1 + (old ? strlen(old) : 0) + 6;
    char *path = malloc(plen);
    snprintf(path, plen, "PATH=%.*s:%s", (int)pn, (const char *)pre, old ? old : "");
    size_t n = 0;
    while (environ[n]) n++;
    char **env = calloc(n + 2, sizeof(char *));
    size_t k = 0;
    for (size_t i = 0; i < n; i++) if (strncmp(environ[i], "PATH=", 5) != 0) env[k++] = environ[i];
    env[k++] = path;
    env[k] = NULL;
    posix_spawn_file_actions_t fa;
    posix_spawn_file_actions_init(&fa);
#ifdef __APPLE__
    posix_spawn_file_actions_addchdir_np(&fa, c);
#else
    posix_spawn_file_actions_addchdir_np(&fa, c);
#endif
    char *argv[] = {"/bin/sh", "-c", script, NULL};
    pid_t pid;
    int rc = posix_spawn(&pid, "/bin/sh", &fa, NULL, argv, env);
    posix_spawn_file_actions_destroy(&fa);
    free(env);
    if (rc != 0) { free(script); free(path); return -rc; }
    int st = 0;
    while (waitpid(pid, &st, 0) < 0 && errno == EINTR) {}
    free(script);
    free(path);
    return WIFEXITED(st) ? WEXITSTATUS(st) : 128 + WTERMSIG(st);
}

int32_t bn_unlink(const uint8_t *path, size_t pn) {
    char p[PATH_MAX];
    if (cpath(p, path, pn)) return EINVAL;
    if (unlink(p) == 0) return 0;
    return errno;
}

// Reads a symlink's target into out; returns the length, or -errno.
// Names of the subdirectories of path, one per line, skipping dot-entries and node_modules (for
// workspace globs over large source trees). Returns the bytes needed: when that exceeds cap,
// nothing usable was written and the caller retries with a bigger buffer; -errno on error.
int64_t bn_subdirs(const uint8_t *path, size_t pn, uint8_t *out, size_t cap) {
    char p[PATH_MAX];
    if (cpath(p, path, pn)) return -EINVAL;
    DIR *d = opendir(p);
    if (!d) return -errno;
    size_t n = 0;
    struct dirent *e;
    while ((e = readdir(d))) {
        if (e->d_name[0] == '.' || strcmp(e->d_name, "node_modules") == 0) continue;
        int dir = e->d_type == DT_DIR;
        if (e->d_type == DT_UNKNOWN) {
            char c[PATH_MAX];
            struct stat st;
            if (snprintf(c, sizeof c, "%s/%s", p, e->d_name) < (int)sizeof c && lstat(c, &st) == 0) dir = S_ISDIR(st.st_mode);
        }
        if (!dir) continue;
        size_t l = strlen(e->d_name);
        if (n + l + 1 <= cap) { memcpy(out + n, e->d_name, l); out[n + l] = '\n'; }
        n += l + 1;
    }
    closedir(d);
    return (int64_t)n;
}

int64_t bn_readlink(const uint8_t *path, size_t pn, uint8_t *out, size_t on) {
    char p[PATH_MAX];
    if (cpath(p, path, pn)) return -EINVAL;
    ssize_t r = readlink(p, (char *)out, on);
    if (r < 0) return -errno;
    return (int64_t)r;
}

// Writes one package's files in a single call. Blood has already parsed and validated every
// tar entry (no absolute paths, no `..`, no links); this only performs the syscalls, relative
// to `base` so the kernel never re-walks the long store prefix.
// index: per entry 6 u64s: kind (0 file, 1 dir), mode, path_off, path_len, data_off, data_len
// (offsets into blob). Returns 0, or errno in the low 32 bits and the entry number above.
int64_t bn_write_tree(const uint8_t *base, size_t bn, const uint8_t *blob, size_t blen,
                      const uint64_t *idx, size_t ilen) {
    char b[PATH_MAX], rel[PATH_MAX];
    if (cpath(b, base, bn)) return EINVAL;
    if (mkdir(b, 0755) != 0 && errno != EEXIST) return errno;
    int bfd = open(b, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    if (bfd < 0) return errno;
    for (size_t e = 0; e + 6 <= ilen; e += 6) {
        uint64_t kind = idx[e], mode = idx[e + 1], po = idx[e + 2], pl = idx[e + 3], dof = idx[e + 4], dl = idx[e + 5];
        if (po > blen || pl > blen - po || dof > blen || dl > blen - dof || pl == 0 || pl >= PATH_MAX) { close(bfd); return ((int64_t)(e / 6) << 32) | EINVAL; }
        memcpy(rel, blob + po, pl);
        rel[pl] = 0;
        if (rel[0] == '/' || memchr(rel, 0, pl)) { close(bfd); return ((int64_t)(e / 6) << 32) | EINVAL; }
        if (kind == 1) {
            if (mkdirat(bfd, rel, 0755) != 0 && errno != EEXIST) { int er = errno; close(bfd); return ((int64_t)(e / 6) << 32) | er; }
            continue;
        }
        int fd = openat(bfd, rel, O_WRONLY | O_CREAT | O_TRUNC | O_NOFOLLOW | O_CLOEXEC, (mode_t)(mode & 0777));
        if (fd < 0) { int er = errno; close(bfd); return ((int64_t)(e / 6) << 32) | er; }
        const uint8_t *d = blob + dof;
        size_t left = dl;
        while (left > 0) {
            ssize_t w = write(fd, d, left);
            if (w < 0) { if (errno == EINTR) continue; int er = errno; close(fd); close(bfd); return ((int64_t)(e / 6) << 32) | er; }
            d += w;
            left -= (size_t)w;
        }
        close(fd);
    }
    close(bfd);
    return 0;
}

// Reads exactly out_len bytes at offset off from path. Returns bytes read or -errno.
int64_t bn_read_at(const uint8_t *path, size_t pn, uint64_t off, uint8_t *out, size_t out_len) {
    char p[PATH_MAX];
    if (cpath(p, path, pn)) return -EINVAL;
    int fd = open(p, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return -errno;
    size_t got = 0;
    while (got < out_len) {
        ssize_t r = pread(fd, out + got, out_len - got, (off_t)(off + got));
        if (r < 0) { if (errno == EINTR) continue; int e = errno; close(fd); return -e; }
        if (r == 0) break;
        got += (size_t)r;
    }
    close(fd);
    return (int64_t)got;
}

// ---------------------------------------------------------------- gzip

#include <zlib.h>

// Inflates a whole gzip member set into out (sized by the caller from the gzip trailer).
// Returns bytes written, -1 on corrupt input, -2 when out is too small.
int64_t bn_gunzip(const uint8_t *in, size_t in_len, uint8_t *out, size_t out_len) {
    z_stream z;
    memset(&z, 0, sizeof z);
    if (inflateInit2(&z, 16 + MAX_WBITS) != Z_OK) return -1;
    size_t done = 0;
    const uint8_t *src = in;
    size_t left = in_len;
    for (;;) {
        z.next_in = (Bytef *)src;
        z.avail_in = (uInt)(left > 0x40000000 ? 0x40000000 : left);
        z.next_out = out + done;
        z.avail_out = (uInt)((out_len - done) > 0x40000000 ? 0x40000000 : (out_len - done));
        size_t in_before = z.avail_in, out_before = z.avail_out;
        int rc = inflate(&z, Z_NO_FLUSH);
        src += in_before - z.avail_in;
        left -= in_before - z.avail_in;
        done += out_before - z.avail_out;
        if (rc == Z_STREAM_END) {
            // concatenated gzip members (allowed by the format)
            if (left == 0) break;
            inflateReset(&z);
            continue;
        }
        if (rc == Z_BUF_ERROR && done == out_len) { inflateEnd(&z); return -2; }
        if (rc != Z_OK) { inflateEnd(&z); return -1; }
        if (left == 0 && z.avail_out != 0) { inflateEnd(&z); return -1; } // truncated
    }
    inflateEnd(&z);
    return (int64_t)done;
}

// ---------------------------------------------------------------- streaming extraction
//
// Blood drives the stream: it feeds compressed bytes, receives decompressed chunks, runs them
// through its validating tar reader and writes each file's bytes as they appear. Nothing here
// decides paths or policy; these are the syscalls.

// A gzip decoder handle (0 on failure).
uint64_t bn_gz_open(void) {
    z_stream *z = calloc(1, sizeof(z_stream));
    if (!z) return 0;
    if (inflateInit2(z, 16 + MAX_WBITS) != Z_OK) { free(z); return 0; }
    return (uint64_t)(uintptr_t)z;
}

void bn_gz_close(uint64_t h) {
    z_stream *z = (z_stream *)(uintptr_t)h;
    if (!z) return;
    inflateEnd(z);
    free(z);
}

// Decompresses from in[state[0]..] into out. state[0] = input consumed so far (updated),
// state[1] = 1 once the stream has ended. Returns bytes produced, or -1 on corrupt input.
int64_t bn_gz_step(uint64_t h, const uint8_t *in, size_t in_len, uint8_t *out, size_t out_len, uint64_t *state, size_t st_len) {
    z_stream *z = (z_stream *)(uintptr_t)h;
    if (!z || st_len < 2) return -1;
    size_t off = (size_t)state[0];
    if (state[1]) return 0;
    if (off > in_len) return -1;
    z->next_in = (Bytef *)(in + off);
    z->avail_in = (uInt)(in_len - off);
    z->next_out = out;
    z->avail_out = (uInt)out_len;
    int rc = inflate(z, Z_NO_FLUSH);
    state[0] = (uint64_t)(in_len - z->avail_in);
    int64_t produced = (int64_t)(out_len - z->avail_out);
    if (rc == Z_STREAM_END) {
        if (state[0] < in_len) inflateReset(z); // another gzip member follows
        else state[1] = 1;
        return produced;
    }
    if (rc == Z_OK || (rc == Z_BUF_ERROR && produced > 0)) return produced;
    if (rc == Z_BUF_ERROR && z->avail_in == 0) return -1; // truncated
    return -1;
}

// mkdir + open a directory fd (creating it). Returns fd or -errno.
int32_t bn_dir_open(const uint8_t *path, size_t pn) {
    char p[PATH_MAX];
    if (cpath(p, path, pn)) return -EINVAL;
    if (mkdir(p, 0755) != 0 && errno != EEXIST) return -errno;
    int fd = open(p, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    return fd < 0 ? -errno : fd;
}

int32_t bn_mkdirat(int32_t dfd, const uint8_t *rel, size_t rn) {
    char r[PATH_MAX];
    if (cpath(r, rel, rn) || r[0] == '/') return EINVAL;
    if (mkdirat(dfd, r, 0755) == 0 || errno == EEXIST) return 0;
    return errno;
}

// Creates (or truncates: duplicate tar entries, last wins) a file below dfd without following
// symlinks. Returns fd or -errno.
int32_t bn_openat(int32_t dfd, const uint8_t *rel, size_t rn, uint32_t mode) {
    char r[PATH_MAX];
    if (cpath(r, rel, rn) || r[0] == '/') return -EINVAL;
    int fd = openat(dfd, r, O_WRONLY | O_CREAT | O_TRUNC | O_NOFOLLOW | O_CLOEXEC, (mode_t)(mode & 0777));
    return fd < 0 ? -errno : fd;
}

int32_t bn_write_fd(int32_t fd, const uint8_t *data, size_t n) {
    while (n > 0) {
        ssize_t w = write(fd, data, n);
        if (w < 0) { if (errno == EINTR) continue; return errno; }
        data += w;
        n -= (size_t)w;
    }
    return 0;
}

int32_t bn_close_fd(int32_t fd) { return close(fd) == 0 ? 0 : errno; }

// ---------------------------------------------------------------- whole-buffer gzip (libdeflate)
//
// libdeflate (vendored, MIT) decodes about twice as fast as zlib but needs the whole output
// buffer, so Blood uses it for packages up to a size cap and streams anything larger.
#include "libdeflate/libdeflate.h"

static __thread struct libdeflate_decompressor *tl_dec;

// Inflates a whole gzip stream into out (sized from the gzip trailer). Returns bytes written,
// or -1 on corrupt input / size mismatch (the caller then falls back to streaming zlib).
int64_t bn_inflate_all(const uint8_t *in, size_t in_len, uint8_t *out, size_t out_len) {
    if (!tl_dec && !(tl_dec = libdeflate_alloc_decompressor())) return -1;
    size_t in_used = 0, out_got = 0;
    enum libdeflate_result r = libdeflate_gzip_decompress_ex(tl_dec, in, in_len, out, out_len, &in_used, &out_got);
    if (r != LIBDEFLATE_SUCCESS || in_used != in_len) return -1; // multi-member or bad: stream instead
    return (int64_t)out_got;
}

// Giant packages (hundreds of MB unpacked): inflate whole into a per-thread buffer that is
// reused across packages and backed by transparent huge pages, so it costs a few hundred page
// faults instead of tens of thousands, with no zero-fill. Blood copies it out in chunks.
#include <sys/mman.h>
static __thread uint8_t *tl_big;
static __thread size_t tl_big_cap, tl_big_len;

// With BNPM_LOW_MEMORY=1, giant packages (next: 157 MB unpacked) take turns: one worker at a
// time holds a giant buffer, so peak memory is one giant, not one per worker.
static pthread_mutex_t big_mu = PTHREAD_MUTEX_INITIALIZER;
static __thread int tl_big_locked;
#define GIANT ((uint64_t)64 << 20)

int64_t bn_big_inflate(const uint8_t *in, size_t in_len, uint64_t want) {
    if (want == 0 || want > ((uint64_t)1 << 32)) return -1;
    // opt-in (BNPM_LOW_MEMORY=1): ~20% less peak memory on Next.js, ~5% slower
    static int low_mem = -1;
    if (low_mem < 0) { const char *lm = getenv("BNPM_LOW_MEMORY"); low_mem = lm && lm[0] == '1'; }
    if (low_mem && want > GIANT && !tl_big_locked) { pthread_mutex_lock(&big_mu); tl_big_locked = 1; }
    if (tl_big_cap < want) {
        if (tl_big) munmap(tl_big, tl_big_cap);
        size_t cap = (want + (2u << 20) - 1) & ~(size_t)((2u << 20) - 1);
        void *p = mmap(NULL, cap, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (p == MAP_FAILED) { tl_big = NULL; tl_big_cap = 0; return -1; }
#ifdef MADV_HUGEPAGE
        madvise(p, cap, MADV_HUGEPAGE);
#endif
        tl_big = p;
        tl_big_cap = cap;
    }
    if (!tl_dec && !(tl_dec = libdeflate_alloc_decompressor())) return -1;
    size_t used = 0, got = 0;
    if (libdeflate_gzip_decompress_ex(tl_dec, in, in_len, tl_big, want, &used, &got) != LIBDEFLATE_SUCCESS || used != in_len || got != want) return -1;
    tl_big_len = got;
    return (int64_t)got;
}

// Copies bytes [at, at+len(out)) of the last bn_big_inflate output into out. Returns bytes copied.
int64_t bn_big_read(uint64_t at, uint8_t *out, size_t out_len) {
    if (!tl_big || at >= tl_big_len) return 0;
    size_t n = tl_big_len - at < out_len ? tl_big_len - at : out_len;
    memcpy(out, tl_big + at, n);
    return (int64_t)n;
}

// ---------------------------------------------------------------- one-shot JSON POST (audit)
//
// A blocking HTTPS POST for commands that need one request (audit's bulk advisory query), kept
// apart from the GET engine. The response stays here until bn_http_take copies it out.
static uint8_t *post_buf;
static size_t post_len, post_cap;

static size_t on_post_body(char *d, size_t sz, size_t nm, void *ud) {
    (void)ud;
    size_t n = sz * nm;
    if (post_len + n > post_cap) {
        size_t c = post_cap ? post_cap * 2 : 65536;
        while (c < post_len + n) c *= 2;
        uint8_t *b = realloc(post_buf, c);
        if (!b) return 0;
        post_buf = b;
        post_cap = c;
    }
    memcpy(post_buf + post_len, d, n);
    post_len += n;
    return n;
}

// Returns the HTTP status (negative on transport failure); the body length via bn_http_len.
int64_t bn_http_post(const uint8_t *url, size_t ul, const uint8_t *body, size_t bl) {
    if (ul == 0 || ul > 4096) return -1;
    if (ensure_curl() != 0) return -4;
    char u[4097];
    memcpy(u, url, ul);
    u[ul] = 0;
    if (offline_mode) return -9;
    if (!url_allowed(u)) return -3;
    post_len = 0;
    CURL *e = curl_easy_init();
    if (!e) return -2;
    struct curl_slist *h = curl_slist_append(NULL, "Content-Type: application/json");
    h = curl_slist_append(h, "Accept: application/json");
    curl_easy_setopt(e, CURLOPT_URL, u);
    curl_easy_setopt(e, CURLOPT_HTTPHEADER, h);
    curl_easy_setopt(e, CURLOPT_POSTFIELDS, (const char *)body);
    curl_easy_setopt(e, CURLOPT_POSTFIELDSIZE_LARGE, (curl_off_t)bl);
    curl_easy_setopt(e, CURLOPT_WRITEFUNCTION, on_post_body);
    curl_easy_setopt(e, CURLOPT_USERAGENT, "bnpm/" BNPM_VERSION " (blood)");
    curl_easy_setopt(e, CURLOPT_PROTOCOLS_STR, "https,http"); // URL checked above
    curl_easy_setopt(e, CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_setopt(e, CURLOPT_SSL_VERIFYHOST, 2L);
    apply_net(e, u);
    curl_easy_setopt(e, CURLOPT_TIMEOUT_MS, 60000L);
    curl_easy_setopt(e, CURLOPT_ACCEPT_ENCODING, meta_encoding());
    long status = -5;
    if (curl_easy_perform(e) == CURLE_OK) curl_easy_getinfo(e, CURLINFO_RESPONSE_CODE, &status);
    curl_easy_cleanup(e);
    curl_slist_free_all(h);
    return (int64_t)status;
}

int64_t bn_http_len(void) { return (int64_t)post_len; }

int32_t bn_http_take(uint8_t *out, size_t out_len) {
    if (out_len < post_len) return -1;
    if (post_len) memcpy(out, post_buf, post_len);
    return 0;
}

// ---------------------------------------------------------------- gzip (pack)
uint64_t bn_gzip_bound(uint64_t n) { return (uint64_t)compressBound((uLong)n) + 64; }

// Gzip-compresses `in` into `out` (sized with bn_gzip_bound). Returns the size, or -1. The
// header carries no timestamp, so the same input always gives the same bytes.
int64_t bn_gzip(const uint8_t *in, size_t n, uint8_t *out, size_t cap) {
    z_stream z;
    memset(&z, 0, sizeof z);
    if (deflateInit2(&z, 9, Z_DEFLATED, 15 + 16, 9, Z_DEFAULT_STRATEGY) != Z_OK) return -1;
    z.next_in = (Bytef *)in;
    z.avail_in = (uInt)n;
    z.next_out = out;
    z.avail_out = (uInt)cap;
    int rc = deflate(&z, Z_FINISH);
    int64_t got = (int64_t)z.total_out;
    deflateEnd(&z);
    return rc == Z_STREAM_END ? got : -1;
}

int32_t bn_is_exec(const uint8_t *p, size_t n) {
    char path[PATH_MAX];
    if (n >= sizeof path) return 0;
    memcpy(path, p, n);
    path[n] = 0;
    struct stat st;
    return stat(path, &st) == 0 && (st.st_mode & 0111) ? 1 : 0;
}

// One-shot registry request (publish, view, dist-tag, deprecate, owner, unpublish, login, ...):
// method GET, PUT, POST or DELETE; an optional JSON body; an optional token (sent only over
// https, or plain http to this machine); an optional one-time password (npm-otp header).
// Returns the HTTP status (negative on transport failure); the body via bn_http_len/take.
int64_t bn_http_req(const uint8_t *method, size_t ml, const uint8_t *url, size_t ul, const uint8_t *body, size_t bl,
                    const uint8_t *tok, size_t tl, const uint8_t *otp, size_t ol) {
    if (ul == 0 || ul > 4096 || tl > MAX_TOKEN || ml == 0 || ml > 7 || ol > 64) return -1;
    char m[8];
    memcpy(m, method, ml);
    m[ml] = 0;
    if (strcmp(m, "GET") && strcmp(m, "PUT") && strcmp(m, "POST") && strcmp(m, "DELETE")) return -1;
    for (size_t i = 0; i < ol; i++) if (!isalnum(otp[i])) return -1;
    if (ensure_curl() != 0) return -4;
    char u[4097];
    memcpy(u, url, ul);
    u[ul] = 0;
    if (offline_mode) return -9;
    if (!url_allowed(u)) return -3;
    if (tl > 0 && !token_allowed(u)) return -6; // never send a token over plain http off this machine
    post_len = 0;
    CURL *e = curl_easy_init();
    if (!e) return -2;
    struct curl_slist *h = curl_slist_append(NULL, "Accept: application/json");
    if (bl > 0) h = curl_slist_append(h, "Content-Type: application/json");
    char *auth = NULL;
    if (tl > 0) {
        auth = bearer_header(tok, tl);
        if (!auth) { curl_slist_free_all(h); curl_easy_cleanup(e); return -1; }
        h = curl_slist_append(h, auth);
    }
    char otph[80];
    if (ol > 0) {
        snprintf(otph, sizeof otph, "npm-otp: %.*s", (int)ol, (const char *)otp);
        h = curl_slist_append(h, otph);
    }
    curl_easy_setopt(e, CURLOPT_URL, u);
    curl_easy_setopt(e, CURLOPT_HTTPHEADER, h);
    if (strcmp(m, "GET") == 0) {
        curl_easy_setopt(e, CURLOPT_HTTPGET, 1L);
    } else {
        curl_easy_setopt(e, CURLOPT_CUSTOMREQUEST, m);
        curl_easy_setopt(e, CURLOPT_POSTFIELDS, bl > 0 ? (const char *)body : "");
        curl_easy_setopt(e, CURLOPT_POSTFIELDSIZE_LARGE, (curl_off_t)bl);
    }
    curl_easy_setopt(e, CURLOPT_WRITEFUNCTION, on_post_body);
    curl_easy_setopt(e, CURLOPT_USERAGENT, "bnpm/" BNPM_VERSION " (blood)");
    curl_easy_setopt(e, CURLOPT_PROTOCOLS_STR, "https,http");
    curl_easy_setopt(e, CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_setopt(e, CURLOPT_SSL_VERIFYHOST, 2L);
    apply_net(e, u);
    curl_easy_setopt(e, CURLOPT_TIMEOUT_MS, 120000L);
    curl_easy_setopt(e, CURLOPT_ACCEPT_ENCODING, meta_encoding());
    long status = -5;
    if (curl_easy_perform(e) == CURLE_OK) curl_easy_getinfo(e, CURLINFO_RESPONSE_CODE, &status);
    curl_easy_cleanup(e);
    curl_slist_free_all(h);
    free(auth);
    return (int64_t)status;
}

// One-shot authenticated PUT (publish). Same response handling as bn_http_post.
int64_t bn_http_put(const uint8_t *url, size_t ul, const uint8_t *body, size_t bl, const uint8_t *tok, size_t tl) {
    return bn_http_req((const uint8_t *)"PUT", 3, url, ul, body, bl, tok, tl, NULL, 0);
}

// Gives a large per-thread inflate buffer back to the kernel after use, so two workers that
// each unpacked a giant package don't both keep hundreds of MB resident.
void bn_big_release(void) {
    if (tl_big && tl_big_cap > ((size_t)32 << 20)) {
        munmap(tl_big, tl_big_cap);
        tl_big = NULL;
        tl_big_cap = 0;
        tl_big_len = 0;
    }
    if (tl_big_locked) { tl_big_locked = 0; pthread_mutex_unlock(&big_mu); }
}

// Index just past the JSON value starting at `at` (a non-space byte), or -1 when the input
// ends first. Bracket matching that skips string contents; values are not validated here
// (bnpm decodes every value it uses with Blood's strict JSON parser).

// Hard-link count of a file (lstat), or -1. Used by `store prune`: a store file still
// linked into some project has a count above 1.
int64_t bn_nlink(const uint8_t *p, size_t n) {
    char path[PATH_MAX];
    if (n >= sizeof path) return -1;
    memcpy(path, p, n);
    path[n] = 0;
    struct stat st;
    if (lstat(path, &st) != 0) return -1;
    return (int64_t)st.st_nlink;
}

// ---------------------------------------------------------------- own executable
// The absolute, resolved path of the running bnpm binary (npm_execpath for scripts), into out;
// returns its length, or -1.
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif
int32_t bn_self_exe(uint8_t *out, size_t cap) {
    char raw[PATH_MAX], real[PATH_MAX];
#ifdef __APPLE__
    uint32_t sz = sizeof raw;
    if (_NSGetExecutablePath(raw, &sz) != 0) return -1;
#else
    ssize_t l = readlink("/proc/self/exe", raw, sizeof raw - 1);
    if (l <= 0) return -1;
    raw[l] = 0;
#endif
    if (!realpath(raw, real)) return -1;
    size_t n = strlen(real);
    if (n > cap) return -1;
    memcpy(out, real, n);
    return (int32_t)n;
}
