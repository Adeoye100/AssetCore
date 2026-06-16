#!/bin/bash
# ============================================================
#  nuclear_fix.sh — AssetCore Three-Wound Surgeon
#
#  WOUND 1: Emoji/unicode corruption inside .h files
#  WOUND 2: Wrong relative paths (../core vs ../../core)
#  WOUND 3: CamelCase include mismatches on Linux ext4
#
#  Run from PROJECT ROOT:
#    cd ~/Documents/CPP/QT/AMS
#    chmod +x nuclear_fix.sh && ./nuclear_fix.sh
# ============================================================
set -euo pipefail

PROJECT="${1:-$(pwd)}"
SRC="$PROJECT/src"

echo ""
echo "  AssetCore Nuclear Fix — Three Wounds, One Script"
echo "  ================================================="
echo ""

[ ! -d "$SRC" ] && echo "ERROR: src/ not found under $PROJECT" && exit 1

# ──────────────────────────────────────────────────────────
#  WOUND 1 — Purge unicode/emoji lines from header files
#  Symptom: extended character not valid in an identifier
#           unterminated #ifndef
# ──────────────────────────────────────────────────────────
echo "[1/4] Purging unicode corruption from header files..."
W1=0
while IFS= read -r -d '' file; do
  if LC_ALL=C grep -qP '[^\x00-\x7F]' "$file" 2>/dev/null; then
    tmp=$(mktemp)
    LC_ALL=C grep -P '^[\x00-\x7F]*$' "$file" > "$tmp" || true
    cp "$tmp" "$file" && rm -f "$tmp"
    echo "    Cleaned: $(realpath --relative-to="$SRC" "$file")"
    W1=$((W1+1))
  fi
done < <(find "$SRC" -name "*.h" -print0)
echo "    Done: $W1 file(s) cleaned."
echo ""

# ──────────────────────────────────────────────────────────
#  WOUND 2 — Fix wrong relative include depths
#  Files 2 folders deep under src/ need ../../ not ../
#  e.g. src/ui/assets/assetformdialog.h -> ../../core/Types.h
# ──────────────────────────────────────────────────────────
echo "[2/4] Fixing relative include path depths..."
W2=0
while IFS= read -r -d '' file; do
  relpath="${file#$SRC/}"
  depth=$(echo "$relpath" | tr -cd '/' | wc -c)
  [ "$depth" -lt 2 ] && continue

  tmp=$(mktemp)
  sed \
    -e 's|#include "\.\./core/|#include "../../core/|g' \
    -e 's|#include "\.\./services/|#include "../../services/|g' \
    -e 's|#include "\.\./models/|#include "../../models/|g' \
    -e 's|#include "\.\./ui/|#include "../../ui/|g' \
    "$file" > "$tmp"

  if ! diff -q "$file" "$tmp" > /dev/null 2>&1; then
    cp "$tmp" "$file"
    echo "    Patched: $relpath"
    W2=$((W2+1))
  fi
  rm -f "$tmp"
done < <(find "$SRC" \( -name "*.h" -o -name "*.cpp" \) -print0)
echo "    Done: $W2 file(s) path-corrected."
echo ""

# ──────────────────────────────────────────────────────────
#  WOUND 3 — CamelCase vs lowercase include mismatch
#  Linux ext4 is case-sensitive. Windows/macOS are not.
#  Build actual-name map then rewrite wrong-case includes.
# ──────────────────────────────────────────────────────────
echo "[3/4] Fixing CamelCase include mismatches..."
W3=0
declare -A HMAP
while IFS= read -r -d '' fp; do
  fn=$(basename "$fp")
  lo=$(echo "$fn" | tr '[:upper:]' '[:lower:]')
  HMAP["$lo"]="$fn"
done < <(find "$SRC" -name "*.h" -print0)

while IFS= read -r -d '' file; do
  changed=0; tmp=$(mktemp)
  while IFS= read -r line; do
    if echo "$line" | grep -qE '^\s*#include\s+"[^"]+\.h"'; then
      inc=$(echo "$line" | sed -E 's/.*"([^"]+\.h)".*/\1/')
      bn=$(basename "$inc")
      lo=$(echo "$bn" | tr '[:upper:]' '[:lower:]')
      if [[ -n "${HMAP[$lo]+_}" ]] && [ "$bn" != "${HMAP[$lo]}" ]; then
        real="${HMAP[$lo]}"
        dir=$(dirname "$inc")
        old="\"$inc\""
        new="\"$([ "$dir" = "." ] && echo "$real" || echo "$dir/$real")\""
        line="${line//$old/$new}"
        echo "    $(basename $file): $bn -> $real"
        changed=1
      fi
    fi
    printf '%s\n' "$line"
  done < "$file" > "$tmp"
  if [ "$changed" -eq 1 ]; then cp "$tmp" "$file"; W3=$((W3+1)); fi
  rm -f "$tmp"
done < <(find "$SRC" \( -name "*.h" -o -name "*.cpp" \) -print0)
echo "    Done: $W3 file(s) case-corrected."
echo ""

# ──────────────────────────────────────────────────────────
#  STEP 4 — Wipe stale CMake build cache
# ──────────────────────────────────────────────────────────
echo "[4/4] Clearing stale CMake build cache..."
BUILD="$PROJECT/build/Imported_Kit-Debug"
if [ -d "$BUILD" ]; then
  rm -rf "$BUILD" && echo "    Wiped: $BUILD"
else
  echo "    Already clean."
fi
echo ""
echo "  =============================================="
echo "  All three wounds treated. Rebuild now:"
echo ""
echo "  cmake -B build/Imported_Kit-Debug -S . -G Ninja \\"
echo "    -DCMAKE_BUILD_TYPE=Debug \\"
echo "    -DCMAKE_PREFIX_PATH=/home/ad/Qt/6.5.3/gcc_64"
echo ""
echo "  cmake --build build/Imported_Kit-Debug --parallel"
echo "  =============================================="
