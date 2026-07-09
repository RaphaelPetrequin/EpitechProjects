#pragma once

#include <string>
#include <iostream>
#include <cstdlib>

class DroidMemory
{
    private:
        size_t _fingerprint;  // The memory's fingerprint (ID)
        size_t _exp;          // Experience acquired

    public:
        DroidMemory(size_t fingerprint = rand(), size_t exp = 0);

        size_t getFingerprint() const;
        size_t getExp() const;
        void setFingerprint(size_t fingerprint);
        void setExp(size_t exp);

        DroidMemory& operator<<(const DroidMemory &other);
        DroidMemory& operator>>(DroidMemory &other) const;
        DroidMemory& operator+=(const DroidMemory &other);
        DroidMemory& operator+=(size_t exp);
        DroidMemory operator+(const DroidMemory& other) const;
        DroidMemory operator+(size_t exp) const;
};

std::ostream& operator<<(std::ostream& os, const DroidMemory& memory);
