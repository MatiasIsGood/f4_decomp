// src/f4staging/f4blk_141b00000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>

// @f4 0x141b0a650
namespace f4m_141b0a650 {
class BSByteBuffer
{
public:
    void* __vfptr;
    char pad0[8];
    float ExpansionFactor;
    char pad1[4];
    unsigned char* pData;
    unsigned __int64 Capacity;
    unsigned __int64 Offset;

    bool Write(std::function<void (unsigned char*, unsigned __int64, unsigned __int64&)> aSource, unsigned __int64 aSize);

private:
    void HandleExpansion(unsigned __int64 aSize);
};

// src: PC_PDB_2019 0x141b0a650
bool BSByteBuffer::Write(std::function<void (unsigned char*, unsigned __int64, unsigned __int64&)> aSource, unsigned __int64 aSize)
{
    HandleExpansion(aSize);
    unsigned __int64 written = 0;
    unsigned __int64 readCount;
    if (aSize)
    {
        do
        {
            unsigned __int64 remaining = aSize - written;
            unsigned char* destination = pData + Offset;
            aSource(destination, remaining, readCount);
            if (readCount == 0)
                break;
            Offset += readCount;
            written += readCount;
        } while (written < aSize);
    }
    return written >= aSize;
}
}   // namespace f4m_141b0a650
