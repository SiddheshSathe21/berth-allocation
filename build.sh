#!/bin/sh
# Rebuild after changing the C++. Needs: pip install ziglang
set -e
python3 -m ziglang c++ -target wasm32-wasi -mexec-model=reactor -std=c++17 -Os -s -fno-exceptions src/wasm.cpp -o berth.wasm
echo "const WASM_BASE64='$(base64 < berth.wasm | tr -d '\n')';" > docs/berth.js
rm berth.wasm
