#pragma once
//#include <Engine/MST/BasicClass.hpp>
//#include <Engine/MST/Bridge.hpp>
#include <string>
#include <functional>
#include <list>
#include <sstream>
#include <iostream>

struct Iter;
struct BasicClass;
struct SVariable;

#ifndef BRIDGE_DLL

#ifdef BRIDGE_EXPORTS
#define BRIDGE_DLL __declspec(dllexport)

#else								 
#define BRIDGE_DLL __declspec(dllimport)
#endif

#endif

namespace concepts {
    namespace simple {
        // Проверка на begin и end
        template<typename T>
        concept Iterable = requires(T t) {
            t.begin();
            t.end();
        };
        
        // Проверка на key_type и mapped_type
        template<typename T>
        concept MappedType = requires(T t) {
            typename T::key_type;
            typename T::mapped_type;
        };
    }

    template<class T>
    concept IsSize_t = std::is_convertible_v<T, size_t> && !std::is_floating_point_v<T>;
    
    template<class T>
    concept IsNotSize_t = !std::is_convertible_v<T, size_t> || std::is_floating_point_v<T>;
    
    template<class T>
    concept IsNotSVariable = !std::is_base_of_v<SVariable, std::decay_t<T>>;
    
    
    // Проверка на возможность отправки в stringstream
    template<typename T>
    concept Streamable = requires(T t, std::stringstream ss) {
        ss << t;
    };
    



    // Проверка на возможность
    template<typename T>
    concept IsSerializable = std::is_base_of_v<BasicClass, T>;
    
    
    // Проверка на массив
    template<typename T>
    concept IsArray = simple::Iterable<T> && !simple::MappedType<T>;
    
    // Проверка на словарь
    template<typename T>
    concept IsMap = simple::Iterable<T> && simple::MappedType<T>;
    
    template<typename T>
    concept IsPair = requires(T t) {
    //    T::first_type;
    //    T::second_type;
        t.first;
        t.second;
    };
    
    template<typename T>
    concept IsString = std::is_convertible_v<T, std::string_view>;

    template<typename T>
    concept IsWstring = std::is_convertible_v<T, std::wstring_view>;
    
    // Проверка на словарь
    template<typename T>
    concept MapLike = requires(T t) {
        typename T::key_type;
        typename T::mapped_type;
        std::begin(t);
        std::end(t);
    };

}




struct SVariable {
    enum class Type : uint8_t {
        None,
        Int8,
        Int16,
        Int32,
        Int64,
        Uint8,
        Uint16,
        Uint32,
        Uint64,
        Float, // float, double
        String, // string
        Wstring, // wstring
        Char,   // char
        Wchar, // wchar_t
        Bool,

        pair,
        //Set,
        Array,
        Dictionary,

        object,
        Enum
    }
    type{ Type::None };     
    //size_t type_hash{ 0 };

    //std::string name{ "none" };

    bool isPointer : 1{ false };
    bool isConst : 1{ false };


    std::function<void* ()> get{ nullptr }; // any
    std::function<void (void*)> set{ nullptr }; // any
    std::function<size_t()> get_size{ nullptr }; // simple -> 1, array,map,object -> .size()
    std::function<void()> clear{ nullptr }; // simple -> 0, array -> [], map -> {}, object -> ???

    std::function<std::string()> to_string{ nullptr }; // if simple
    std::function<void(std::string const&)> from_string{ nullptr }; // if simple

    std::function<SVariable(size_t)> get_array{ nullptr };          // if array
    std::function<void(size_t, SVariable)> insert_array{ nullptr }; // if array
    std::function<void(size_t)> erase_array{ nullptr };             // if array

    std::function<SVariable(SVariable)> get_dictionary{ nullptr };      // if dictionary
    std::function<void(SVariable)> erase_dictionary{ nullptr };         // if dictionary

    std::function<SVariable()> get_first { nullptr };  // if pair
    std::function<SVariable()> get_second{ nullptr };  // if pair

    std::function<Iter()> get_begin{ nullptr };  // if array, dictionary, ?class?
    std::function<Iter()> get_end{ nullptr };    // if array, dictionary, ?class?


    ///////////////////////////////////////////////////////////////////////////////

    SVariable() = default;

    template<concepts::IsNotSVariable T>
    SVariable(T&& value) {
        Create(value);
    }

