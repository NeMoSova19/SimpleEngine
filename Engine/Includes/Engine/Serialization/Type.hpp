#pragma once
#include <Engine/Serialization/Object.hpp>
#include <Engine/Serialization/StaticClassInfo.hpp>
#include <Engine/Localization/Converter.hpp>
#include <nlohmann/json.hpp>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>

#ifndef BRIDGE_DLL

#ifdef BRIDGE_EXPORTS
#define BRIDGE_DLL __declspec(dllexport)

#else								 
#define BRIDGE_DLL __declspec(dllimport)
#endif

#endif

struct Type;
struct TypeInfo;
struct Function;
struct Component;
using Json = nlohmann::json;

namespace concepts {
    namespace specialization {
        // pair
        template<typename T>
        struct _is_std_pair : std::false_type {};

        template<typename T1, typename T2>
        struct _is_std_pair<std::pair<T1, T2>> : std::true_type {};


        // is_char
        template <typename T>
        concept is_ansi_char =
            std::is_same_v<std::remove_cvref_t<T>, char> ||
            std::is_same_v<std::remove_cvref_t<T>, signed char> ||
            std::is_same_v<std::remove_cvref_t<T>, unsigned char>;

        template <typename T>
        concept is_wide_char = std::is_same_v<std::remove_cvref_t<T>, wchar_t>;

        template <typename T>
        concept is_utf8_char = std::is_same_v<std::remove_cvref_t<T>, char8_t>;

        template <typename T>
        concept is_utf16_char = std::is_same_v<std::remove_cvref_t<T>, char16_t>;

        template <typename T>
        concept is_utf32_char = std::is_same_v<std::remove_cvref_t<T>, char32_t>;


        // is_string
        template <typename T>
        concept is_std_string_ansi = std::is_same_v<std::remove_cvref_t<T>, std::basic_string<char>>;

        template <typename T>
        concept is_std_string_wide = std::is_same_v<std::remove_cvref_t<T>, std::basic_string<wchar_t>>;

        template <typename T>
        concept is_std_string_utf8 = std::is_same_v<std::remove_cvref_t<T>, std::basic_string<char8_t>>;

        template <typename T>
        concept is_std_string_utf16 = std::is_same_v<std::remove_cvref_t<T>, std::basic_string<char16_t>>;

        template <typename T>
        concept is_std_string_utf32 = std::is_same_v<std::remove_cvref_t<T>, std::basic_string<char32_t>>;


        // is_string_view
        template <typename T>
        concept is_std_string_view_ansi = std::is_same_v<std::remove_cvref_t<T>, std::basic_string_view<char>>;

        template <typename T>
        concept is_std_string_view_wide = std::is_same_v<std::remove_cvref_t<T>, std::basic_string_view<wchar_t>>;

        template <typename T>
        concept is_std_string_view_utf8 = std::is_same_v<std::remove_cvref_t<T>, std::basic_string_view<char8_t>>;

        template <typename T>
        concept is_std_string_view_utf16 = std::is_same_v<std::remove_cvref_t<T>, std::basic_string_view<char16_t>>;

        template <typename T>
        concept is_std_string_view_utf32 = std::is_same_v<std::remove_cvref_t<T>, std::basic_string_view<char32_t>>;


        // to_string_stream
        template<typename T>
        concept _is_to_stream_ansi = requires(T t, std::stringstream ss_ansi) {
            ss_ansi << t;
        };

        template<typename T>
        concept _is_to_stream_wide = requires(T t, std::wstringstream ss_wide) {
            ss_wide << t;
        };

        template<typename T>
        concept _is_to_stream_utf8 = requires(T t, std::basic_stringstream<char8_t> ss_utf8) {
            ss_utf8 << t;
        };

        template<typename T>
        concept _is_to_stream_utf16 = requires(T t, std::basic_stringstream<char16_t> ss_utf16) {
            ss_utf16 << t;
        };

        template<typename T>
        concept _is_to_stream_utf32 = requires(T t, std::basic_stringstream<char32_t> ss_utf32) {
            ss_utf32 << t;
        };


        // from_string_stream
        template<typename T>
        concept _is_from_stream_ansi = requires(T t, std::stringstream ss_ansi) {
            ss_ansi >> t;
        };

        template<typename T>
        concept _is_from_stream_wide = requires(T t, std::wstringstream ss_wide) {
            ss_wide >> t;
        };

        template<typename T>
        concept _is_from_stream_utf8 = requires(T t, std::basic_stringstream<char8_t> ss_utf8) {
            ss_utf8 >> t;
        };

        template<typename T>
        concept _is_from_stream_utf16 = requires(T t, std::basic_stringstream<char16_t> ss_utf16) {
            ss_utf16 >> t;
        };

