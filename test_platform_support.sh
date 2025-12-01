#!/bin/bash

# Cross-platform test script for AI Algorithm C library
# This script tests the platform support and license logic

# Test configuration
TEST_NAME="AI Algorithm C Library Platform Support Test"

# Print test header
echo "========================================"
echo "$TEST_NAME"
echo "========================================"
echo

# Detect platform
PLATFORM="$(uname -s)"
echo "Detected platform: $PLATFORM"
echo

# Check if library files exist
echo "Checking library files..."

# Expected files based on platform
if [ "$PLATFORM" = "Linux" ]; then
    EXPECTED_STATIC="libai_algorithm_c.a"
    EXPECTED_DYNAMIC="libai_algorithm_c.so"
    EXPECTED_EXEC_EXT=""
elif [ "$PLATFORM" = "Darwin" ]; then
    EXPECTED_STATIC="libai_algorithm_c.a"
    EXPECTED_DYNAMIC="libai_algorithm_c.dylib"
    EXPECTED_EXEC_EXT=""
elif [ "$PLATFORM" = "MINGW32_NT-10.0" ] || [ "$PLATFORM" = "MINGW64_NT-10.0" ] || [ "$PLATFORM" = "MSYS_NT-10.0" ]; then
    EXPECTED_STATIC="libai_algorithm_c.a"
    EXPECTED_DYNAMIC="libai_algorithm_c.dll"
    EXPECTED_EXEC_EXT=".exe"
else
    EXPECTED_STATIC="libai_algorithm_c.a"
    EXPECTED_DYNAMIC="libai_algorithm_c.so"
    EXPECTED_EXEC_EXT=""
fi

# Check static library
if [ -f "$EXPECTED_STATIC" ]; then
    echo "✓ Static library found: $EXPECTED_STATIC"
else
    echo "✗ Static library not found: $EXPECTED_STATIC"
fi

# Check dynamic library
if [ -f "$EXPECTED_DYNAMIC" ]; then
    echo "✓ Dynamic library found: $EXPECTED_DYNAMIC"
else
    echo "✗ Dynamic library not found: $EXPECTED_DYNAMIC"
fi

# Check examples
LINEAR_EXAMPLE="examples/linear_regression/linear_regression_example$EXPECTED_EXEC_EXT"
LOGISTIC_EXAMPLE="examples/logistic_regression/logistic_regression_example$EXPECTED_EXEC_EXT"

if [ -f "$LINEAR_EXAMPLE" ]; then
    echo "✓ Linear regression example found: $LINEAR_EXAMPLE"
else
    echo "✗ Linear regression example not found: $LINEAR_EXAMPLE"
fi

if [ -f "$LOGISTIC_EXAMPLE" ]; then
    echo "✓ Logistic regression example found: $LOGISTIC_EXAMPLE"
else
    echo "✗ Logistic regression example not found: $LOGISTIC_EXAMPLE"
fi

echo

# Test license logic if test_license exists
TEST_LICENSE="test_license$EXPECTED_EXEC_EXT"
if [ -f "$TEST_LICENSE" ]; then
    echo "Testing license logic..."
    ./$TEST_LICENSE
else
    echo "Test license executable not found, skipping license test."
fi

echo

echo "========================================"
echo "Test completed."
echo "========================================"
