#include <utility>
#include "str.h"
#include <cstring>
#include <stdexcept>
#include <climits>

Str::Str(int length) : capacity(length) {
    if (length < 0) throw std::invalid_argument("Negative length");
    str = new char[(size_t)capacity + 1]();
}

Str::Str(const char *text) : str(nullptr), capacity(0) { *this = text; }
Str::Str(const Str& other) : Str(other.capacity) {
    std::memcpy(str, other.str, (size_t)capacity + 1);
}
Str::~Str() { delete[] str; }
int Str::length() const { return static_cast<int>(std::strlen(str)); }
char *Str::contents() { return str; }
const char *Str::contents() const { return str; }

int Str::compare(const char *text) const {
    if (!text) throw std::invalid_argument("Null string");
    return std::strcmp(str, text);
}
int Str::compare(const Str& other) const { return compare(other.str); }

Str& Str::operator=(const char *text) {
    if (!text) throw std::invalid_argument("Null string");
    size_t size = std::strlen(text);
    if (size > INT_MAX) throw std::length_error("String too long");
    // 입력이 현재 문자열의 일부일 수 있으므로 복사 후 기존 공간을 해제한다.
    char *copy = new char[size + 1];
    std::memcpy(copy, text, size + 1);
    delete[] str;
    str = copy;
    capacity = (int)size;
    return *this;
}

Str& Str::operator=(const Str& other) {
    if (this != &other) {
        Str copy(other);
        std::swap(str, copy.str);
        std::swap(capacity, copy.capacity);
    }
    return *this;
}
