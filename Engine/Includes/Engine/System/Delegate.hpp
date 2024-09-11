#pragma once
#include <functional>
#include <map>


template<class T>
struct Delegate;

template<typename T> struct _IsDelegate : std::false_type {};
template<typename T> struct _IsDelegate<Delegate<T>> : std::true_type {};
template<typename T> constexpr bool _IsDelegate_v = _IsDelegate<T>::value;

template<class T, class D>
concept IsSimple = !_IsDelegate_v<T> && !std::is_reference_v<T> && !std::is_pointer_v<T> && std::is_constructible_v<D, T>;

template<class T, class D>
concept IsNotSimple = !_IsDelegate_v<T> && (std::is_reference_v<T> || std::is_pointer_v<T>) && std::is_constructible_v<D, T>;

template<class T>
concept IsDelegate = _IsDelegate_v<T>;


template<class Ret, class... Args>
struct Delegate<Ret(Args...)> {
    using FunctionType = std::function<Ret(Args...)>;





    struct IdType {
        size_t id_func;
        bool is_func;
        size_t id{ cnt++ };
        static inline size_t cnt{ 0 };

        bool operator<(const IdType& other) const {
            if (!is_func || !other.is_func) {
                return id > other.id;
            }
            if (is_func && other.is_func) {
                return id_func < other.id_func;
            }
            return false;
        }
    };





    // Конструкторы

    Delegate() = default;

    template<IsNotSimple<FunctionType> T>
    Delegate(T func) {
        IdType type{ size_t(func), true };
        funcs[type] = func;
    }

    template<IsSimple<FunctionType> T>
    Delegate(T func) {
        IdType type{ 0, false };
        funcs[type] = func;
    }

    template<IsDelegate T>
    Delegate(T& delegate) {
        for (auto& [key, value] : delegate.funcs) {
            funcs[key] = value;
        }
    }





    // Вызов всех функций

    void operator()(Args... _Args) {
        for (const auto& [id, func] : funcs) {
            if (func) func(_Args...);
        }
    }





    // Подписка

    template<IsDelegate T>
    Delegate& operator += (T& delegate) {
        for (auto& [key, value] : delegate.funcs) {
            funcs[key] = value;
        }
        return *this;
    }

    template<IsNotSimple<FunctionType> T>
    Delegate& operator+=(T func) {
        IdType type{ size_t(func), true };
        funcs[type] = func;
        return *this;
    }

    template<IsSimple<FunctionType> T>
    Delegate& operator+=(T func) {
        IdType type{ 0, false };
        funcs[type] = func;
        return *this;
    }





    // Отписка

    template<IsNotSimple<FunctionType> T>
    Delegate& operator-=(T func) {
        IdType type{ size_t(func), true };
        funcs.erase(type);
        return *this;
    }

    template<IsDelegate T>
    Delegate& operator -= (T const delegate) {
        for (auto& [key, value] : delegate.funcs) {
            funcs.erase(key);
        }
        return *this;
    }





private:
    std::map<IdType, FunctionType> funcs;
};





template<class T>
Delegate<T> operator + (Delegate<T>& d1, Delegate<T>& d2) {
    Delegate<T> d{ d1 };
    d += d2;
    return d;
}





template<class T>
Delegate<T> operator - (Delegate<T>& d1, Delegate<T>& d2) {
    Delegate<T> d{ d1 };
    d -= d2;
    return d;
}