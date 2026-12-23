#include <string>

std::string& FUN_140262be0(std::string*, size_t, size_t);
std::string& FUN_1409ff5b0(std::string*, size_t, size_t, const char*, size_t);

namespace std {
template<> inline string& string::erase(size_t offset, size_t count)
{
    return FUN_140262be0(this, offset, count);
}
template<> inline string& string::replace(size_t offset, size_t count, const char* source, size_t length)
{
    return FUN_1409ff5b0(this, offset, count, source, length);
}
}

// src: PC_PDB_2019 0x1409ff160
template std::string& std::string::replace(std::string::const_iterator _First, std::string::const_iterator _Last, std::string::iterator _First2, std::string::iterator _Last2);
