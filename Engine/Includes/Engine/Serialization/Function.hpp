#pragma once
#include <list>
#include <functional>
#include <Engine/Serialization/Type.hpp>

struct Function {

    template <class ReturnType, class ClassType, class... Args>
    static Function GetFunction(ReturnType(*method)(Args...), ClassType const* instance) {
        Function result;
        result.args = { TypeInfo::GetTypeInfo<Args>()... };

        result.func = [method](std::list<Type> arguments_list) -> Type {
            if (arguments_list.size() != sizeof...(Args)) {
                throw std::invalid_argument("Number of arguments does not match");
            }

            auto arguments_tuple = [&arguments_list]() {
                std::tuple<std::remove_cvref_t<Args>...> tuple;
                auto iterator = arguments_list.begin();
                std::apply(
                    [&iterator](auto&... args) {
                        ((args = iterator++->template Get<std::decay_t<decltype(args)>>()), ...);
                    },
                    tuple);
                return tuple;
                }();

            if constexpr (std::is_same_v<ReturnType, void>) {
                std::apply(method, arguments_tuple);
                return Type();
            }
            else {
                return Type::GetTypeTemp(std::apply(method, arguments_tuple));
            }
            };

        return result;
    }

    template <class ReturnType, class ClassType, class... Args>
    static Function GetFunction(ReturnType(ClassType::* method)(Args...) const, ClassType const* instance) {
        Function result;
        result.args = { TypeInfo::GetTypeInfo<Args>()... };

        std::function<ReturnType(Args...)> callable = [method, instance](Args... arguments) -> ReturnType {
            return (instance->*method)(arguments...);
            };

        result.func = [callable](std::list<Type> arguments_list) -> Type {
            if (arguments_list.size() != sizeof...(Args)) {
                throw std::invalid_argument("Number of arguments does not match");
            }

            auto arguments_tuple = [&arguments_list]() {
                std::tuple<std::remove_cvref_t<Args>...> tuple;
                auto iterator = arguments_list.begin();
                std::apply(
                    [&iterator](auto&... args) {
                        ((args = iterator++->template Get<std::decay_t<decltype(args)>>()), ...);
                    },
                    tuple);
                return tuple;
                }();

            if constexpr (std::is_same_v<ReturnType, void>) {
                std::apply(callable, arguments_tuple);
                return Type();
            }
            else {
                return Type::GetTypeTemp(std::apply(callable, arguments_tuple));
            }
            };

        return result;
    }

    template <class ReturnType, class ClassType, class... Args>
    static Function GetFunction(ReturnType(ClassType::* method)(Args...) const, ClassType* instance) {
        Function result;
        result.args = { TypeInfo::GetTypeInfo<Args>()... };

        std::function<ReturnType(Args...)> callable = [method, instance](Args... arguments) -> ReturnType {
            return (instance->*method)(arguments...);
            };

        result.func = [callable](std::list<Type> arguments_list) -> Type {
            if (arguments_list.size() != sizeof...(Args)) {
                throw std::invalid_argument("Number of arguments does not match");
            }

            auto arguments_tuple = [&arguments_list]() {
                std::tuple<std::remove_cvref_t<Args>...> tuple;
                auto iterator = arguments_list.begin();
                std::apply(
                    [&iterator](auto&... args) {
                        ((args = iterator++->template Get<std::decay_t<decltype(args)>>()), ...);
                    },
                    tuple);
                return tuple;
                }();

            if constexpr (std::is_same_v<ReturnType, void>) {
                std::apply(callable, arguments_tuple);
                return Type();
            }
            else {
                return Type::GetTypeTemp(std::apply(callable, arguments_tuple));
            }
            };

        return result;
    }

    template <class ReturnType, class ClassType, class... Args>
    static Function GetFunction(ReturnType(ClassType::* method)(Args...), ClassType* instance) {
        Function result;
        result.args = { TypeInfo::GetTypeInfo<Args>()... };

        std::function<ReturnType(Args...)> callable = [method, instance](Args... arguments) -> ReturnType {
            return (instance->*method)(arguments...);
            };

        result.func = [callable](std::list<Type> arguments_list) -> Type {
            if (arguments_list.size() != sizeof...(Args)) {
                throw std::invalid_argument("Number of arguments does not match");
            }

            auto arguments_tuple = [&arguments_list]() {
                std::tuple<std::remove_cvref_t<Args>...> tuple;
                auto iterator = arguments_list.begin();
                std::apply(
                    [&iterator](auto&... args) {
                        ((args = iterator++->template Get<std::decay_t<decltype(args)>>()), ...);
                    },
                    tuple);
                return tuple;
                }();

            if constexpr (std::is_same_v<ReturnType, void>) {
                std::apply(callable, arguments_tuple);
                return Type();
            }
            else {
                return Type::GetTypeTemp(std::apply(callable, arguments_tuple));
            }
            };

        return result;
    }

    template <class ReturnType, class... Args>
    static Function GetFunction(ReturnType(*method)(Args...)) {
        Function result;
        result.args = { TypeInfo::GetTypeInfo<Args>()... };

        result.func = [method](std::list<Type> arguments_list) -> Type {
            if (arguments_list.size() != sizeof...(Args)) {
                throw std::invalid_argument("Number of arguments does not match");
            }

            auto arguments_tuple = [&arguments_list]() {
                std::tuple<std::remove_cvref_t<Args>...> tuple;
                auto iterator = arguments_list.begin();
                std::apply(
                    [&iterator](auto&... args) {
                        ((args = iterator++->template Get<std::decay_t<decltype(args)>>()), ...);
                    },
                    tuple);
                return tuple;
                }();

            if constexpr (std::is_same_v<ReturnType, void>) {
                std::apply(method, arguments_tuple);
                return Type();
            }
            else {
                return Type::GetTypeTemp(std::apply(method, arguments_tuple));
            }
            };

        return result;
    }

    Type operator()(std::list<Type> args) {
        return func(args);
    }

    const std::list<TypeInfo>& GetTypeInfoArgs() {
        return args;
    }

private:
    std::function<Type(std::list<Type>)> func{ [](std::list<Type>) {return Type::null; } };
    std::list<TypeInfo> args;
};