   //SVariable(SVariable const& value) {
   //    std::cout << "Constructor Var&\n";
   //}
    
    //SVariable(SVariable&& value) noexcept {
    //    std::cout << "Constructor Var&&\n";
    //}



    template<concepts::IsNotSVariable T>
    SVariable& operator =(T&& value) {
        Create(value);
        
        //std::cout << "Is T";
        //if constexpr (std::is_reference_v<T>) std::cout << "&&";
        //
        //std::cout << '\n';

        return *this;
    }
    //SVariable& operator =(SVariable& value) {
    //    std::cout << "Is Var&\n";
    //    return *this;
    //}
    //SVariable& operator =(SVariable&& value) noexcept {
    //    std::cout << "Is Var&&\n";
    //    return *this;
    //}




    template<class T>
    explicit operator T() {
        return *(T*)get();
    }

    template<class T>
    T& Get() {
        return *(T*)get();
    }

    template<class T>
    void Set(T&& val) {
        set((void*)&val);
    }

    template<concepts::IsSize_t _size_t>
    SVariable operator[](_size_t const& i) {
        std::cout << "By size_t\n";
        return SVariable();
    }

    template<concepts::IsNotSize_t _not_size_t>
    SVariable operator[](_not_size_t&& i) {
        std::cout << "By not_size_t\n";
        return SVariable();
    }


    size_t GetSize() {
        return get_size();
    }

    void FromJson(std::string const& s) {

    }
    void ToJson() {

    }

    Iter begin();
    Iter end();

    

private:

    BRIDGE_DLL std::string GetEnumValue(size_t id, size_t key);
    
    template<class PreType>
    void Create(PreType&& val) {
        // test Enum
        using T = std::decay_t<PreType>;

        using IsPointer = std::is_pointer<T>;
        using IsConst = std::is_const<T>;

        isPointer = IsPointer::value;
        isConst = IsConst::value;

        //std::cout << isPointer << ' ' << isConst << '\n';

        get = [&]() -> void* {return (void*)(&val); };
        if constexpr (!IsPointer::value && !IsConst::value){
            //set = [&](void* ptr) -> void { val = *(T*)(ptr); };
        }
        else {
            set = [&](void* ptr) -> void { };
        }
        get_size = [&]() { return Size(val); };
        //clear = [&]() { Clear(val); };


        if constexpr (std::is_enum_v<T>) {
            type = Type::Enum;
            
            //to_string = [&]() {std::stringstream ss; ss << GetEnumValue(typeid(T).hash_code(), (size_t)val) << '(' << val << ')'; return ss.str(); };
        }
        else if constexpr (concepts::Streamable<T>) { // может быть отправлено в stringstream напрямую
            type = GetStreamableType<T>();
            to_string = [&]() {std::stringstream ss; ss << val; return ss.str(); };
            //from_string = [&](std::string const& s) {std::stringstream ss(s); std::getline(ss, val); };
            return;
        }
        else if constexpr (concepts::IsPair<T>) { // проверка на словарь
            type = SVariable::Type::pair;
            get_first = [&]() {return SVariable(val.first); };
            get_second = [&]() {return SVariable(val.second); };
            to_string = [&]() {
                std::stringstream ss(
                    std::format("[{},{}]",SVariable(val.first).to_string(), SVariable(val.second).to_string())
                    ); 
                return ss.str(); 
                    };

            return;
        }
        else if constexpr (concepts::IsArray<T>) { // проверка на массив
            type = SVariable::Type::Array;
            to_string = [&]() {std::stringstream ss; ss << "[ "; for (auto& u : val) { ss << SVariable(u).to_string() << ' '; };  ss << "] "; return ss.str(); };
            //get_array = [&](size_t i) {return SVariable(val[i]); };
            //get_begin = [&]() { return Iter(val.begin()); };
            //get_end = [&]() { return Iter(val.end()); };
            insert_array;
            erase_array;
            return;
        }
        else if constexpr (concepts::IsMap<T>) { // проверка на словарь
            type = SVariable::Type::Dictionary;
            to_string = [&]() {std::stringstream ss; ss << "{ "; for (auto& [k, v] : val) { ss << SVariable(k).to_string() << ": " << SVariable(v).to_string() << ' '; };  ss << "} "; return ss.str(); };
            //get_dictionary = [&](SVariable i) {return SVariable(val[i]); };
            //get_begin = [&]() { return Iter(val.begin()); };
            //get_end = [&]() { return Iter(val.end()); };
            erase_dictionary;
            return;
        }
        else if constexpr (concepts::IsSerializable<T>) {
            type = SVariable::Type::object;
            to_string = [&]() {std::stringstream ss; ss << "{ "; for (auto& [k, v] : val.GetFields()) { ss << k << ": " << v.to_string() << ' '; };  ss << "} "; return ss.str(); };
            //get_object = [&]() {return classes[typeid(T).hash_code()]; };
            //get_object_vars = [&]() {return val.GetVars(); };
            return;
        }
        type = SVariable::Type::None;
        to_string = [&]() { return typeid(val).name(); };
    }

