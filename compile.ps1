# Compilation script for AI Algorithm C library
# This script manually compiles all source files and builds the examples
# Supports multiple platforms including Windows, Linux, and macOS

# Detect platform
$IsWindows = $PSVersionTable.PSVersion.Major -ge 6 -and $IsWindows
if (-not $IsWindows) {
    $IsWindows = $PSVersionTable.Platform -eq "Win32NT"
}

if ($IsWindows) {
    # Windows settings
    $DYNAMIC_LIB_EXT = ".dll"
    $EXEC_EXT = ".exe"
    $SHARED_FLAGS = @("-shared")
    $LDFLAGS = @("-Wl,--out-implib,lib${PROJECT_NAME}.lib")
    $PathSeparator = "\"
} else {
    # Linux/macOS settings (when running PowerShell on non-Windows)
    $DYNAMIC_LIB_EXT = ".so"
    $EXEC_EXT = ""
    $SHARED_FLAGS = @("-shared", "-fPIC")
    $LDFLAGS = @()
    $PathSeparator = "/"
}

# Compiler settings
$CC = "gcc"
$COMPILE_TIME = [Math]::Floor([decimal](Get-Date(Get-Date).ToUniversalTime()-uformat "%s"))
$CFLAGS = @("-Wall", "-Wextra", "-Iinclude", "-Iinclude/linear_regression", "-Iinclude/logistic_regression", "-g", "-O2", "-DCOMPILE_TIME=$COMPILE_TIME")
$AR = "ar"
$ARFLAGS = @("rcs")

# Library and output names
$PROJECT_NAME = "ai_algorithm_c"
$STATIC_LIB = "lib${PROJECT_NAME}.a"
$DYNAMIC_LIB = "lib${PROJECT_NAME}${DYNAMIC_LIB_EXT}"

# Directory structure
$SRC_DIR = "src"
$LINEAR_REG_DIR = "linear_regression"
$LOGISTIC_REG_DIR = "logistic_regression"
$EXAMPLES_DIR = "examples"

Write-Host "=== Compiling AI Algorithm C Library ==="
Write-Host "Platform: $Platform"
Write-Host "Dynamic library extension: $DYNAMIC_LIB_EXT"
Write-Host "Executable extension: $EXEC_EXT"

# Get all source files
$CORE_SRCS = Get-ChildItem -Path "${SRC_DIR}${PathSeparator}*.c" -File | ForEach-Object { $_.FullName }
$LINEAR_REG_SRCS = Get-ChildItem -Path "${SRC_DIR}${PathSeparator}${LINEAR_REG_DIR}${PathSeparator}*.c" -File | ForEach-Object { $_.FullName }
$LOGISTIC_REG_SRCS = Get-ChildItem -Path "${SRC_DIR}${PathSeparator}${LOGISTIC_REG_DIR}${PathSeparator}*.c" -File | ForEach-Object { $_.FullName }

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

# Build dynamic library
Write-Host "Building dynamic library $DYNAMIC_LIB"
& $CC @($SHARED_FLAGS) @($LDFLAGS) -o "$DYNAMIC_LIB" @($OBJS)
if ($LASTEXITCODE -ne 0) {
    Write-Host "Error: Dynamic library creation failed"
    exit 1
}

# Compile linear regression example
$LINEAR_EXAMPLE_SRC = "${EXAMPLES_DIR}${PathSeparator}${LINEAR_REG_DIR}${PathSeparator}linear_regression_example.c"
$LINEAR_EXAMPLE_EXE = "${EXAMPLES_DIR}${PathSeparator}${LINEAR_REG_DIR}${PathSeparator}linear_regression_example${EXEC_EXT}"

Write-Host "Compiling linear regression example"
& $CC @($CFLAGS) "$LINEAR_EXAMPLE_SRC" --% -L. -lai_algorithm_c -o examples\linear_regression\linear_regression_example.exe
if ($LASTEXITCODE -ne 0) {
    Write-Host "Error: Compilation failed for linear regression example"
    exit 1
}

# Compile logistic regression example
$LOGISTIC_EXAMPLE_SRC = "${EXAMPLES_DIR}${PathSeparator}${LOGISTIC_REG_DIR}${PathSeparator}logistic_regression_example.c"
$LOGISTIC_EXAMPLE_EXE = "${EXAMPLES_DIR}${PathSeparator}${LOGISTIC_REG_DIR}${PathSeparator}logistic_regression_example${EXEC_EXT}"

Write-Host "Compiling logistic regression example"
& $CC @($CFLAGS) "$LOGISTIC_EXAMPLE_SRC" --% -L. -lai_algorithm_c -o examples\logistic_regression\logistic_regression_example.exe
if ($LASTEXITCODE -ne 0) {
    Write-Host "Error: Compilation failed for logistic regression example"
    exit 1
}

Write-Host "=== Compilation completed successfully ==="
Write-Host "Static library: $STATIC_LIB"
Write-Host "Dynamic library: $DYNAMIC_LIB"
Write-Host "Examples:"
Write-Host "  - $LINEAR_EXAMPLE_EXE"
Write-Host "  - $LOGISTIC_EXAMPLE_EXE"