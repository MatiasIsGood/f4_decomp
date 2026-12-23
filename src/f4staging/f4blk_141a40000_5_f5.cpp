// src/f4staging/f4blk_141a40000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a45290
namespace f4m_141a45290 {
namespace hkbInternal
{
struct lua_State;
struct hksInstruction
{
    unsigned int code;
};
namespace hks
{
struct HashTable;
// hkbInternal::hks::endianSwap (0x141a1e050)
static void FUN_141a1e050(void* data, unsigned __int64 size)
{
    unsigned char* p = static_cast<unsigned char*>(data);
    unsigned char c;
    switch (size)
    {
    case 8:
        c = p[0]; p[0] = p[7]; p[7] = c;
        c = p[1]; p[1] = p[6]; p[6] = c;
        c = p[2]; p[2] = p[5]; p[5] = c;
        c = p[3]; p[3] = p[4]; p[4] = c;
        break;
    case 4:
        c = p[0]; p[0] = p[3]; p[3] = c;
        c = p[1]; p[1] = p[2]; p[2] = c;
        break;
    case 2:
        c = p[0]; p[0] = p[1]; p[1] = c;
        break;
    }
}


class BytecodeWriter
{
protected:
    void dumpSize(unsigned __int64 size);
    void dumpBlock(const void* block, unsigned __int64 size);
    void writeAlignmentBytes();

    template <class T>
    void dumpScalar(T value)
    {
        dumpBlock(&value, sizeof(T));
    }

    template <class T>
    void dumpVector(const T* vector, unsigned __int64 numElements, int align);

    lua_State* m_state;
    void* m_writer;
    void* m_writerData;
    const int m_stripLevel;
    int m_swapEndian;
    int m_status;
    HashTable* m_prototypesTable;
    int m_seenPrototypes;
    BytecodeWriter* m_gcPrev;
    unsigned __int64 m_offset;
};

// src: PC_PDB_2019 0x141a45290
template <>
void BytecodeWriter::dumpVector<hksInstruction>(const hksInstruction* vector, unsigned __int64 numElements, int align)
{
    dumpSize(numElements);
    if (align)
        writeAlignmentBytes();
    if (m_swapEndian)
    {
        for (; numElements; --numElements, ++vector)
        {
            hksInstruction toWrite = *vector;
            FUN_141a1e050(&toWrite, sizeof(toWrite));
            dumpScalar(toWrite);
        }
    }
    else
    {
        dumpBlock(vector, numElements * sizeof(hksInstruction));
    }
}
}
}
}   // namespace f4m_141a45290
