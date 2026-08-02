#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$project_dir"

g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o number_guesser
echo "Build successful: $project_dir/number_guesser"

if [[ "${1:-}" != "--build-only" ]]; then
    ./number_guesser
fi
