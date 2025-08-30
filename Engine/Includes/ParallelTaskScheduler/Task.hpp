#pragma once
#include <memory>
#include <vector>
#include <functional>

#ifndef PTS_DLL

#ifdef PTS_EXPORTS
#define PTS_DLL __declspec(dllexport)

#else								 
#define PTS_DLL __declspec(dllimport)
#endif

#endif

struct WorkerThread;
struct TaskScheduler;

struct alignas(16) Task
{
    friend WorkerThread;
    friend TaskScheduler;

    PTS_DLL static std::shared_ptr<Task> Make(std::function<bool(WorkerThread&)> f);
    PTS_DLL static std::shared_ptr<Task> Make(size_t prior, std::function<bool(WorkerThread&)> f);
    PTS_DLL static std::shared_ptr<Task> Make(std::function<bool(WorkerThread&)> f, std::function<void()> resp);
    PTS_DLL static std::shared_ptr<Task> Make(size_t prior, std::function<bool(WorkerThread&)> f, std::function<void()> resp);
    
    PTS_DLL static void Connect(std::shared_ptr<Task> left, std::shared_ptr<Task> right);
    PTS_DLL static void Connect(std::shared_ptr<Task> left, std::vector<std::shared_ptr<Task>> right);
    PTS_DLL static void Connect(std::vector<std::shared_ptr<Task>> left, std::shared_ptr<Task> right);
    PTS_DLL static void Connect(std::vector<std::shared_ptr<Task>> left, std::vector<std::shared_ptr<Task>> right);

    PTS_DLL bool operator < (Task const& right) const;

private:
    Task(size_t prior, std::function<bool(WorkerThread&)> f);
    Task(size_t prior, std::function<bool(WorkerThread&)> f, std::function<void()> resp);

    std::function<bool(WorkerThread&)> func;
    std::function<void()> response;
    size_t priority{ 0 };
    size_t uid{ _uid++ };

    std::vector<std::shared_ptr<Task>> activate_next;

    static inline size_t _uid{ 0 };
};

struct TaskPtrCompare {
    bool operator()(const std::shared_ptr<Task>& a, const std::shared_ptr<Task>& b) const {
        return *a < *b;
    }
};