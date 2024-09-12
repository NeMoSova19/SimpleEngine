#pragma once
#include <Engine/MST/SVariable.hpp>
#include <functional>
#include <memory>

struct Bridge;
struct SVariable;
struct BasicClass;

struct Iter final {

    //Iter() = default; // ???

    template<class T>
    Iter(T t) { // ok
        //std::cout << "Constructor T\n";
        ptr = std::make_shared<T>(t);

        next = [&](Iter* iter) { ++(*(T*)iter->ptr.get()); };
        get = [&](Iter* iter) { return SVariable(*(*(T*)iter->ptr.get())); };
        get_ptr = [&](Iter* iter) {return (*(T*)iter->ptr.get())._Ptr; };
        make_new = [&](Iter const* iter) { return std::make_shared<T>(*(T*)iter->ptr.get()); };
    }

    Iter(Iter const& t) { // ok
        //std::cout << "Constructor const&\n";
        ptr = t.make_new(&t);
        next = t.next;
        get = t.get;
        get_ptr = t.get_ptr;
        make_new = t.make_new;
    }
    Iter(Iter&& t) noexcept { // ??
        //std::cout << "Constructor &&\n";
        ptr = std::move(t.ptr);
        next = std::move(t.next);
        get = std::move(t.get);
        get_ptr = std::move(t.get_ptr);
        make_new = std::move(t.make_new);
    }
    ~Iter() { // ??
        //std::cout << "Destructor\n";
    } 

    template<class T>
    Iter& operator =(T t) { // ok
        //std::cout << "Constructor T\n";
        ptr = std::make_shared<T>(t);

        next = [&](Iter* iter) { ++(*(T*)iter->ptr.get()); };
        get = [&](Iter* iter) { return SVariable(*(*(T*)iter->ptr.get())); };
        get_ptr = [&](Iter* iter) {return (*(T*)iter->ptr.get())._Ptr; };
        make_new = [&](Iter const* iter) { return std::make_shared<T>(*(T*)iter->ptr.get()); };
        return *this;
    }
    Iter& operator =(Iter const& t) { // ok
        //std::cout << "Operator = const&\n";
        ptr = t.make_new(&t);
        next = t.next;
        get = t.get;
        get_ptr = t.get_ptr;
        make_new = t.make_new;
        return *this;
    }
    Iter& operator =(Iter&& t) noexcept { // ??
        //std::cout << "Operator = &&\n";
        ptr = std::move(t.ptr);
        next = std::move(t.next);
        get = std::move(t.get);
        get_ptr = std::move(t.get_ptr);
        make_new = std::move(t.make_new);
        return *this;
    }

    SVariable operator * () {
        return get(this);
    }

    Iter& operator ++(int) {
        next(this);
        return *this;
    }

    Iter& operator ++() {
        next(this);
        return *this;
    }

    bool operator != (Iter& other) {
        return get_ptr(this) != other.get_ptr(&other);
    }

private:

    std::shared_ptr<void> ptr;

    std::function<void(Iter*)> next;
    std::function<SVariable(Iter*)> get;
    std::function<void* (Iter*)> get_ptr;
    std::function<std::shared_ptr<void>(Iter const*)> make_new;
};