        template<typename T>
        concept _is_from_stream_utf32 = requires(T t, std::basic_stringstream<char32_t> ss_utf32) {
            ss_utf32 >> t;
        };

    }

    //template<typename T>
    //concept _has_indexing = requires(T a) { a[0]; };
    // 
    //template <typename T>
    //concept has_brackets_v = requires(T t, auto arg) {
    //    t[arg];
    //};

    // прошли отбор /////////////////////////////////////////////////////////

    template <typename T>
    concept is_integral_v = std::is_integral_v<std::remove_cvref_t<T>>;

    template <typename T>
    concept is_unsigned_v = std::is_unsigned_v<std::remove_cvref_t<T>>;

    template <typename T>
    concept sizeof_supported_v = requires() {
        sizeof(T);
    };

    template <typename T>
    constexpr size_t sizeof_safe() {
        if constexpr (sizeof_supported_v<T>)
        {
            return sizeof(T);
        }
        return 0;
    }

    template <typename T>
    concept is_float_v = std::is_floating_point_v<T>;

    template <typename T>
    concept can_begin_end_v =
        requires(T t) {
        std::begin(t);
        std::end(t);
    };

    template <typename T>
    concept can_cbegin_cend_v =
        requires(T t) {
        std::cbegin(t);
        std::cend(t);
    };

    template <typename T, typename D>
    concept can_push_back_v =
        requires(T t, D d)
    {
        t.push_back(d);
    };

    template <typename T, typename D, typename B>
    concept can_insert_pair_v =
        requires(T t, D d, B b)
    {
        t.insert({ d, b });
    };

    template <typename T, typename D>
    concept can_insert_v =
        requires(T t, D d)
    {
        t.insert(d);
    };

    template <typename T>
    concept can_by_index_v =
        requires(T t, size_t i)
    {
        t[i];
    };

    template <typename T, typename D>
    concept can_by_type_v =
        requires(T t, D i)
    {
        t[i];
    };

    template <typename T>
    concept is_bool_v = std::is_same_v<std::remove_cvref_t<T>, bool>;

    template<typename T>
    concept _is_std_pair_v = specialization::_is_std_pair<std::remove_cvref_t<T>>::value;

    template <typename T>
    concept is_raw_pointer_v = std::is_pointer_v<std::remove_cvref_t<T>>;

    template<typename T>
    concept _is_smart_pointer =
        std::is_same_v<std::remove_cvref_t<T>, std::shared_ptr<typename T::element_type>> ||
        std::is_same_v<std::remove_cvref_t<T>, std::weak_ptr<typename T::element_type>> ||
        std::is_same_v<std::remove_cvref_t<T>, std::unique_ptr<typename T::element_type>>;

    template<typename T>
    concept _is_smart_pointer_object_base =
        (
            std::is_same_v<std::remove_cvref_t<T>, std::shared_ptr<typename T::element_type>> ||
            std::is_same_v<std::remove_cvref_t<T>, std::weak_ptr<typename T::element_type>> ||
            std::is_same_v<std::remove_cvref_t<T>, std::unique_ptr<typename T::element_type>>
            )
        &&
        std::is_base_of_v<Object, typename T::element_type>
        ;

    template<typename T>
    concept _is_weak_pointer =
        std::is_same_v<std::remove_cvref_t<T>, std::weak_ptr<typename T::element_type>>;

    template<typename T>
    concept _is_base_of_object = std::is_base_of_v<Object, std::remove_cvref_t<T>>;

    template<typename T>
    concept _has_size = requires(T a) { std::size(a); };

    template <typename T>
    concept is_const_v = std::is_const_v<std::remove_reference_t<T>>;

    template <typename T>
    concept is_reference_v = std::is_reference_v<T>;

    template <typename T>
    concept is_volatile_v = std::is_volatile_v<std::remove_reference_t<T>>;

    enum class CharType : uint8_t
    {
        none = 0b00000,
        ansi = 0b00001,
        wide = 0b00010,
        utf8 = 0b00100,
        utf16 = 0b01000,
        utf32 = 0b10000
    };
    typedef uint8_t CharTypeMask;

    template <typename T>
    constexpr CharType is_char() {
        return
            CharType(
                (specialization::is_ansi_char<T> << 0) |
                (specialization::is_wide_char<T> << 1) |
                (specialization::is_utf8_char<T> << 2) |
                (specialization::is_utf16_char<T> << 3) |
                (specialization::is_utf32_char<T> << 4)
            );
    }

