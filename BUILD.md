# 跨平台构建指南

## 支持的平台

- ✅ Windows (10/11)
- ✅ macOS (11.0+)
- 🔧 Linux (实验性支持)

## 自动平台检测

程序在启动时会自动检测并显示当前运行平台：
- 平台名称 (Windows/macOS/Linux)
- 系统版本信息

## 构建要求

### 通用要求
- CMake 3.16 或更高版本
- C++17 兼容的编译器
- Qt 6.x (Core, Widgets, Sql, Network, Concurrent)

### Windows 特定要求
- Visual Studio 2019/2022 (MSVC)
- Qt6 Windows 版本
- 可选: QXlsx 用于 Excel 导出

### macOS 特定要求  
- Xcode 命令行工具
- Qt6 macOS 版本
- 最低部署目标: macOS 11.0

## 构建步骤

### Windows

#### 方法 1: 使用构建脚本
```batch
build-windows.bat
```

#### 方法 2: 手动构建
```batch
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022" -A x64 ^
    -DCMAKE_PREFIX_PATH="C:/Qt/6.5.0/msvc2019_64" ^
    -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
```

#### 静态编译 (单个 exe)
```batch
mkdir build-static
cd build-static
cmake .. -G "Visual Studio 17 2022" -A x64 ^
    -DCMAKE_PREFIX_PATH="C:/Qt/6.5.0/msvc2019_64" ^
    -DBUILD_STATIC=ON ^
    -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
```

### macOS

#### 方法 1: 使用构建脚本
```bash
chmod +x build-macos.sh
./build-macos.sh
```

#### 方法 2: 手动构建
```bash
mkdir build
cd build
cmake .. -G "Unix Makefiles" \
    -DCMAKE_PREFIX_PATH="/opt/homebrew/opt/qt" \
    -DCMAKE_BUILD_TYPE=Release
make -j$(sysctl -n hw.ncpu)
```

#### 使用 Homebrew 安装依赖
```bash
brew install cmake qt
export Qt6_DIR="/opt/homebrew/opt/qt"
```

## 平台差异处理

### 配置文件存储
- **Windows**: `应用程序目录/config.ini`
- **macOS**: 
  - 开发模式: `应用程序目录/config.ini`
  - Bundle 模式: `~/Library/Application Support/config.ini`

### 日志文件存储
- **Windows**: `应用程序目录/log/`
- **macOS**:
  - 开发模式: `应用程序目录/log/`
  - Bundle 模式: `~/Library/Application Support/log/`

### 数据库存储
- **Windows**: `应用程序目录/log/log.db`
- **macOS**: 
  - 开发模式: `应用程序目录/log/log.db`
  - Bundle 模式: `~/Library/Application Support/log/log.db`

## 运行

### Windows
```batch
# 开发版本
build\Release\JieDanSystem.exe

# 静态编译版本  
build-static\JieDanSystem.exe
```

### macOS
```bash
# 开发版本
build/JieDanSystem

# 或直接打开 .app bundle
open build/JieDanSystem.app
```

## 跨平台特性

### 已适配功能
✅ 自动平台检测和路径适配
✅ 配置文件跨平台存储
✅ 日志系统跨平台工作
✅ 数据库跨平台存储
✅ 单实例检测 (QSharedMemory)
✅ 语音播报 (如果 Qt 模块可用)

### 平台特定优化
- **Windows**: 
  - Win32 可执行文件标志
  - 静态编译时链接 Windows 系统库
  
- **macOS**: 
  - App Bundle 支持
  - macOS 部署目标设置
  - 链接 macOS 系统框架

## 故障排除

### CMake 找不到 Qt6
确保设置了正确的 `CMAKE_PREFIX_PATH`:
```bash
# Windows
-DCMAKE_PREFIX_PATH="C:/Qt/6.5.0/msvc2019_64"

# macOS  
-DCMAKE_PREFIX_PATH="/opt/homebrew/opt/qt"
```

### macOS 编译错误
确保安装了 Xcode 命令行工具:
```bash
xcode-select --install
```

### 运行时找不到配置文件
程序会自动创建配置文件在合适的位置，查看启动日志确认具体路径。

## 技术细节

### 平台检测代码
使用 Qt 的预处理器宏:
- `Q_OS_WIN` - Windows 平台
- `Q_OS_MAC` - macOS 平台  
- `Q_OS_LINUX` - Linux 平台

### 路径适配
通过 `PlatformHelper` 类统一处理不同平台的路径差异。

## 贡献

如需添加对新平台的支持或改进现有跨平台功能，请提交 Issue 或 Pull Request。
