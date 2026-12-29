#!/usr/bin/perl
# Adds bnpm to vltpkg/benchmarks' suite as two more package managers, modelled on upm's
# entries (every upm definition gets twins): `bnpm` (its default, project-local layout) and
# `bnpmgvs` (the same binary with --global-store, bnpm's opt-in global virtual store). The
# second name has no separator because the suite matches tool names as whole words.
# Usage: perl vltbench-add-bnpm.pl <suite dir>
use strict;
use warnings;

my $suite = shift or die "usage: $0 <suite dir>\n";
my @files = (glob("$suite/scripts/*.sh"), glob("$suite/scripts/variations/*.sh"),
             "$suite/scripts/collect-package-count.js", "$suite/scripts/collect-process-count.js",
             "$suite/scripts/generate-chart.js");

sub twin { my ($l, $u, $n) = @_; $l =~ s/UPM/$u/g; $l =~ s/(?<![a-z])upm(?![a-z])/$n/g; $l }

for my $f (@files) {
    open my $in, '<', $f or die "$f: $!";
    my @lines = <$in>;
    close $in;
    my @out;
    for my $l (@lines) {
        # tool lists: "... aube upm ..." / "...,aube,upm,..." / PMS=(... upm)
        $l =~ s/\baube upm\b/aube upm bnpm bnpmgvs/g;
        $l =~ s/aube,upm\b/aube,upm,bnpm,bnpmgvs/g;
        my $is_comment = $l =~ /^\s*#/;
        my $def = !$is_comment && (
            $l =~ /BENCH_[A-Z_]*UPM\b/            # definitions, prepares, hyperfine pairs
            || $l =~ /\[upm\]=/                     # associative maps
            || $l =~ /filename: 'upm-/              # collect-*.js
            || $l =~ /^\s*upm\) printf/             # add-remove-state cache dirs
            || $l =~ /^\s*upm: "#/                  # chart colour
            || $l =~ /^\s*clean_upm_cache\s*$/      # clean_all_cache call
        );
        if (!$def) { push @out, $l; next }
        my $t = twin($l, "BNPM", "bnpm");
        my $g = twin($l, "BNPMGVS", "bnpmgvs");
        # a hyperfine argument list ends at the last upm line: keep it continued
        if ($l =~ /BENCH_INCLUDE_UPM:\+--command-name/ && $l !~ /\\\s*$/) {
            (my $c = $l) =~ s/\s*$/ \\\n/;
            (my $c2 = $t) =~ s/\s*$/ \\\n/;
            push @out, $c, $c2, $g;
        } else {
            push @out, $l, $t, $g;
        }
    }
    my $text = join '', @out;
    open my $o, '>', $f or die "$f: $!";
    print $o $text;
    close $o;
}

# bnpm's own commands (the twins above copied upm's)
sub edit {
    my ($f, $from, $to) = @_;
    local $/;
    open my $in, '<', $f or die "$f: $!";
    my $t = <$in>;
    close $in;
    my $n = ($t =~ s/\Q$from\E/$to/g);
    die "$f: no match for: $from\n" unless $n;
    open my $o, '>', $f or die;
    print $o $t;
    close $o;
}
my $v = "$suite/scripts/variations";
# Scripts disabled like every other tool (bnpm already runs only trusted ones).
edit("$v/common.sh", 'BENCH_INSTALL_BNPM="bnpm install --silent"', 'BENCH_INSTALL_BNPM="bnpm install --ignore-scripts --silent"');
edit("$v/common.sh", 'BENCH_INSTALL_BNPMGVS="bnpmgvs install --silent"', 'BENCH_INSTALL_BNPMGVS="bnpm install --global-store --ignore-scripts --silent"');
edit("$v/ci.sh", 'BENCH_CI_BNPM="bnpm install --frozen-lockfile --silent"', 'BENCH_CI_BNPM="bnpm install --frozen-lockfile --ignore-scripts --silent"');
edit("$v/ci.sh", 'BENCH_CI_BNPMGVS="bnpmgvs install --frozen-lockfile --silent"', 'BENCH_CI_BNPMGVS="bnpm install --global-store --frozen-lockfile --ignore-scripts --silent"');
edit("$v/ci.sh", '"bnpmgvs install --silent")', '"bnpm install --global-store --ignore-scripts --silent")');
edit("$v/add-remove.sh", 'BENCH_ADD_BNPM="bnpm add $AR_SPEC --silent"', 'BENCH_ADD_BNPM="bnpm add $AR_SPEC --ignore-scripts --silent"');
edit("$v/add-remove.sh", 'BENCH_REMOVE_BNPM="bnpm remove $AR_NAME --silent"', 'BENCH_REMOVE_BNPM="bnpm remove $AR_NAME --ignore-scripts --silent"');
edit("$v/add-remove.sh", 'BENCH_ADD_BNPMGVS="bnpmgvs add $AR_SPEC --silent"', 'BENCH_ADD_BNPMGVS="bnpm add $AR_SPEC --global-store --ignore-scripts --silent"');
edit("$v/add-remove.sh", 'BENCH_REMOVE_BNPMGVS="bnpmgvs remove $AR_NAME --silent"', 'BENCH_REMOVE_BNPMGVS="bnpm remove $AR_NAME --global-store --ignore-scripts --silent"');
for my $f ("$v/run.sh", "$v/build.sh", "$v/build-cache.sh") { local $/; open my $in, '<', $f or die; my $t = <$in>; close $in; $t =~ s/timeout \$BENCH_TIMEOUT bnpmgvs run/timeout \$BENCH_TIMEOUT bnpm run/g; open my $o, '>', $f or die; print $o $t; close $o; }
# ci+setup (installing the tool itself) is not run for bnpm: it would install the v0.3.1
# release over the build under test.

