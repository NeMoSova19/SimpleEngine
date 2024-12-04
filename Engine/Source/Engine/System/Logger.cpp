#include <Engine/System/Logger.hpp>
#include <Engine/System/StackTrace.hpp>
#include <SFML/System/Err.hpp>
#include <sstream>
#include <iomanip>


Text LogLevel2String(Logger::LogLevel logLevel) {
    switch (logLevel)
    {
    case Logger::Debug:
        return "Debug";
    case Logger::Info:
        return " Info";
    case Logger::Warning:
        return " Warn";
    case Logger::Error:
        return "Error";
    }
    return "";
}

RGBA LogLevel2Color(Logger::LogLevel logLevel) {
    switch (logLevel)
    {
    case Logger::Debug:
        return RGBA::Azure;
    case Logger::Info:
        return RGBA::Amber;
    case Logger::Warning:
        return RGBA::Magenta;
    case Logger::Error:
        return RGBA::Red;
    }
    return RGBA::White;
}

Text GetDateTime(Logger::LogLevel logLevel) {
    std::time_t t = std::time(nullptr);
    std::tm* now = std::localtime(&t);
    auto now_c = std::chrono::system_clock::now();

    std::ostringstream wss;
    wss << "[" << std::put_time(now, "%d.%m.%Y %H:%M:%S.") << (std::chrono::duration_cast<std::chrono::milliseconds>(now_c.time_since_epoch()).count() % 1000)/100 << ' ' << LogLevel2String(logLevel) << "]: ";

    return wss.str();
}

Text GetTimedFileName() {
    std::time_t t = std::time(nullptr);
    std::tm* now = std::localtime(&t);

    std::ostringstream wss;
    wss << "Log " << std::put_time(now, "%d.%m.%Y %H.%M.%S") << " .txt";

return wss.str();
}

void Logger::Log(LogLevel logError, Text msg, uint8_t withStackTrace) {
    if (logError < minLogLevel) return;

    LogData ld;
    ld.text = GetDateTime(logError) + msg;
    ld.color = LogLevel2Color(logError);

    switch (withStackTrace)
    {
    case 1:
    {
        std::string stackTrace = "\tStack trace:\n" + GetStackTraceString(2);
        ld.text += '\n' + stackTrace;
    }
        break;
    case 2:
    {
        std::string stackTrace = "In Function: " + GetStackTraceLastPlaceString(2);
        ld.text += '\n' + stackTrace;
    }
        break;
    }

    threadSync.lock();

    history.push_back(ld);
    file << ld.text << std::endl << std::endl;

    threadSync.unlock();
}

void Logger::SetLogLevel(LogLevel logLevel) {
    minLogLevel = logLevel;
}



struct LoggerStreambuf : public std::streambuf {
    LoggerStreambuf(Logger::LogLevel ll) : ll(ll) {}

    // Переопределяем функцию для обработки одного символа
    virtual int_type overflow(int_type c = EOF) override {
        if (c != EOF) {
            // Добавляем символ к буферу строки
            buffer_ += static_cast<char>(c);
            // Когда встречаем конец строки, отправляем её в логгер
            if (c == '\n') {
                Logger::Log(ll, "! " + buffer_);
                buffer_.clear();
            }
        }
        return c;
    }

    Logger::LogLevel ll;
    std::string buffer_;
};



struct LoggerWstreambuf : public std::wstreambuf {
    LoggerWstreambuf(Logger::LogLevel ll) : ll(ll) {}
    // Переопределяем функцию для обработки одного символа
    virtual int_type overflow(int_type c = WEOF) override {
        if (c != WEOF) {
            // Добавляем символ к буферу строки
            buffer_ += static_cast<wchar_t>(c);
            // Когда встречаем конец строки, отправляем её в логгер
            if (c == L'\n') {
                Logger::Log(ll, Text(L"! " + buffer_));
                buffer_.clear();
            }
        }
        return c;
    }

    Logger::LogLevel ll;
    std::wstring buffer_;
};


LoggerStreambuf logBufI{ Logger::Info };
LoggerStreambuf logBufE{ Logger::Error };

LoggerWstreambuf wlogBufI{ Logger::Info };
LoggerWstreambuf wlogBufE{ Logger::Error };

#include <Engine/FileManager/ResourceManager.hpp>

void Logger::Init()
{
    std::cout.rdbuf(&logBufI);
    std::cerr.rdbuf(&logBufE);
    std::clog.rdbuf(&logBufI);
    sf::err().rdbuf(&logBufE);

    std::wcout.rdbuf(&wlogBufI);
    std::wcerr.rdbuf(&wlogBufE);
    std::wclog.rdbuf(&wlogBufI);

    auto raw = "Logs/" + (std::string)GetTimedFileName();
    auto path = ResourceManager::CreateFile(raw);
    
    if(path.empty()){
        std::cerr << "Can't create log file by name: " << raw << std::endl;
    }
    else {
        file.open(path);
    }
}