    template <typename T>
    constexpr CharType is_string() {
        return
            CharType(
                (specialization::is_std_string_ansi<T> << 0) |
                (specialization::is_std_string_wide<T> << 1) |
                (specialization::is_std_string_utf8<T> << 2) |
                (specialization::is_std_string_utf16<T> << 3) |
                (specialization::is_std_string_utf32<T> << 4)
            );
    }

    template <typename T>
    constexpr CharType is_string_view() {
        return
            CharType(
                (specialization::is_std_string_view_ansi<T> << 0) |
                (specialization::is_std_string_view_wide<T> << 1) |
                (specialization::is_std_string_view_utf8<T> << 2) |
                (specialization::is_std_string_view_utf16<T> << 3) |
                (specialization::is_std_string_view_utf32<T> << 4)
            );
    }

    template <typename T>
    constexpr CharTypeMask is_to_string_stream() {
        return
            (specialization::_is_to_stream_ansi<T> << 0) |
            (specialization::_is_to_stream_wide<T> << 1) |
            (specialization::_is_to_stream_utf8<T> << 2) |
            (specialization::_is_to_stream_utf16<T> << 3) |
            (specialization::_is_to_stream_utf32<T> << 4)
            ;
    }

    template <typename T>
    constexpr CharTypeMask is_from_string_stream() {
        return
            (specialization::_is_from_stream_ansi<T> << 0) |
            (specialization::_is_from_stream_wide<T> << 1) |
            (specialization::_is_from_stream_utf8<T> << 2) |
            (specialization::_is_from_stream_utf16<T> << 3) |
            (specialization::_is_from_stream_utf32<T> << 4)
            ;
    }

    template<typename T>
    concept _has_pair_in_begin = requires(T a)
    {
        typename std::iterator_traits<decltype(a.begin())>::value_type;
        requires _is_std_pair_v<typename std::iterator_traits<decltype(a.begin())>::value_type>;
    };

    template <typename T>
    using begin_value_type_t = typename std::iterator_traits<decltype(std::declval<T>().begin())>::value_type;
}

struct TypeIterator {
private:
    void* it{ nullptr }; // itType* it;

    std::function<Type()> get;
    std::function<bool(TypeIterator const&)> compare;
    std::function<void()> next{ []() {} };
    std::function<void()> onDestroy{ []() {} };

    TypeIterator(int) {};

public:
    //TypeIterator& operator ++(int) {
    //    next();
    //    return *this;
    //}

    TypeIterator& operator ++() {
        next();
        return *this;
    }

    Type operator * () const;

    Type operator -> () const;

    bool operator == (TypeIterator const& other) const {
        return compare(other);
    }

    bool operator != (TypeIterator const& other) const {
        return !compare(other);
    }

    ~TypeIterator()
    {
        onDestroy();
    }

    TypeIterator();

    template<class itType>
    static TypeIterator GetTypeIterator(itType const && val) {
        
        TypeIterator typeIterator(0);

        typeIterator.it = new itType(val);

        typeIterator.onDestroy = [&]() {
            delete ((itType*)typeIterator.it);
            };

        typeIterator.next = [&]() {
            ((itType*)typeIterator.it)->operator++();
            };

        typeIterator.get = [&]() {
            return Type::GetType(**(itType*)typeIterator.it);
            };

        typeIterator.compare = [&](TypeIterator const& other) {
            return *(itType*)typeIterator.it == *(itType*)other.it;
            };

        return typeIterator;
    }
};

struct TypeInfo {
    bool    null_          : 1 {true };
    bool    constant_     : 1 {false};
    bool    reference_    : 1 {false};
    bool    volatile_     : 1 {false};
    bool    integral_     : 1 {false};
    bool    unsigned_     : 1 {false};
    bool    float_        : 1 {false};
    bool    bool_         : 1 {false};
    bool    pair_         : 1 {false};
    bool    enum_         : 1 {false};
    bool    rawPointer_   : 1 {false};
    bool    smartPointer_ : 1 {false};
    bool    baseObject_   : 1 {false};
    bool    begin_end_    : 1 {false};
    bool    cbegin_cend_  : 1 {false};
    bool    size_         : 1 {false};
    bool    return_pair_  : 1 {false};
    concepts::CharType char_             {0};
    concepts::CharType string_           {0};
    concepts::CharType string_view_      {0};
    concepts::CharTypeMask to_ss_        {0};
    concepts::CharTypeMask from_ss_      {0};
    size_t  sizeof_           {0};

    size_t      typeID          { 0 }; // hash_type
    size_t      pointerTypeID   { 0 }; // hash_type
    std::string typeName        {   }; // hash_name
    std::string pointerTypeName {   }; // hash_name
    std::string typeRawName     {   }; // hash_raw_name

   // std::shared_ptr<TypeInfo>
   //     first_type { nullptr },
   //     second_type { nullptr };

