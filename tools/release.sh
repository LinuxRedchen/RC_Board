#!/usr/bin/env bash
#
# 给某一块板打 tag 并发布 GitHub Release，自动挂上 Gerber、原理图与 BOM
#
# 用法（在仓库根目录执行）：
#   tools/release.sh ESP32/ESP32RC-V1.2                 # tag 由目录名生成：esp32rc-v1.2
#   tools/release.sh ESP32/ESP32RC-V1.2 --dry-run       # 只打印将执行的动作，不改仓库
#   tools/release.sh ESP32/ESP32RC-V1.2 esp32rc-v1.3    # 手动指定 tag
#
# 依赖 GitHub CLI（gh）。没装会给出安装命令，并打印纯网页操作步骤。
#
set -euo pipefail

REPO_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BOARD=""
TAG=""
DRY_RUN=0
usage(){ awk 'NR>1 && /^#/ { sub(/^# ?/, ""); print; next } NR>1 { exit }' "${BASH_SOURCE[0]}"; }

for arg in "$@"; do
  case "$arg" in
    -n|--dry-run) DRY_RUN=1 ;;
    -h|--help) usage; exit 0 ;;
    -*) echo "未知参数：$arg" >&2; exit 1 ;;
    *)  if [[ -z "$BOARD" ]]; then BOARD="$arg"; else TAG="$arg"; fi ;;
  esac
done

die() { printf '\033[31m✗ %s\033[0m\n' "$1" >&2; exit 1; }
ok()  { printf '\033[32m✓ %s\033[0m\n' "$1"; }
info(){ printf '\033[36m· %s\033[0m\n' "$1"; }
run() { if [[ $DRY_RUN -eq 1 ]]; then printf '\033[90m  [dry-run] %s\033[0m\n' "$*"; else "$@"; fi; }

[[ -n "$BOARD" ]] || { usage; echo; die "缺少板卡路径，例如：tools/release.sh ESP32/ESP32RC-V1.2"; }

cd "$REPO_DIR"
[[ -d .git ]] || die "当前目录不是 git 仓库：$REPO_DIR"

# ---- 0. 板卡路径校验 ----
BOARD="${BOARD%/}"
[[ -d "$BOARD" ]] || die "板卡目录不存在：$BOARD"
BOARD_NAME="$(basename "$BOARD")"
[[ -f "$BOARD/README.md" ]] || die "$BOARD 里没有 README.md，不像是板卡目录（结构见 docs/repo-structure.md）"
# tag 默认由目录名生成：ESP32RC-V1.2 -> esp32rc-v1.2
TAG="${TAG:-$(printf '%s' "$BOARD_NAME" | tr '[:upper:]' '[:lower:]')}"
info "板卡：$BOARD_NAME     tag：$TAG"

# ---- 1. 环境检查 ----
[[ -n "$(git remote get-url origin 2>/dev/null)" ]] \
  || die "还没绑定远端，先跑 tools/publish.sh <owner/repo>"

if [[ -n "$(git status --porcelain)" ]]; then
  git status --short
  die "工作区有未提交的改动"
fi
ok "工作区干净"

# ---- 2. 产物收集（按约定目录自动找，新增板卡不用改脚本）----
ASSETS=()
for f in "$BOARD"/hardware/pcb/*.zip "$BOARD"/hardware/schematic/*.pdf \
         "$BOARD"/hardware/bom/*.csv "$BOARD"/hardware/3d/*.step "$BOARD"/hardware/3d/*.stp; do
  [[ -f "$f" ]] && ASSETS+=("$f")
done
[[ ${#ASSETS[@]} -gt 0 ]] || die "$BOARD/hardware/ 下没找到可上传的产物（Gerber zip / 原理图 PDF / BOM / STEP）"
info "将上传 ${#ASSETS[@]} 个文件："
printf '    %s\n' "${ASSETS[@]}"

# ---- 3. 从该板的 CHANGELOG 抽本次版的说明 ----
# 说明文件放在 .git/ 里：不进版本库，也避免在 Windows 上操作系统临时目录
NOTES=".git/release-notes-${TAG}.md"
trap 'rm -f "$NOTES" 2>/dev/null || true' EXIT
if [[ -f "$BOARD/CHANGELOG.md" ]]; then
  awk '/^## \[/{n++} n==1 && /^---$/{exit} n==1' "$BOARD/CHANGELOG.md" > "$NOTES"
else
  : > "$NOTES"
fi
if [[ ! -s "$NOTES" ]]; then
  printf '\033[33m! %s/CHANGELOG.md 里没找到版本小节，用默认说明\033[0m\n' "$BOARD"
  printf '%s 硬件设计开源：原理图、Gerber、引脚定义。\n' "$BOARD_NAME" > "$NOTES"
fi

# ---- 4. 打 tag ----
if git rev-parse --verify "refs/tags/$TAG" >/dev/null 2>&1; then
  info "tag $TAG 已存在，跳过创建"
else
  run git tag -a "$TAG" -m "Release $TAG"
  [[ $DRY_RUN -eq 1 ]] || ok "已创建 tag $TAG"
fi
run git push origin "$TAG"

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
  2) Choose a tag 选 $TAG
  3) Title 填「$BOARD_NAME 开源发布」，说明从 $BOARD/CHANGELOG.md 的对应小节复制
  4) 拖入这些文件作为附件：
$(printf '       %s\n' "${ASSETS[@]}")
  5) Publish release

EOF
  exit 0
fi

if ! gh auth status >/dev/null 2>&1; then
  die "gh 未登录，先执行 gh auth login"
fi

if gh release view "$TAG" >/dev/null 2>&1; then
  info "Release $TAG 已存在，改为补传附件"
  run gh release upload "$TAG" "${ASSETS[@]}" --clobber
else
  TITLE="$BOARD_NAME 开源发布"
  run gh release create "$TAG" "${ASSETS[@]}" --title "$TITLE" --notes-file "$NOTES"
fi

ok "发布完成"
if [[ $DRY_RUN -eq 0 ]]; then
  gh release view "$TAG" --json url -q .url 2>/dev/null || true
fi
