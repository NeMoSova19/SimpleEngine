#include <ParallelTaskScheduler/Task.hpp>
#include <ParallelTaskScheduler/TaskScheduler.hpp>

Task::Task(size_t prior, std::function<bool(WorkerThread&)> f)
    : priority(prior), func(f)
{
}

Task::Task(size_t prior, std::function<bool(WorkerThread&)> f, std::function<void()> resp)
    : priority(prior), func(f), response(resp)
{
}

std::shared_ptr<Task> Task::Make(std::function<bool(WorkerThread&)> f)
{
    return std::shared_ptr<Task>(new Task(0, f));
}

std::shared_ptr<Task> Task::Make(size_t prior, std::function<bool(WorkerThread&)> f)
{
    return std::shared_ptr<Task>(new Task(prior, f));
}

std::shared_ptr<Task> Task::Make(std::function<bool(WorkerThread&)> f, std::function<void()> resp)
{
    return std::shared_ptr<Task>(new Task(0, f, resp));
}

std::shared_ptr<Task> Task::Make(size_t prior, std::function<bool(WorkerThread&)> f, std::function<void()> resp)
{
    return std::shared_ptr<Task>(new Task(prior, f, resp));
}

void Task::Connect(std::shared_ptr<Task> left, std::shared_ptr<Task> right)
{
    left->activate_next.push_back(right);
    TaskScheduler::waiting[right->uid] = std::make_pair(1, right);
}

void Task::Connect(std::shared_ptr<Task> left, std::vector<std::shared_ptr<Task>> right)
{
    left->activate_next.append_range(right);
    for (auto& u : right)// u->isReady = 1;
        TaskScheduler::waiting[u->uid] = std::make_pair(1, u);
}

void Task::Connect(std::vector<std::shared_ptr<Task>> left, std::shared_ptr<Task> right)
{
    for (auto& u : left) u->activate_next.push_back(right);
    TaskScheduler::waiting[right->uid] = std::make_pair(left.size(), right);
}

void Task::Connect(std::vector<std::shared_ptr<Task>> left, std::vector<std::shared_ptr<Task>> right)
{
    for (auto& u : left) u->activate_next.append_range(right);
    for (auto& u : right)// u->isReady = left.size();
        TaskScheduler::waiting[u->uid] = std::make_pair(left.size(), u);
}

bool Task::operator<(Task const& right) const
{
    return priority < right.priority;
}