    template<class T>
    size_t Size(T&& val) {
        if constexpr (std::is_same_v<std::decay_t<T>, std::decay_t<int8_t>>)  { return 1; }
        if constexpr (std::is_same_v<std::decay_t<T>, std::decay_t<int16_t>>) { return 1; }
        if constexpr (std::is_same_v<std::decay_t<T>, std::decay_t<int32_t>>) { return 1; }
        if constexpr (std::is_same_v<std::decay_t<T>, std::decay_t<int64_t>>) { return 1; }

        if constexpr (std::is_same_v<std::decay_t<T>, std::decay_t<uint8_t>>)  { return 1; }
        if constexpr (std::is_same_v<std::decay_t<T>, std::decay_t<uint16_t>>) { return 1; }
        if constexpr (std::is_same_v<std::decay_t<T>, std::decay_t<uint32_t>>) { return 1; }
        if constexpr (std::is_same_v<std::decay_t<T>, std::decay_t<uint64_t>>) { return 1; }

        if constexpr (std::is_same_v<std::decay_t<T>, std::decay_t<float_t>>)  { return 1; }
        if constexpr (std::is_same_v<std::decay_t<T>, std::decay_t<double_t>>) { return 1; }

        if constexpr (concepts::IsString<std::decay_t<T>>)  { return val.size(); }
        if constexpr (std::is_same_v<std::decay_t<T>, std::decay_t<std::wstring>>) { return val.size(); }

        if constexpr (std::is_same_v<std::decay_t<T>, std::decay_t<char>>)    { return 1; }
        if constexpr (std::is_same_v<std::decay_t<T>, std::decay_t<wchar_t>>) { return 1; }

        if constexpr (std::is_same_v<std::decay_t<T>, std::decay_t<bool>>) { return 1; }

        if constexpr (concepts::IsArray<T>) { return val.size(); } // array
        if constexpr (concepts::IsMap<T>) { return val.size(); } // map
        if constexpr (concepts::IsSerializable<T>) { return val.GetFieldNames().size(); } // class
        // ...  enum

        return 0;
    }

    template<class T>
    SVariable::Type constexpr GetStreamableType() {
        if constexpr (std::is_same_v<T, int8_t>)   return SVariable::Type::Int8;
        if constexpr (std::is_same_v<T, int16_t>)  return SVariable::Type::Int16;
        if constexpr (std::is_same_v<T, int32_t>)  return SVariable::Type::Int32;
        if constexpr (std::is_same_v<T, int64_t>)  return SVariable::Type::Int64;

        if constexpr (std::is_same_v<T, uint8_t>)  return SVariable::Type::Uint8;
        if constexpr (std::is_same_v<T, uint16_t>) return SVariable::Type::Uint16;
        if constexpr (std::is_same_v<T, uint32_t>) return SVariable::Type::Uint32;
        if constexpr (std::is_same_v<T, uint64_t>) return SVariable::Type::Uint64;

        if constexpr (std::is_same_v<T, float_t>)  return SVariable::Type::Float;
        if constexpr (std::is_same_v<T, double_t>) return SVariable::Type::Float;

        if constexpr (concepts::IsString<T>)       return SVariable::Type::String;
        if constexpr (concepts::IsWstring<T>)      return SVariable::Type::Wstring;

        if constexpr (std::is_same_v<T, char>)     return SVariable::Type::Char;
        if constexpr (std::is_same_v<T, wchar_t>)  return SVariable::Type::Wchar;

        if constexpr (std::is_same_v<T, bool>)    return SVariable::Type::Bool;

        return SVariable::Type::None;
    }
};


