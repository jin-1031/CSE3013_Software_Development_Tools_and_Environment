#pragma once

class Str {
    char *str;
    int capacity;
public:
    Str(int length);
    Str(const char *text);
    Str(const Str& other);
    ~Str();
    int length() const;
    char *contents();
    const char *contents() const;
    int compare(const char *text) const;
    int compare(const Str& other) const;
    Str& operator=(const char *text);
    Str& operator=(const Str& other);
};
