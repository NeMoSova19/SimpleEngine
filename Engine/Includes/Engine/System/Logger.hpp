#pragma once
#include <Engine/System/StandartTypes.hpp>
#include <iostream>
#include <fstream>
#include <string>
#include <mutex>
#include <list>

struct StackFrameSimple {
    std::string file{ "none" };
    std::string name{ "none" };
    unsigned int line{ 0 };
};

//StackFrameSimple GetCallingFunction();


struct Logger final {

    enum LogLevel {
        Debug,    // Для отладочной информации.
        Info,     // Для общих информационных сообщений.
        Warning,  // Для предупреждений.
        Error,    // Для ошибок, требующих внимания.
        None      // Для отключения вывода ошибок
    };

    struct LogData {
        std::vector<StackFrameSimple> stackTrace;
        std::string text;
        RGBA color;
    };

    static void Log     (LogLevel logError, std::string_view msg);
    template<typename ...T>
    static void LogDbgF(std::string_view formatString, T ...args) {
        Log(LogLevel::Debug, std::vformat(formatString.data(), std::make_format_args(args...)));
    }
    static void LogDbg  (std::string_view msg) {
        Log(LogLevel::Debug, msg);
    }
    static void LogInfo (std::string_view msg) {
        Log(LogLevel::Info, msg);
    }
    template<typename ...T>
    static void LogInfoF(std::string_view formatString, T ...args) {
        Log(LogLevel::Info, std::vformat(formatString.data(), std::make_format_args(args...)));
    }
    template<typename ...T>
    static void LogErrF(std::string_view formatString, T ...args) {
        Log(LogLevel::Error, std::vformat(formatString.data(), std::make_format_args(args...)));
    }
    template<typename ...T>
    static void LogWarnF(std::string_view formatString, T ...args) {
        Log(LogLevel::Warning, std::vformat(formatString.data(), std::make_format_args(args...)));
    }
    static void LogWarn (std::string_view msg) {
        Log(LogLevel::Warning, msg);
    }

    static void LogErr  (std::string_view msg) {
        Log(LogLevel::Error, msg);
    }



    static void Log     (LogLevel logError, std::wstring_view msg);
    static void LogDbg(std::wstring_view msg) {
        Log(LogLevel::Debug, msg);
    }

    static void LogInfo(std::wstring_view msg) {
        Log(LogLevel::Info, msg);
    }
    static void LogWarn(std::wstring_view msg) {
        Log(LogLevel::Warning, msg);
    }
    static void LogErr(std::wstring_view msg) {
        Log(LogLevel::Error, msg);
    }

    static void SetLogLevel (LogLevel logLevel);

    Logger() = delete;
    Logger(Logger&&) = delete;
    ~Logger() = delete;

    static void Init();

    static inline std::list<LogData> history;

private:
    static inline LogLevel minLogLevel{ LogLevel::Debug };
    static inline std::mutex threadSync;
    static inline std::ofstream file;
};