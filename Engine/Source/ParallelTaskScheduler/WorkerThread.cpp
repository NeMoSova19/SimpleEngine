#include <ParallelTaskScheduler/TaskScheduler.hpp>
#include <ParallelTaskScheduler/WorkerThread.hpp>
#include <ParallelTaskScheduler/Task.hpp>
#include <chrono>

using namespace std::chrono_literals;

WorkerThread::WorkerThread()
    : thr(&WorkerThread::InfiniteWorker, this)
{
}

WorkerThread::~WorkerThread()
{
    isClosed.store(true);
    isStopped.store(true);
    isStopped.notify_all();
    if (thr.joinable())
        thr.join();
}

void WorkerThread::Stop()
{
    isStopped.store(true);
    isStopped.notify_all();
}

void WorkerThread::Unstop()
{
    isStopped.store(false);
    isStopped.notify_all();
}

bool WorkerThread::IsStopped() const
{
    return isStopped.load();
}

bool WorkerThread::IsClosed() const
{
    return isClosed.load();
}

bool WorkerThread::NeedExit() const
{
    return isStopped.load() || isClosed.load();
}



void WorkerThread::InfiniteWorker()
{
    while (!isClosed.load()) {
        if (isStopped.load() != false) isStopped.wait(false);
        if (isClosed.load()) return;

        if (!TaskScheduler::jobs.empty()) {
            TaskScheduler::mutex.lock();
            if (!TaskScheduler::jobs.empty()) {
                auto job = TaskScheduler::jobs.top();
                TaskScheduler::jobs.pop();
                TaskScheduler::mutex.unlock();

                if (!job) continue;

                if (isStopped.load() != false) isStopped.wait(false);
                if (isClosed.load()) return;

                if (job->func(*this)) {
                    if (job->response) job->response();
                    for (auto& u : job->activate_next) {
                        if (!TaskScheduler::waiting.contains(u->uid)) continue;

                        TaskScheduler::mutex2.lock();
                        if (!TaskScheduler::waiting.contains(u->uid))
                        {
                            TaskScheduler::mutex2.unlock();
                            continue;
                        }

                        auto& elem = TaskScheduler::waiting[u->uid];
                        elem.first--;
                        if (!elem.first)
                        {
                            TaskScheduler::mutex.lock();
                            TaskScheduler::jobs.emplace(elem.second);
                            TaskScheduler::mutex.unlock();

                            TaskScheduler::waiting.erase(u->uid);
                        }
                        TaskScheduler::mutex2.unlock();
                    }
                }
                else {
                    TaskScheduler::mutex2.lock();
                    for (auto& u : job->activate_next) {
                        if (!TaskScheduler::waiting.contains(u->uid)) continue;
                        TaskScheduler::DeleteWaitingBranch(u->uid);
                    }
                    TaskScheduler::mutex2.unlock();
                }
            }
            else
            {
                TaskScheduler::mutex.unlock();
                std::this_thread::sleep_for(300ms);
            }
        }
        else {
            std::this_thread::sleep_for(300ms);
        }
    }
}