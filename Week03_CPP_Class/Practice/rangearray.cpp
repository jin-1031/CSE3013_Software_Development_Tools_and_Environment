#include "RangeArray.h"
#include <climits>
#include <stdexcept>

static int rangeLength(int low, int high) {
    long long size = (long long)high - low + 1;
    if (size <= 0 || size > INT_MAX) throw std::invalid_argument("Invalid range");
    return (int)size;
}

RangeArray::RangeArray(int i, int j) : Array(rangeLength(i, j)), low(i), high(j) {}
RangeArray::~RangeArray() = default;
int RangeArray::baseValue() { return low; }
int RangeArray::endValue() { return high; }

int& RangeArray::operator[](int i) {
    if (i < low || i > high) throw std::out_of_range("Array bound error!");
    return Array::operator[](i - low);
}

int RangeArray::operator[](int i) const {
    if (i < low || i > high) throw std::out_of_range("Array bound error!");
    return Array::operator[](i - low);
}
