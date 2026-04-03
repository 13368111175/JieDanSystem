#!/bin/bash
echo "========================================"
echo "结单系统 - macOS 构建脚本"
echo "========================================"
echo ""

# 检测操作系统
echo "检测到 macOS 系统"
echo "系统版本: $(sw_vers -productVersion)"
echo ""

# 检查 CMake 是否安装
if ! command -v cmake &> /dev/null; then
    echo "错误: CMake 未安装"
    echo "请运行: brew install cmake"
    exit 1
fi

# 检查 Qt6 是否安装
if ! command -v qmake6 &> /dev/null && [ -z "$Qt6_DIR" ]; then
    echo "提示: 未检测到 Qt6，请确保 Qt6 已安装"
    echo "如果使用 Homebrew: brew install qt"
    echo "如果手动安装，请设置 Qt6_DIR 环境变量"
    echo ""
    
    # 尝试常见的 Qt6 路径
    if [ -d "/opt/homebrew/opt/qt" ]; then
        export Qt6_DIR="/opt/homebrew/opt/qt"
        echo "使用 Homebrew Qt6: $Qt6_DIR"
    elif [ -d "$HOME/Qt/6.5.0/macos" ]; then
        export Qt6_DIR="$HOME/Qt/6.5.0/macos"
        echo "使用官方 Qt6: $Qt6_DIR"
    fi
fi

# 创建构建目录
mkdir -p build
cd build

echo "开始配置 CMake..."
cmake .. -G "Unix Makefiles" \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_PREFIX_PATH="${Qt6_DIR}"

if [ $? -ne 0 ]; then
    echo ""
    echo "CMake 配置失败"
    echo "请检查 Qt6 路径和依赖项"
    cd ..
    exit 1
fi

echo ""
echo "开始编译..."
make -j$(sysctl -n hw.ncpu)

if [ $? -ne 0 ]; then
    echo ""
    echo "编译失败"
    cd ..
    exit 1
fi

echo ""
echo "========================================"
echo "编译成功！"
echo "应用程序位置: build/JieDanSystem.app"
echo "========================================"
echo ""
echo "提示: 可以运行以下命令启动应用:"
echo "  open build/JieDanSystem.app"
echo ""

cd ..
