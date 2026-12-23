// src/f4staging/f4blk_142420000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142425ea0
namespace f4m_142425ea0 {
extern "C" const unsigned char DAT_142ee9a08[];

namespace Scaleform {
template <class T, int PageShift, int PageTableIncrement, int Stat>
class ArrayPagedLH_POD {
public:
    const T& operator[](size_t index) const
    {
        return Pages[index >> PageShift][index & ((size_t(1) << PageShift) - 1)];
    }

private:
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    void* pHeap;
    T** Pages;
};

namespace GFx {
template <class Container>
class PathDataDecoder {
public:
    unsigned int ReadUInt30(unsigned int position, unsigned int* value) const;

    unsigned int ReadRawEdge(unsigned int position, unsigned char* output) const
    {
        unsigned char header = (*Data)[position++];
        *output++ = header;
        const unsigned int extraBytes = DAT_142ee9a08[header & 0xF];
        for (unsigned int i = 0; i < extraBytes; ++i)
            *output++ = (*Data)[position++];
        return extraBytes + 1;
    }

private:
    const Container* Data;
};

class FontCompactor {
public:
    unsigned long ComputePathHash(unsigned int position) const;

private:
    char fontState[0x18];
    PathDataDecoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261>> Decoder;
};

// src: PC_PDB_2019 0x142425ea0
unsigned long FontCompactor::ComputePathHash(unsigned int position) const
{
    unsigned int packedCount;
    unsigned long hash = 0;
    position += Decoder.ReadUInt30(position, &packedCount);
    unsigned int edgeCount = packedCount >> 1;
    while (edgeCount) {
        --edgeCount;
        unsigned char edge[16];
        const unsigned int edgeSize = Decoder.ReadRawEdge(position, edge);
        position += edgeSize;
        for (unsigned int i = 0; i < edgeSize; ++i)
            hash = (hash * 33) ^ edge[i];
    }
    return hash;
}
}
}
}   // namespace f4m_142425ea0
