#pragma once

#include <cstdarg>
#include <cstdint>
#include <string> 
#include <memory> 
#include <string_view>
#include <vector>
#include <map>
#include <mutex>


namespace logger {

enum class LogLevel : uint8_t {
    ERROR=0, 
    WARN, 
    INFO, 
    DEBUG, 
    VERBOSE
}; 

struct LoggerRecords {
    LogLevel    level;
    std::string message;
    std::string tag; 
    uint64_t    ms;
    id_t        core;
};

class ILogSink {
public: 
    virtual void write(const LoggerRecords& records) = 0; 
    virtual ~ILogSink() = default;
}; 

class ConsoleSink : public ILogSink {
public:
    explicit ConsoleSink() = default;
    void write(const LoggerRecords& records) override; 

private:
    const char* levelToString(LogLevel level) const;
};

class Logger {
public: 
    static Logger& getInstance(); 
    void init();
    void addSink(std::unique_ptr<ILogSink> sink); 
    void setLogLevel(LogLevel level);
    void setTagLevel(LogLevel level, const std::string& tag);

    void vlog(LogLevel level, std::string_view tag, const char* fmt, va_list args);
    void log(LogLevel level, std::string_view tag, const char* fmt, ...);
private:
    Logger() = default;
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    ~Logger() = default;

    bool pass(LogLevel level, std::string_view tag);

private: 
    LogLevel                               global_{LogLevel::INFO}; 
    std::map<std::string, LogLevel>        tag_level_;
    void*                                  mutex_{nullptr}; 
    std::vector<std::unique_ptr<ILogSink>> sinks_;
};
}

#define ERROR(TAG, FMT, ...) ::logger::Logger::getInstance().log(::logger::LogLevel::ERROR,   TAG, FMT, ##__VA_ARGS__)
#define WARNING(TAG, FMT, ...) ::logger::Logger::getInstance().log(::logger::LogLevel::WARN,    TAG, FMT, ##__VA_ARGS__)
#define INFO(TAG, FMT, ...) ::logger::Logger::getInstance().log(::logger::LogLevel::INFO,    TAG, FMT, ##__VA_ARGS__)
#define DEBUG(TAG, FMT, ...) ::logger::Logger::getInstance().log(::logger::LogLevel::DEBUG,   TAG, FMT, ##__VA_ARGS__)
#define VERBOSE(TAG, FMT, ...) ::logger::Logger::getInstance().log(::logger::LogLevel::VERBOSE, TAG, FMT, ##__VA_ARGS__)
