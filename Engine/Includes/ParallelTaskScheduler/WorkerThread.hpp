#pragma once
#include <thread>

#ifndef PTS_DLL

#ifdef PTS_EXPORTS
#define PTS_DLL __declspec(dllexport)

#else								 
#define PTS_DLL __declspec(dllimport)
#endif

#endif

struct alignas(8) WorkerThread {
    PTS_DLL WorkerThread();
    PTS_DLL WorkerThread(WorkerThread const&) = delete;
    PTS_DLL ~WorkerThread();

    PTS_DLL void Stop();
    PTS_DLL void Unstop();

    PTS_DLL bool IsStopped() const;
    PTS_DLL bool IsClosed() const;
    PTS_DLL bool NeedExit() const;

private:
    void InfiniteWorker();

    std::jthread thr;
    std::atomic_bool isStopped{ false };
    std::atomic_bool isClosed{ false };
};