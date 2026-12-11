#!/usr/bin/env sh
set -eu

if [ "$#" -ne 1 ]; then
    echo "Usage: sh apply_patch.sh /path/to/AzaharPlus" >&2
    exit 2
fi

TARGET=$(CDPATH= cd -- "$1" && pwd)
PATCH_DIR=$(CDPATH= cd -- "$(dirname -- "$0")/patches" && pwd)
PATCH_FILE="$PATCH_DIR/0001-install-virtualuma-service.patch"

if [ ! -f "$TARGET/src/core/core.cpp" ]; then
    echo "Error: '$TARGET' does not look like an AzaharPlus source checkout." >&2
    exit 2
fi

git -C "$TARGET" apply --check "$PATCH_FILE"
git -C "$TARGET" apply "$PATCH_FILE"

echo "VirtuaLuma host-service hook applied successfully."
echo "Next: add_subdirectory() as described in docs/AZAHARPLUS_INTEGRATION.md"
