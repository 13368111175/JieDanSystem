@echo off
chcp 65001 >nul
setlocal enabledelayedexpansion

echo ============================================
echo   QT结单系统 - 一键编译脚本
echo ============================================
echo.

:: ========== 编译模式选择 ==========
:: 设置 BUILD_MODE=static 使用静态Qt编译为单exe
:: 设置 BUILD_MODE=shared 使用动态Qt编译(需要DLL)
set "BUILD_MODE=static"

:: ========== 配置区 (按实际环境修改) ==========
set "QT_DIR_SHARED=C:\Qt\6.10.2\msvc2022_64"
set "QT_DIR_STATIC=E:\qt-everywhere-src-6.10.0\qt-static-install"
set "QT_CMAKE=C:\Qt\Tools\CMake_64\bin\cmake.exe"
set "QT_NINJA=C:\Qt\Tools\Ninja\ninja.exe"
set "VS_VCVARS=C:\Program Files\Microsoft Visual Studio\18\Professional\VC\Auxiliary\Build\vcvarsall.bat"
set "BUILD_TYPE=Release"
set "SRC_DIR=%~dp0."

:: 根据模式选择Qt路径和构建目录
if "%BUILD_MODE%"=="static" (
    set "QT_DIR=%QT_DIR_STATIC%"
    set "BUILD_DIR=%~dp0build-static"
    set "STATIC_FLAG=-DBUILD_STATIC=ON"
    echo [模式] 静态编译 - 输出单个exe，无需DLL
) else (
    set "QT_DIR=%QT_DIR_SHARED%"
    set "BUILD_DIR=%~dp0build"
    set "STATIC_FLAG=-DBUILD_STATIC=OFF"
    echo [模式] 动态编译 - 需要DLL
)

:: ========== 检查工具 ==========
if not exist "%QT_CMAKE%" (
    echo [错误] 找不到 CMake: %QT_CMAKE%
    echo 请修改脚本中的 QT_CMAKE 路径
    goto :error
)
if not exist "%QT_NINJA%" (
    echo [错误] 找不到 Ninja: %QT_NINJA%
    echo 请修改脚本中的 QT_NINJA 路径
    goto :error
)
if not exist "%VS_VCVARS%" (
    echo [错误] 找不到 MSVC 环境: %VS_VCVARS%
    echo 请修改脚本中的 VS_VCVARS 路径
    goto :error
)
if not exist "%QT_DIR%\lib\cmake\Qt6\Qt6Config.cmake" (
    echo [错误] 找不到 Qt6: %QT_DIR%
    echo 请修改脚本中的 QT_DIR 路径
    goto :error
)

echo [信息] Qt路径: %QT_DIR%
echo [信息] 编译器: MSVC (x64)
echo [信息] 构建类型: %BUILD_TYPE%
echo.

:: ========== 初始化 MSVC 环境 ==========
echo [1/4] 初始化 MSVC x64 编译环境...
call "%VS_VCVARS%" x64 >nul 2>&1
if errorlevel 1 (
    echo [错误] MSVC 环境初始化失败
    goto :error
)
echo       完成.
echo.

:: ========== CMake 配置 ==========
echo [2/4] CMake 配置...
if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"

"%QT_CMAKE%" -S "%SRC_DIR%" -B "%BUILD_DIR%" ^
    -G "Ninja" ^
    -DCMAKE_BUILD_TYPE=%BUILD_TYPE% ^
    -DCMAKE_PREFIX_PATH="%QT_DIR%" ^
    -DCMAKE_MAKE_PROGRAM="%QT_NINJA%" ^
    -DCMAKE_C_COMPILER=cl ^
    -DCMAKE_CXX_COMPILER=cl ^
    %STATIC_FLAG%

if errorlevel 1 (
    echo [错误] CMake 配置失败
    goto :error
)
echo       完成.
echo.

:: ========== 编译 ==========
echo [3/4] 编译项目...
"%QT_CMAKE%" --build "%BUILD_DIR%" --config %BUILD_TYPE% -j %NUMBER_OF_PROCESSORS%

if errorlevel 1 (
    echo [错误] 编译失败
    goto :error
)
echo       完成.
echo.

:: ========== 部署 Qt DLL (仅动态模式) ==========
if "%BUILD_MODE%"=="static" (
    echo [4/4] 静态编译完成，无需部署DLL
    set "EXE_PATH=%BUILD_DIR%\JieDanSystem.exe"
    if not exist "!EXE_PATH!" (
        if exist "%BUILD_DIR%\Release\JieDanSystem.exe" (
            set "EXE_PATH=%BUILD_DIR%\Release\JieDanSystem.exe"
        )
    )
) else (
echo [4/4] 部署 Qt 运行时...
set "EXE_PATH=%BUILD_DIR%\JieDanSystem.exe"

if not exist "%EXE_PATH%" (
    :: Release 模式下可能在子目录
    if exist "%BUILD_DIR%\Release\JieDanSystem.exe" (
        set "EXE_PATH=%BUILD_DIR%\Release\JieDanSystem.exe"
    )
)

if exist "%EXE_PATH%" (
    echo       正在运行 windeployqt6...
    "%QT_DIR%\bin\windeployqt6.exe" --no-translations --no-opengl-sw "%EXE_PATH%"
    if errorlevel 1 (
        echo [警告] windeployqt 运行失败，可能需要手动复制 DLL
    ) else (
        echo       完成.
    )
    :: 复制 ElaWidgetTools DLL
    if exist "%BUILD_DIR%\ElaWidgetTools\ElaWidgetTools.dll" (
        copy /Y "%BUILD_DIR%\ElaWidgetTools\ElaWidgetTools.dll" "%BUILD_DIR%\" >nul
        echo       已复制 ElaWidgetTools.dll
    )
) else (
    echo [警告] 未找到 exe 文件，跳过 DLL 部署
)
)

echo.
echo ============================================
echo   编译成功！
if "%BUILD_MODE%"=="static" (
    echo   输出路径: !EXE_PATH!
    echo   模式: 静态编译 ^(单文件exe, 无需Qt DLL^)
    for %%A in ("!EXE_PATH!") do set /a "SIZE_MB=%%~zA / 1048576"
    for %%A in ("!EXE_PATH!") do echo   文件大小: %%~zA bytes ^(约 !SIZE_MB! MB^)
) else (
    echo   输出路径: !EXE_PATH!
    echo   模式: 动态编译 ^(需要DLL^)
)
echo ============================================
echo.
goto :end

:error
echo.
echo ============================================
echo   编译失败，请检查上方错误信息
echo ============================================
echo.
pause
exit /b 1

:end
pause
exit /b 0
