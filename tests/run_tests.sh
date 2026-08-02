#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
test_dir="$(mktemp -d "${TMPDIR:-/tmp}/cloudexify-p1.XXXXXX")"

cleanup() {
    case "$(basename "$test_dir")" in
        cloudexify-p1.*) rm -rf -- "$test_dir" ;;
    esac
}
trap cleanup EXIT

cp -R "$project_dir/data" "$test_dir/data"
g++ -std=c++17 -Wall -Wextra -pedantic "$project_dir/main.cpp" -o "$test_dir/number_guesser"

(
    cd "$test_dir"
    NO_COLOR=1 CLOUDEXIFY_NO_CLEAR=1 ./number_guesser <<'INPUT' > smoke-output.txt

1
demo
demo123

1
1
1
-1

4

10

0

0
INPUT
)

grep -Fq "PLAYER COMMAND DECK" "$test_dir/smoke-output.txt"
grep -Fq "ABANDONED" "$test_dir/smoke-output.txt"
grep -Fq "CAREER INTELLIGENCE" "$test_dir/smoke-output.txt"
grep -Fq "ACHIEVEMENT CABINET" "$test_dir/smoke-output.txt"
grep -Fq "ARENA SESSION SAVED" "$test_dir/smoke-output.txt"
grep -Fq "RATING=" "$test_dir/data/players.txt"
grep -Fq "RESULT=QUIT" "$test_dir/data/history.txt"

echo "All Neon Number Arena smoke tests passed."