    template<class T>
    static TypeInfo GetTypeInfo() {
        TypeInfo type;

        type.typeID = typeid(T).hash_code();
        type.typeName = typeid(T).name();
        type.typeRawName = typeid(T).raw_name();
        type.constant_ = concepts::is_const_v<T>;
        type.reference_ = concepts::is_reference_v<T>;
        type.volatile_ = concepts::is_volatile_v<T>;
        type.integral_ = concepts::is_integral_v<T>;
        type.unsigned_ = concepts::is_unsigned_v<T>;
        type.float_ = concepts::is_float_v<T>;
        type.bool_ = concepts::is_bool_v<T>;
        type.pair_ = concepts::_is_std_pair_v<T>;
        type.enum_ = std::is_enum_v<T>;
        type.rawPointer_ = concepts::is_raw_pointer_v<T>;
        type.smartPointer_ = concepts::_is_smart_pointer<T>;
        type.baseObject_ = concepts::_is_base_of_object<T>;
        type.begin_end_ = concepts::can_begin_end_v<T>;
        type.cbegin_cend_ = concepts::can_cbegin_cend_v<T>;
        type.size_ = concepts::_has_size<T>;
        type.return_pair_ = concepts::_has_pair_in_begin<T>;
        type.char_ = concepts::is_char<T>();
        type.string_ = concepts::is_string<T>();
        type.string_view_ = concepts::is_string_view<T>();
        type.to_ss_ = concepts::is_to_string_stream<T>();
        type.from_ss_ = concepts::is_from_string_stream<T>();
        type.sizeof_ = concepts::sizeof_safe<T>();
        type.null_ = type.constant_ || type.string_view_ != concepts::CharType::none || !(type.smartPointer_ ||  (type.to_ss_ && type.from_ss_) || type.integral_ || type.unsigned_ || type.float_ || type.bool_ || type.pair_ || type.enum_ || type.baseObject_ || type.begin_end_ || type.cbegin_cend_ || type.char_ != concepts::CharType::none || type.string_ != concepts::CharType::none);
        
        if constexpr (concepts::_is_smart_pointer<T>) {
            if constexpr (concepts::_is_smart_pointer_object_base<T>) {
                type.pointerTypeName = T::element_type::GetTypeName_();
            }
            else {
                type.pointerTypeName = typeid(T::element_type).name();
            }
            type.pointerTypeID = typeid(T::element_type).hash_code();
        }

        //if (type.to_ss_ && type.from_ss_) {
        //
        //}
        //else {
        //    if constexpr (concepts::can_begin_end_v<T>) { // все итерируемые контейнеры
        //        if constexpr (concepts::_has_pair_in_begin<T>) { // контейнеры возвращающие пару "ключ - значение"
        //            type.first_type = std::make_shared<TypeInfo>();
        //            *type.first_type = GetTypeInfo<typename concepts::begin_value_type_t<T>::first_type>();
        //
        //            type.second_type = std::make_shared<TypeInfo>();
        //            *type.second_type = GetTypeInfo<typename concepts::begin_value_type_t<T>::second_type>();
        //        }
        //        else { // контейнеры возвращающие "значение"
        //            type.first_type = std::make_shared<TypeInfo>();
        //            *type.first_type = GetTypeInfo<concepts::begin_value_type_t<T>>();
        //        }
        //    }
        //}
        
        return type;
    }
};

struct ReferenceCounter {
    size_t count{ 0 };
};

struct Type : TypeInfo {
    Type() : Type(GetTypeInfo<void>()) {}
    Type(Type&&) = default;
    Type(Type const& other) {
        null_ = other.null_;
        constant_ = other.constant_;
        reference_ = other.reference_;
        volatile_ = other.volatile_;
        integral_ = other.integral_;
        unsigned_ = other.unsigned_;
        float_ = other.float_;
        bool_ = other.bool_;
        pair_ = other.pair_;
        enum_ = other.enum_;
        rawPointer_ = other.rawPointer_;
        smartPointer_ = other.smartPointer_;
        baseObject_ = other.baseObject_;
        begin_end_ = other.begin_end_;
        cbegin_cend_ = other.cbegin_cend_;
        size_ = other.size_;
        return_pair_ = other.return_pair_;
        char_ = other.char_;
        string_ = other.string_;
        string_view_ = other.string_view_;
        to_ss_ = other.to_ss_;
        from_ss_ = other.from_ss_;
        sizeof_ = other.sizeof_;
        typeID = other.typeID;
        typeName = other.typeName;
        typeRawName = other.typeRawName;
        pointerTypeID = other.pointerTypeID;
        pointerTypeName = other.pointerTypeName;

        ptr = other.ptr;
        isTemporary = other.isTemporary;
        cnt_references = other.cnt_references;
        if (isTemporary) cnt_references->count++;
        _is_type_casted_to_object = other._is_type_casted_to_object;

        _cast_to_object = other._cast_to_object;
        _copy = other._copy;
        _setter = other._setter;
        _getter = other._getter;
        _delete = other._delete;
        _begin = other._begin;
        _end = other._end;
        _size = other._size;
        _first = other._first;
        _second = other._second;
        _to_json = other._to_json;
        _from_json = other._from_json;
        _cast_to_object = other._cast_to_object;
        _cast_to_shared_object = other._cast_to_shared_object;
        _reset_shared = other._reset_shared;

    }
    Type(TypeInfo&& ti) : TypeInfo(ti) {}
    ~Type() {
        if (isTemporary) {
            cnt_references->count--;
            if (cnt_references->count == 0) _delete();
        }
    }

