cmake_minimum_required(VERSION 3.16)
project(JieDanSystem VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# ============ 平台检测 ============
if(APPLE)
    message(STATUS "Building for macOS")
    set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "Minimum macOS deployment version")
elseif(WIN32)
    message(STATUS "Building for Windows")
elseif(UNIX)
    message(STATUS "Building for Linux/Unix")
endif()

# ============ 静态编译选项 ============
option(BUILD_STATIC "使用静态Qt库编译为单个exe" OFF)

if(BUILD_STATIC AND MSVC)
    # 静态Qt用 /MD 编译，保持一致（无需设置 /MT）
    # 链接优化：移除未引用函数和合并相同函数
    set(CMAKE_EXE_LINKER_FLAGS_RELEASE "${CMAKE_EXE_LINKER_FLAGS_RELEASE} /OPT:REF /OPT:ICF")
endif()

# ============ Qt6 ============
find_package(Qt6 REQUIRED COMPONENTS
    Core Widgets Sql Network Concurrent
)
# TextToSpeech 可选（静态Qt可能未编译此模块）
find_package(Qt6 QUIET COMPONENTS TextToSpeech)
if(Qt6TextToSpeech_FOUND)
    add_compile_definitions(HAS_TEXT_TO_SPEECH)
    message(STATUS "Qt6TextToSpeech found - 语音播报启用")
else()
    message(STATUS "Qt6TextToSpeech not found - 语音播报禁用")
endif()
# ElaWidgetTools 需要 WidgetsPrivate
find_package(Qt6 REQUIRED COMPONENTS WidgetsPrivate)

# ElaWidgetTools 需要 QT_VERSION_MAJOR 变量
set(QT_VERSION_MAJOR 6)

# ============ ElaWidgetTools (静态编译时强制构建为静态库) ============
if(BUILD_STATIC)
    set(ELAWIDGETTOOLS_BUILD_STATIC_LIB ON CACHE BOOL "" FORCE)
endif()

find_package(ElaWidgetTools QUIET)
if(NOT ElaWidgetTools_FOUND)
    set(ELA_INNER_DIR "${CMAKE_SOURCE_DIR}/third_party/ElaWidgetTools/ElaWidgetTools")
    if(EXISTS "${ELA_INNER_DIR}/CMakeLists.txt")
        add_subdirectory(${ELA_INNER_DIR} ${CMAKE_BINARY_DIR}/ElaWidgetTools)
    elseif(EXISTS "${CMAKE_SOURCE_DIR}/third_party/ElaWidgetTools/CMakeLists.txt")
        add_subdirectory(third_party/ElaWidgetTools)
    else()
        message(FATAL_ERROR
            "找不到 ElaWidgetTools，请执行以下任一操作：\n"
            "  1) 通过 vcpkg / 系统包管理器安装 ElaWidgetTools\n"
            "  2) 将 ElaWidgetTools 源码放到 ${CMAKE_SOURCE_DIR}/third_party/ElaWidgetTools/\n"
            "  3) 设置 CMAKE_PREFIX_PATH 指向 ElaWidgetTools 安装路径"
        )
    endif()
endif()

# ============ QXlsx (可选, 用于 Excel 导入导出) ============
find_package(QXlsx QUIET)
if(QXlsx_FOUND)
    add_compile_definitions(HAS_QXLSX)
    message(STATUS "QXlsx found - Excel import/export enabled")
else()
    message(STATUS "QXlsx not found - Excel import/export will use CSV fallback")
endif()

# ============ 源文件 ============
set(COMMON_SOURCES
    src/common/ConfigManager.cpp
    src/common/Database.cpp
    src/common/NetworkQuery.cpp
    src/common/CommonFunctions.cpp
    src/common/DetailHelper.cpp
    src/common/PlatformHelper.cpp
)

set(COMMON_HEADERS
    src/common/GlobalVars.h
    src/common/DataModels.h
    src/common/ConfigManager.h
    src/common/Database.h
    src/common/NetworkQuery.h
    src/common/CommonFunctions.h
    src/common/DetailHelper.h
    src/common/PlatformHelper.h
)

set(UI_SOURCES
    src/ui/LoginDialog.cpp
    src/ui/MainWindow.cpp
    src/ui/EditInfoDialog.cpp
    src/ui/StatisticsDialog.cpp
    src/ui/EditDetailDialog.cpp
    src/ui/CannedMsgDialog.cpp
    src/ui/FailRecordDialog.cpp
    src/ui/ManualBarcodeDialog.cpp
    src/ui/SearchCustomerDialog.cpp
    src/ui/VoiceSettingDialog.cpp
    src/ui/TimeSettingDialog.cpp
)

set(UI_HEADERS
    src/ui/LoginDialog.h
    src/ui/MainWindow.h
    src/ui/EditInfoDialog.h
    src/ui/StatisticsDialog.h
    src/ui/EditDetailDialog.h
    src/ui/CannedMsgDialog.h
    src/ui/FailRecordDialog.h
    src/ui/ManualBarcodeDialog.h
    src/ui/SearchCustomerDialog.h
    src/ui/VoiceSettingDialog.h
    src/ui/TimeSettingDialog.h
)

add_executable(${PROJECT_NAME}
    src/main.cpp
    ${COMMON_SOURCES} ${COMMON_HEADERS}
    ${UI_SOURCES} ${UI_HEADERS}
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/common
    ${CMAKE_SOURCE_DIR}/src/ui
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Core Qt6::Widgets Qt6::Sql Qt6::Network Qt6::Concurrent
    ElaWidgetTools
)

if(Qt6TextToSpeech_FOUND)
    target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::TextToSpeech)
endif()

if(QXlsx_FOUND)
    target_link_libraries(${PROJECT_NAME} PRIVATE QXlsx::QXlsx)
endif()

# macOS 和 Windows 特定设置
if(APPLE)
    # macOS 应用包设置
    set_target_properties(${PROJECT_NAME} PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_GUI_IDENTIFIER "com.shoplived.jiedansystem"
        MACOSX_BUNDLE_BUNDLE_NAME "结单系统"
    )
elseif(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES WIN32_EXECUTABLE TRUE)
endif()

# ============ 静态编译：导入Qt插件 & 链接系统库 ============
if(BUILD_STATIC AND WIN32)
    # Qt6 静态构建自动处理插件导入 (qt_import_plugins)
    # 只需确保链接必要的 Windows 系统库
    target_link_libraries(${PROJECT_NAME} PRIVATE
        ws2_32 winmm iphlpapi userenv dwmapi uxtheme
        crypt32 secur32 bcrypt ncrypt
        dnsapi mpr netapi32
        ole32 oleaut32 uuid advapi32 shell32 user32 gdi32 winspool
        version shlwapi setupapi
    )
elseif(BUILD_STATIC AND APPLE)
    # macOS 静态编译链接系统框架
    target_link_libraries(${PROJECT_NAME} PRIVATE
        "-framework AppKit"
        "-framework CoreFoundation"
        "-framework Security"
        "-framework SystemConfiguration"
    )
endif()
