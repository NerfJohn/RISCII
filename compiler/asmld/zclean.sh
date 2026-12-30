# Run from script's directory.
SCRIPT_DIR="$(dirname "$0")"
cd "$SCRIPT_DIR" || exit 1

# Delete build/artifacts.
rm -rf ./build ./artifact

# Report.
echo Build/artifacts cleaned