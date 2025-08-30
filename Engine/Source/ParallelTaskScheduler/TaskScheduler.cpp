#include <ParallelTaskScheduler/Task.hpp>
#include <ParallelTaskScheduler/TaskScheduler.hpp>

void TaskScheduler::AddTask(std::shared_ptr<Task> job)
{
    mutex.lock();
    jobs.emplace(job);
    mutex.unlock();
}

void TaskScheduler::AddTask(std::function<bool(WorkerThread&)> func)
{
    mutex.lock();
    jobs.emplace(Task::Make(func));
    mutex.unlock();
}

void TaskScheduler::AddTask(size_t priority, std::function<bool(WorkerThread&)> func)
{
    mutex.lock();
    jobs.emplace(Task::Make(priority, func));
    mutex.unlock();
}

void TaskScheduler::AddTask(std::function<bool(WorkerThread&)> func, std::function<void()> response)
{
    mutex.lock();
    jobs.emplace(Task::Make(0, func, response));
    mutex.unlock();
}

void TaskScheduler::AddTask(size_t priority, std::function<bool(WorkerThread&)> func, std::function<void()> response)
{
    mutex.lock();
    jobs.emplace(Task::Make(priority, func, response));
    mutex.unlock();
}

void TaskScheduler::Abort()
{
    workers.clear();
}

void TaskScheduler::DeleteWaitingBranch(size_t task_id)
{
    if (!waiting.contains(task_id)) return;

    auto& [count, task] = waiting[task_id];

    if (count == size_t(-1)) return;
    count = size_t(-1);

    for (auto& u : task->activate_next) {
        DeleteWaitingBranch(u->uid);
    }

    waiting.erase(task_id);
}

TaskScheduler::_::_()
{
    size_t threads = std::thread::hardware_concurrency();
    workers.reserve(threads);
    for (size_t i = 0; i < threads; i++)
    {
        workers.emplace_back(std::make_unique<WorkerThread>());
    }
}