@echo off
echo ========================================
echo 结单系统 - 跨平台构建脚本
echo ========================================
echo.

REM 检测操作系统
echo 检测到 Windows 系统
echo.

REM 检查 CMake 是否安装
where cmake >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo 错误: CMake 未安装或未在 PATH 中
    echo 请安装 CMake 并将其添加到系统 PATH
    pause
    exit /b 1
)

REM 检查 Qt6 是否安装
echo 检查 Qt6 环境...
echo.

REM 创建构建目录
if not exist "build" mkdir build
cd build

echo 开始配置 CMake...
cmake .. -G "Visual Studio 17 2022" -A x64 ^
    -DCMAKE_PREFIX_PATH="C:/Qt/6.5.0/msvc2019_64" ^
    -DCMAKE_BUILD_TYPE=Release

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo CMake 配置失败
    echo 请检查 Qt6 路径和依赖项
    cd ..
    pause
    exit /b 1
)

echo.
echo 开始编译...
cmake --build . --config Release

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo 编译失败
    cd ..
    pause
    exit /b 1
)

echo.
echo ========================================
echo 编译成功！
echo 可执行文件位置: build\Release\JieDanSystem.exe
echo ========================================
cd ..
pause
