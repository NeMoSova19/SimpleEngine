#pragma once
#include <ParallelTaskScheduler/WorkerThread.hpp>
#include <ParallelTaskScheduler/Task.hpp>
#include <functional>
#include <memory>
#include <queue>
#include <mutex>

#ifndef PTS_DLL

#ifdef PTS_EXPORTS
#define PTS_DLL __declspec(dllexport)

#else								 
#define PTS_DLL __declspec(dllimport)
#endif

#endif

struct TaskScheduler {
    friend WorkerThread;
    friend Task;

    PTS_DLL static void AddTask(std::shared_ptr<Task> job); //
    PTS_DLL static void AddTask(std::function<bool(WorkerThread&)> func);
    PTS_DLL static void AddTask(size_t priority, std::function<bool(WorkerThread&)> func);
    PTS_DLL static void AddTask(std::function<bool(WorkerThread&)> func, std::function<void()> response);
    PTS_DLL static void AddTask(size_t priority, std::function<bool(WorkerThread&)> func, std::function<void()> response);
    PTS_DLL static void Abort();

private: 
    static void DeleteWaitingBranch(size_t task_id);

    static inline std::unordered_map<size_t, std::pair<size_t, std::shared_ptr<Task>>> waiting;
    static inline std::priority_queue<std::shared_ptr<Task>, std::vector<std::shared_ptr<Task>>, TaskPtrCompare> jobs;
    static inline std::vector<std::unique_ptr<WorkerThread>> workers;
    static inline std::mutex mutex;
    static inline std::mutex mutex2;

    static inline struct _
    {
        PTS_DLL _();
    } __init_class__;
};