    Type& operator = (Type const& other)
    {
        if (isTemporary) {
            cnt_references->count--;
            if (cnt_references->count == 0) _delete();
        }

        null_ = other.null_;
        constant_ = other.constant_;
        reference_ = other.reference_;
        volatile_ = other.volatile_;
        integral_ = other.integral_;
        unsigned_ = other.unsigned_;
        float_ = other.float_;
        bool_ = other.bool_;
        pair_ = other.pair_;
        enum_ = other.enum_;
        rawPointer_ = other.rawPointer_;
        smartPointer_ = other.smartPointer_;
        baseObject_ = other.baseObject_;
        begin_end_ = other.begin_end_;
        cbegin_cend_ = other.cbegin_cend_;
        size_ = other.size_;
        return_pair_ = other.return_pair_;
        char_ = other.char_;
        string_ = other.string_;
        string_view_ = other.string_view_;
        to_ss_ = other.to_ss_;
        from_ss_ = other.from_ss_;
        sizeof_ = other.sizeof_;
        typeID = other.typeID;
        typeName = other.typeName;
        typeRawName = other.typeRawName;
        pointerTypeID = other.pointerTypeID;
        pointerTypeName = other.pointerTypeName;

        ptr = other.ptr;
        isTemporary = other.isTemporary;
        cnt_references = other.cnt_references;
        if (isTemporary) cnt_references->count++;
        _is_type_casted_to_object = other._is_type_casted_to_object;

        _cast_to_object = other._cast_to_object;
        _copy = other._copy;
        _setter = other._setter;
        _getter = other._getter;
        _delete = other._delete;
        _begin = other._begin;
        _end = other._end;
        _size = other._size;
        _first = other._first;
        _second = other._second;
        _to_json = other._to_json;
        _from_json = other._from_json;
        _cast_to_object = other._cast_to_object;
        _cast_to_shared_object = other._cast_to_shared_object;
        _reset_shared = other._reset_shared;

        return *this;
    };

    static Type null;

    template<class T>
    static Type GetTypeTemp(T val) {
        Type type(GetTypeInfo<T>());

        type.isTemporary = true;
        type.ptr = new T(val);
        type.cnt_references = new ReferenceCounter;
        type.cnt_references->count++;

        type._delete = [&]()
            {
                delete (T*)type.ptr;
                delete type.cnt_references;
            };

        FillType(type, *(T*)type.ptr);

        return type;
    }

