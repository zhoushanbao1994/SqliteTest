#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <libgen.h>
#include <stdarg.h>
#include <stdint.h>
#include "zlog.h"
#include "zsql.h"

ZLog *g_zlog = NULL;

//返回系统从运行以来的时间 ms
uint64_t GetSysRunTimeMs()
{
    struct timespec times = {0, 0};
    uint64_t time_ms = 0;

    // 计量系统启动后到现在的时间
    clock_gettime(CLOCK_MONOTONIC, &times);
    //printf("CLOCK_MONOTONIC: %lu, %lu\n", times.tv_sec, times.tv_nsec);

    time_ms = (uint64_t)(times.tv_sec) * 1000LL + times.tv_nsec / 1000000LL;

    return time_ms;
}

// 判断时间戳是否过期
bool IsTimeOut(uint64_t *start_time_ms, uint64_t timeout_ms)
{
    uint64_t now_time_ms = GetSysRunTimeMs();
    if (now_time_ms - *start_time_ms >= timeout_ms) {
        *start_time_ms = now_time_ms;
        return true;
    }
    return false;
}

// 获取当前时间，以年月日时分秒格式的字符串返回
bool GetDateTimeStr(char *time_str, int max_len)
{
    time_t t;
    struct tm *nowtime;
    time(&t);
    nowtime = localtime(&t);
    //strftime(time_str, max_len, "%Y-%m-%d %H:%M:%S", nowtime);
    strftime(time_str, max_len, "%Y%m%dT%H%M%S", nowtime);
    return true;
}

// 获取当前时间，以年月日格式的字符串返回
bool GetDateStr(char *time_str, int max_len)
{
    time_t t;
    struct tm *nowtime;
    time(&t);
    nowtime = localtime(&t);
    //strftime(time_str, max_len, "%Y-%m-%d %H:%M:%S", nowtime);
    strftime(time_str, max_len, "%Y%m%d", nowtime);
    return true;
}

// 获取当前时间，以时分秒格式的字符串返回
bool GetTimeStr(char *time_str, int max_len)
{
    time_t t;
    struct tm *nowtime;
    time(&t);
    nowtime = localtime(&t);
    //strftime(time_str, max_len, "%Y-%m-%d %H:%M:%S", nowtime);
    strftime(time_str, max_len, "%H%M%S", nowtime);
    return true;
}

// 获取当前程序文件所在路径
bool GetCurrFilePath(char *dir_path, int max_len)
{
    char exe_path[512] = { 0 };
    // 读取当前进程的可执行文件路径
    ssize_t len = readlink("/proc/self/exe", exe_path, sizeof(exe_path) - 1);
    // 读取失败
    if (len < 0) {
        memset(dir_path, 0x00, max_len);
        return false;
    }
    // 字符串末尾添加'\0'
    exe_path[len] = '\0';
    // 提取文件路径，不包括文件名
    snprintf(dir_path, max_len, "%s", dirname(exe_path));
    return true;
}

int main()
{
    // sql语句
    #define SQL_MAX_LEN 1024
    char sql[SQL_MAX_LEN] = { 0 };

    // 数据库名称
    const char *db_file_name = "test.db";

    // 获取当前时间，以年月日时分秒格式的字符串返回
    char datetime_str[32] = { 0 };
    GetDateStr(datetime_str, sizeof(datetime_str));
    printf("当前时间:\"%s\"\n", datetime_str);

    // 表名称
    char table_name[256] = { 0 };
    snprintf(table_name, sizeof(table_name), "table_%s", datetime_str);
    printf("表名称:\"%s\"\n", table_name);

    // 获取当前程序文件所在路径
    char curr_path[512] = { 0 };
    GetCurrFilePath(curr_path, sizeof(curr_path));
    printf("当前程序文件路径:\"%s\"\n", curr_path);

    // 日志文件绝对路径
    char log_file_path[512] = { 0 };
    snprintf(log_file_path, sizeof(log_file_path), "%s/%s/", curr_path, "log");
    printf("日志文件绝对路径:\"%s\"\n", log_file_path);

    // 日志文件名
    char log_file_name[512] = { 0 };
    snprintf(log_file_name, sizeof(log_file_name), "%s%s", datetime_str, ".txt");
    printf("日志文件名:\"%s\"\n", log_file_name);

    // 创建日志对象
    g_zlog = new ZLog(log_file_path, log_file_name);
    g_zlog->WriteLog("------------------ 程序启动 ------------------");

    // 设置随机数种子
    srand(time(NULL));
    // 生成随机数
    int rand_num = rand() % 1000;
    g_zlog->WriteLog("随机数:\"%d\"", rand_num);
    // 延时0~999毫秒
    usleep(rand_num * 1000);

    // 打开数据库
    sqlite3 *db = Sqlite3Open(db_file_name);

    // 创建表
    SqlExecCreateTab(db, table_name);

    // 插入数据
    for(int i = 0; i < 1000; i++) {
        char name[32] = { 0 };
        snprintf(name, sizeof(name), "name_%04d", i);
        SqlExecInsertLine(db, table_name, i, name, i, i*10, i/10, kDataType_U16, 0.1, 0, "unit", "explanation");
    }

    // 关闭数据库
    Sqlite3Close(db);

    uint64_t start_time_ms = 0, end_time_ms = 0, diff_time_ms = 0;
    uint64_t total_diff_time_ms = 0, total_count = 0, avg_time_ms = 0;
    while(1) {
        // 获取开始时间
        start_time_ms = GetSysRunTimeMs();
        // 打开数据库
        sqlite3 *db = Sqlite3Open(db_file_name);
        // 更新（根据地址）
        for(int i = 0; i < 1000; i++) {
            SqlExecUpdateValueForAddr(db, table_name, i, GetSysRunTimeMs());
        }
        // 关闭数据库
        Sqlite3Close(db);
        // 获取结束时间
        end_time_ms = GetSysRunTimeMs();
        // 计算时间差
        diff_time_ms = end_time_ms - start_time_ms;
        // 计算总时间差
        total_diff_time_ms += diff_time_ms;
        // 计算总次数
        total_count++;
        // 计算平均时间差
        avg_time_ms = total_diff_time_ms / total_count;
        // 输出时间差
        g_zlog->WriteLog("当前时间差:\"%d ms\", 平均时间差:\"%d ms\"\n", diff_time_ms, avg_time_ms);
    }
}
