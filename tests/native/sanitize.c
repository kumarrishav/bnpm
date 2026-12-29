// Runs native/bnpm.c's pure helpers under AddressSanitizer and UndefinedBehaviorSanitizer:
// hashing, the gzip decoders fed valid, truncated and random input, the URL policy and the
// tree writer's bounds checks. Blood cannot link a sanitized binary, so this compiles the C
// layer on its own. Run with tests/sanitize.sh.
#include "../../native/bnpm.c"

#include <assert.h>
#include <stdio.h>

static int checks;
#define CHECK(c) do { if (!(c)) { fprintf(stderr, "%s:%d: CHECK(%s) failed\n", __FILE__, __LINE__, #c); exit(1); } checks++; } while (0)

static uint64_t rng = 0x9e3779b97f4a7c15ull;
static uint32_t rnd(void) { rng ^= rng << 13; rng ^= rng >> 7; rng ^= rng << 17; return (uint32_t)rng; }

static int allowed(const char *u) { return bn_url_allowed((const uint8_t *)u, strlen(u)); }

static void test_hashes(void) {
    uint8_t out[64];
    CHECK(bn_sha512((const uint8_t *)"abc", 3, out, sizeof out) == 0);
    static const uint8_t want[8] = {0xdd, 0xaf, 0x35, 0xa1, 0x93, 0x61, 0x7a, 0xba};
    CHECK(memcmp(out, want, 8) == 0);
    CHECK(bn_sha1((const uint8_t *)"abc", 3, out, 20) == 0);
    CHECK(out[0] == 0xa9 && out[1] == 0x99);
}

// Every decoder must reject (not crash on) each prefix of a valid stream and random bytes.
static void decode_all_ways(const uint8_t *gz, size_t n, size_t plain_len, int valid) {
    uint8_t *out = malloc(plain_len + 1);
    int64_t a = bn_gunzip(gz, n, out, plain_len);
    int64_t b = bn_inflate_all(gz, n, out, plain_len);
    if (valid) CHECK(a == (int64_t)plain_len && b == (int64_t)plain_len);
    else CHECK(a < 0 || b < 0 || a == b);
    if (plain_len > 0) {
        int64_t c = bn_big_inflate(gz, n, plain_len);
        if (valid) CHECK(c == (int64_t)plain_len);
        uint8_t chunk[97];
        uint64_t at = 0;
        int64_t r;
        while ((r = bn_big_read(at, chunk, sizeof chunk)) > 0) at += (uint64_t)r;
        bn_big_release();
    }
    uint64_t h = bn_gz_open();
    CHECK(h != 0);
    uint64_t st[2] = {0, 0};
    uint8_t buf[257];
    int64_t total = 0, r;
    for (int guard = 0; guard < 100000; guard++) {
        r = bn_gz_step(h, gz, n, buf, sizeof buf, st, 2);
        if (r <= 0) break;
        total += r;
    }
    if (valid) CHECK(total == (int64_t)plain_len && st[1] == 1);
    uint64_t past[2] = {(uint64_t)n + 1, 0}; // input offset beyond the buffer
    CHECK(bn_gz_step(h, gz, n, buf, sizeof buf, past, 2) == -1);
    bn_gz_close(h);
    free(out);
}

static void test_gzip(void) {
    size_t n = 200000;
    uint8_t *plain = malloc(n);
    for (size_t i = 0; i < n; i++) plain[i] = (uint8_t)("bnpm tarball "[i % 13] ^ (i % 251 == 0 ? rnd() : 0));
    uint64_t cap = bn_gzip_bound(n);
    uint8_t *gz = malloc(cap);
    int64_t gl = bn_gzip(plain, n, gz, cap);
    CHECK(gl > 0);
    uint8_t *gz2 = malloc(cap);
    CHECK(bn_gzip(plain, n, gz2, cap) == gl && memcmp(gz, gz2, (size_t)gl) == 0); // deterministic
    decode_all_ways(gz, (size_t)gl, n, 1);
    uint8_t *out = malloc(n);
    CHECK(bn_gunzip(gz, (size_t)gl, out, n) == (int64_t)n && memcmp(out, plain, n) == 0);
    CHECK(bn_gunzip(gz, (size_t)gl, out, n - 1) == -2); // output too small
    for (size_t cut = 0; cut < (size_t)gl; cut += 1 + cut / 3) decode_all_ways(gz, cut, n, 0);
    for (int i = 0; i < 300; i++) {
        size_t at = rnd() % (size_t)gl;
        uint8_t old = gz[at];
        gz[at] ^= (uint8_t)(1 + rnd() % 255);
        decode_all_ways(gz, (size_t)gl, n, 0);
        gz[at] = old;
    }
    for (int i = 0; i < 300; i++) {
        size_t len = rnd() % 512;
        uint8_t junk[512];
        for (size_t k = 0; k < len; k++) junk[k] = (uint8_t)rnd();
        if (len >= 2 && i % 2) { junk[0] = 0x1f; junk[1] = 0x8b; }
        decode_all_ways(junk, len, 64, 0);
    }
    free(plain); free(gz); free(gz2); free(out);
}

