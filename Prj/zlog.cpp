#include "zlog.h"
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <stdarg.h>

ZLog::ZLog(const char *file_path, const char *file_name)
{
    // 日志文件路径
    memset(file_path_, 0, sizeof(file_path_));
    strncpy(file_path_, file_path, sizeof(file_path_) - 1);
    // 日志文件名称
    memset(file_name_, 0, sizeof(file_name_));
    strncpy(file_name_, file_name, sizeof(file_name_) - 1);
    // 日志文件的完整名称
    memset(file_full_name_, 0, sizeof(file_full_name_));
    snprintf(file_full_name_, sizeof(file_full_name_), "%s/%s", file_path_, file_name_);

    printf("[%s][%d][%s]日志文件的完整名称:\"%s\"\n", __FILE__, __LINE__, __FUNCTION__, file_full_name_);

    // 如果文件夹不存在则创建文件夹
    CreateDir(file_path_);

    // 日志写入文件的互斥锁
    plog_mutex_ = new std::mutex();
}

ZLog::~ZLog()
{
    if(plog_mutex_ != NULL) {
        delete plog_mutex_;
        plog_mutex_ = NULL;
    }
}


// 如果文件夹不存在则创建文件夹
int ZLog::CreateDir(const char *dir_path)
{
    // 判断存放文件的路径是否存在，若存在则直接返回1
    if(access(dir_path, F_OK) == 0) {
        return 1;
    }

    char cmd[512] = { 0 };
    memset(cmd, 0x00, sizeof(cmd));
    snprintf(cmd, sizeof(cmd), "mkdir -p %s", dir_path);
    system(cmd);

    return 0;
}

// 获取当前时间，以年月日时分秒格式的字符串返回
bool ZLog::GetDateTimeStr(char *datetime_str, int max_len)
{
    time_t t;
    struct tm *nowtime;
    time(&t);
    nowtime = localtime(&t);
    strftime(datetime_str, max_len, "%Y%m%dT%H%M%S", nowtime);
    return true;
}

// 获取当前时间，以年月日格式的字符串返回
bool ZLog::GetDateStr(char *date_str, int max_len)
{
    time_t t;
    struct tm *nowtime;
    time(&t);
    nowtime = localtime(&t);
    strftime(date_str, max_len, "%Y%m%d", nowtime);
    return true;
}

// 获取当前时间，以时分秒格式的字符串返回
bool ZLog::GetTimeStr(char *time_str, int max_len)
{
    time_t t;
    struct tm *nowtime;
    time(&t);
    nowtime = localtime(&t);
    strftime(time_str, max_len, "%H%M%S", nowtime);
    return true;
}

// 写日志
int ZLog::WriteLog(const char *fmt, ...)
{
    // 获取日志写入文件的互斥锁
    plog_mutex_->lock();

    // 打开文件(追加方式)
    FILE *fp = fopen(file_full_name_, "a");
    if(fp == NULL) {
        plog_mutex_->unlock();
        printf("Open File Error:%s\r\n", file_full_name_);
        return -1;
    }

    // 获取当前时间，以年月日时分秒格式的字符串返回
    memset(curr_date_time_, 0x00, CURR_DATE_TIME_MAX_LEN);
    GetDateTimeStr(curr_date_time_, CURR_DATE_TIME_MAX_LEN);

    // 生成日志字符串
    memset(curr_log_buf_, 0x00, CURR_LOG_BUF_MAX_LEN);
    va_list args;
    va_start(args, fmt);
    vsnprintf(curr_log_buf_, CURR_LOG_BUF_MAX_LEN, fmt, args);
    va_end(args);
    // 将日志写入文件
    fprintf(fp, "[%s] %s\n", curr_date_time_, curr_log_buf_);

    // 刷新缓冲区
    sync();

    // 关闭文件
    fclose(fp);
    fp = NULL;

    // 释放日志写入文件的互斥锁
    plog_mutex_->unlock();

    // 返回成功
    return 1;
}
