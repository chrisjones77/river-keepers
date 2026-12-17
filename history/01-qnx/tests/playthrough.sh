#!/bin/sh
set -eu
printf 'i\ns\np\nv\nd\nh\nq\n' | ./build/plant 0 1 > build/play-pump.txt
printf 'i\ne\nf\nd\nh\nq\n' | ./build/plant 1 1 > build/play-defer.txt
printf 'i\ns\nc\nk\nv\nd\nh\nq\n' | ./build/plant 2 1 > build/play-instrument.txt
grep -q 'DEFENSIBLE: stable change verified' build/play-pump.txt
grep -q 'DEFENSIBLE DEFERRAL: unresolved, escalated' build/play-defer.txt
grep -q 'DEFENSIBLE: stable change verified' build/play-instrument.txt
printf 'p\nq\n' | ./build/plant > build/play-reject.txt
grep -q 'REJECTED: Inspect first' build/play-reject.txt
echo 'PASS scripted keyboard playthroughs'
for seed in -1 997 65535 99999999999999999999 x ''; do
 if ./build/plant 0 "$seed" </dev/null >build/invalid.txt 2>&1; then
  echo 'FAIL accepted invalid seed'; exit 1
 fi
done
for seed in 0 996; do ./build/plant 0 "$seed" </dev/null >build/valid.txt; done
echo 'PASS bounded decimal seed input'
