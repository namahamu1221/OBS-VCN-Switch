#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
bin="$(mktemp)"
trap 'rm -f "$bin"' EXIT
g++ -std=c++20 -Wall -Wextra -pedantic tests/test_core.cpp -o "$bin"
"$bin"
