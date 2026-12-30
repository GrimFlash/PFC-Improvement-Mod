#pragma once
#include <windows.h>
#include <cstdint>
#include <cstring>

namespace mem
{
    /**
     * @return Address of the exe base
     */
    inline std::uint8_t *ExeBase()
    {
        return reinterpret_cast<std::uint8_t *>(GetModuleHandleW(nullptr));
    }

    /**
     * @brief Reads a T at base + offset
     */
    template <class T>
    T Read(const void *base, std::uintptr_t offset)
    {
        T value;
        std::memcpy(&value, static_cast<const std::uint8_t *>(base) + offset, sizeof(T));
        return value;
    }

    /**
     * @brief Writes a T at base + offset
     */
    template <class T>
    void Write(void *base, std::uintptr_t offset, const T &value)
    {
        std::memcpy(static_cast<std::uint8_t *>(base) + offset, &value, sizeof(T));
    }
}