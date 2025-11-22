#pragma once
#include <Engine/Localization/Converter.hpp>
#include <string>
#include <ostream>
#include <istream>

class MultyText;

// обертка над std::string
// хранит все символы ASCII + текущую кодовую страницу
class ENGINE_API Text {
    std::string m_string;
    friend MultyText;
public:
    // Конструкторы
    Text() = default;

    Text(const std::string& str) : m_string(str) {}
    explicit Text(const std::u8string& str) : m_string(to_short(str)) {}
    explicit Text(const std::wstring& str) : m_string(to_short(str)) {}
    explicit Text(const std::u16string& str) : m_string(to_short(str)) {}
    explicit Text(const std::u32string& str) : m_string(to_short(str)) {}
    explicit Text(const MultyText& txt);

    Text(const char* str) : m_string(str) {}
    explicit Text(const char8_t* str) : m_string(to_short(str)) {}
    explicit Text(const wchar_t* str) : m_string(to_short(str)) {}
    explicit Text(const char16_t* str) : m_string(to_short(str)) {}
    explicit Text(const char32_t* str) : m_string(to_short(str)) {}

    Text(char str) : m_string(1, str) {}

    // Преобразования
    operator std::string() const;

    // Методы работы со строкой

    // Возвращает подстроку с позиции pos длиной len
    Text substr(size_t pos, size_t len = std::string::npos) const;

    // Ищет первое вхождение строки str начиная с позиции pos
    size_t find(const Text& str, size_t pos = 0) const;

    // Ищет первое вхождение строки str начиная с конца
    size_t rfind(const Text& str) const;

    // Заменяет часть строки начиная с позиции pos длиной len на строку str
    void replace(size_t pos, size_t len, const Text& str);

    // Проверяет, начинается ли строка с префикса str
    bool starts_with(const Text& str) const;

    // Проверяет, заканчивается ли строка суффиксом str
    bool ends_with(const Text& str) const;

    // Очищает строку
    void clear();

    // Проверяет, пуста ли строка
    bool empty() const;

    // Возвращает размер строки
    size_t size() const;

    // Возвращает символ по индексу с проверкой границ
    char at(size_t ind) const;

    const char& operator[](size_t ind) const;
    char& operator[](size_t ind);

    // Возвращает ссылку на первый символ строки
    char& front();

    // Возвращает ссылку на последний символ строки
    char& back();

    // Добавляет символ в конец строки
    void push_back(char ch);

    // Удаляет последний символ строки
    void pop_back();

    // Изменяет размер строки
    void resize(size_t newSize, char fill = '\0');

    // Меняет содержимое двух строк
    void swap(Text& other);

    // Добавляет строку str к текущей
    void append(const Text& str);

    // Сравнивает текущую строку с другой
    int compare(const Text& str) const;

    constexpr std::string& string() noexcept {
        return m_string;
    }

    constexpr const std::string& string() const noexcept {
        return m_string;
    }

    const std::string u8string() const noexcept {
        auto _str = _to_UTF8(m_string);
        return std::string(_str.begin(), _str.end());
    }

    constexpr const char* c_str() const noexcept {
        return m_string.c_str();
    }

    // Перегрузка операторов ввода/вывода
    friend std::ostream& operator<<(std::ostream& os, const Text& text);
    friend std::basic_ostream<char8_t>& operator<<(std::basic_ostream<char8_t>& wos, const Text& text);
    friend std::istream& operator>>(std::istream& is, Text& text);
    friend std::basic_istream<char8_t>& operator>>(std::basic_istream<char8_t>& wis, Text& text);

    Text operator+(const Text& other) const;
    Text& operator+=(const Text& other);
    bool operator==(const Text& other) const;
    bool operator!=(const Text& other) const;
    bool operator <(const Text& other) const;

private:
    static std::u8string to_wide(std::string str) {
        return _to_UTF8(str);
    }

    static std::string to_short(std::u8string wstr) {
        return _to_ANSI(wstr);
    }

    static std::string to_short(std::u16string wstr) {
        return _to_ANSI(wstr);
    }

    static std::string to_short(std::u32string wstr) {
        return _to_ANSI(wstr);
    }

    static std::string to_short(std::wstring wstr) {
        return _to_ANSI(wstr);
    }
};


namespace std {
    template <>
    struct hash<Text> {
        std::size_t operator()(const Text& text) const {
            return hash<std::string>()(text.string());
        }
    };
}

extern std::ostream& operator<<(std::ostream& os, const Text& text);
extern std::basic_ostream<char8_t>& operator<<(std::basic_ostream<char8_t>& wos, const Text& text);
extern std::istream& operator>>(std::istream& is, Text& text);
extern std::basic_istream<char8_t>& operator>>(std::basic_istream<char8_t>& wis, Text& text);