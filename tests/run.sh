#!/bin/sh
# Run the ML/I tests and compare with tests/results.
#
#   sh tests/run.sh            run every test
#   sh tests/run.sh alter s    run the named tests
#
# Output goes to tests/out. The elapsed time line is ignored.

cd "$(dirname "$0")" || exit 2
[ -x ../ml1 ] || { echo "Build ml1 first (run make)." >&2; exit 2; }
[ $# -gt 0 ] || set -- alter arith errors escalate macrotim names outflags \
    overflow override s skipins strings structur

rm -rf ./out
mkdir -p out && cp ./*.ml1 out/ && cd out || exit 2

fail=0
for t in "$@"; do
    # Some tests provoke errors on purpose, so the exit status is not checked.
    timeout 30 ../../ml1 -bo sets18.ml1 "$t.ml1" -o "$t.out" -o "$t.out2" -d "$t.err" 2>/dev/null
    grep -av '^Elapsed time' "../results/$t.err" >"$t.want"
    grep -av '^Elapsed time' "$t.err" >"$t.got"
    ok=1
    diff -a "../results/$t.out" "$t.out" || ok=0
    diff -a "$t.want" "$t.got" || ok=0
    if [ -f "../results/$t.out2" ]; then
        diff -a "../results/$t.out2" "$t.out2" || ok=0
    fi
    if [ $ok = 1 ]; then
        echo "ok   $t"
    else
        echo "FAIL $t"
        fail=1
    fi
done
exit $fail