static void test_url_policy(void) {
    CHECK(allowed("https://registry.npmjs.org/ms"));
    CHECK(allowed("http://localhost:4873/ms"));
    CHECK(allowed("http://127.0.0.1/ms"));
    CHECK(allowed("http://[::1]:4873/ms"));
    CHECK(!allowed("http://registry.npmjs.org/ms"));
    CHECK(!allowed("http://localhost@evil.example/ms"));
    CHECK(!allowed("ftp://localhost/ms"));
    CHECK(!allowed(""));
    const char *list = "Mirror.Internal, other.host";
    CHECK(bn_net_allow_http((const uint8_t *)list, strlen(list)) == 2);
    CHECK(allowed("http://mirror.internal/ms"));
    CHECK(!allowed("http://mirror.internal.evil.example/ms"));
    CHECK(bn_net_allow_http((const uint8_t *)"", 0) == 0);
    CHECK(!allowed("http://mirror.internal/ms"));
    char longurl[5000];
    memset(longurl, 'a', sizeof longurl);
    CHECK(bn_url_allowed((const uint8_t *)longurl, sizeof longurl) == 0);
}

static void test_tokens(void) {
    const char *tok = "secret";
    CHECK(bn_net_add_auth((const uint8_t *)"https://npm.acme.dev/", 21, (const uint8_t *)tok, 6) == 0);
    CHECK(bn_net_add_auth((const uint8_t *)"https://bad.example/", 20, (const uint8_t *)"a\nb", 3) == -1);
    CHECK(auth_for("https://npm.acme.dev/@acme/x") != NULL);
    CHECK(auth_for("https://registry.npmjs.org/x") == NULL);
    CHECK(auth_for("http://npm.acme.dev/@acme/x") == NULL); // never over plain http off this machine
    // An .npmrc key with no trailing slash ("//corp.example:_authToken") gives a prefix that
    // must not match other hosts or ports that merely start with the same text.
    CHECK(bn_net_add_auth((const uint8_t *)"https://corp.example", 20, (const uint8_t *)tok, 6) == 0);
    CHECK(auth_for("https://corp.example/x") != NULL);
    CHECK(auth_for("https://corp.example") != NULL);
    CHECK(auth_for("https://corp.example.evil.example/x.tgz") == NULL);
    CHECK(auth_for("https://corp.example:8443/x.tgz") == NULL);
    CHECK(auth_for("https://corp.examplex/x.tgz") == NULL);
    CHECK(auth_for("https://npm.acme.dev.evil.example/x.tgz") == NULL);
}

static void test_write_tree(void) {
    char dir[] = "/tmp/bnpm-sanitize.XXXXXX";
    CHECK(mkdtemp(dir) != NULL);
    char base[300];
    snprintf(base, sizeof base, "%s/pkg", dir);
    const char blob[] = "a.txtsubsub/b.txthello";
    uint64_t idx[] = {
        0, 0644, 0, 5, 17, 5,   // a.txt = "hello"
        1, 0755, 5, 3, 0, 0,    // sub/
        0, 0644, 8, 9, 17, 5,   // sub/b.txt = "hello"
    };
    CHECK(bn_write_tree((const uint8_t *)base, strlen(base), (const uint8_t *)blob, sizeof blob - 1, idx, 18) == 0);
    uint64_t past[] = {0, 0644, 0, 5, 17, 500};
    CHECK((bn_write_tree((const uint8_t *)base, strlen(base), (const uint8_t *)blob, sizeof blob - 1, past, 6) & 0xffffffff) == EINVAL);
    uint64_t wrap[] = {0, 0644, UINT64_MAX - 1, 4, 0, 0}; // offset + length wraps around
    CHECK((bn_write_tree((const uint8_t *)base, strlen(base), (const uint8_t *)blob, sizeof blob - 1, wrap, 6) & 0xffffffff) == EINVAL);
    uint64_t abs_path[] = {0, 0644, 0, 1, 0, 0};
    CHECK((bn_write_tree((const uint8_t *)base, strlen(base), (const uint8_t *)"/", 1, abs_path, 6) & 0xffffffff) == EINVAL);
    char cmd[400];
    snprintf(cmd, sizeof cmd, "rm -rf '%s'", dir);
    CHECK(system(cmd) == 0);
}

int main(void) {
    test_hashes();
    test_gzip();
    test_url_policy();
    test_tokens();
    test_write_tree();
    printf("sanitize: %d checks passed\n", checks);
    return 0;
}
