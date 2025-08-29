#pragma once

#include "common.hpp"
#include "console.hpp"

namespace core {

class NullStreamBuf : public std::streambuf {
protected:
    virtual int overflow(int) override {
        setp(nullptr, nullptr);
        return '\0';
    }
};

class NullStream : private NullStreamBuf, public std::ostream {
public:
    NullStream() : std::ostream(this) {}
    NullStreamBuf* rdbuf() const { return (NullStreamBuf*)this; }

    explicit operator bool() const noexcept { return false; }
};

extern inline NullStream null_stream{};

enum class LogLevel {
    TRACE,
    DEBUG,
    INFO,
    WARNING,
    ERROR,
    FATAL,
};

class Logger {
    static constexpr ConsoleColor COLOR_LEVEL_TRACE = GREY_FRONT_STR;
    static constexpr ConsoleColor COLOR_LEVEL_DEBUG = GREEN_FRONT_STR;
    static constexpr ConsoleColor COLOR_LEVEL_INFO = CYAN_FRONT_STR;
    static constexpr ConsoleColor COLOR_LEVEL_WARNING = YELLOW_FRONT_STR;
    static constexpr ConsoleColor COLOR_LEVEL_ERROR = RED_FRONT_STR;
    static constexpr ConsoleColor COLOR_LEVEL_FATAL = MAGENTA_FRONT_STR;

    std::ostream& file_stream_;
    std::ostream& console_stream_;

    std::string timestamp_() const {
        auto time_now = std::chrono::system_clock::now();
        auto time_sec = std::chrono::system_clock::to_time_t(time_now);
        auto time_msec = std::chrono::duration_cast<std::chrono::milliseconds>(time_now.time_since_epoch());
        auto time_local = std::localtime(&time_sec);

        std::array<char, 32> time_str{};
        std::strftime(time_str.data(), time_str.size(), "%Y/%m/%d %H:%M:%S", time_local);
        auto time_msec_val = time_msec.count() % 1000;

        return std::format("{}.{:03d}", time_str.data(), time_msec_val);
    }

    std::string level_str_(LogLevel level) {
        switch(level) {
            case LogLevel::TRACE:
                return "TRACE";
            case LogLevel::DEBUG:
                return "DEBUG";
            case LogLevel::INFO:
                return "INFO";
            case LogLevel::WARNING:
                return "WARNING";
            case LogLevel::ERROR:
                return "ERROR";
            case LogLevel::FATAL:
                return "FATAL";
            default:
                return "UNDEFINED";
        }
    }

    ConsoleColor level_color_(LogLevel level) {
        switch(level) {
            case LogLevel::TRACE:
                return COLOR_LEVEL_TRACE;
            case LogLevel::DEBUG:
                return COLOR_LEVEL_DEBUG;
            case LogLevel::INFO:
                return COLOR_LEVEL_INFO;
            case LogLevel::WARNING:
                return COLOR_LEVEL_WARNING;
            case LogLevel::ERROR:
                return COLOR_LEVEL_ERROR;
            case LogLevel::FATAL:
                return COLOR_LEVEL_FATAL;
            default:
                return COLOR_LEVEL_FATAL;
        }
    }

    void output_(LogLevel level, const std::string& message) {
        auto timestamp = timestamp_();
        auto level_str = level_str_(level);
        auto level_color = level_color_(level);

        if(file_stream_) {
            file_stream_ << std::format("<{}>[{}]: {}", timestamp, level_str, message) << std::endl;
        }

        if(console_stream_) {
            console_stream_ << std::format("{}<{}>[{}]: {}{}", level_color.head, timestamp, level_str, message, level_color.tail) << std::endl;
        }
    }

    Logger(std::ostream& file_stream = null_stream, std::ostream& console_stream = std::cerr) noexcept : file_stream_(file_stream), console_stream_(console_stream) {
        std::cerr << std::format("[host initialize]: logger is initialized") << std::endl;
    }

public:
    ~Logger() noexcept {
        std::cerr << std::format("[host finalize]: logger is finalized") << std::endl;
    }
    Logger(const Logger&) = delete;
    auto& operator=(const Logger&) = delete;
    Logger(Logger&&) = delete;
    auto& operator=(Logger&&) = delete;

    static auto& get(std::ostream& file_stream = null_stream, std::ostream& console_stream = std::cerr) noexcept {
        static auto logger = Logger(file_stream, console_stream);
        return logger;
    }

    void trace(const std::string& message) {
        output_(LogLevel::TRACE, message);
    }
    void debug(const std::string& message) {
        output_(LogLevel::DEBUG, message);
    }
    void info(const std::string& message) {
        output_(LogLevel::INFO, message);
    }
    void warning(const std::string& message) {
        output_(LogLevel::WARNING, message);
    }
    void error(const std::string& message) {
        output_(LogLevel::ERROR, message);
    }
    void fatal(const std::string& message) {
        output_(LogLevel::FATAL, message);
    }
};

#define LOG_LEVEL_TRACE 1
#define LOG_LEVEL_DEBUG 1
#define LOG_LEVEL_INFO 1
#define LOG_LEVEL_WARNING 1
#define LOG_LEVEL_ERROR 1
#define LOG_LEVEL_FATAL 1

#define LOGGER (core::Logger::get())

#if (LOG_LEVEL_TRACE)
#define LOG_TRACE(message) (LOGGER.trace(message))
#else
#define LOG_TRACE(message)
#endif

#if (LOG_LEVEL_DEBUG)
#define LOG_DEBUG(message) (LOGGER.debug(message))
#else
#define LOG_DEBUG(message)
#endif
#if (LOG_LEVEL_INFO)
#define LOG_INFO(message) (LOGGER.info(message))
#else
#define LOG_INFO(message)
#endif
#if (LOG_LEVEL_WARNING)
#define LOG_WARNING(message) (LOGGER.warning(message))
#else
#define LOG_WARNING(message)
#endif
#if (LOG_LEVEL_ERROR)
#define LOG_ERROR(message) (LOGGER.error(message))
#else
#define LOG_ERROR(message)
#endif
#if (LOG_LEVEL_FATAL)
#define LOG_FATAL(message) (LOGGER.fatal(message))
#else
#define LOG_FATAL(message)
#endif

}