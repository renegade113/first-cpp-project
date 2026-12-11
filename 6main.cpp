#include <cstring>
#include <iomanip>
#include <iostream>

template <typename T>
T readNumber(const unsigned char* source) {
    // Копируем байты, так как исходное число может лежать по невыровненному адресу.
    alignas(T) unsigned char bytes[sizeof(T)];
    void* start = std::memcpy(bytes, source, sizeof(T));
    return *reinterpret_cast<const T*>(start);
}

int main() {
    static_assert(sizeof(short) == 2 && sizeof(float) == 4 && sizeof(long long) == 8);
    const unsigned char data[] = {
        0xBE, 0x00, 0x00, 0x00, 0x08, 0x41, 0x6F, 0xFF,
        0xB9, 0xC6, 0x98, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x92, 0xC1
    };

    std::cout << std::fixed << std::setprecision(2);
    std::cout << readNumber<short>(data) << '\n';
    std::cout << readNumber<float>(data + 2) << '\n';
    std::cout << readNumber<short>(data + 6) << '\n';
    std::cout << readNumber<long long>(data + 8) << '\n';
    std::cout << readNumber<float>(data + 16) << '\n';
}
