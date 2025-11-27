#pragma once
#include <Windows.h>
#include <optional>
#include <unordered_map>
#include <string>

extern HANDLE hGame;

template<typename T>
T RPM(uintptr_t address)
{
    T buffer {};
    ReadProcessMemory(hGame, reinterpret_cast<LPCVOID>( address ), &buffer, sizeof(T), nullptr);
    return buffer;
}

template<typename T>
bool RPM(uintptr_t address, T& outBuffer)
{
    SIZE_T bytesRead = 0;
    return ReadProcessMemory(hGame, reinterpret_cast<LPCVOID>( address ), &outBuffer, sizeof(T), &bytesRead)
        && bytesRead == sizeof(T);
}

template<>
inline float* RPM<float*>(uintptr_t address)
{
    static float buffer[16] {};
    ReadProcessMemory(hGame, reinterpret_cast<LPCVOID>( address ), &buffer, sizeof(buffer), nullptr);
    return buffer;
}

template<typename T>
bool RPM(uintptr_t address, T* outBuffer, size_t count)
{
    SIZE_T bytesRead = 0;
    BOOL result = ReadProcessMemory(hGame, reinterpret_cast<LPCVOID>( address ), outBuffer, sizeof(T) * count, &bytesRead);

    return result && bytesRead == sizeof(T) * count;
}

template<typename T>
void WPM(uintptr_t address, const T& value)
{
    WriteProcessMemory(hGame, reinterpret_cast<LPVOID>( address ), &value, sizeof(T), nullptr);
}

inline void WPM(uintptr_t address, const BYTE* buffer, size_t size)
{
    WriteProcessMemory(hGame, reinterpret_cast<LPVOID>( address ), buffer, size, nullptr);
}

//struct RTTICompleteObjectLocator
//{
//    uint32_t signature;
//    uint32_t offset;
//    uint32_t cdOffset;
//    uint32_t pointerTypeDescriptor;
//    uint32_t pointerClassDescriptor;
//};
//
//struct TypeDescriptorLocal
//{
//    uint32_t pointerVFTable;
//    uint32_t reserve;
//    char name[128];
//};
//
//std::unordered_map<uint32_t, std::string> classNameCache;
//
//std::string DemangleMSVC(const std::string& mangled)
//{
//    if (mangled.rfind(".?AV") == 0 && mangled.size() > 6 && mangled.substr(mangled.size() - 2) == "@@")
//    {
//        return mangled.substr(4, mangled.size() - 6);
//    }
//
//    return mangled;
//}
//
//std::string GetClassNameFromObject(uint32_t address)
//{
//    uint32_t vptr = RPM<uint32_t>(address);
//
//    if (!vptr) return "";
//
//    auto it = classNameCache.find(vptr);
//
//    if (it != classNameCache.end()) return it->second;
//
//    uint32_t completeObjectLocatorPointer = RPM<uint32_t>(vptr - 4);
//
//    if (!completeObjectLocatorPointer) return "";
//
//    RTTICompleteObjectLocator completeObjectLocator = RPM<RTTICompleteObjectLocator>(completeObjectLocatorPointer);
//
//    if (!completeObjectLocator.pointerTypeDescriptor) return "";
//
//    TypeDescriptorLocal typeDescriptor = RPM<TypeDescriptorLocal>(completeObjectLocator.pointerTypeDescriptor);
//
//    std::string mangled(typeDescriptor.name);
//    std::string demangled = DemangleMSVC(mangled);
//
//    classNameCache[vptr] = demangled;
//
//    return demangled;
//}