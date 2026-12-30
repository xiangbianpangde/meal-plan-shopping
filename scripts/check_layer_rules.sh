#!/usr/bin/env bash
# ============================================================================
# 分层硬约束自动检查脚本
# 检查项：
#   1. core/ 目录下严禁 include 任何 Qt 头文件（#include <Q... 或 "q..."）
#   2. core/ 目录下严禁直接 include ui/ 头文件
# ============================================================================
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "$0")/.." && pwd)"
FAIL=0

echo "[check] 检查 core/ 是否误引入 Qt 头文件..."
if grep -rnE '#include\s*[<"](Q[A-Z]|Qt|q[a-z]+widget)' "${ROOT_DIR}/core/"; then
    echo "[FAIL] core/ 中发现 Qt 头文件依赖，违反分层硬约束！"
    FAIL=1
fi

echo "[check] 检查 core/ 是否反向依赖 ui/..."
if grep -rnE '#include\s*[<"](\.\./)?ui/' "${ROOT_DIR}/core/"; then
    echo "[FAIL] core/ 中发现反向依赖 ui/！"
    FAIL=1
fi

if [[ "${FAIL}" -eq 0 ]]; then
    echo "[PASS] 分层硬约束检查通过。"
else
    exit 1
fi
