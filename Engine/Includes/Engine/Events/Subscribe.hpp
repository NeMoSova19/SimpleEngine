// subscribe.hpp
#pragma once
#include <Engine/Events/ISubscribe.hpp>
#include <list>
#include <memory>
#include <functional>

template<typename Func>
struct SubscribeImpl : ISubscribe {
    explicit SubscribeImpl(std::function<void()> del_func)
        : del_func(std::move(del_func)) {
    }

    void Delete() override { del_func(); }
    void SetDeprecated() { isDeprecated = true; }

private:
    std::function<void()> del_func;
};

class Subscribe {
public:
    Subscribe() = default;
    Subscribe(const Subscribe&) = delete;
    Subscribe(Subscribe&&) = delete;
    Subscribe& operator=(const Subscribe&) = delete;
    Subscribe& operator=(Subscribe&&) = delete;
    ~Subscribe()
    {
        for (auto& sub : subs) {
            if (!sub->IsDeprecated()) {
                sub->Delete();
            }
        }
    }

    void operator+=(std::shared_ptr<ISubscribe> ptr) {
        subs.emplace_back(std::move(ptr));
    }

private:
    std::list<std::shared_ptr<ISubscribe>> subs;
};