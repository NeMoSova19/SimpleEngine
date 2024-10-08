#pragma once
#include <type_traits>
#include <Engine/System/GameObject.hpp>


template<typename FuncT>
concept IsMemberFunctionP = std::is_member_function_pointer_v<FuncT>;

template<typename ClassT>
concept IsClassRef = !std::is_pointer_v<ClassT> && std::is_class_v<ClassT>;

template<typename ClassT>
concept IsClassPointer = std::is_pointer_v<ClassT> && std::is_class_v<std::remove_pointer_t<ClassT>>;



struct IBaseEventData { virtual ~IBaseEventData() = default; };
struct IBaseEventHandler { virtual ~IBaseEventHandler() = default; };
struct IUserEventHandler { virtual ~IUserEventHandler() = default; };