    template<class T>
    static void FillType(Type& type, T& val) {
        type._copy = [&]() -> Type {
            if constexpr (std::is_copy_constructible_v<T>)
            {
                return Type::GetTypeTemp(val);
            }
            else {
                return Type::null;
            }
            };

        if constexpr (concepts::can_begin_end_v<T>)
        {
            type._begin = [&]() { return TypeIterator::GetTypeIterator(val.begin()); };
            type._end = [&]() { return TypeIterator::GetTypeIterator(val.end()); };
        }
        if constexpr (concepts::_has_size<T>)
        {
            type._size = [&]() { return val.size(); };
        }
        if constexpr (concepts::_is_std_pair_v<T>)
        {
            type._first = [&]() {return Type::GetType(val.first); };
            type._second = [&]() {return Type::GetType(val.second); };
        }
        if constexpr (concepts::_is_base_of_object<T>)
        {
            type._cast_to_object = [&]() { return dynamic_cast<Object*>(&val); };
            type._is_type_casted_to_object = true;
        }
        if constexpr (concepts::_is_smart_pointer<T> && !concepts::_is_weak_pointer<T>)
        {
            type._is_null_pointer = [&]() -> bool { if (val) return true; return false; };
            if constexpr (concepts::_is_smart_pointer_object_base<T>) 
            {
                type._cast_to_object = [&]() { return dynamic_cast<Object*>(val.get()); };
                type._cast_to_shared_object = [&]() {return std::dynamic_pointer_cast<Object>(val); };
                type._is_type_casted_to_object = true;
                type._reset_shared = [&](std::shared_ptr<Object> ptr) {val = std::dynamic_pointer_cast<T::element_type>(ptr); };
            }
        }

        //if constexpr (!concepts::is_const_v<T>) {

        if constexpr (concepts::is_raw_pointer_v<T>) //
        {
            //type._to_json = [&]() { return Json(std::string("Raw pointer on: ") + std::ToString((size_t)val)); };
            //
        }
        else if constexpr (concepts::_is_smart_pointer<T> && !concepts::_is_weak_pointer<T>) //
        {
            if constexpr (concepts::_is_smart_pointer_object_base<T>) {
                type._to_json = [&]() {return Json(val ? val->GetUUID() : "nullptr"); };
                if constexpr (!concepts::is_const_v<T>)
                {
                    type._from_json = [&](Json js) { std::string data = js; val = std::dynamic_pointer_cast<T::element_type>(Object::GetObjectByUUID(data)); };
                }
            }
        }
        else if constexpr (concepts::_is_weak_pointer<T>) //
        {
            //type._to_json = [&]() { return Json("Weak pointer"); };
            //
        }
        else if constexpr (concepts::_is_std_pair_v<T>) // ok
        {
            type._to_json = [&]() { return Json({ GetType(val.first)._to_json(), GetType(val.second)._to_json() }); };
            if constexpr (!concepts::is_const_v<T>)
                type._from_json = [&](Json js) { GetType(val.first)._from_json(js[0]); GetType(val.second)._from_json(js[1]); };
        }
        else if constexpr (std::is_enum_v<T>) // ok
        {
            type._to_json = [&]() { return Json((size_t)val); };
            if constexpr (!concepts::is_const_v<T>)
                type._from_json = [&](Json js) { val = (T)js; };
        }
        else if constexpr (concepts::is_char<T>() != concepts::CharType::none) // nok
        {

            type._to_json = [&]() { return Json(int(val)); };
            if constexpr (concepts::is_char<T>() == concepts::CharType::ansi) {
                if constexpr (!concepts::is_const_v<T>)
                    type._from_json = [&](Json js)
                    {
                        if (js.is_string())
                            val = (T)std::stoi((std::string)js);
                        else if (js.is_number())
                            val = (T)(int)js;
                    };
            }
        }
        else if constexpr (concepts::is_bool_v<T>) // ok
        {
            type._to_json = [&]() { return Json(val); };
            if constexpr (!concepts::is_const_v<T>)
                type._from_json = [&](Json js)
                {
                    if (js.is_string())
                        val = (T)std::stoi((std::string)js);
                    else
                        val = js;
                };
        }
        else if constexpr (concepts::is_integral_v<T>) // ok
        {
            type._to_json = [&]() { return Json(val); };
            if constexpr (!concepts::is_const_v<T>)
                type._from_json = [&](Json js)
                {
                    if (js.is_string())
                        val = (T)std::stoll((std::string)js);
                    else
                        val = js;
                };
        }
        else if constexpr (concepts::is_float_v<T>) // ok
        {
            type._to_json = [&]() { return Json(val); };
            if constexpr (!concepts::is_const_v<T>)
                type._from_json = [&](Json js)
                {
                    if (js.is_string())
                        val = (T)std::stod((std::string)js);
                    else
                        val = js;
                };
        }
        else if constexpr (concepts::is_string<T>() != concepts::CharType::none) // nok
        {
            type._to_json = [&]() { return Json(_to_UTF8(val).c_str()); };
            if constexpr (!concepts::is_const_v<T>)
            {

                type._from_json = [&](Json js)
                    {
                        auto raw = std::string(js);
                        std::u8string str(raw.begin(), raw.end());
                        if constexpr (concepts::is_string<T>() == concepts::CharType::ansi) {
                            val = _to_ANSI(str);
                        }
                        else if constexpr (concepts::is_string<T>() == concepts::CharType::utf8) {
                            val = str;
                        }
                        else if constexpr (concepts::is_string<T>() == concepts::CharType::utf16) {
                            val = _to_UTF16(str);
                        }
                        else if constexpr (concepts::is_string<T>() == concepts::CharType::utf32) {
                            val = _to_UTF32(str);
                        }
                        else if constexpr (concepts::is_string<T>() == concepts::CharType::wide) {
                            val = _to_Wchar(str);
                        }
                    };
            }
        }
        else if constexpr (concepts::is_string_view<T>() != concepts::CharType::none) // not serialized
        {
            //type._to_json = [&]() { return Json(_to_UTF8(val).c_str()); };
        }
        else if constexpr (concepts::is_to_string_stream<T>() != 0 && concepts::is_from_string_stream<T>() != 0)
        {
            if constexpr ((uint8_t)concepts::is_to_string_stream<T>() & (uint8_t)concepts::CharType::wide) {
                type._to_json = [&]() { std::basic_stringstream<wchar_t> ss; ss << val; return Json(ss.str().c_str()); };
                type._from_json = [&](Json js) {
                    std::string raw = js;
                    std::u8string str(raw.begin(), raw.end());
                    std::basic_stringstream<wchar_t> ss(_to_Wchar(str));
                    ss >> val; };
            }
            else if constexpr ((uint8_t)concepts::is_to_string_stream<T>() & (uint8_t)concepts::CharType::utf8) {
                type._to_json = [&]() { std::basic_stringstream<char8_t> ss; ss << val; return Json(ss.str().c_str()); };
                type._from_json = [&](Json js) {
                    std::string raw = js;
                    std::u8string str(raw.begin(), raw.end());
                    std::basic_stringstream<char8_t> ss(str);
                    ss >> val; };
            }
            else if constexpr ((uint8_t)concepts::is_to_string_stream<T>() & (uint8_t)concepts::CharType::utf16) {
                type._to_json = [&]() { std::basic_stringstream<char16_t> ss; ss << val; return Json(ss.str().c_str()); };
                type._from_json = [&](Json js) {
                    std::string raw = js;
                    std::u8string str(raw.begin(), raw.end());
                    std::basic_stringstream<char16_t> ss(_to_UTF16(str));
                    ss >> val; };
            }
            else if constexpr ((uint8_t)concepts::is_to_string_stream<T>() & (uint8_t)concepts::CharType::utf32) {
                type._to_json = [&]() { std::basic_stringstream<char32_t> ss; ss << val; return Json(ss.str().c_str()); };
                type._from_json = [&](Json js) {
                    std::string raw = js;
                    std::u8string str(raw.begin(), raw.end());
                    std::basic_stringstream<char32_t> ss(_to_UTF32(str));
                    ss >> val; };
            }
            else if constexpr ((uint8_t)concepts::is_to_string_stream<T>() & (uint8_t)concepts::CharType::ansi) {
                type._to_json = [&]() { std::basic_stringstream<char> ss; ss << val; return Json(ss.str().c_str()); };
                type._from_json = [&](Json js) {
                    std::string raw = js;
                    std::u8string str(raw.begin(), raw.end());
                    std::basic_stringstream<char> ss(_to_ANSI(str));
                    ss >> val; };
            }
        }
        else if constexpr (concepts::can_begin_end_v<T>) // ok
        {
            if constexpr (concepts::_has_pair_in_begin<T>)
            {
                type._to_json = [&]() {
                    Json res;
                    for (auto& u : val) {
                        //std::basic_stringstream<char> ss; ss << u.first; ss.str()
                        std::string key;
                        auto t = GetType(u.first)._to_json();
                        if (t.is_string()) key = t;
                        else {
                            std::stringstream ss; ss << t; key = ss.str();
                        }
                        res[key] = GetType(u.second)._to_json();
                    }
                    return res;
                    };
                if constexpr (!concepts::is_const_v<T>)
                    type._from_json = [&](Json js)
                    {
                        val = T();
                        using T1 = std::remove_const_t<typename concepts::begin_value_type_t<T>::first_type>;
                        using T2 = typename concepts::begin_value_type_t<T>::second_type;
                        for (auto& it : js.items()) {
                            T1 t1; T2 t2;
                            GetType(t1)._from_json(Json::parse(it.key()));
                            GetType(t2)._from_json(it.value());

                            if constexpr (concepts::can_by_type_v<T, T1>) {
                                val[t1] = t2;
                            }
                            else if constexpr (concepts::can_insert_pair_v<T, T1, T2>) {
                                val.insert({ t1, t2 });
                            }
                        }
                    };
            }
            else
            {
                type._to_json = [&]()
                    {
                        Json res;
                        for (auto& u : val) {
                            res.push_back(GetType(u)._to_json());
                        }
                        return res;
                    };
                if constexpr (!concepts::is_const_v<T>)
                    type._from_json = [&](Json js)
                    {
                        val = T();
                        size_t i = 0;
                        using T1 = typename concepts::begin_value_type_t<T>;
                        for (auto& it : js) {
                            T1 t1; GetType(t1)._from_json(it);
                            if constexpr (concepts::can_push_back_v<T, T1>) {
                                val.push_back(t1);
                            }
                            else if constexpr (concepts::can_insert_v<T, T1>) {
                                val.insert(t1);
                            }
                            else if constexpr (concepts::can_by_index_v<T>) {
                                val[i++] = t1;
                            }
                        }
                    };
            }
        }

        else if constexpr (concepts::_is_base_of_object<T>) // ok
        {
            type._to_json = [&]()
                {
                    Json res;
                    std::function<void(std::shared_ptr<StaticClassInfo>)> rec_f = [&](std::shared_ptr<StaticClassInfo> sci) -> void
                        {
                            for (auto u : sci->bases) {
                                rec_f(u.lock());
                            }
                            for (auto& u : sci->methods) {
                                Type t = u.second(dynamic_cast<Object*>(&val));
                                if (t.null_) continue; // пропуск не сериализуемых типов
                                res[u.first] = t._to_json();
                            }
                        };
                    rec_f(val.GetStaticClassInfo());

                    return res;
                };
            type._from_json = [&](Json js)
                {
                    std::function<void(std::shared_ptr<StaticClassInfo>)> rec_f = [&](std::shared_ptr<StaticClassInfo> sci) -> void
                        {
                            for (auto u : sci->bases) {
                                rec_f(u.lock());
                            }
                            for (auto& u : sci->methods) {
                                Type t = u.second(dynamic_cast<Object*>(&val));
                                if (t.null_) continue; // пропуск не сериализуемых типов
                                if (!js.contains(u.first)) continue;
                                if constexpr (std::is_copy_constructible_v<T>) {
                                    if (t.HasSetter()) {
                                        T copy = val;
                                        Type temp = u.second(dynamic_cast<Object*>(&copy));
                                        temp._from_json(js[u.first]);
                                        t.CallSetter({ temp });
                                    }
                                    else {
                                        t._from_json(js[u.first]);
                                    }
                                }
                                else {
                                    t._from_json(js[u.first]);
                                }
                            }
                        };
                    rec_f(val.GetStaticClassInfo());
                };

            //}

        }
    }

