#pragma once
#include <Engine/Core/Color.hpp>
#include <iostream>
#include <fstream>
#include <string>
#include <mutex>
#include <list>
#include <Engine/Localization/Text.hpp>


struct ENGINE_API Zero {
    Zero() = default;
    Zero(int start) : count(start) {}

    int count{ 0 };

    Zero& operator ++(int) {
        count++;
        return *this;
    }
};


struct ENGINE_API Logger final {

    enum LogLevel {
        Debug,    // Для отладочной информации.
        Info,     // Для общих информационных сообщений.
        Warning,  // Для предупреждений.
        Error,    // Для ошибок, требующих внимания.
        None      // Для отключения вывода ошибок
    };

    struct LogData {
        Text time;
        Text stackTrace;
        Text text;
        RGBA color;
    };

    // String
    static void Log     (LogLevel logError, Text msg, uint8_t withStackTrace = 0);

    // Debug
    template<typename ...T>
    static void LogDbg(Text formatString, T ...args) {
        Log(LogLevel::Debug, std::vformat((std::string)formatString, std::make_format_args(args...)));
    }
    template<typename ...T>
    static void LogDbgST(Text formatString, T ...args) {
        Log(LogLevel::Debug, std::vformat((std::string)formatString, std::make_format_args(args...)), 1);
    }

    // Info
    template<typename ...T>
    static void LogInfo(Text formatString, T ...args) {
        Log(LogLevel::Info, std::vformat((std::string)formatString, std::make_format_args(args...)));
    }
    template<typename ...T>
    static void LogInfoST(Text formatString, T ...args) {
        Log(LogLevel::Info, std::vformat((std::string)formatString, std::make_format_args(args...)), 1);
    }

    // Warning
    template<typename ...T>
    static void LogWarn(Text formatString, T ...args) {
        Log(LogLevel::Warning, std::vformat((std::string)formatString, std::make_format_args(args...)));
    }
    template<typename ...T>
    static void LogWarnST(Text formatString, T ...args) {
        Log(LogLevel::Warning, std::vformat((std::string)formatString, std::make_format_args(args...)), 1);
    }

    // Error
    template<typename ...T>
    static void LogErr(Text formatString, T ...args) {
        Log(LogLevel::Error, std::vformat((std::string)formatString, std::make_format_args(args...)));
    }
    template<typename ...T>
    static void LogErrST(Text formatString, T ...args) {
        Log(LogLevel::Error, std::vformat((std::string)formatString, std::make_format_args(args...)), 1);
    }
    template<typename ...T>
    static void LogErrLST(Text formatString, T ...args) {
        Log(LogLevel::Error, std::vformat((std::string)formatString, std::make_format_args(args...)), 2);
    }

    static void SetLogLevel (LogLevel logLevel);
    static void ClearHistory();
    static const std::list<std::pair<LogData, Zero>>& GetHistory();

    Logger() = delete;
    Logger(Logger&&) = delete;
    ~Logger() = delete;



    //static void Init();
private:
    static std::list<std::pair<LogData, Zero>>& __GetHistory();
    static int __Init();
    static int ___Init();

    //static inline std::list<std::pair<LogData, Zero>>& history{ __GetHistory() };
    static inline LogLevel minLogLevel{ LogLevel::Debug };
    static inline std::mutex threadSync;
    static inline std::basic_ofstream<char8_t> file;

    static inline struct _
    {
        _();
        ~_();
    } __init_class__;
};