#pragma once
#include <QString>
#include <QStringList>
#include <QAtomicInt>
#include <QMutex>

/**
 * 全局变量 - 对应原 C# 全局变量类
 */
namespace GlobalVars
{
    inline bool 开启排序 = false;
    inline bool 暂停发送 = false;
    inline bool 恢复对话 = false;
    inline QStringList 失败集合;
    inline QString 发送时间;
    inline int 播放语速 = 4;
    inline int 默认等待 = 3000;
    inline int 搜寻等待 = 3000;
    inline int 判断等待 = 3000;
    inline QAtomicInt 发送次数{0};
    inline QAtomicInt 正在发送{0};
    inline QMutex 失败锁;
}