    template<class T>
    static Type GetType(T& val) {
        Type type(GetTypeInfo<T>());

        type.ptr = (void*)&val;

        FillType(type, val);

        return type;
    }

    Type& SetGetter(Function func);
    Function GetGetter();
    bool HasGetter();


    Type& SetSetter(Function func);
    Function GetSetter();
    bool HasSetter();

    Type CallSetter(std::list<Type> args);

    Type Copy() {
        return _copy();
    }

    size_t GetAddress() {
        return size_t(ptr);
    }

    TypeIterator begin() noexcept {
        return _begin();
    }

    TypeIterator end() noexcept {
        return _end();
    }

    size_t size() noexcept {
        return _size();
    }

    Type first() {
        return _first();
    }

    Type second() {
        return _second();
    }

    Json ToJson() {
        return _to_json();
    }

    void FromJson(Json js) {
        _from_json(js);
    }

    template<class T>
    void Set(T&& val) {
        f_setVal((void*)(&val));
    }
    
    template<class T>
    T& Get() {
        return *(T*)ptr;
    }

    Object* CastToObject() {
        return _cast_to_object();
    }

    std::shared_ptr<Object> CastToSharedObject() {
        return _cast_to_shared_object();
    }

    bool IsNullPointer() const {
        return _is_null_pointer();
    }

