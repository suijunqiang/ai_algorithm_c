# Compilation script for AI Algorithm C library
# This script manually compiles all source files and builds the examples

# Compiler settings
$CC = "gcc"
$CFLAGS = @("-Wall", "-Wextra", "-Iinclude", "-Iinclude/linear_regression", "-Iinclude/logistic_regression", "-g", "-O2")
$AR = "ar"
$ARFLAGS = @("rcs")

# Library and output names
$PROJECT_NAME = "ai_algorithm_c"
$STATIC_LIB = "lib${PROJECT_NAME}.a"

# Directory structure
$SRC_DIR = "src"
$LINEAR_REG_DIR = "linear_regression"
$LOGISTIC_REG_DIR = "logistic_regression"
$EXAMPLES_DIR = "examples"

Write-Host "=== Compiling AI Algorithm C Library ==="

# Get all source files
$CORE_SRCS = Get-ChildItem -Path "${SRC_DIR}\*.c" -File | ForEach-Object { $_.FullName }
$LINEAR_REG_SRCS = Get-ChildItem -Path "${SRC_DIR}\${LINEAR_REG_DIR}\*.c" -File | ForEach-Object { $_.FullName }
$LOGISTIC_REG_SRCS = Get-ChildItem -Path "${SRC_DIR}\${LOGISTIC_REG_DIR}\*.c" -File | ForEach-Object { $_.FullName }

# Combine all source files
$ALL_SRCS = @($CORE_SRCS) + @($LINEAR_REG_SRCS) + @($LOGISTIC_REG_SRCS)

# Create object files from source files
$OBJS = @()
foreach ($src in $ALL_SRCS) {
    $obj = $src -replace "\.c$", ".o"
    $OBJS += $obj
    
    Write-Host "Compiling $src -> $obj"
    & $CC @($CFLAGS) -c -o "$obj" "$src"
    if ($LASTEXITCODE -ne 0) {
        Write-Host "Error: Compilation failed for $src"
        exit 1
    }
}

# Build static library
Write-Host "Building static library $STATIC_LIB"
& $AR @($ARFLAGS) "$STATIC_LIB" @($OBJS)
if ($LASTEXITCODE -ne 0) {
    Write-Host "Error: Library creation failed"
    exit 1
}

# Compile linear regression example
$LINEAR_EXAMPLE_SRC = "${EXAMPLES_DIR}\${LINEAR_REG_DIR}\linear_regression_example.c"
$LINEAR_EXAMPLE_EXE = "${EXAMPLES_DIR}\${LINEAR_REG_DIR}\linear_regression_example.exe"

Write-Host "Compiling linear regression example"
& $CC @($CFLAGS) "$LINEAR_EXAMPLE_SRC" --% -L. -lai_algorithm_c -o "examples\linear_regression\linear_regression_example.exe"
if ($LASTEXITCODE -ne 0) {
    Write-Host "Error: Compilation failed for linear regression example"
    exit 1
}

# Compile logistic regression example
$LOGISTIC_EXAMPLE_SRC = "${EXAMPLES_DIR}\${LOGISTIC_REG_DIR}\logistic_regression_example.c"
$LOGISTIC_EXAMPLE_EXE = "${EXAMPLES_DIR}\${LOGISTIC_REG_DIR}\logistic_regression_example.exe"

Write-Host "Compiling logistic regression example"
& $CC @($CFLAGS) "$LOGISTIC_EXAMPLE_SRC" --% -L. -lai_algorithm_c -o "examples\logistic_regression\logistic_regression_example.exe"
if ($LASTEXITCODE -ne 0) {
    Write-Host "Error: Compilation failed for logistic regression example"
    exit 1
}

Write-Host "=== Compilation completed successfully ==="
Write-Host "Static library: $STATIC_LIB"
Write-Host "Examples:" 
Write-Host "  - $LINEAR_EXAMPLE_EXE"
Write-Host "  - $LOGISTIC_EXAMPLE_EXE"