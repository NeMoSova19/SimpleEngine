#define _CRT_SECURE_NO_WARNINGS true
#include <Engine/System/Logger.hpp>
#include <windows.h>
#include <dbghelp.h>
#include <filesystem>
#include <SFML/System/Err.hpp>
//#include <Engine/Components/Console.hpp>

#pragma comment(lib, "dbghelp.lib")



inline std::string basename(const std::string& file)
{
    size_t i = file.find_last_of("\\/");
    if (i == std::string::npos)
    {
        return file;
    }
    else
    {
        return file.substr(i + 1);
    }
}

struct StackFrame : StackFrameSimple
{
    DWORD64 address;
    std::string module;
};

inline std::vector<StackFrameSimple> GetStackTrace()
{
#if _WIN64
    DWORD machine = IMAGE_FILE_MACHINE_AMD64;
#else
    DWORD machine = IMAGE_FILE_MACHINE_I386;
#endif
    HANDLE process = GetCurrentProcess();
    HANDLE thread = GetCurrentThread();

    if (SymInitialize(process, NULL, TRUE) == FALSE)
    {
        return {};
    }

    SymSetOptions(SYMOPT_LOAD_LINES);

    CONTEXT    context = {};
    context.ContextFlags = CONTEXT_FULL;
    RtlCaptureContext(&context);

#if _WIN64
    STACKFRAME frame = {};
    frame.AddrPC.Offset = context.Rip;
    frame.AddrPC.Mode = AddrModeFlat;
    frame.AddrFrame.Offset = context.Rbp;
    frame.AddrFrame.Mode = AddrModeFlat;
    frame.AddrStack.Offset = context.Rsp;
    frame.AddrStack.Mode = AddrModeFlat;
#else
    STACKFRAME frame = {};
    frame.AddrPC.Offset = context.Eip;
    frame.AddrPC.Mode = AddrModeFlat;
    frame.AddrFrame.Offset = context.Ebp;
    frame.AddrFrame.Mode = AddrModeFlat;
    frame.AddrStack.Offset = context.Esp;
    frame.AddrStack.Mode = AddrModeFlat;
#endif

    std::vector<StackFrameSimple> frames;
    int i{ 0 };

    while (StackWalk(machine, process, thread, &frame, &context, NULL, SymFunctionTableAccess, SymGetModuleBase, NULL))
    {
        if (i < 3) {
            i++;
            continue;
        }

        frames.emplace_back();

#if _WIN64
        DWORD64 offset = 0;
#else
        DWORD offset = 0;
#endif
        char symbolBuffer[sizeof(IMAGEHLP_SYMBOL) + 255];
        PIMAGEHLP_SYMBOL symbol = (PIMAGEHLP_SYMBOL)symbolBuffer;
        symbol->SizeOfStruct = sizeof(IMAGEHLP_SYMBOL) + 255;
        symbol->MaxNameLength = 254;

        if (SymGetSymFromAddr(process, frame.AddrPC.Offset, &offset, symbol))
        {
            frames.back().name = symbol->Name;
        }
        else
        {
            frames.back().name = "Unknown Function";
        }

        if (frames.back().name == "invoke_main") {
            frames.pop_back();
            break;
        }

        IMAGEHLP_LINE line;
        line.SizeOfStruct = sizeof(IMAGEHLP_LINE);

        DWORD offset_ln = 0;
        if (SymGetLineFromAddr(process, frame.AddrPC.Offset, &offset_ln, &line))
        {
            frames.back().file = line.FileName;
            frames.back().line = line.LineNumber;
        }
        else
        {
            frames.back().line = 0;
        }
    }

    SymCleanup(process);

    return frames;
}

std::string LogLevel2String(Logger::LogLevel logLevel) {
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

std::string GetDateTime(Logger::LogLevel logLevel) {
    std::time_t t = std::time(nullptr);
    std::tm* now = std::localtime(&t);
    auto now_c = std::chrono::system_clock::now();

    std::ostringstream wss;
    wss << "[" << std::put_time(now, "%d.%m.%Y %H:%M:%S.") << (std::chrono::duration_cast<std::chrono::milliseconds>(now_c.time_since_epoch()).count() % 1000)/100 << ' ' << LogLevel2String(logLevel) << "]: ";

    return wss.str();
}

std::string GetTimedFileName() {
    std::time_t t = std::time(nullptr);
    std::tm* now = std::localtime(&t);

    std::ostringstream wss;
    wss << "Log " << std::put_time(now, "%d.%m.%Y %H.%M.%S") << " .txt";

return wss.str();
}

void Logger::Log(LogLevel logError, std::string_view msg) {
    if (logError < minLogLevel) return;

    LogData ld;
    ld.text = GetDateTime(logError) + std::string(msg);
    ld.color = LogLevel2Color(logError);

#ifdef _DEBUG
    if (logError >= LogLevel::Warning) {
        ld.stackTrace = GetStackTrace();
    }
#endif

    threadSync.lock();
    history.push_back(ld);

    file << ld.text << std::endl;

#ifdef _DEBUG
    if (logError >= LogLevel::Warning) {
    file << "\tStack trace:" << std::endl;
        for (auto& u : ld.stackTrace) {
            file << "\t\t" << u.file << ' ' << u.line << ' ' << u.name << std::endl;
        }
    }
#endif
    threadSync.unlock();
}

void Logger::Log(LogLevel logError, std::wstring_view msg)
{
    if (logError < minLogLevel) return;

    std::wstring _msg = msg.data();
    LogData ld;
    ld.text = GetDateTime(logError) + std::string(_msg.begin(), _msg.end());
    ld.color = LogLevel2Color(logError);

#ifdef _DEBUG
    if (logError >= LogLevel::Warning) {
        ld.stackTrace = GetStackTrace();
    }
#endif

    threadSync.lock();
    history.push_back(ld);

    file << ld.text << std::endl;

#ifdef _DEBUG
    if (logError >= LogLevel::Warning) {
        file << "\tStack trace:" << std::endl;
        for (auto& u : ld.stackTrace) {
            file << "\t\t" << u.file << ' ' << u.line << ' ' << u.name << std::endl;
        }
    }
#endif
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
                Logger::Log(ll, L"! " + buffer_);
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

    auto raw = "Logs/" + GetTimedFileName();
    auto path = ResourceManager::CreateFile(raw);
    
    if(path.empty()){
        std::cerr << "Can't create log file by name: " << raw << std::endl;
    }
    else {
        file.open(path);
    }
}