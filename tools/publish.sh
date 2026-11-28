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
TARGET=""
BRANCH="main"
DRY_RUN=0

die() { printf '\033[31m✗ %s\033[0m\n' "$1" >&2; exit 1; }
ok()  { printf '\033[32m✓ %s\033[0m\n' "$1"; }
info(){ printf '\033[36m· %s\033[0m\n' "$1"; }
run() { if [[ $DRY_RUN -eq 1 ]]; then printf '\033[90m  [dry-run] %s\033[0m\n' "$*"; else "$@"; fi; }
usage(){ awk 'NR>1 && /^#/ { sub(/^# ?/, ""); print; next } NR>1 { exit }' "${BASH_SOURCE[0]}"; }

for arg in "$@"; do
  case "$arg" in
    -n|--dry-run) DRY_RUN=1 ;;
    -h|--help)    usage; exit 0 ;;
    -*)           die "未知参数：$arg" ;;
    *)  if [[ -z "$TARGET" ]]; then TARGET="$arg"; else BRANCH="$arg"; fi ;;
  esac
done

if [[ -z "$TARGET" ]]; then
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
  [[ $DRY_RUN -eq 1 ]] || die "先提交或 stash，再推送"
else
  ok "工作区干净"
fi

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
    run git remote set-url origin "$URL"
  else
    info "origin 已是 $URL"
  fi
else
  run git remote add origin "$URL"
  [[ $DRY_RUN -eq 1 ]] || ok "已添加 origin → $URL"
fi

# ---- 5. 推送 ----
info "开始推送（第一次会要求输入 GitHub 用户名 + Token）"
if [[ $DRY_RUN -eq 1 ]]; then
  run git push -u origin "$BRANCH"
else
  git push -u origin "$BRANCH" \
    || die "推送失败。常见原因：仓库非空（建库时勾了 README）、Token 权限不足、仓库名拼错"
  ok "推送完成"
fi

echo
ok "仓库地址：${URL%.git}"
echo
echo "接下来："
echo "  1) 仓库页 About 填 Description 与 Topics（见 docs/release-checklist.md）"
echo "  2) 发首个 Release：tools/release.sh"
