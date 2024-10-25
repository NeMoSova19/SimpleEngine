#pragma once
#include <string>
#include <iostream>
#include <mutex>

struct StackFrameSimple {
    std::string file{ "none" };
    std::string name{ "none" };
    unsigned int line{ 0 };
};

StackFrameSimple GetCallingFunction();


struct Logger final {

    enum LogLevel {
        Debug,    // Для отладочной информации.
        Info,     // Для общих информационных сообщений.
        Warning,  // Для предупреждений.
        Error,    // Для ошибок, требующих внимания.
        None      // Для отключения вывода ошибок
    };


    static void Log     (LogLevel logError, std::string_view msg);
    static void LogDbg  (std::string_view msg) {
        Log(LogLevel::Debug, msg);
    }
    static void LogInfo (std::string_view msg) {
        Log(LogLevel::Info, msg);
    }
    template<typename ...T>
    static void LogInfoF(std::string_view formatString, T ...args) {
        //Log(LogLevel::Info, std::vformat(formatString.data(), std::make_format_args(args...)));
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
    static void SetOutput   (std::ostream& _out);

    Logger() = delete;
    Logger(Logger&&) = delete;
    ~Logger() = delete;

    static inline std::ostream* out = std::_Ptr_cout;
    static inline bool isConsole{ true };
    static inline LogLevel minLogLevel{ LogLevel::Debug };
    static inline std::mutex threadSync;
};