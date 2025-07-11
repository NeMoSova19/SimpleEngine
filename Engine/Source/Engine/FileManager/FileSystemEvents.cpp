#include <Engine/FileManager/FileSystemEvents.hpp>
#include <libuv/uv.h>
#include <iostream>
#include <format>
#include <thread>

bool isActive = true;
Delegate<void(FileSystemEventType, fs::path)>* event;

void fs_event_cb(uv_fs_event_t* handle, const char* filename, int events, int status) {
    if (status < 0) return;
    if (!isActive) return;

    fs::path full_path = handle->path; 
    if(filename) full_path /= filename;

    event->operator()((FileSystemEventType)events, full_path);

}

uv_loop_t* loop{ nullptr };
uv_fs_event_t fs_event_req;
std::thread* thread_ptr{ nullptr };

void fs_loop_thread() {
    
    uv_run(loop, UV_RUN_DEFAULT);

    uv_loop_close(loop);
}

int StartFileSystemLoop(std::filesystem::path const& path, Delegate<void(FileSystemEventType, fs::path)>* delegate)
{
    event = delegate;
 
    loop = uv_default_loop();

    //const char* path_to_watch = "./";
    uv_fs_event_init(loop, &fs_event_req);
    int r = uv_fs_event_start(&fs_event_req, fs_event_cb, path.string().c_str(), UV_FS_EVENT_RECURSIVE);
    if (r != 0) {
        std::cerr << std::format("FileSystemEvents не удалось запустить. Ошибка:\n{}", uv_strerror(r));
        return 1;
    }

    std::cout << std::format("FileSystemEvents запущен");

    thread_ptr = new std::thread(fs_loop_thread);

    return 0;
}

int StopFileSystemLoop()
{
    if (!thread_ptr) {
        std::cerr << std::format("FileSystemEvents не удалось остановить");
        return 1;
    }

    isActive = false;
    uv_stop(loop);

    thread_ptr->detach();
    delete thread_ptr;

    std::cout << std::format("FileSystemEvents завершен");

    return 0;
}
