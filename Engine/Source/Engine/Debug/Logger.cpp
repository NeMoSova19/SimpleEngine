#include <Engine/Debug/Logger.hpp>
#include <Statistics/Proc_Info.hpp>
#include <Engine/Debug/StackTrace.hpp>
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
    ld.time = GetDateTime(logError);
    ld.text = msg;
    ld.color = LogLevel2Color(logError);

    switch (withStackTrace)
    {
    case 1:
    {
        ld.stackTrace = "\tStack trace:\n" + GetStackTraceString(2);
    }
        break;
    case 2:
    {
        ld.stackTrace = "\tIn Function: " + GetStackTraceLastPlaceString(2);
    }
        break;
    }


    threadSync.lock();
    __Init();
    auto& history = __GetHistory();

    if (!history.empty()) {
        auto& last = history.back();
        if (last.first.color == ld.color && last.first.text == ld.text) {
            last.second++;
            last.first.time = ld.time;
        }
        else {
            if (last.second.count > 1)
                file << std::format(" ({})\n\n", last.second.count);
            else
                file << "\n\n";
            history.emplace_back(ld, 1);
            file << ld.time << ld.text;
            std::flush(file);
        }
    }
    else {
        history.emplace_back(ld, 1);
        file << ld.time << ld.text;
        std::flush(file);
    }

    threadSync.unlock();
}

void Logger::SetLogLevel(LogLevel logLevel) {
    minLogLevel = logLevel;
}

void Logger::ClearHistory()
{
    __Init();

    auto& history = __GetHistory();
    if (!history.empty()) {
        auto& last = history.back();
        if (last.second.count > 1)
            file << std::format(" ({})\n\n", last.second.count);
        else
            file << "\n\n";
        std::flush(file);
    }
    history.clear();
}

const std::list<std::pair<Logger::LogData, Zero>>& Logger::GetHistory()
{
    return __GetHistory();
}



struct LoggerStreambuf : public std::streambuf {
    LoggerStreambuf(Logger::LogLevel ll) : ll(ll) {}

    // Переопределяем функцию для обработки одного символа
    virtual int_type overflow(int_type c = EOF) override {
        if (c != EOF) {
            // Добавляем символ к буферу строки
            // Когда встречаем конец строки, отправляем её в логгер
            if (c == '\n') {
                Logger::Log(ll, "! " + buffer_);
                buffer_.clear();
                return c;
            }
            buffer_ += static_cast<char>(c);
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
            // Когда встречаем конец строки, отправляем её в логгер
            if (c == L'\n') {
                Logger::Log(ll, Text(L"! " + buffer_));
                buffer_.clear();
                return c;
            }
            buffer_ += static_cast<wchar_t>(c);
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

#include <Engine/FileManager/FileManager.hpp>

//void Logger::Init()
//{
//    std::cout.rdbuf(&logBufI);
//    std::cerr.rdbuf(&logBufE);
//    std::clog.rdbuf(&logBufI);
//
//    std::wcout.rdbuf(&wlogBufI);
//    std::wcerr.rdbuf(&wlogBufE);
//    std::wclog.rdbuf(&wlogBufI);
//
//    auto raw = "Logs/" + (std::string)GetTimedFileName();
//    auto path = ResourceManager::CreateFileM(raw);
//    
//    if(path.empty()){
//        std::cerr << "Can't create log file by name: " << raw << std::endl;
//    }
//    else {
//        file.open(path);
//    }
//}

std::list<std::pair<Logger::LogData, Zero>>& Logger::__GetHistory()
{
    static std::list<std::pair<Logger::LogData, Zero>> h;
    return h;
}


int Logger::___Init() {
    const auto& args = Proc_Info::WArgs();

    std::cout.rdbuf(&logBufI);
    std::cerr.rdbuf(&logBufE);
    std::clog.rdbuf(&logBufI);

    std::wcout.rdbuf(&wlogBufI);
    std::wcerr.rdbuf(&wlogBufE);
    std::wclog.rdbuf(&wlogBufI);

    fs::path path{ args.size() == 2 ? args[1] : L"./1" };
    path = path.parent_path();
    path = path / "Logs" / (std::string)GetTimedFileName();
    //auto raw = "Logs/" + (std::string)GetTimedFileName();
    path = ResourceManager::CreateFileM(path);

    if (path.empty()) {
        return -1;
    }

    file.open(path);
    return 0;
    
}

int Logger::__Init()
{
    static int v = ___Init();
    return v;
}





Logger::_::_()
{
    std::cout.rdbuf(&logBufI);
    std::cerr.rdbuf(&logBufE);
    std::clog.rdbuf(&logBufI);

    std::wcout.rdbuf(&wlogBufI);
    std::wcerr.rdbuf(&wlogBufE);
    std::wclog.rdbuf(&wlogBufI);
}

Logger::_::~_()
{
    file.close();
}