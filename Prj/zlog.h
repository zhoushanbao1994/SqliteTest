#ifndef __ZLOG_H__
#define __ZLOG_H__
#include <mutex>

class ZLog
{
public:
    ZLog(const char *file_path, const char *file_name);
    ~ZLog();

    // 写日志
    int WriteLog(const char *fmt, ...);

private:
    // 如果文件夹不存在则创建文件夹
    int CreateDir(const char *dir_path);
    // 获取当前时间，以年月日时分秒格式的字符串返回
    bool GetDateTimeStr(char *datetime_str, int max_len);
    // 获取当前时间，以年月日格式的字符串返回
    bool GetDateStr(char *date_str, int max_len);
    // 获取当前时间，以时分秒格式的字符串返回
    bool GetTimeStr(char *time_str, int max_len);

private:
    // 日志文件路径
    char file_path_[512] = { 0 };
    // 日志文件名称(不包含路径的文件名)
    char file_name_[256] = { 0 };
    // 日志文件的完整名称
    char file_full_name_[1024] = { 0 };

    // 日志写入文件的互斥锁
    std::mutex *plog_mutex_ = NULL;

    // 当前日期时间字符串
    const static int CURR_DATE_TIME_MAX_LEN = 32;
    char curr_date_time_[CURR_DATE_TIME_MAX_LEN] = { 0 };
    // 当前日志字符串
    const static int CURR_LOG_BUF_MAX_LEN = 10240;
    char curr_log_buf_[CURR_LOG_BUF_MAX_LEN] = { 0 };
};

#endif /* __ZLOG_H__ */
