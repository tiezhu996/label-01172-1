#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <cstdio>
#include <cstdarg>
#include <ctime>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

enum class LogLevel {
    Debug = 0,
    Info = 1,
    Warning = 2,
    Error = 3,
    Fatal = 4
};

class Logger {
public:
    static Logger& getInstance() {
        static Logger instance;
        return instance;
    }
    
    void setLevel(LogLevel level) { minLevel_ = level; }
    LogLevel getLevel() const { return minLevel_; }
    
    void debug(const char* format, ...) {
        va_list args;
        va_start(args, format);
        log(LogLevel::Debug, format, args);
        va_end(args);
    }
    
    void info(const char* format, ...) {
        va_list args;
        va_start(args, format);
        log(LogLevel::Info, format, args);
        va_end(args);
    }
    
    void warning(const char* format, ...) {
        va_list args;
        va_start(args, format);
        log(LogLevel::Warning, format, args);
        va_end(args);
    }
    
    void error(const char* format, ...) {
        va_list args;
        va_start(args, format);
        log(LogLevel::Error, format, args);
        va_end(args);
    }
    
    void fatal(const char* format, ...) {
        va_list args;
        va_start(args, format);
        log(LogLevel::Fatal, format, args);
        va_end(args);
    }

private:
    Logger() : minLevel_(LogLevel::Info) {}
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    
    void log(LogLevel level, const char* format, va_list args) {
        if (level < minLevel_) return;
        
        // 获取时间戳
        time_t now = time(nullptr);
        struct tm* timeinfo = localtime(&now);
        char timestamp[32];
        strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", timeinfo);
        
        // 日志级别标签
        const char* levelStr = getLevelString(level);
        const char* colorCode = getColorCode(level);
        const char* resetCode = "\033[0m";
        
        // 格式化消息
        char message[1024];
        vsnprintf(message, sizeof(message), format, args);
        
#ifdef __EMSCRIPTEN__
        // Emscripten 环境下输出到控制台
        printf("[%s] %s: %s\n", timestamp, levelStr, message);
#else
        // 本地环境带颜色输出
        fprintf(stderr, "%s[%s] %s: %s%s\n", colorCode, timestamp, levelStr, message, resetCode);
#endif
        
        // Fatal 级别需要特殊处理
        if (level == LogLevel::Fatal) {
#ifdef __EMSCRIPTEN__
            emscripten_force_exit(1);
#else
            exit(1);
#endif
        }
    }
    
    const char* getLevelString(LogLevel level) const {
        switch (level) {
            case LogLevel::Debug:   return "DEBUG";
            case LogLevel::Info:    return "INFO ";
            case LogLevel::Warning: return "WARN ";
            case LogLevel::Error:   return "ERROR";
            case LogLevel::Fatal:   return "FATAL";
            default: return "UNKNOWN";
        }
    }
    
    const char* getColorCode(LogLevel level) const {
        switch (level) {
            case LogLevel::Debug:   return "\033[36m";  // Cyan
            case LogLevel::Info:    return "\033[32m";  // Green
            case LogLevel::Warning: return "\033[33m";  // Yellow
            case LogLevel::Error:   return "\033[31m";  // Red
            case LogLevel::Fatal:   return "\033[35m";  // Magenta
            default: return "";
        }
    }
    
    LogLevel minLevel_;
};

// 便捷宏定义
#define LOG_DEBUG(...)   Logger::getInstance().debug(__VA_ARGS__)
#define LOG_INFO(...)    Logger::getInstance().info(__VA_ARGS__)
#define LOG_WARNING(...) Logger::getInstance().warning(__VA_ARGS__)
#define LOG_ERROR(...)   Logger::getInstance().error(__VA_ARGS__)
#define LOG_FATAL(...)   Logger::getInstance().fatal(__VA_ARGS__)

#endif // LOGGER_H
