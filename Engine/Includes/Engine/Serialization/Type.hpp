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
struct Typer;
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
    concept _is_smart_pointer_shared_object_base =
        (
            std::is_same_v<std::remove_cvref_t<T>, std::shared_ptr<typename T::element_type>> ||
            std::is_same_v<std::remove_cvref_t<T>, std::weak_ptr<typename T::element_type>> ||
            std::is_same_v<std::remove_cvref_t<T>, std::unique_ptr<typename T::element_type>>
            )
        &&
        std::is_base_of_v<SharedObject_, typename T::element_type>
        ;

    template<typename T>
    concept _is_smart_pointer_uuidobject_base =
        (
            std::is_same_v<std::remove_cvref_t<T>, std::shared_ptr<typename T::element_type>> ||
            std::is_same_v<std::remove_cvref_t<T>, std::weak_ptr<typename T::element_type>> ||
            std::is_same_v<std::remove_cvref_t<T>, std::unique_ptr<typename T::element_type>>
            )
        &&
        std::is_base_of_v<UUIDObject, typename T::element_type>
        ;

    template<typename T>
    concept _is_smart_pointer_fileobject_base =
        (
            std::is_same_v<std::remove_cvref_t<T>, std::shared_ptr<typename T::element_type>> ||
            std::is_same_v<std::remove_cvref_t<T>, std::weak_ptr<typename T::element_type>> ||
            std::is_same_v<std::remove_cvref_t<T>, std::unique_ptr<typename T::element_type>>
            )
        &&
        std::is_base_of_v<FileObject, typename T::element_type>
        ;

    template<typename T>
    concept _is_shared_pointer =
        std::is_same_v<std::remove_cvref_t<T>, std::shared_ptr<typename T::element_type>>;

    template<typename T>
    concept _is_weak_pointer =
        std::is_same_v<std::remove_cvref_t<T>, std::weak_ptr<typename T::element_type>>;

    template<typename T>
    concept _is_unique_pointer =
        std::is_same_v<std::remove_cvref_t<T>, std::unique_ptr<typename T::element_type>>;

    template<typename T>
    concept _is_base_of_object = std::is_base_of_v<Object, std::remove_cvref_t<T>>;
    
    template<typename T>
    concept _is_base_of_shared_object = std::is_base_of_v<SharedObject_, std::remove_cvref_t<T>>;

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

    template <typename T>
    constexpr size_t get_smart_pointer_hash() {
        if constexpr (_is_smart_pointer<T>) {
            return typeid(T::element_type).hash_code();
        }
        return typeid(T).hash_code();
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

//struct TypeIterator {
//private:
//    void* it{ nullptr }; // itType* it;
//
//    std::function<Type()> get;
//    std::function<bool(TypeIterator const&)> compare;
//    std::function<void()> next{ []() {} };
//    std::function<void()> onDestroy{ []() {} };
//
//    TypeIterator(int) {};
//
//public:
//    //TypeIterator& operator ++(int) {
//    //    next();
//    //    return *this;
//    //}
//
//    TypeIterator& operator ++() {
//        next();
//        return *this;
//    }
//
//    Type operator * () const;
//
//    Type operator -> () const;
//
//    bool operator == (TypeIterator const& other) const {
//        return compare(other);
//    }
//
//    bool operator != (TypeIterator const& other) const {
//        return !compare(other);
//    }
//
//    ~TypeIterator()
//    {
//        onDestroy();
//    }
//
//    TypeIterator();
//
//    template<class itType>
//    static TypeIterator GetTypeIterator(itType const && val) {
//        
//        TypeIterator typeIterator(0);
//
//        typeIterator.it = new itType(val);
//
//        typeIterator.onDestroy = [&]() {
//            delete ((itType*)typeIterator.it);
//            };
//
//        typeIterator.next = [&]() {
//            ((itType*)typeIterator.it)->operator++();
//            };
//
//        typeIterator.get = [&]() {
//            return Type::GetType(**(itType*)typeIterator.it);
//            };
//
//        typeIterator.compare = [&](TypeIterator const& other) {
//            return *(itType*)typeIterator.it == *(itType*)other.it;
//            };
//
//        return typeIterator;
//    }
//};

/*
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
    static std::string GetNormalName() {
        std::string rawType = typeid(T).name();
        std::stringstream ss(rawType);
        std::string lastWord = "", word;
        while (ss >> word) {
            lastWord = word;
        }
        return lastWord;
    }

    template<class T>
    static TypeInfo GetTypeInfo() {
        TypeInfo type;

        type.typeID = typeid(T).hash_code();
        type.typeName = GetNormalName<T>();// typeid(T).name();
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
                type.pointerTypeName = GetNormalName<typename T::element_type>();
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
        //_begin = other._begin;
        //_end = other._end;
        _size = other._size;
        _first = other._first;
        _second = other._second;
        _to_json = other._to_json;
        _from_json = other._from_json;
        _cast_to_object = other._cast_to_object;
        _cast_to_object_ptr = other._cast_to_object_ptr;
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
        //_begin = other._begin;
        //_end = other._end;
        _size = other._size;
        _first = other._first;
        _second = other._second;
        _to_json = other._to_json;
        _from_json = other._from_json;
        _cast_to_object = other._cast_to_object;
        _cast_to_object_ptr = other._cast_to_object_ptr;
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

        //if constexpr (concepts::can_begin_end_v<T>)
        //{
        //    type._begin = [&]() { return TypeIterator::GetTypeIterator(val.begin()); };
        //    type._end = [&]() { return TypeIterator::GetTypeIterator(val.end()); };
        //}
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
            //// ПЕРЕДЕЛАТЬ !!!
            type._is_null_pointer = [&]() -> bool { if (val) return true; return false; };
            if constexpr (concepts::_is_smart_pointer_uuidobject_base<T>)
            {
                type._cast_to_object = [&]() { return dynamic_cast<Object*>(val.get()); };
                type._cast_to_shared_object = [&]() {return std::dynamic_pointer_cast<SharedObject_>(val); };
                type._is_type_casted_to_object = true;
                type._reset_shared = [&](std::shared_ptr<SharedObject_> ptr) {val = std::dynamic_pointer_cast<T::element_type>(ptr); };
            }
            if constexpr (concepts::_is_smart_pointer_fileobject_base<T>)
            {
                type._cast_to_object = [&]() { return nullptr; };
                type._cast_to_shared_object = [&]() {return std::dynamic_pointer_cast<SharedObject_>(val); };
                type._is_type_casted_to_object = true;
                type._reset_shared = [&](std::shared_ptr<SharedObject_> ptr) {val = std::dynamic_pointer_cast<T::element_type>(ptr); };
            }
            if constexpr (concepts::_is_smart_pointer_object_base<T>)
            {
                type._cast_to_object_ptr = [&]() {return std::dynamic_pointer_cast<Object>(val); };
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
            if constexpr (concepts::_is_smart_pointer_uuidobject_base<T>) {
                type._to_json = [&](Type&) {return Json(val ? val->GetUUID() : "nullptr"); };
                if constexpr (!concepts::is_const_v<T>)
                {
                    type._from_json = [&](Type& loc_type, Json js)
                        {
                            auto& tt = val;
                            std::string data = js;
                            if (data == "nullptr") return;
                            if (UUIDObject::HasObjectByUUID(data)) {
                                needUpdateJsonPtrs.erase(data);
                                tt = std::dynamic_pointer_cast<T::element_type>(UUIDObject::GetObjectByUUID(data));
                            }
                            else {
                                needUpdateJsonPtrs[data].first = loc_type;
                                needUpdateJsonPtrs[data].second = js;
                            }
                        };
                }
            }
            if constexpr (concepts::_is_smart_pointer_fileobject_base<T>)
            {
                type._to_json = [&](Type&) { if (val) return Json(val->GetPath().u8string().c_str()); return Json(""); };

                if constexpr (!concepts::is_const_v<T>)
                {
                    type._from_json = [&](Type& loc_type, Json js)
                        {
                            std::string raw = js;
                            std::u8string str(raw.begin(), raw.end());
                            val = FileObject::LoadFileObject<T::element_type>(str);
                        };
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
            type._to_json = [&](Type&) { return Json({ GetType(val.first)._to_json(), GetType(val.second)._to_json() }); };
            if constexpr (!concepts::is_const_v<T>)
                type._from_json = [&](Type&, Json js) {
                Type t1 = GetType(val.first);
                Type t2 = GetType(val.second);
                t1._from_json(t1, js[0]);
                t2._from_json(t2, js[1]);
                };
        }
        else if constexpr (std::is_enum_v<T>) // ok
        {
            type._to_json = [&](Type&) { return Json((size_t)val); };
            if constexpr (!concepts::is_const_v<T>)
                type._from_json = [&](Type&, Json js) { val = (T)js; };
        }
        else if constexpr (concepts::is_char<T>() != concepts::CharType::none) // nok
        {

            type._to_json = [&](Type&) { return Json(int(val)); };
            if constexpr (concepts::is_char<T>() == concepts::CharType::ansi) {
                if constexpr (!concepts::is_const_v<T>)
                    type._from_json = [&](Type&, Json js)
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
            type._to_json = [&](Type&) { return Json(val); };
            if constexpr (!concepts::is_const_v<T>)
                type._from_json = [&](Type&, Json js)
                {
                    if (js.is_string())
                        val = (T)std::stoi((std::string)js);
                    else
                        val = js;
                };
        }
        else if constexpr (concepts::is_integral_v<T>) // ok
        {
            type._to_json = [&](Type&) { return Json(val); };
            if constexpr (!concepts::is_const_v<T>)
                type._from_json = [&](Type&, Json js)
                {
                    if (js.is_string())
                        val = (T)std::stoll((std::string)js);
                    else
                        val = js;
                };
        }
        else if constexpr (concepts::is_float_v<T>) // ok
        {
            type._to_json = [&](Type& loc_type)
                {
                    if (loc_type.HasGetter()) {
                        return Json(loc_type.CallGetter().Get<T>());
                    }
                    return Json(val);
                };
            if constexpr (!concepts::is_const_v<T>)
                type._from_json = [&](Type& loc_type, Json js)
                {
                    if (loc_type.HasSetter()) {
                        T vvv;
                        if (js.is_string())
                            vvv = (T)std::stod((std::string)js);
                        else
                            vvv = js;

                        loc_type.CallSetter({ Type::GetType(vvv) });
                        return;
                    }

                    if (js.is_string())
                        val = (T)std::stod((std::string)js);
                    else
                        val = js;
                };
        }
        else if constexpr (concepts::is_string<T>() != concepts::CharType::none) // nok
        {
            type._to_json = [&](Type&) { return Json(_to_UTF8(val).c_str()); };
            if constexpr (!concepts::is_const_v<T>)
            {

                type._from_json = [&](Type&, Json js)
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
                type._to_json = [&](Type&) { std::basic_stringstream<wchar_t> ss; ss << val; return Json(ss.str().c_str()); };
                type._from_json = [&](Type&, Json js) {
                    std::string raw = js;
                    std::u8string str(raw.begin(), raw.end());
                    std::basic_stringstream<wchar_t> ss(_to_Wchar(str));
                    ss >> val; };
            }
            else if constexpr ((uint8_t)concepts::is_to_string_stream<T>() & (uint8_t)concepts::CharType::utf8) {
                type._to_json = [&](Type&) { std::basic_stringstream<char8_t> ss; ss << val; return Json(ss.str().c_str()); };
                type._from_json = [&](Type&, Json js) {
                    std::string raw = js;
                    std::u8string str(raw.begin(), raw.end());
                    std::basic_stringstream<char8_t> ss(str);
                    ss >> val; };
            }
            else if constexpr ((uint8_t)concepts::is_to_string_stream<T>() & (uint8_t)concepts::CharType::utf16) {
                type._to_json = [&](Type&) { std::basic_stringstream<char16_t> ss; ss << val; return Json(ss.str().c_str()); };
                type._from_json = [&](Type&, Json js) {
                    std::string raw = js;
                    std::u8string str(raw.begin(), raw.end());
                    std::basic_stringstream<char16_t> ss(_to_UTF16(str));
                    ss >> val; };
            }
            else if constexpr ((uint8_t)concepts::is_to_string_stream<T>() & (uint8_t)concepts::CharType::utf32) {
                type._to_json = [&](Type&) { std::basic_stringstream<char32_t> ss; ss << val; return Json(ss.str().c_str()); };
                type._from_json = [&](Type&, Json js) {
                    std::string raw = js;
                    std::u8string str(raw.begin(), raw.end());
                    std::basic_stringstream<char32_t> ss(_to_UTF32(str));
                    ss >> val; };
            }
            else if constexpr ((uint8_t)concepts::is_to_string_stream<T>() & (uint8_t)concepts::CharType::ansi) {
                type._to_json = [&](Type&) { std::basic_stringstream<char> ss; ss << val; return Json(ss.str().c_str()); };
                type._from_json = [&](Type&, Json js) {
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
                type._to_json = [&](Type&) {
                    Json res;
                    for (auto& u : val) {
                        //std::basic_stringstream<char> ss; ss << u.first; ss.str()
                        std::string key;
                        Type tuf = GetType(u.first);
                        auto t = tuf._to_json(tuf);
                        if (t.is_string()) key = t;
                        else {
                            std::stringstream ss; ss << t; key = ss.str();
                        }
                        Type tus = GetType(u.second);
                        res[key] = tus._to_json(tus);
                    }
                    return res;
                    };
                if constexpr (!concepts::is_const_v<T>)
                    type._from_json = [&](Type&, Json js)
                    {
                        val = T();
                        using T1 = std::remove_const_t<typename concepts::begin_value_type_t<T>::first_type>;
                        using T2 = typename concepts::begin_value_type_t<T>::second_type;
                        for (auto& it : js.items()) {
                            T1 t1; T2 t2;
                            Type tt1 = GetType(t1);
                            Type tt2 = GetType(t2);
                            tt1._from_json(tt1, Json::parse(it.key()));
                            tt2._from_json(tt2, it.value());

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
                type._to_json = [&](Type&)
                    {
                        Json res;
                        for (auto& u : val) {
                            Type tt = GetType(u);
                            res.push_back(tt._to_json(tt));
                        }
                        return res;
                    };
                if constexpr (!concepts::is_const_v<T>)
                    type._from_json = [&](Type&, Json js)
                    {
                        val = T();
                        size_t i = 0;
                        using T1 = typename concepts::begin_value_type_t<T>;
                        for (auto& it : js) {
                            T1 t1;
                            Type tt1 = GetType(t1);
                            tt1._from_json(tt1, it);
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
            type._to_json = [&](Type&)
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
                                res[u.first] = t._to_json(t);
                            }
                        };
                    rec_f(val.GetStaticClassInfo());

                    return res;
                };
            type._from_json = [&](Type&, Json js)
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
                                        temp._from_json(temp, js[u.first]);
                                        t.CallSetter({ temp });
                                    }
                                    else {
                                        t._from_json(t, js[u.first]);
                                    }
                                }
                                else {
                                    t._from_json(t, js[u.first]);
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
    Type CallGetter();

    Type Copy() {
        return _copy();
    }

    size_t GetAddress() {
        return size_t(ptr);
    }

    //TypeIterator begin() noexcept {
    //    return _begin();
    //}
    //
    //TypeIterator end() noexcept {
    //    return _end();
    //}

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
        return _to_json(*this);
    }

    void FromJson(Json js) {
        _from_json(*this, js);
    }

    static void UpdateJsonPtrs() {
        if (needUpdateJsonPtrs.empty()) return;

        std::vector<std::string> ids;
        ids.reserve(needUpdateJsonPtrs.size());

        for (auto& [k, v] : needUpdateJsonPtrs) {
            ids.push_back(k);
        }

        for (auto& u : ids) {
            auto& [f, s] = needUpdateJsonPtrs[u];
            f._from_json(f, s);
        }
    }

    static size_t GetCountJsonPtrsNeededUpdate() {
        return needUpdateJsonPtrs.size();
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

    std::shared_ptr<Object> CastToObjectPtr() {
        return _cast_to_object_ptr();
    }

    std::shared_ptr<SharedObject_> CastToSharedObject() {
        return _cast_to_shared_object();
    }

    bool IsNullPointer() const {
        return _is_null_pointer();
    }

    bool IsTypeCastedToSharedObject() const {
        return _is_type_casted_to_object;
    }

    void ResetShared(std::shared_ptr<SharedObject_> ptr = nullptr) {
        _reset_shared(ptr);
    }

private:

    static inline std::unordered_map<std::string, std::pair<Type, Json>> needUpdateJsonPtrs{};

    bool _is_type_casted_to_object{ false };
    bool isTemporary{ false };
    ReferenceCounter* cnt_references{ nullptr };
    void* ptr{ nullptr };

    std::function<void()> _delete{ []() {} };

    std::function<bool()> _is_null_pointer{ []() { return false; } };
    std::function<Function()> _setter;
    std::function<Function()> _getter;
    std::function<Type()> _copy;
    //std::function<TypeIterator()> _begin{ []() { return TypeIterator(); } };
    //std::function<TypeIterator()> _end{ []() { return TypeIterator(); } };
    std::function<size_t()> _size{ []() { return 0; } };
    std::function<Type()> _first{ []() { return Type::null; } };
    std::function<Type()> _second{ []() { return Type::null; } };
    std::function<Json(Type&)> _to_json{ [](Type&) { return Json(); } }; ////////////////////
    std::function<void(Type&, Json)> _from_json{ [](Type&, Json) {} }; ////////////////////
    std::function<Object* ()> _cast_to_object{ []() {return nullptr; } };
    std::function<std::shared_ptr<Object>()> _cast_to_object_ptr{ []() {return nullptr; } };
    std::function<std::shared_ptr<SharedObject_>()> _cast_to_shared_object{ []() {return nullptr; } };
    std::function<void(std::shared_ptr<SharedObject_>)> _reset_shared{ [](std::shared_ptr<SharedObject_>) {} };
};
*/


/*
Не сериализуются:

константы
любые указатели
std::basic_string_view<T>
*/










struct Typer {
public:
    //Typer(Typer const&) = delete;
    //Typer(Typer&&) = delete;
    //
    //Typer& operator =(Typer const&) = delete;
    //Typer& operator =(Typer&&) = delete;

    static const bool IsExist(size_t hash_code) {
        return data.contains(hash_code);
    }

    static Typer& Get(size_t hash_code) {
        return *data[hash_code].get();
    }

    template<typename T>
    static Typer& Get() {

        size_t hash_code = typeid(T).hash_code();
        if (data.contains(hash_code)) {
            return *data[hash_code].get();
        }

        data[hash_code] = std::unique_ptr<Typer>(new Typer);
        Typer& type = *data[hash_code].get();

        type.hash_code = typeid(T).hash_code();
        type.type_name = GetNormalName<T>();
        type.raw_type_name = typeid(T).raw_name();
        type.is_default_constructible = std::is_default_constructible_v<T>;
        type.is_copyable = std::is_copy_constructible_v<T> || std::is_default_constructible_v<T> && std::is_copy_assignable_v<T>;
        type.is_const = concepts::is_const_v<T>;
        type.is_reference = concepts::is_reference_v<T>;
        type.is_volatile = concepts::is_volatile_v<T>;
        type.is_integral = concepts::is_integral_v<T>;
        type.is_unsigned = concepts::is_unsigned_v<T>;
        type.is_floating_point = concepts::is_float_v<T>;
        type.is_bool = concepts::is_bool_v<T>;
        type.is_pair = concepts::_is_std_pair_v<T>;
        type.is_enum = std::is_enum_v<T>;
        type.is_raw_pointer = concepts::is_raw_pointer_v<T>;
        type.is_smart_pointer = concepts::_is_smart_pointer<T>;
        type.has_begin_end = concepts::can_begin_end_v<T>;
        type.has_cbegin_cend = concepts::can_cbegin_cend_v<T>;
        type.has_size_method = concepts::_has_size<T>;
        type.returns_pair = concepts::_has_pair_in_begin<T>;
        type.char_type = concepts::is_char<T>();
        type.string_type = concepts::is_string<T>();
        type.string_view_type = concepts::is_string_view<T>();
        type.to_string_stream_mask = concepts::is_to_string_stream<T>();
        type.from_string_stream_mask = concepts::is_from_string_stream<T>();
        type.size_in_bytes = concepts::sizeof_safe<T>();
        type.is_castable_to_object = concepts::_is_base_of_object<T>;
        type.is_castable_to_object_ptr = concepts::_is_smart_pointer_object_base<T>;
        type.is_castable_to_shared_object_ = concepts::_is_base_of_shared_object<T>;
        type.is_castable_to_shared_object_ptr = concepts::_is_smart_pointer_shared_object_base<T>;
        type.is_none = type.is_const || type.string_view_type != concepts::CharType::none || !(type.is_castable_to_object || type.is_smart_pointer || (type.to_string_stream_mask && type.from_string_stream_mask) || type.is_integral || type.is_unsigned || type.is_floating_point || type.is_bool || type.is_pair || type.is_enum || type.has_begin_end || type.has_cbegin_cend || type.char_type != concepts::CharType::none || type.string_type != concepts::CharType::none);

        using D = std::remove_reference_t<T>;

        type.FillConstructions<D>();

        if constexpr (concepts::_is_smart_pointer<D>) {
            type.pointer_type_name = GetNormalName<typename D::element_type>();
        }
        type.pointer_type_id = concepts::get_smart_pointer_hash<D>();

        if constexpr (concepts::_has_size<D>)
        {
            type._size = [](void const* ptr) { return std::size(*(D*)ptr); };
        }

        if constexpr (concepts::_is_smart_pointer<D>) {
            if constexpr (concepts::_is_weak_pointer<D>) {
                type._pointer_to_bool = [](void* ptr) -> bool { return !((D*)ptr)->expired(); };
            }
            else {
                type._pointer_to_bool = [](void* ptr) -> bool { return bool(*(D*)ptr); };
            }
        }

        if constexpr (concepts::is_raw_pointer_v<D>)
        {
            type.FillRawPointer<D>();
        }
        else if constexpr (concepts::_is_unique_pointer<D>)
        {
            type.FillUniquePointer<D>();
        }
        else if constexpr (concepts::_is_weak_pointer<D>)
        {
            type.FillWeakPointer<D>();
        }
        else if constexpr (concepts::_is_shared_pointer<D>)
        {
            type.FillSharedPointer<D>();
        }
        else if constexpr (concepts::_is_std_pair_v<D>)
        {
            type.FillPair<D>();
        }
        else if constexpr (std::is_enum_v<D>)
        {
            type.FillEnum<D>();
        }
        else if constexpr (concepts::is_char<D>() != concepts::CharType::none)
        {
            type.FillChar<D>();
        }
        else if constexpr (concepts::is_bool_v<D>)
        {
            type.FillBool<D>();
        }
        else if constexpr (concepts::is_integral_v<D>)
        {
            type.FillIntegral<D>();
        }
        else if constexpr (concepts::is_float_v<D>)
        {
            type.FillFloat<D>();
        }
        else if constexpr (concepts::is_string<D>() != concepts::CharType::none)
        {
            type.FillString<D>();
        }
        else if constexpr (concepts::is_string_view<D>() != concepts::CharType::none)
        {
            type.FillStringView<D>();
        }
        else if constexpr (concepts::is_to_string_stream<D>() != 0 && concepts::is_from_string_stream<D>() != 0)
        {
            type.FillToFromStringStream<D>();
        }
        else if constexpr (concepts::can_begin_end_v<D>)
        {
            if constexpr (concepts::_has_pair_in_begin<D>)
            {
                type.FillIteratePair<D>();
            }
            else
            {
                type.FillIterateSingle<D>();
            }
        }
        else if constexpr (concepts::_is_base_of_object<D>)
        {
            type.FillObjectBased<D>();
        }

        return *data[hash_code].get();
    }

    /////////////////////////////////////////////////////////////////
    bool    is_none : 1 {false};
    bool    is_copyable : 1 {false};
    bool    is_default_constructible : 1 {false};
    bool    is_const : 1 {false};
    bool    is_reference : 1 {false};
    bool    is_volatile : 1 {false};
    bool    is_integral : 1 {false};
    bool    is_unsigned : 1 {false};
    bool    is_floating_point : 1 {false};
    bool    is_bool : 1 {false};
    bool    is_pair : 1 {false};
    bool    is_enum : 1 {false};
    bool    is_raw_pointer : 1 {false};
    bool    is_smart_pointer : 1 {false};
    bool    has_begin_end : 1 {false};
    bool    has_cbegin_cend : 1 {false};
    bool    has_size_method : 1 {false};
    bool    returns_pair : 1 {false};
    bool    is_castable_to_object : 1 {false};
    bool    is_castable_to_object_ptr : 1 {false};
    bool    is_castable_to_shared_object_ : 1 {false};
    bool    is_castable_to_shared_object_ptr : 1 {false};

    concepts::CharType     char_type{ 0 };
    concepts::CharType     string_type{ 0 };
    concepts::CharType     string_view_type{ 0 };
    concepts::CharTypeMask to_string_stream_mask{ 0 };
    concepts::CharTypeMask from_string_stream_mask{ 0 };

    size_t      size_in_bytes{ 0 };
    size_t      hash_code{ 0 };
    size_t      pointer_type_id{ 0 };
    std::string type_name;
    std::string pointer_type_name;
    std::string raw_type_name;          // имя «сырых» шаблонов, до деманглинга
    /////////////////////////////////////////////////////////////////

    struct InfoForUpdate {
        Typer const* t{ nullptr };
        Function* setter{ nullptr };
        Json data{};
    };
    static inline std::unordered_map<void*, InfoForUpdate> needUpdateJsonPtrs{};

    std::function<Json(void* ptr, Function*)> _to_json{ [](void* ptr, Function*) { return Json(); } }; ////////////////////
    std::function<void(void* ptr, Json, Function*)> _from_json{ [](void* ptr, Json, Function*) {} }; ////////////////////

    std::function<Type(void*)> _first;
    std::function<Type(void*)> _second;
    std::function<Type (void*)> _copy;
    std::function<Type (void*)> _new;

    std::function<size_t(void const*)> _size{ [](void const*) { return 0; } };

    std::function<bool(void*)> _pointer_to_bool{ [](void*) { return false; } };
    std::function<Object* (void*)> _cast_to_object{ [](void*) {return nullptr; } };
    std::function<void* (Object*)> _cast_from_object{ [](Object*) {return nullptr; } };
    std::function<std::shared_ptr<Object>(void*)> _cast_to_object_ptr{ [](void*) {return nullptr; } };
    std::function<std::shared_ptr<SharedObject_>(void*)> _cast_to_shared_object_ptr{ [](void*) {return nullptr; } };
    std::function<void (void*, std::shared_ptr<SharedObject_>)> _reset_shared;

private:
    Typer() = default;

    template<class T>
    static std::string GetNormalName() {
        std::string rawType = typeid(T).name();
        if (rawType.starts_with("class")) {
            return rawType.substr(6);
        }
        if (rawType.starts_with("struct")) {
            return rawType.substr(7);
        }
        return rawType;
    }

    template<class T>
    void FillConstructions();

    template<class T>
    void FillRawPointer();

    template<class T> /////
    void FillSharedPointer();

    template<class T>
    void FillWeakPointer();

    template<class T>
    void FillUniquePointer();

    template<class T> //////
    void FillPair();

    template<class T>
    void FillEnum();

    template<class T>
    void FillChar();

    template<class T>
    void FillBool();

    template<class T>
    void FillIntegral();

    template<class T>
    void FillFloat();

    template<class T>
    void FillString();

    template<class T>
    void FillStringView();

    template<class T>
    void FillToFromStringStream();

    template<class T>
    void FillIteratePair();

    template<class T>
    void FillIterateSingle();

    template<class T>
    void FillObjectBased();

    static inline std::unordered_map<size_t, std::unique_ptr<Typer>> data;
};




struct Type : TyperGS {
public:
    Type() : TyperGS(&Typer::Get<void>()) {}
    Type(Typer const& type) : TyperGS(&type) {}
    Type(std::shared_ptr<void> ptr, Typer& type) : deleter(ptr), ptr(ptr.get()), TyperGS(&type) {}
    friend StaticPropertiesData;

    Type(Type&&) = default;
    Type(Type const&) = default;

    Type& operator = (Type const& other) noexcept
    {
        this->ptr       = other.ptr;
        this->deleter   = other.deleter;
        return *this;
    }
    Type& operator = (Type&& other) noexcept
    {
        //this->ptr       = std::move(other.ptr);
        //this->_setter   = std::move(other._setter);
        //this->_getter   = std::move(other._getter);
        //this->type      = std::move(other.type);
        //this->deleter   = std::move(other.deleter);
        this->ptr = other.ptr;
        this->deleter = other.deleter;
        return *this;
    }

    template<class T>
    static Type GetType(T& val) {
        Type t(Typer::Get<T>());
        t.ptr = (void*)&val;

        return t;
    }

    template<class T>
    static Type GetTypeTemp(T val) {
        Type t(Typer::Get<T>());

        t.ptr = new T(val);
        t.deleter = std::shared_ptr<void>(t.ptr, [](void* pp) {T* ptr = (T*)pp; delete ptr; });

        return t;
    }

    Type& SetSetter(std::shared_ptr<Function> setter);
    Type& SetGetter(std::shared_ptr<Function> getter);

    Json ToJson() {
        return type->_to_json(ptr, _getter.get());
    }

    void FromJson(Json data) {
        type->_from_json(ptr, data, _setter.get());
    }

    template<class T>
    T& GetRef() {
        return *(T*)ptr;
    }

    template<class T>
    T* GetPtr() {
        return (T*)ptr;
    }

    //Type Copy() {
    //    return _copy();
    //}

    size_t GetAddress() {
        return size_t(ptr);
    }

    size_t size() noexcept {
        return type->_size(ptr);
    }

    Type first() {
        return type->_first(ptr);
    }

    Type second() {
        return type->_second(ptr);
    }

    Type Copy() {
        return type->_copy(ptr);
    }

    static void UpdateJsonPtrs() {
        if (Typer::needUpdateJsonPtrs.empty()) return;

        std::vector<void*> ids;
        ids.reserve(Typer::needUpdateJsonPtrs.size());

        for (auto& [k, v] : Typer::needUpdateJsonPtrs) {
            ids.push_back(k);
        }

        for (auto& u : ids) {
            auto& info = Typer::needUpdateJsonPtrs[u];
            info.t->_from_json(u, info.data, info.setter);
        }
    }

    static size_t GetCountJsonPtrsNeededUpdate() {
        return Typer::needUpdateJsonPtrs.size();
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
        return type->_cast_to_object(ptr);
    }

    std::shared_ptr<Object> CastToObjectPtr() {
        return type->_cast_to_object_ptr(ptr);
    }

    std::shared_ptr<SharedObject_> CastToSharedObject() {
        return type->_cast_to_shared_object_ptr(ptr);
    }

    //bool IsNullPointer() const {
    //    return _is_null_pointer();
    //}

    //bool IsTypeCastedToSharedObject() const {
    //    return type.is_castable_to_shared_object_ptr;
    //}

    void ResetShared(std::shared_ptr<SharedObject_> sha = nullptr) {
        type->_reset_shared(ptr, sha);
    }

    void* ptr{ nullptr };
    static Type null;

private:
    Type(void* ptr, TyperGS const& type) : ptr(ptr), TyperGS(type) {};
    std::shared_ptr<void> deleter;

};















struct Function {

    template <class ReturnType, class ClassType, class... Args>
    static std::shared_ptr<Function> GetFunction(ReturnType(*method)(Args...), ClassType const* instance) {
        std::shared_ptr<Function> result = std::shared_ptr<Function>(new Function);

        //result->args = { Typer::Get<Args>()... };

        result->func = [method](std::list<Type> arguments_list) -> Type {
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
    static std::shared_ptr<Function> GetFunction(ReturnType(ClassType::* method)(Args...) const, ClassType const* instance) {
        std::shared_ptr<Function> result = std::shared_ptr<Function>(new Function);

        //result->args = { Typer::Get<Args>()... };

        std::function<ReturnType(Args...)> callable = [method, instance](Args... arguments) -> ReturnType {
            return (instance->*method)(arguments...);
            };

        result->func = [callable](std::list<Type> arguments_list) -> Type {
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
    static std::shared_ptr<Function> GetFunction(ReturnType(ClassType::* method)(Args...) const, ClassType* instance) {
        std::shared_ptr<Function> result = std::shared_ptr<Function>(new Function);

        //result->args = { Typer::Get<Args>()... };

        std::function<ReturnType(Args...)> callable = [method, instance](Args... arguments) -> ReturnType {
            return (instance->*method)(arguments...);
            };

        result->func = [callable](std::list<Type> arguments_list) -> Type {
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
    static std::shared_ptr<Function> GetFunction(ReturnType(ClassType::* method)(Args...), ClassType* instance) {
        std::shared_ptr<Function> result = std::shared_ptr<Function>(new Function);

        //result->args = { Typer::Get<Args>()... };

        std::function<ReturnType(Args...)> callable = [method, instance](Args... arguments) -> ReturnType {
            return (instance->*method)(arguments...);
            };

        result->func = [callable](std::list<Type> arguments_list) -> Type {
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
    static std::shared_ptr<Function> GetFunctionWithoutClass(ReturnType(ClassType::* method)(Args...)) {
        std::shared_ptr<Function> result = std::shared_ptr<Function>(new Function);

        //result->args = { Typer::Get<Args>()... };
        result->needClassPtr = true;

        std::function<ReturnType(Object*, Args...)> callable = [method](Object* instance, Args... arguments) -> ReturnType {
            return (dynamic_cast<ClassType*>(instance)->*method)(arguments...);
            };

        result->func = [callable](std::list<Type> arguments_list) -> Type
            {
                if (arguments_list.size() != 1 + sizeof...(Args)) {
                    throw std::invalid_argument("Number of arguments does not match");
                }

                auto arguments_tuple = [&arguments_list]() {
                    std::tuple<Object*, std::remove_cvref_t<Args>...> tuple;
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
    static std::shared_ptr<Function> GetFunction(ReturnType(*method)(Args...)) {
        std::shared_ptr<Function> result = std::shared_ptr<Function>(new Function);

        //result->args = { Typer::Get<Args>()... };

        result->func = [method](std::list<Type> arguments_list) -> Type {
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

    Type Apply(std::list<Type> args = {}) {
        return func(args);
    }

    const std::list<Typer>& GetTypeInfoArgs() {
        return args;
    }

    bool needClassPtr{ false };
private:
    Function() = default;

    std::function<Type(std::list<Type>)> func;
    std::list<Typer> args;
};



template<class T>
void Typer::FillConstructions()
{
    if constexpr (std::is_copy_constructible_v<T>) {
        _copy = [](void* ptr) -> Type
            {
                T* new_ptr = new T(*(T*)ptr);
                std::shared_ptr<void> new_s_ptr((void*)new_ptr, [](void* ppp) {T* p = (T*)ppp; delete p; });
                return Type(new_s_ptr, Typer::Get<T>());
            };
    }
    else if constexpr (std::is_default_constructible_v<T> && std::is_copy_assignable_v<T>) {
        _copy = [](void* ptr) -> Type
            {
                T* new_ptr = new T();
                (*new_ptr) = *(T*)ptr;
                std::shared_ptr<void> new_s_ptr((void*)new_ptr, [](void* ppp) {T* p = (T*)ppp; delete p; });
                return Type(new_s_ptr, Typer::Get<T>());
            };
    }
}

template<class T>
void Typer::FillRawPointer()
{
    // не поддерживается
}

template<class T> /////
void Typer::FillSharedPointer()
{
    if constexpr (concepts::_is_smart_pointer_object_base<T>) {
        _cast_to_object_ptr = [](void* ptr) {return std::dynamic_pointer_cast<Object>(*(T*)ptr); };
    }
    if constexpr (concepts::_is_smart_pointer_shared_object_base<T>) {
        _cast_to_shared_object_ptr = [](void* ptr) {return std::dynamic_pointer_cast<SharedObject_>(*(T*)ptr); };
        _reset_shared = [](void* ptr, std::shared_ptr<SharedObject_> new_ptr) {*(T*)ptr = std::dynamic_pointer_cast<T::element_type>(new_ptr); };
    }

    if constexpr (concepts::_is_smart_pointer_uuidobject_base<T>) {
        _to_json = [](void* ptr, Function*) { if (*(T*)ptr) return Json((*(T*)ptr)->GetUUID()); return Json(""); };

        if constexpr (!concepts::is_const_v<T>)
        {
            _from_json = [](void* ptr, Json js, Function* setter)
                {
                    if (js.is_null()) return;
                    std::string data = js;

                    if (UUIDObject::HasObjectByUUID(data)) {
                        needUpdateJsonPtrs.erase(ptr);
                        *(T*)ptr = std::dynamic_pointer_cast<T::element_type>(UUIDObject::GetObjectByUUID(data));
                    }
                    else {
                        needUpdateJsonPtrs[ptr].t = &Typer::Get<T>();
                        needUpdateJsonPtrs[ptr].data = js;
                        needUpdateJsonPtrs[ptr].setter = setter;
                    }
                };
        }
    }
    if constexpr (concepts::_is_smart_pointer_fileobject_base<T>)
    {
        _to_json = [](void* ptr, Function*) { if (*(T*)ptr) return Json((*(T*)ptr)->GetPath().u8string().c_str()); return Json(); };

        if constexpr (!concepts::is_const_v<T>)
        {
            _from_json = [](void* ptr, Json js, Function*)
                {
                    if (js.is_null()) return;
                    std::string raw = js;
                    std::u8string str(raw.begin(), raw.end());
                    *(T*)ptr = FileObject::LoadFileObject<T::element_type>(str);
                };
        }
    }
}

template<class T>
void Typer::FillWeakPointer()
{
    if constexpr (concepts::_is_smart_pointer_object_base<T>) {
        _cast_to_object_ptr = [](void* ptr) {return std::dynamic_pointer_cast<Object>(((T*)ptr)->lock()); };
    }
    if constexpr (concepts::_is_smart_pointer_shared_object_base<T>) {
        _cast_to_shared_object_ptr = [](void* ptr) {return std::dynamic_pointer_cast<SharedObject_>(((T*)ptr)->lock()); };
        _reset_shared = [](void* ptr, std::shared_ptr<SharedObject_> new_ptr) {*(T*)ptr = std::dynamic_pointer_cast<T::element_type>(new_ptr); };
    }

    if constexpr (concepts::_is_smart_pointer_uuidobject_base<T>) {
        _to_json = [](void* ptr, Function*) { if (!((T*)ptr)->expired()) return Json(((T*)ptr)->lock()->GetUUID()); return Json(""); };

        if constexpr (!concepts::is_const_v<T>)
        {
            _from_json = [](void* ptr, Json js, Function* setter)
                {
                    if (js.is_null()) return;
                    std::string data = js;

                    if (UUIDObject::HasObjectByUUID(data)) {
                        needUpdateJsonPtrs.erase(ptr);
                        *(T*)ptr = std::dynamic_pointer_cast<T::element_type>(UUIDObject::GetObjectByUUID(data));
                    }
                    else {
                        needUpdateJsonPtrs[ptr].t = &Typer::Get<T>();
                        needUpdateJsonPtrs[ptr].data = js;
                        needUpdateJsonPtrs[ptr].setter = setter;
                    }
                };
        }
    }
    if constexpr (concepts::_is_smart_pointer_fileobject_base<T>)
    {
        _to_json = [](void* ptr, Function*) { if (!((T*)ptr)->expired()) return Json(((T*)ptr)->lock()->GetPath().u8string().c_str()); return Json(); };

        if constexpr (!concepts::is_const_v<T>)
        {
            _from_json = [](void* ptr, Json js, Function*)
                {
                    if (js.is_null()) return;
                    std::string raw = js;
                    std::u8string str(raw.begin(), raw.end());
                    *(T*)ptr = FileObject::LoadFileObject<T::element_type>(str);
                };
        }
    }
}

template<class T>
void Typer::FillUniquePointer()
{
    // не поддерживается
}

template<class T> //////
void Typer::FillPair()
{
    _first = [](void* ptr) {return Type::GetType(((T*)ptr)->first); };
    _second = [](void* ptr) {return Type::GetType(((T*)ptr)->second); };
    _to_json = [](void* ptr, Function*) { return Json({ Typer::Get<T::first_type>()._to_json(&((T*)ptr)->first), Typer::Get<T::second_type>()._to_json(&((T*)ptr)->second) }); };
    if constexpr (!concepts::is_const_v<T>)
        _from_json = [](void* ptr, Json js, Function*)
        {
            Typer::Get<T::first_type>()._from_json(&((T*)ptr)->first, js[0]);
            Typer::Get<T::second_type>()._from_json(&((T*)ptr)->second, js[1]);
        };
}

template<class T>
void Typer::FillEnum()
{
    _to_json = [](void* ptr, Function*) { return Json((size_t) * (T*)ptr); };
    if constexpr (!concepts::is_const_v<T>)
        _from_json = [](void* ptr, Json js, Function*) { *(T*)ptr = (T)js; };
}

template<class T>
void Typer::FillChar()
{
    _to_json = [](void* ptr) { return Json(int(*(T*)ptr)); };
    if constexpr (concepts::is_char<T>() == concepts::CharType::ansi) {
        if constexpr (!concepts::is_const_v<T>)
            _from_json = [](void* ptr, Json js, Function*)
            {
                if (js.is_string())
                    *(T*)ptr = (T)std::stoi((std::string)js);
                else if (js.is_number())
                    *(T*)ptr = (T)(int)js;
            };
    }
}

template<class T>
void Typer::FillBool()
{
    _to_json = [](void* ptr, Function*) { return Json(*(T*)ptr); };
    if constexpr (!concepts::is_const_v<T>)
        _from_json = [](void* ptr, Json js, Function*)
        {
            if (js.is_string())
                *(T*)ptr = (T)std::stoi((std::string)js);
            else
                *(T*)ptr = js;
        };
}

template<class T>
void Typer::FillIntegral()
{
    _to_json = [](void* ptr, Function*) { return Json(*(T*)ptr); };
    if constexpr (!concepts::is_const_v<T>)
        _from_json = [](void* ptr, Json js, Function*)
        {
            if (js.is_string())
                *(T*)ptr = (T)std::stoll((std::string)js);
            else
                *(T*)ptr = js;
        };
}

template<class T>
void Typer::FillFloat()
{
    _to_json = [](void* ptr, Function* getter)
        {
            if (getter) {
                return Json(getter->Apply().Get<T>());
            }
            return Json(*(T*)ptr);
        };
    if constexpr (!concepts::is_const_v<T>)
        _from_json = [](void* ptr, Json js, Function* setter)
        {
            if (setter) {
                T vvv;
                if (js.is_string())
                    vvv = (T)std::stod((std::string)js);
                else
                    vvv = js;

                setter->Apply({ Type::GetType(vvv) });
                return;
            }

            if (js.is_string())
                *(T*)ptr = (T)std::stod((std::string)js);
            else
                *(T*)ptr = js;
        };
}

template<class T>
void Typer::FillString()
{
    _to_json = [](void* ptr, Function*) { return Json(_to_UTF8(*(T*)ptr).c_str()); };
    if constexpr (!concepts::is_const_v<T>)
    {
        _from_json = [](void* ptr, Json js, Function*)
            {
                auto raw = std::string(js);
                std::u8string str(raw.begin(), raw.end());
                if constexpr (concepts::is_string<T>() == concepts::CharType::ansi) {
                    *(T*)ptr = _to_ANSI(str);
                }
                else if constexpr (concepts::is_string<T>() == concepts::CharType::utf8) {
                    *(T*)ptr = str;
                }
                else if constexpr (concepts::is_string<T>() == concepts::CharType::utf16) {
                    *(T*)ptr = _to_UTF16(str);
                }
                else if constexpr (concepts::is_string<T>() == concepts::CharType::utf32) {
                    *(T*)ptr = _to_UTF32(str);
                }
                else if constexpr (concepts::is_string<T>() == concepts::CharType::wide) {
                    *(T*)ptr = _to_Wchar(str);
                }
            };
    }
}

template<class T>
void Typer::FillStringView()
{
    // не поддерживается
}

template<class T>
void Typer::FillToFromStringStream()
{
    if constexpr ((uint8_t)concepts::is_to_string_stream<T>() & (uint8_t)concepts::CharType::wide) {
        _to_json = [](void* ptr, Function* getter) { std::basic_stringstream<wchar_t> ss; ss << *(T*)ptr; return Json(ss.str().c_str()); };
        _from_json = [](void* ptr, Json js, Function*) {
            std::string raw = js;
            std::u8string str(raw.begin(), raw.end());
            std::basic_stringstream<wchar_t> ss(_to_Wchar(str));
            ss >> *(T*)ptr; };
    }
    else if constexpr ((uint8_t)concepts::is_to_string_stream<T>() & (uint8_t)concepts::CharType::utf8) {
        _to_json = [](void* ptr, Function* getter) { std::basic_stringstream<char8_t> ss; ss << *(T*)ptr; return Json(ss.str().c_str()); };
        _from_json = [](void* ptr, Json js, Function*) {
            std::string raw = js;
            std::u8string str(raw.begin(), raw.end());
            std::basic_stringstream<char8_t> ss(str);
            ss >> *(T*)ptr; };
    }
    else if constexpr ((uint8_t)concepts::is_to_string_stream<T>() & (uint8_t)concepts::CharType::utf16) {
        _to_json = [](void* ptr, Function* getter) { std::basic_stringstream<char16_t> ss; ss << *(T*)ptr; return Json(ss.str().c_str()); };
        _from_json = [](void* ptr, Json js, Function*) {
            std::string raw = js;
            std::u8string str(raw.begin(), raw.end());
            std::basic_stringstream<char16_t> ss(_to_UTF16(str));
            ss >> *(T*)ptr; };
    }
    else if constexpr ((uint8_t)concepts::is_to_string_stream<T>() & (uint8_t)concepts::CharType::utf32) {
        _to_json = [](void* ptr, Function* getter) { std::basic_stringstream<char32_t> ss; ss << *(T*)ptr; return Json(ss.str().c_str()); };
        _from_json = [](void* ptr, Json js, Function*) {
            std::string raw = js;
            std::u8string str(raw.begin(), raw.end());
            std::basic_stringstream<char32_t> ss(_to_UTF32(str));
            ss >> *(T*)ptr; };
    }
    else if constexpr ((uint8_t)concepts::is_to_string_stream<T>() & (uint8_t)concepts::CharType::ansi) {
        _to_json = [](void* ptr, Function* getter) { std::basic_stringstream<char> ss; ss << *(T*)ptr; return Json(ss.str().c_str()); };
        _from_json = [](void* ptr, Json js, Function*) {
            std::string raw = js;
            std::u8string str(raw.begin(), raw.end());
            std::basic_stringstream<char> ss(_to_ANSI(str));
            ss >> *(T*)ptr; };
    }
}

template<class T>
void Typer::FillIteratePair()
{
    //using T1orig = typename concepts::begin_value_type_t<T>::first_type;
    using T1 = std::remove_const_t<typename concepts::begin_value_type_t<T>::first_type>;
    using T2 = typename concepts::begin_value_type_t<T>::second_type;

    _to_json = [](void* ptr, Function*) {
        Json res;
        for (auto& u : *(T*)ptr) {
            std::string key;
            auto t = Typer::Get<T1>()._to_json(&u.first);
            if (t.is_string()) key = t;
            else {
                std::stringstream ss;
                ss << t;
                key = ss.str();
            }
            res[key] = Typer::Get<T2>()._to_json(&u.second);
        }
        return res;
        };
    if constexpr (!concepts::is_const_v<T>)
        _from_json = [](void* ptr, Json js, Function*)
        {
            *(T*)ptr = T();

            for (auto& it : js.items()) {
                T1 t1; T2 t2;
                Typer::Get<T1>()._from_json(&t1, Json::parse(it.key()));
                Typer::Get<T2>()._from_json(&t2, it.value());

                if constexpr (concepts::can_by_type_v<T, T1>) {
                    (*(T*)ptr)[t1] = t2;
                }
                else if constexpr (concepts::can_insert_pair_v<T, T1, T2>) {
                    (T*)ptr->insert({ t1, t2 });
                }
            }
        };
}

template<class T>
void Typer::FillIterateSingle()
{
    _to_json = [](void* ptr, Function*)
        {
            Json res;
            for (auto& u : *(T*)ptr) {
                res.push_back(Typer::Get<std::remove_reference_t<decltype(u)>>()._to_json(&u, 0));
            }
            return res;
        };
    if constexpr (!concepts::is_const_v<T>)
        _from_json = [](void* ptr, Json js, Function*)
        {
            *(T*)ptr = T();
            size_t i = 0;
            using T1 = typename concepts::begin_value_type_t<T>;
            for (auto& it : js) {
                T1 t1;
                Typer::Get<T1>()._from_json(&t1, it, 0);

                if constexpr (concepts::can_push_back_v<T, T1>) {
                    ((T*)ptr)->push_back(t1);
                }
                else if constexpr (concepts::can_insert_v<T, T1>) {
                    (*(T*)ptr)->insert(t1);
                }
                else if constexpr (concepts::can_by_index_v<T>) {
                    (*(T*)ptr)[i++] = t1;
                }
            }
        };
}
struct Image;

template<class T>
void Typer::FillObjectBased()
{
    //if constexpr(!concepts::is_const_v<T>)
        _cast_to_object = [](void* ptr) { return dynamic_cast<Object*>((std::remove_const_t<T>*)ptr); };

    _to_json = [](void* obj_ptr, Function*)
        {
            Object* ptr = (Object*)obj_ptr;
            Json res;
            std::function<void(std::shared_ptr<StaticClassInfo>)> rec_f = [&](std::shared_ptr<StaticClassInfo> sci) -> void
                {
                    for (auto u : sci->bases) {
                        rec_f(u.lock());
                    }
                    for (auto& u : sci->properties) {
                        if (u.type.type->is_none) continue;

                        if (u.type._getter) {
                            //auto casted_ptr = dynamic_cast<std::remove_const_t<T>*>(ptr);
                            res[u.name] = u.type._getter->Apply({ Type::GetType(ptr) }).ToJson();
                        }
                        else {
                            if (u.type.type->is_castable_to_object) {
                                res[u.name] = u.type.type->_to_json(u.type.type->_cast_to_object(u.getPtr(ptr)), 0);
                            }
                            else {
                                res[u.name] = u.type.type->_to_json(u.getPtr(ptr), 0);
                            }
                        }
                        //Type t = u.second(dynamic_cast<Object*>((std::remove_const_t<T>*)ptr));
                        //if (t.type.is_none) continue; // пропуск не сериализуемых типов
                        //res[u.first] = t.ToJson();
                    }
                };
            rec_f(ptr->GetStaticClassInfo());
    
            return res;
        };

    if constexpr (!concepts::is_const_v<T>)
        _from_json = [](void* obj_ptr, Json js, Function* setter)
        {
            Object* ptr = (Object*)obj_ptr;

            std::function<void(std::shared_ptr<StaticClassInfo>)> rec_f = [&](std::shared_ptr<StaticClassInfo> sci) -> void
                {
                    for (auto u : sci->bases) {
                        rec_f(u.lock());
                    }

                    for (auto& u : sci->properties) {
                        if (u.type.type->is_none) continue;
                        if (!js.contains(u.name)) continue;

                        if constexpr (std::is_default_constructible_v<T>) {
                            if (u.type._setter) {
                                Type copy = u.type.type->_copy(u.getPtr(ptr));
                                if (u.type.type->is_castable_to_object) {
                                    copy.type->_from_json(copy.ptr, js[u.name], 0);
                                }
                                else {
                                    copy.FromJson(js[u.name]);
                                }
                                //Type t = Type::GetType(temp);
                                //t.FromJson(js[u.name]);
                                //T* casted_ptr = dynamic_cast<T*>(ptr);
                                u.type._setter->Apply({ Type::GetType(ptr), copy });
                            }
                            else {
                                if (u.type.type->is_castable_to_object) {
                                    u.type.type->_from_json(u.type.type->_cast_to_object(u.getPtr(ptr)), js[u.name], 0);
                                }
                                else {
                                    u.type.type->_from_json(u.getPtr(ptr), js[u.name], 0);
                                }
                            }
                        }
                        else {
                            if (u.type.type->is_castable_to_object) {
                                u.type.type->_from_json(u.type.type->_cast_to_object(u.getPtr(ptr)), js[u.name], 0);
                            }
                            else {
                                u.type.type->_from_json(u.getPtr(ptr), js[u.name], 0);
                            }
                        }
                    }
                };
            rec_f(ptr->GetStaticClassInfo());
        };
}