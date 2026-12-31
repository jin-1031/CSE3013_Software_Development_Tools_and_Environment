#include "Array.h"
#include <iostream>
#include <stdexcept>

Array::Array(int size) : len(size) {
    if (size < 0) throw std::invalid_argument("Negative array size");
    data.resize(size);
}

int Array::length() const { return len; }

int& Array::operator[](int i) { return data.at(i); }

int Array::operator[](int i) const { return data.at(i); }

void Array::print() {
    std::cout << "[";
    for (int value : data) std::cout << " " << value;
    std::cout << "]\n";
}
