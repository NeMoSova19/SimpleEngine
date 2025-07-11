#pragma once
#include <Engine/Events/Delegate.hpp>
#include <filesystem>

namespace fs = std::filesystem;

enum class FileSystemEventType {
    FILE_ADDED = 1,
    FILE_REMOVED = 1,
    FILE_MODIFIED = 2,
    FILE_RENAMED = 1,
    
    UV_RENAME = 1,
    UV_CHANGE = 2
};

#ifndef libuv_DLL

#ifdef LIBUV_EXPORTS
#define libuv_DLL __declspec(dllexport)

#else								 
#define libuv_DLL __declspec(dllimport)
#endif

#endif

libuv_DLL int StartFileSystemLoop(std::filesystem::path const& path, Delegate<void(FileSystemEventType, fs::path)>* delegate);
libuv_DLL int StopFileSystemLoop();