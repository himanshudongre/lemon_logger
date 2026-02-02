#!/bin/bash
set -e

echo "🍋 Lemon Logger Verification Script"
echo "==================================="

# 1. Build
echo "[1/4] Building..."
if [ ! -d "build" ]; then
  mkdir build
fi
cd build
cmake -DLLF_ENABLE_LLM=ON ..
make -j4
cd ..

# 2. Run Demos
echo "[2/4] Running Demos..."

# Breadcrumbs (Expect success)
echo "  - Breadcrumbs Demo"
./build/examples/breadcrumbs_demo || true # It crashes on purpose, so allow failure code

# Network (Needs server, skip or start mock?)
# Skipping interactive network demo for automated script

# LLM (Expect failure if no key, but run binary)
echo "  - LLM Demo"
./build/examples/llm_demo || true 

# 3. CLI Validation
echo "[3/4] Testing CLI..."
echo '{"id":"test","description":"test","severity":"INFO","component":"test"}' > test_inc.json

./build/tools/cli/llog validate test_inc.json
./build/tools/cli/llog analyze test_inc.json
./build/tools/cli/llog save test_inc.json
./build/tools/cli/llog list

rm test_inc.json

echo "==================================="
echo "✅ Verification Complete!"
