#!/usr/bin/env bash
# Run from anywhere:  bash tests/run_tests.sh
# Builds bin/p4, runs every test case and compares its output (stdout + stderr)
# with tests/expected/<ID>.txt.
# Regenerate the expected files from the current program:  bash tests/run_tests.sh --update
cd "$(dirname "$0")/.." || exit 1
mkdir -p bin tests/expected
g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p4 || { echo "Build failed"; exit 1; }

UPDATE=0
[ "$1" = "--update" ] && UPDATE=1
pass=0; fail=0

# check <ID> <data_folder> <input_file>
check() {
    id=$1; data=$2; input=$3
    actual=$(./bin/p4 "$data" S001 < "tests/inputs/$input" 2>&1)
    if [ "$UPDATE" -eq 1 ]; then
        printf '%s\n' "$actual" > "tests/expected/$id.txt"
        echo "updated $id"
    elif diff -q --strip-trailing-cr <(printf '%s\n' "$actual") "tests/expected/$id.txt" > /dev/null; then
        pass=$((pass + 1)); echo "PASS $id"
    else
        fail=$((fail + 1)); echo "FAIL $id"
    fi
}

check TC01  data/sample     TC01.txt
check TC02  data/full       TC02.txt
check TC03  data/full       TC03.txt
check TC04a data/full       TC04.txt
check TC04b data/edge/dirty TC04.txt
check TC05  data/edge/empty TC05.txt
check TC06  data/sample     TC06.txt
check TC07a data/sample     TC07_eof.txt
check TC07b data/sample     TC07_no.txt

[ "$UPDATE" -eq 1 ] && exit 0
echo "pass=$pass fail=$fail"
[ "$fail" -eq 0 ]
