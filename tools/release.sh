#!/usr/bin/env bash
#
# 打 tag 并发布 GitHub Release，自动挂上 Gerber 与原理图 PDF
#
# 用法：
#   tools/release.sh              # 默认打 v1.2
#   tools/release.sh v1.3
#   tools/release.sh v1.2 --dry-run    # 只打印将执行的动作，不改仓库
#
# 依赖 GitHub CLI（gh）。没装会给出安装命令，并打印纯网页操作步骤。
#
set -euo pipefail

REPO_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
VERSION=""
DRY_RUN=0
usage(){ awk 'NR>1 && /^#/ { sub(/^# ?/, ""); print; next } NR>1 { exit }' "${BASH_SOURCE[0]}"; }

for arg in "$@"; do
  case "$arg" in
    -n|--dry-run) DRY_RUN=1 ;;
    -h|--help) usage; exit 0 ;;
    -*) echo "未知参数：$arg" >&2; exit 1 ;;
    *)  VERSION="$arg" ;;
  esac
done
VERSION="${VERSION:-v1.2}"

die() { printf '\033[31m✗ %s\033[0m\n' "$1" >&2; exit 1; }
ok()  { printf '\033[32m✓ %s\033[0m\n' "$1"; }
info(){ printf '\033[36m· %s\033[0m\n' "$1"; }
run() { if [[ $DRY_RUN -eq 1 ]]; then printf '\033[90m  [dry-run] %s\033[0m\n' "$*"; else "$@"; fi; }

cd "$REPO_DIR"
[[ -d .git ]] || die "当前目录不是 git 仓库：$REPO_DIR"

# ---- 1. 环境检查 ----
[[ -n "$(git remote get-url origin 2>/dev/null)" ]] \
  || die "还没绑定远端，先跑 tools/publish.sh <owner/repo>"

if [[ -n "$(git status --porcelain)" ]]; then
  git status --short
  die "工作区有未提交的改动"
fi
ok "工作区干净"

# ---- 2. 产物检查 ----
ASSETS=()
for f in hardware/pcb/ESP32RC-V1.2-Gerber.zip hardware/schematic/schematic-V1.2.pdf; do
  [[ -f "$f" ]] && ASSETS+=("$f") || printf '\033[33m! 缺少产物 %s，将跳过\033[0m\n' "$f"
done
[[ ${#ASSETS[@]} -gt 0 ]] || die "没有可上传的产物"
info "将上传：${ASSETS[*]}"

# ---- 3. 从 CHANGELOG 抽本次版的说明 ----
# 说明文件放在 .git/ 里：不进版本库，也避免在 Windows 上操作系统临时目录
NOTES=".git/release-notes-${VERSION}.md"
trap 'rm -f "$NOTES" 2>/dev/null || true' EXIT
awk '/^## \[/{n++} n==1 && /^---$/{exit} n==1' CHANGELOG.md > "$NOTES"
if [[ ! -s "$NOTES" ]]; then
  printf '\033[33m! CHANGELOG 里没找到版本小节，用默认说明\033[0m\n'
  printf '硬件设计开源：原理图、Gerber、引脚定义。\n' > "$NOTES"
fi

# ---- 4. 打 tag ----
if git rev-parse --verify "refs/tags/$VERSION" >/dev/null 2>&1; then
  info "tag $VERSION 已存在，跳过创建"
else
  run git tag -a "$VERSION" -m "Release $VERSION"
  [[ $DRY_RUN -eq 1 ]] || ok "已创建 tag $VERSION"
fi
run git push origin "$VERSION"

# ---- 5. gh 发布 ----
if ! command -v gh >/dev/null 2>&1; then
  cat <<EOF

$(printf '\033[33m! 未检测到 GitHub CLI（gh），无法自动建 Release\033[0m')

安装（任选其一）：
  winget install --id GitHub.cli -e
  scoop install gh

装完重新登录后执行本脚本即可：gh auth login

或者纯网页操作：
  1) 打开仓库页 → 右侧 Releases → Draft a new release
  2) Choose a tag 选 $VERSION
  3) Title 填「V1.2 首版开源」，说明从 CHANGELOG.md 的对应小节复制
  4) 拖入这两个文件作为附件：
$(printf '       %s\n' "${ASSETS[@]}")
  5) Publish release

EOF
  exit 0
fi

if ! gh auth status >/dev/null 2>&1; then
  die "gh 未登录，先执行 gh auth login"
fi

if gh release view "$VERSION" >/dev/null 2>&1; then
  info "Release $VERSION 已存在，改为补传附件"
  run gh release upload "$VERSION" "${ASSETS[@]}" --clobber
else
  TITLE="$(printf '%s 首版开源' "${VERSION#v}")"
  run gh release create "$VERSION" "${ASSETS[@]}" --title "$TITLE" --notes-file "$NOTES"
fi

ok "发布完成"
if [[ $DRY_RUN -eq 0 ]]; then
  gh release view "$VERSION" --json url -q .url 2>/dev/null || true
fi
