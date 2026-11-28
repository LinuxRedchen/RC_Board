#!/usr/bin/env bash
#
# 首次推送：绑定远端仓库并上传 main 分支
#
# 用法：
#   tools/publish.sh LinuxRedchen/esp32rc-mainboard-v1.2
#   tools/publish.sh https://github.com/LinuxRedchen/esp32rc-mainboard-v1.2.git
#   tools/publish.sh <owner/repo> <分支名>        # 默认 main
#
# 前提：GitHub 上已经建好**空仓库**（不要勾 README / .gitignore / License）。
# GitHub 不再接受账号密码，凭据请用 Personal Access Token（权限勾 repo）。
#
set -euo pipefail

REPO_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TARGET="${1:-}"
BRANCH="${2:-main}"

die() { printf '\033[31m✗ %s\033[0m\n' "$1" >&2; exit 1; }
ok()  { printf '\033[32m✓ %s\033[0m\n' "$1"; }
info(){ printf '\033[36m· %s\033[0m\n' "$1"; }
usage(){ awk 'NR>1 && /^#/ { sub(/^# ?/, ""); print; next } NR>1 { exit }' "${BASH_SOURCE[0]}"; }

if [[ -z "$TARGET" || "$TARGET" == "-h" || "$TARGET" == "--help" ]]; then
  usage
  exit 0
fi

# ---- 1. 归一化远端地址 ----
case "$TARGET" in
  http*|git@*) URL="$TARGET" ;;
  */*)         URL="https://github.com/${TARGET}.git" ;;
  *)           die "看不懂的参数「$TARGET」，请给 owner/repo 或完整 git 地址" ;;
esac

cd "$REPO_DIR"
[[ -d .git ]] || die "当前目录不是 git 仓库：$REPO_DIR"

# ---- 2. 工作区必须干净 ----
if [[ -n "$(git status --porcelain)" ]]; then
  printf '\033[33m! 工作区有未提交的改动：\033[0m\n'
  git status --short
  die "先提交或 stash，再推送"
fi
ok "工作区干净"

# ---- 3. 当前分支检查 ----
CURRENT="$(git rev-parse --abbrev-ref HEAD)"
if [[ "$CURRENT" != "$BRANCH" ]]; then
  info "当前分支是 $CURRENT，将推送 $BRANCH"
  git rev-parse --verify "$BRANCH" >/dev/null 2>&1 || die "分支 $BRANCH 不存在"
fi

# ---- 4. 绑定 origin ----
if git remote get-url origin >/dev/null 2>&1; then
  OLD="$(git remote get-url origin)"
  if [[ "$OLD" != "$URL" ]]; then
    info "origin 原为 $OLD，改为 $URL"
    git remote set-url origin "$URL"
  else
    info "origin 已是 $URL"
  fi
else
  git remote add origin "$URL"
  ok "已添加 origin → $URL"
fi

# ---- 5. 推送 ----
info "开始推送（第一次会要求输入 GitHub 用户名 + Token）"
if git push -u origin "$BRANCH"; then
  ok "推送完成"
else
  die "推送失败。常见原因：仓库非空（建库时勾了 README）、Token 权限不足、仓库名拼错"
fi

echo
ok "仓库地址：${URL%.git}"
echo
echo "接下来："
echo "  1) 仓库页 About 填 Description 与 Topics（见 docs/release-checklist.md）"
echo "  2) 发首个 Release：tools/release.sh"
