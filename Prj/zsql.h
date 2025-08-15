#ifndef __ZSQL_H__
#define __ZSQL_H__
#include "sqlite3/sqlite3.h"

typedef enum dataType {
    kDataType_U16 = 0,
    kDataType_S16 = 1,
} DataType_E;


// 无需回调函数的执行SQL语句
int Sqlite3Exec(sqlite3* db, const char *sql, int debug = 0);

// 需要回调函数的执行SQL语句
int Sqlite3Exec(sqlite3* db, const char *sql,
        int (*callback)(void*,int,char**,char**), void *arg,
        int debug = 0);

// 打开数据库
sqlite3 *Sqlite3Open(const char *filename);

// 关闭数据库
void Sqlite3Close(sqlite3 *db);

// 创建表
int SqlExecCreateTab(sqlite3 *db, const char *tabname);

// 插入一行
int SqlExecInsertLine(
        sqlite3 *db,                    // 数据库句柄
        const char *tab_name,           // 表名
        int addr,                       // 记录-地址
        const char *name,               // 记录-名称
        int value,                      // 记录-当前值
        int defaultvalue,               // 记录-默认值
        int factoryvalue,               // 记录-出厂值
        DataType_E type,                // 记录-数据类型
        double coeff,                   // 记录-系数
        int offset,                     // 记录-偏移量
        const char *unit,               // 记录-单位
        const char *explanation);       // 记录-说明

// 更新（根据地址）
int SqlExecUpdateValueForAddr(sqlite3 *db, const char *tabname, const int addr, int value);

#endif /* __ZSQL_H__ */