# cache, lockfile and project-file cleanup
my $c = "$suite/scripts/clean-helpers.sh";
edit($c, "clean_upm_cache() {\n", "clean_bnpm_cache() {\n  safe_remove \"\${BNPM_STORE:-\${XDG_CACHE_HOME:-\$HOME/.cache}/bnpm}\"\n  safe_remove \"\${XDG_CACHE_HOME:-\$HOME/.cache}/bnpm\"\n}\n\nclean_upm_cache() {\n");
edit($c, "  upm.lock\n", "  upm.lock\n  bnpm-lock.json\n");
# bnpmgvs shares bnpm's store and lockfile
edit($c, "clean_upm_cache() {\n", "clean_bnpmgvs_cache() {\n  clean_bnpm_cache\n}\n\nclean_upm_cache() {\n");
edit($c, "      clean_upm_cache)\n", "      clean_bnpmgvs_cache)\n        clean_bnpmgvs_cache\n        ;;\n      clean_upm_cache)\n");
edit($c, "      clean_upm_cache)\n", "      clean_bnpm_cache)\n        clean_bnpm_cache\n        ;;\n      clean_upm_cache)\n");
# package-count: recognise bnpm's lockfile first (it never coexists with another tool's here)
# bnpm and bnpmgvs both write bnpm-lock.json; the global store's node_modules links into the store
edit("$suite/scripts/package-count.sh", "  if [[ -f \"upm.lock\" ]]; then", "  if [[ -f \"bnpm-lock.json\" ]]; then\n    if find node_modules -maxdepth 2 -type l -lname '*/gvs/*' 2>/dev/null | grep -q .; then echo \"bnpmgvs\"; else echo \"bnpm\"; fi\n  elif [[ -f \"upm.lock\" ]]; then");
# add-remove snapshots bnpm's store with the project
edit("$suite/scripts/add-remove-state.sh", "    bnpm) printf '%s\\n' \"\$HOME/.bnpm\" \"\$data/bnpm\" \"\$cache/bnpm\" ;;", "    bnpm) printf '%s\\n' \"\$cache/bnpm\" ;;");
edit("$suite/scripts/add-remove-state.sh", "    bnpmgvs) printf '%s\\n' \"\$HOME/.bnpmgvs\" \"\$data/bnpmgvs\" \"\$cache/bnpmgvs\" ;;", "    bnpmgvs) printf '%s\\n' \"\$cache/bnpm\" ;;");
print "bnpm added\n";
# the wrapper's list of known tools
edit("$suite/bench", "  upm\n", "  upm\n  bnpm\n  bnpmgvs\n");
# vlt's benchmark registry needs vlt's private token; use the public npm registry like every other tool
for my $f (glob("$suite/fixtures/*/vlt.json")) {
    edit($f, 'https://registry.vlt.io/vlt-benchmarks/npm/', 'https://registry.npmjs.org/');
}
print "wrapper + vlt registry patched\n";
