#ifndef BITSTRING_H
#define BITSTRING_H

#include <stdexcept>
#include <string>
#include <initializer_list>
#include <algorithm>
#include <memory>

class BitString {
private:
    unsigned char* data;
    size_t size;
    
    void validateBit(unsigned char bit) const;
    void copyFrom(const BitString& other);
    void moveFrom(BitString&& other) noexcept;
    void ensureSameSize(const BitString& other, const std::string& operation) const;
    BitString removeLeadingZeros() const;

public:
    BitString();
    BitString(const size_t& n, unsigned char value = 0);
    BitString(const std::initializer_list<unsigned char>& list);
    BitString(const std::string& str);
    BitString(const BitString& other);
    BitString(BitString&& other) noexcept;
    ~BitString() noexcept;

    // Удаляем операторы присваивания для иммутабельности
    BitString& operator=(const BitString& other) = delete;
    BitString& operator=(BitString&& other) = delete;

    size_t getSize() const noexcept;
    std::string toString() const;

    // Битвые операции
    BitString logicalAnd(const BitString& other) const;
    BitString logicalOr(const BitString& other) const;
    BitString logicalXor(const BitString& other) const;
    BitString logicalNot() const;

    // Арифметические операции
    BitString add(const BitString& other) const;
    BitString subtract(const BitString& other) const;

    // Операции сравнения
    bool equals(const BitString& other) const;
    bool lessThan(const BitString& other) const;
    bool greaterThan(const BitString& other) const;
};

#endif