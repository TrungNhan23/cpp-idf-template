#include <cstring> 
#include <cstdio>
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "logger/logger.hpp"


namespace logger {

const char* ConsoleSink::levelToString(LogLevel level) const {
    switch(level) {
        case LogLevel::ERROR: return "ERROR";
        case LogLevel::WARN:  return "WARN";
        case LogLevel::INFO:  return "INFO";
        case LogLevel::DEBUG: return "DEBUG";
        case LogLevel::VERBOSE:return "VERBOSE";
        default: return "?";
    }
}

void ConsoleSink::write(const LoggerRecords& r) {
    uint64_t ms = r.ms;
    int sec = (int)(ms/1000);
    char ts[32];
    std::snprintf(ts, sizeof(ts), "%02d:%02d:%02d",
                  (sec/3600)%24, (sec/60)%60, sec%60);

    std::fprintf(stdout, " %s - %s - %s ", ts, levelToString(r.level), r.tag.c_str());
    std::fputs(r.message.c_str(), stdout);
    std::fputc('\n', stdout);
    std::fflush(stdout);
}

Logger& Logger::getInstance() {
    static Logger logger;
    return logger;
}
void Logger::init() {
    if (!mutex_) mutex_ = xSemaphoreCreateMutex();
    
    if (sinks_.empty()) {
        addSink(std::unique_ptr<ILogSink>(new ConsoleSink()));
    }
}
void Logger::addSink(std::unique_ptr<ILogSink> sink) {
    sinks_.emplace_back(std::move(sink));
}

void Logger::setLogLevel(LogLevel level) { 
    global_ = level; 
}

void Logger::setTagLevel(LogLevel level, const std::string& tag) {
     tag_level_[std::move(tag)] = level; 
}

bool Logger::pass(LogLevel level, std::string_view tag) {
    auto it = tag_level_.find(std::string(tag));
    LogLevel lim = (it == tag_level_.end()) ? global_ : it->second;
    return static_cast<int>(level) <= static_cast<int>(lim);
}

void Logger::vlog(LogLevel level, std::string_view tag, const char* fmt, va_list args) {
    if (!pass(level, tag)) return;

    char buf[512];
    vsnprintf(buf, sizeof(buf), fmt, args);

    LoggerRecords rec;
    rec.level = level;
    rec.tag   = std::string(tag);
    rec.message   = std::string(buf);
    rec.ms    = (uint64_t)(esp_timer_get_time() / 1000ULL);
    rec.core  = 0;

    if (mutex_) xSemaphoreTake(static_cast<SemaphoreHandle_t>(mutex_), portMAX_DELAY);
    for (auto& s : sinks_) s->write(rec);
    if (mutex_) xSemaphoreGive(static_cast<SemaphoreHandle_t>(mutex_));
}

void Logger::log(LogLevel lv, std::string_view tag, const char* fmt, ...) {
    va_list ap; va_start(ap, fmt);
    vlog(lv, tag, fmt, ap);
    va_end(ap);
}
}
