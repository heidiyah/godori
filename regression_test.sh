#!/bin/bash
# regression_test.sh
# Runs godori with fixed seeds and compares the output to saved baselines in tests/.
# Usage: ./regression_test.sh            compare current output to the baselines
#        ./regression_test.sh --record   save current output as the new baselines

cd "$(dirname "$0")" || exit 1

# test cases: seeds[i] is run with inputs[i] typed at the keyboard
seeds=(1 56)
inputs=("" "y")

tmp=$(mktemp)
trap 'rm -f "$tmp"; make -s clean' EXIT   # always clean up, even on failure

make -s || exit 1
mkdir -p tests

failed=0
for i in "${!seeds[@]}"; do
    seed=${seeds[$i]}
    baseline="tests/seed_${seed}.txt"

    printf '%s\n' "${inputs[$i]}" | ./godori "$seed" > "$tmp"

    if [ "$1" = "--record" ]; then
        cp "$tmp" "$baseline"
        echo "RECORDED seed $seed -> $baseline"
    elif [ ! -f "$baseline" ]; then
        echo "MISSING  seed $seed: no $baseline (run with --record first)"
        failed=1
    elif diff -u "$baseline" "$tmp"; then
        echo "PASS     seed $seed"
    else
        echo "FAIL     seed $seed (diff above: - baseline, + current)"
        failed=1
    fi
done

exit $failed
