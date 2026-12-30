# Settings.
CMAKE_GENERATOR="MSYS Makefiles"
BUILD_DIR="build"
EXEC_NAME="asmld"
OUTPUT_DIR="artifact"

# Run from script's directory.
SCRIPT_DIR="$(dirname "$0")"
cd "$SCRIPT_DIR" || exit 1

# Build the exe.
cmake -S . -B "$BUILD_DIR" -G "$CMAKE_GENERATOR" -DEXEC_NAME="$EXEC_NAME" || fail "CMake configure failed"
cmake --build "$BUILD_DIR" || fail "CMake build failed"

# Move exe to output folder.
mkdir -p "$OUTPUT_DIR"
mv -f "$BUILD_DIR"/"$EXEC_NAME".exe "$OUTPUT_DIR/"

# Report on result.
OUT_FILE="$OUTPUT_DIR"/"$EXEC_NAME".exe
if [ -e "$OUT_FILE" ]; then
echo YAHOO! "$OUT_FILE" created
else
echo "$OUT_FILE not built"
fi
