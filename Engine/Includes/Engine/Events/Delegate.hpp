#pragma once
#include <Engine/Events/ISubscribe.hpp>
#include <Engine/Events/Subscribe.hpp>
#include <functional>
#include <memory>
#include <list>

template<typename>
class Delegate;

template<typename Ret, typename... Args>
class ENGINE_API Delegate<Ret(Args...)> {
public:
    struct Data {
        //std::string name;
        //void* classPtr{ nullptr };
        //std::shared_ptr<Function> func;
        std::function<Ret(Args...)> func;
        std::weak_ptr<SubscribeImpl<Ret(Args...)>> subImpl;
    };

    Delegate() = default;

    Delegate(Delegate const&) = delete;
    Delegate(Delegate &&) = delete;

    Delegate& operator =(Delegate const&) = delete;
    Delegate& operator =(Delegate&&) = delete;

    ~Delegate() {
        for (auto& data : functions) {
            if (data.subImpl.expired()) continue;
                data.subImpl.lock()->SetDeprecated();
        }
    }

    void operator()(Args... args) const {
        for (auto it = functions.rbegin(); it != functions.rend(); it++) {
            it->func( std::forward<Args>(args)... );
        }
    }

    std::shared_ptr<ISubscribe> Add(Ret(*func)(Args...)) {
        functions.emplace_front(Data{ func, {} });

        auto it = functions.begin();
        auto sub = std::make_shared<SubscribeImpl<Ret(Args...)>>([this, it] {
            functions.erase(it);
            });

        it->subImpl = sub;
        return sub;
    }

    template<class T>
    std::shared_ptr<ISubscribe> Add(T* obj, Ret(T::* method)(Args...)) {
        auto wrapper = [obj, method](Args... args) -> Ret {
            return (obj->*method)(std::forward<Args>(args)...);
            };
        
        functions.emplace_front(Data{ std::move(wrapper), {} });

        auto it = functions.begin();
        auto sub = std::make_shared<SubscribeImpl<Ret(Args...)>>([this, it] {
            functions.erase(it);
            });

        it->subImpl = sub;
        return sub;
    }

    inline size_t Size() const noexcept { return functions.size(); }
    inline bool Empty() const noexcept { return functions.empty(); }

private:
    std::list<Data> functions;
};