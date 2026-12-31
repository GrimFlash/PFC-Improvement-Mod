#pragma once
#include <string>
#include <Windows.h>
#include <cstdint>
#include <cstring>

#define SAFE_RELEASE(x) if( x ) { (x)->Release(); (x) = NULL; }
#define SAFE_DELETE(x) if( x ) { delete(x); (x) = NULL; }
#define SAFE_DELETE_ARRAY(x) if( x ) { delete [] (x); (x) = NULL; }
#define SHOWERROR(s,f,l) char buf[1024]; sprintf( buf, "File: %s\nLine: %d\n%s",f,l,s); MessageBox( 0, buf, "Error", 0 );
#define SHOWERROR_W(s,f,l) wchar_t buf[1024]; wsprintf(buf, L"File: %s\nLine: %d\n%s",f,l,s); MessageBox(0, buf, L"Error", 0);

#define nameof(symbol) #symbol

bool utils_WriteFile(const char* path, void* inBuffer, unsigned long bufferSize, bool binaryFile = false, bool append = false);
bool utils_ReadFile(const char* path, void* outBuffer, unsigned long bufferSize, bool binaryFile = false);

std::string utf16_to_utf8(const std::wstring& wstr);
int SafeDereferencePtr(int* ptr);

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