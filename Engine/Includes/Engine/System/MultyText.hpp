#pragma once
#include <Engine/System/Converter.hpp>
#include <string>
#include <ostream>
#include <istream>

class Text;

// обертка над std::u32string
// хранит все символы любого языка
class MultyText {
    std::u32string m_string;
    friend Text;
public:
    // Конструкторы
    MultyText() = default;

    MultyText(const std::u32string& wstr) : m_string(wstr) {}
    MultyText(const std::wstring& wstr) : m_string(to_wide(wstr)) {}
    explicit MultyText(const std::u16string& wstr) : m_string(to_wide(wstr)) {}
    explicit MultyText(const std::u8string& wstr) : m_string(to_wide(wstr)) {}
    explicit MultyText(const std::string& str) : m_string(to_wide(str)) {}
    explicit MultyText(const Text& str);

    MultyText(const char32_t* wstr) : m_string(wstr) {}
    MultyText(const wchar_t* str) : m_string(to_wide(str)) {}
    explicit MultyText(const char16_t* str) : m_string(to_wide(str)) {}
    explicit MultyText(const char8_t* str) : m_string(to_wide(str)) {}
    explicit MultyText(const char* str) : m_string(to_wide(str)) {}

    MultyText(char str) : m_string(to_wide(std::string(1, str))) {}

    // Преобразования
    operator std::u32string() const;

    // Методы работы со строкой

    // Возвращает подстроку с позиции pos длиной len
    MultyText substr(size_t pos, size_t len = std::u32string::npos) const;

    // Ищет первое вхождение строки str начиная с позиции pos
    size_t find(const MultyText& str, size_t pos = 0) const;

    // Заменяет часть строки начиная с позиции pos длиной len на строку str
    void replace(size_t pos, size_t len, const MultyText& str);

    // Проверяет, начинается ли строка с префикса str
    bool starts_with(const MultyText& str) const;

    // Проверяет, заканчивается ли строка суффиксом str
    bool ends_with(const MultyText& str) const;

    // Очищает строку
    void clear();

    // Проверяет, пуста ли строка
    bool empty() const;

    // Возвращает размер строки
    size_t size() const;

    // Возвращает символ по индексу с проверкой границ
    char32_t at(size_t ind) const;

    const char32_t& operator[](size_t ind) const;
    char32_t& operator[](size_t ind);

    // Возвращает ссылку на первый символ строки
    char32_t& front();

    // Возвращает ссылку на последний символ строки
    char32_t& back();

    // Добавляет символ в конец строки
    void push_back(char32_t ch);

    // Удаляет последний символ строки
    void pop_back();

    // Изменяет размер строки
    void resize(size_t newSize, char32_t fill = U'\0');

    // Меняет содержимое двух строк
    void swap(MultyText& other);

    // Добавляет строку str к текущей
    void append(const MultyText& str);

    // Сравнивает текущую строку с другой
    int compare(const MultyText& str) const;

    // Перегрузка операторов
    friend std::basic_ostream<char8_t>& operator<<(std::basic_ostream<char8_t>& wos, const MultyText& text);
    friend std::basic_ostream<char32_t>& operator<<(std::basic_ostream<char32_t>& wos, const MultyText& text);
    friend std::basic_istream<char8_t>& operator>>(std::basic_istream<char8_t>& wis, MultyText& text);
    friend std::basic_istream<char32_t>& operator>>(std::basic_istream<char32_t>& wis, MultyText& text);

    MultyText operator+(const MultyText& other) const;
    MultyText& operator+=(const MultyText& other);
    bool operator==(const MultyText& other) const;
    bool operator!=(const MultyText& other) const;

private:
    static std::u32string to_wide(std::string str) {
        return ANSI_to_UTF32(str);
    }
    static std::u32string to_wide(std::u8string str) {
        return UTF8_to_UTF32(str);
    }
    static std::u32string to_wide(std::u16string str) {
        return UTF16_to_UTF32(str);
    }
    static std::u32string to_wide(std::wstring str) {
        return UTF16_to_UTF32(str);
    }

    static std::string to_string(std::u32string wstr) {
        return UTF32_to_ANSI(wstr);
    }
    static std::u8string to_u8string(std::u32string wstr) {
        return UTF32_to_UTF8(wstr);
    }
    static std::u16string to_u16string(std::u32string wstr) {
        return UTF32_to_UTF16(wstr);
    }
};

extern std::basic_ostream<char8_t>& operator<<(std::basic_ostream<char8_t>& wos, const MultyText& text);
extern std::basic_ostream<char32_t>& operator<<(std::basic_ostream<char32_t>& wos, const MultyText& text);
extern std::basic_istream<char8_t>& operator>>(std::basic_istream<char8_t>& wis, MultyText& text);
extern std::basic_istream<char32_t>& operator>>(std::basic_istream<char32_t>& wis, MultyText& text);