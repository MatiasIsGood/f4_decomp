#include "f4_common.h"

class NiString;
char* FUN_142974ff0(const char* string) throw();          // NiString::AllocateAndCopy
void FUN_1429735b0(NiString* string, const char* other);  // NiString::Concatenate(const char*)

// Gamebryo's reference-counted string: the handle points at the characters, the length is stored just before them.
// src: Gamebryo (NiString)
class NiString {
public:
    NiString(const char* string)
    {
        m_kHandle = FUN_142974ff0(string);
        CalcLength();
    }

    void CalcLength()
    {
        if (m_kHandle)
            ((size_t*)m_kHandle)[-1] = strlen(m_kHandle);
    }

    void Concatenate(const NiString& other) { FUN_1429735b0(this, other.m_kHandle); }

    char* m_kHandle;
};

// src: Gamebryo (NiString.cpp operator+)
NiString operator+(const char* left, const NiString& right)
{
    NiString result(left);
    result.Concatenate(right);
    return result;
}
