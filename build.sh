#!/usr/bin/env bash
#
# Build the ATK-RetroSeries-V1 target of Retro-Go from this overlay.
#
# This repository does NOT redistribute upstream Retro-Go or its bundled
# third-party emulator cores. Upstream Retro-Go (ducalex/retro-go, pinned to
# release 1.44) is fetched directly from upstream as a git submodule; this
# script then lays the Attaky overlay (a new build target) on top and builds.
#
# Requires an activated ESP-IDF environment (see upstream Retro-Go docs).
#
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
cd "$HERE"

echo ">> Fetching pinned upstream Retro-Go (ducalex/retro-go @ 1.44)..."
git submodule update --init upstream

echo ">> Applying Attaky overlay (ATK-RetroSeries-V1 target + assets)..."
cp -R overlay/. upstream/

echo ">> Applying framework patches..."
for p in patches/*.patch; do
  if git -C upstream apply --reverse --check "$HERE/$p" 2>/dev/null; then
    echo "   already applied: $(basename "$p")"
  else
    git -C upstream apply --whitespace=nowarn "$HERE/$p"
    echo "   applied: $(basename "$p")"
  fi
done

echo ">> Building ATK-RetroSeries-V1..."
export PROJECT_VER="$(cat VERSION)"
cd upstream
exec ./rg_tool.py --target ATK-RetroSeries-V1 "${@:-build}"
