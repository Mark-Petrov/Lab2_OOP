#include "BitString.h"
#include <algorithm>
#include <cstring>

void BitString::validateBit(unsigned char bit) const {
    if (bit != 0 && bit != 1) {
        throw std::invalid_argument("Бит должен быть 0 или 1");
    }
}

void BitString::copyFrom(const BitString& other) {
    size = other.size;
    data = new unsigned char[size];
    std::copy(other.data, other.data + size, data);
}

void BitString::moveFrom(BitString&& other) noexcept {
    size = other.size;
    data = other.data;
    other.size = 0;
    other.data = nullptr;
}

BitString::BitString() : size(0), data(nullptr) {}

BitString::BitString(const size_t& n, unsigned char value) : size(n) {
    validateBit(value);
    data = new unsigned char[size];
    std::fill(data, data + size, value);
}

BitString::BitString(const std::initializer_list<unsigned char>& list) : size(list.size()) {
    data = new unsigned char[size];
    size_t i = 0;
    for (unsigned char bit : list) {
        validateBit(bit);
        data[i++] = bit;
    }
}

BitString::BitString(const std::string& str) : size(str.length()) {
    data = new unsigned char[size];
    for (size_t i = 0; i < size; ++i) {
        char c = str[i];
        if (c == '0') data[i] = 0;
        else if (c == '1') data[i] = 1;
        else throw std::invalid_argument("Строка может содержать только из 0 или 1");
    }
}

BitString::BitString(const BitString& other) {
    copyFrom(other);
}

BitString::BitString(BitString&& other) noexcept {
    moveFrom(std::move(other));
}

BitString BitString::removeLeadingZeros() const {
    size_t start = 0;
    while (start < size && data[start] == 0) {
        start++;
    }
    if (start == size) {
        return BitString(1, 0); // строка "0"
    }
    size_t newSize = size - start;
    BitString result;
    result.size = newSize;
    result.data = new unsigned char[newSize];
    std::copy(data + start, data + size, result.data);
    return result;
}

BitString::~BitString() noexcept {
    delete[] data;
}

size_t BitString::getSize() const noexcept {
    return size;
}

std::string BitString::toString() const {
    std::string result;
    for (size_t i = 0; i < size; ++i) {
        result += (data[i] == 0) ? '0' : '1';
    }
    return result;
}

BitString BitString::logicalAnd(const BitString& other) const {
    if (size != other.size) {
        throw std::invalid_argument("Для данной операции размеры строк должны быть одинаковыми");
    }
    
    BitString result(size);
    for (size_t i = 0; i < size; ++i) {
        result.data[i] = data[i] & other.data[i];
    }
    return result;
}

BitString BitString::logicalOr(const BitString& other) const {
    if (size != other.size) {
        throw std::invalid_argument("Для данной операции размеры строк должны быть одинаковыми");
    }
    
    BitString result(size);
    for (size_t i = 0; i < size; ++i) {
        result.data[i] = data[i] | other.data[i];
    }
    return result;
}

BitString BitString::logicalXor(const BitString& other) const {
    if (size != other.size) {
        throw std::invalid_argument("Для данной операции размеры строк должны быть одинаковыми");
    }
    
    BitString result(size);
    for (size_t i = 0; i < size; ++i) {
        result.data[i] = data[i] ^ other.data[i];
    }
    return result;
}

BitString BitString::logicalNot() const {
    BitString result(size);
    for (size_t i = 0; i < size; ++i) {
        result.data[i] = (data[i] == 0) ? 1 : 0;
    }
    return result;
}