    bool IsTypeCastedToObject() const {
        return _is_type_casted_to_object;
    }

    void ResetShared(std::shared_ptr<Object> ptr = nullptr) {
        _reset_shared(ptr);
    }

private:
    bool _is_type_casted_to_object{ false };
    bool isTemporary{ false };
    ReferenceCounter* cnt_references{ nullptr };
    void* ptr{ nullptr };

    std::function<void()> _delete{ []() {} };

    std::function<bool()> _is_null_pointer{ []() { return false; } };
    std::function<Function()> _setter;
    std::function<Function()> _getter;
    std::function<Type()> _copy;
    std::function<TypeIterator()> _begin{ []() { return TypeIterator(); } };
    std::function<TypeIterator()> _end{ []() { return TypeIterator(); } };
    std::function<size_t()> _size{ []() { return 0; } };
    std::function<Type()> _first{ []() { return Type::null; } };
    std::function<Type()> _second{ []() { return Type::null; } };
    std::function<Json()> _to_json{ []() { return Json(); } };
    std::function<void(Json)> _from_json{ [](Json) { } };
    std::function<Object* ()> _cast_to_object{ []() {return nullptr; } };
    std::function<std::shared_ptr<Object> ()> _cast_to_shared_object{ []() {return nullptr; } };
    std::function<void(std::shared_ptr<Object>)> _reset_shared{ [](std::shared_ptr<Object>) { } };
};



/*
Не сериализуются:

константы
любые указатели
std::basic_string_view<T>
*/