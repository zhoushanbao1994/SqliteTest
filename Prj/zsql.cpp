#include "zsql.h"
#include <stdio.h>
#include <stdlib.h>
#include "zlog.h"

extern ZLog *g_zlog;

// 数据类型字符串转ID
static DataType_E DataTypeStr2Id(const char* str)
{
    if((str == "u16") || (str == "U16")) {
        return kDataType_U16;
    }
    else if((str == "s16") || (str == "s16") || (str == "i16") || (str == "I16")) {
        return kDataType_S16;
    }
    else {
        return kDataType_U16;
    }
}
// 数据类型ID转字符串
static const char *DataTypeId2Str(DataType_E id)
{
    if(id == kDataType_U16) {
        return "U16";
    }
    else if(id == kDataType_S16) {
        return "S16";
    }
    else {
        return "U16";
    }
}

// 无需回调函数的执行SQL语句
int Sqlite3Exec(sqlite3* db, const char *sql, int debug)
{
    char *zErrMsg = 0;

    /* Execute SQL statement */
    int rc = sqlite3_exec(db, sql, NULL, 0, &zErrMsg);
    if( rc != SQLITE_OK ) {
        g_zlog->WriteLog("[%s] SQL执行失败: %s", sql, zErrMsg);
        sqlite3_free(zErrMsg);
    }
    else if(debug == 1) {
        g_zlog->WriteLog("[%s] SQL执行成功", sql);
    }

    return rc;
}

// 需要回调函数的执行SQL语句
int Sqlite3Exec(sqlite3* db, const char *sql,
        int (*callback)(void*,int,char**,char**), void *arg,
        int debug)
{
    char *zErrMsg = 0;

    /* Execute SQL statement */
    int rc = sqlite3_exec(db, sql, callback, arg, &zErrMsg);
    if( rc != SQLITE_OK ) {
        g_zlog->WriteLog("[%s] SQL执行失败: %s", sql, zErrMsg);
        sqlite3_free(zErrMsg);
    }
    else if(debug == 1) {
        g_zlog->WriteLog("[%s] SQL执行成功", sql);
    }

    return rc;
}

// 打开数据库
sqlite3 *Sqlite3Open(const char *filename)
{
    // 打开数据库
    sqlite3* db;
    // 打开数据库
    int rc = sqlite3_open(filename, &db);
    if( rc != SQLITE_OK ) {
        g_zlog->WriteLog("无法打开数据库:\"%s\", 错误信息：%s", filename, sqlite3_errmsg(db));
        exit(EXIT_FAILURE);
        return NULL;
    }
    g_zlog->WriteLog("打开数据库:\"%s\"成功", filename);
    return db;
}

// 关闭数据库
void Sqlite3Close(sqlite3 *db)
{
    sqlite3_close(db);
}

// 创建表
int SqlExecCreateTab(sqlite3 *db, const char *tabname)
{
    char sql[1024] = { 0 };

    /* 创建表 Create SQL statement */
    sprintf(sql, "CREATE TABLE IF NOT EXISTS %s("/* 如果表不存在，则创建表%s */\
         "ADDR INT PRIMARY KEY UNIQUE NOT NULL," /* ADDR 整型 主键 唯一 不能为空 */\
         "ADDRHEX          TEXT    NOT NULL," /* ADDRHEX 文本 不能为空 */\
         "NAME             TEXT            ," /* 名称  文本 不能为空 */\
         "VALUE            INT     NOT NULL," /* 当前值 整型 不能为空 */\
         "DEFAULTVALUE     INT             ," /* 默认值（逻辑上上可将当前值设为默认值） 整型 不能为空 */\
         "FACTORYVALUE     INT             ," /* 出厂值（逻辑上不可修改） 整型 不能为空 */\
         "TYPE             TXT             ," /* 数据类型 字符串 不能为空 */\
         "COEFFICIENT      REAL            ," /* 系数 浮点型 不能为空 */\
         "OFFSET           INT             ," /* 偏移量 整型 不能为空 */\
         "UNIT             TEXT            ," /* 单位 文本 不能为空 */\
         "EXPLANATION      TEXT           );", tabname);

    return Sqlite3Exec(db, sql, 1);
}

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
        const char *explanation)        // 记录-说明
{
    char sql[1024] = { 0 };

    /* INSERT 操作 Create SQL statement */
    //sprintf(sql, "INSERT INTO %s VALUES (%d, '%s', %d ) SELECT %d \
    //            WHERE NOT EXISTS (SELECT 1 from %s WHERE ADDR=%d);"
    //            , tab_name, addr, name, value, addr, tab_name, addr);
    sprintf(sql, "INSERT INTO %s (ADDR, ADDRHEX, NAME, VALUE, DEFAULTVALUE, FACTORYVALUE, TYPE, COEFFICIENT, OFFSET, UNIT, EXPLANATION) \
                  SELECT %d,'0x%04X','%s',%d,%d,%d,'%s',%f,%d,'%s','%s' WHERE NOT EXISTS (SELECT * from %s WHERE ADDR=%d);",
                  tab_name,
                  addr, addr, name, value, defaultvalue, factoryvalue, DataTypeId2Str(type), coeff, offset, unit, explanation,
                  tab_name, addr);

    return Sqlite3Exec(db, sql, 1);
}

// 更新（根据地址）
int SqlExecUpdateValueForAddr(sqlite3 *db, const char *tabname, const int addr, int value)
{
    char sql[1024] = { 0 };

    /* Create SQL statement */
    sprintf(sql, "UPDATE %s SET VALUE = %d WHERE ADDR=%d", tabname, value, addr);

    return Sqlite3Exec(db, sql);
}
