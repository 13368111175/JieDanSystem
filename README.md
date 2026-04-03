# QT结单系统

基于 Qt6 + ElaWidgetTools 实现的结单管理系统，1:1 对齐 .NET 虾皮聊聊对单项目（不含报表功能）。

## 功能列表

| 功能 | 状态 | 说明 |
|------|------|------|
| 系统登入 | ✅ | 账号密码登入 + 机器码验证 |
| 条码扫描 | ✅ | 键盘输入条码,回车触发查询 |
| 手工条码 | ✅ | 手动输入条码查询 |
| 手工新增 | ✅ | 手动添加订单记录 |
| 编辑明细 | ✅ | 双击行编辑订单信息 |
| 查看明细 | ✅ | 右键查看客人所有喊单明细 |
| 删除记录 | ✅ | 右键删除订单记录 |
| 清空数据 | ✅ | 清空所有数据 |
| 导入数据 | ✅ | 导入 Excel/CSV 数据 |
| 导出数据 | ✅ | 导出 Excel/CSV 数据 |
| 统计分类 | ✅ | 按客人分类查看明细/汇总 |
| 失败记录 | ✅ | 查看/清空发送失败记录 |
| 发送对单 | ✅ | 罐头消息设置 + 发送框架 |
| 语音播报 | ✅ | TTS 语音播报金额 |
| 时间设置 | ✅ | 搜寻/判断/默认等待时间配置 |
| 编码排序 | ✅ | 按编码列排序 |
| 列排序   | ✅ | 点击列头排序(需先开启) |
| 加载缓存 | ✅ | 从 SQLite 加载扫码缓存 |
| 配置持久化 | ✅ | QSettings 持久化配置 |
| 数据库缓存 | ✅ | SQLite 缓存扫码数据 |
| 汇总报表 | ❌ | 按需求排除 |

## 依赖

- **Qt 6.x** (Core, Widgets, Sql, Network, TextToSpeech)
- **ElaWidgetTools** (现代 Fluent Design 风格 UI 控件库)
- **QXlsx** (可选, 用于 Excel .xlsx 导入导出, 无则自动回退为 CSV)

## 构建

```bash
# 方式1: ElaWidgetTools 已安装到系统或通过 CMAKE_PREFIX_PATH 指定
mkdir build && cd build
cmake .. -DCMAKE_PREFIX_PATH="<Qt路径>;<ElaWidgetTools路径>"
cmake --build .

# 方式2: ElaWidgetTools 作为子目录
# 将 ElaWidgetTools 源码放到 third_party/ElaWidgetTools/
mkdir build && cd build
cmake .. -DCMAKE_PREFIX_PATH="<Qt路径>"
cmake --build .
```

## 项目结构

```
QT结单系统/
├── CMakeLists.txt          # 项目构建配置
├── README.md
└── src/
    ├── main.cpp            # 程序入口
    ├── common/             # 公共模块
    │   ├── GlobalVars.h    # 全局变量
    │   ├── DataModels.h    # 数据模型
    │   ├── ConfigManager   # 配置持久化 (QSettings)
    │   ├── Database        # SQLite 数据库操作
    │   ├── NetworkQuery    # 网络查询 (条码/登入)
    │   ├── CommonFunctions # 公共函数 (日志/TTS/导出)
    │   └── DetailHelper    # 明细提取与格式化
    └── ui/                 # 窗体界面
        ├── LoginDialog     # 系统登入
        ├── MainWindow      # 主控窗体 (ElaWindow)
        ├── EditInfoDialog  # 编辑信息 / 手工新增
        ├── EditDetailDialog# 查看喊单明细
        ├── StatisticsDialog# 统计分类
        ├── CannedMsgDialog # 罐头消息 / 发送设定
        ├── FailRecordDialog# 失败记录
        ├── ManualBarcodeDialog # 手工条码
        ├── SearchCustomerDialog# 搜寻客人
        ├── VoiceSettingDialog  # 语音播报设置
        └── TimeSettingDialog   # 时间设置
```

## 与原 .NET 项目对照

| 原 C# 类 | Qt 对应类 | 说明 |
|-----------|-----------|------|
| 全局变量 | GlobalVars (namespace) | inline 变量 |
| 配置保存 | ConfigManager | QSettings 替代 SharpConfig |
| 数据库类 | Database | Qt SQL + SQLite |
| 网络查询 | NetworkQuery | QNetworkAccessManager |
| 公共函数 | CommonFunctions | 日志/TTS/导出 |
| 获取明细 | DetailHelper | 明细提取/格式化 |
| 数据模型 | DataModels.h | 各 struct 对应原 class |
| 系统登入 | LoginDialog | QDialog |
| 主控窗体 | MainWindow | ElaWindow |
| 编辑信息 | EditInfoDialog | QDialog + Ela控件 |
| 编辑明细 | EditDetailDialog | QDialog |
| 统计分类 | StatisticsDialog | QDialog |
| 罐头窗体 | CannedMsgDialog | QDialog |
| 失败记录 | FailRecordDialog | QDialog |
| 手工条码 | ManualBarcodeDialog | QDialog |
| 搜寻客人 | SearchCustomerDialog | QDialog |
| 语音播报 | VoiceSettingDialog | QDialog |
| 时间设置 | TimeSettingDialog | QDialog |
