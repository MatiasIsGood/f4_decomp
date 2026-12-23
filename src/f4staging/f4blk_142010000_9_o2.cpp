// src/f4staging/f4blk_142010000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x142019520
namespace f4m_142019520 {
struct Layout_142019520 {
    uint8_t unk00[0x40];
    uint32_t field40;   
    uint8_t unk44[0x0c];
    uint32_t field50;   
    uint8_t unk54[0x34];
    uint32_t field88;   
};

uint32_t FUN_142019520(const Layout_142019520* self)
{
    uint32_t a = self->field50;
    uint32_t b = self->field88;
    uint64_t r8 = (uint64_t)b + 0x30;
    r8 = a + r8 * 2;
    uint32_t d = self->field40;
    return (uint32_t)(d + r8 * 2);
}
}   // namespace f4m_142019520

// @f4 0x142019980
namespace f4m_142019980 {
class hkaAnimation:public hkReferencedObject { public: unsigned __int64 field10,field18,field20,field28,field30; };
struct OffsetPair { unsigned short low,high; };
class hkaPredictiveCompressedAnimation:public hkaAnimation {
public:
 hkArray<unsigned char,hkContainerHeapAllocator> m_compressedData;
 hkArray<unsigned short,hkContainerHeapAllocator> m_intData;
 int m_intArrayOffsets[9];
 void getCompressedDataOffset(unsigned int frame,unsigned int& start,unsigned int& end) const;
 template<class Index> unsigned int readOffset(Index index) const {
  const OffsetPair* pairs=reinterpret_cast<const OffsetPair*>(m_intData.begin()+m_intArrayOffsets[0]);
  return (static_cast<unsigned int>(pairs[index].high)<<16) | pairs[index].low;
 }
};
// src: PC_PDB_2019 0x142019980
void hkaPredictiveCompressedAnimation::getCompressedDataOffset(unsigned int frame,unsigned int& start,unsigned int& end) const {
 start=0;
 unsigned int block=frame/15;
 if(block) start=readOffset(static_cast<int>(block-1));
 end=readOffset(block);
}
}   // namespace f4m_142019980

// @f4 0x142019a80
namespace f4m_142019a80 {
// src: PC_PDB_2019 0x142019a80
void applyWeights(uint16_t** bitmap, uint8_t* weights, int n)
{
    if (!weights)
        return;

    int remaining = n;
    uint8_t* w = weights;
    uint16_t** bp = bitmap;
    int64_t offset = 0;
    int64_t total = n;

    if (n <= 0)
        return;

    while (true) {
        uint16_t* bitsPtr = *bp;
        int bits = *bitsPtr;
        *bp = bitsPtr + 1;

        int count = (remaining < 16) ? remaining : 16;

        uint8_t* p = w + offset;
        for (int i = 0; i < count; i++) {
            uint8_t bit = static_cast<uint8_t>(bits & 1);
            bits >>= 1;
            p[i] &= static_cast<uint8_t>(-(int8_t)bit);
        }

        offset += 16;
        remaining -= 16;
        if (offset >= total)
            break;
    }
}
}   // namespace f4m_142019a80

// @f4 0x142019bc0
namespace f4m_142019bc0 {
// src: Havok (hkSimdFloat32)
class hkSimdFloat32
{
public:
    void store1(float* p) const { _mm_store_ss(p, m_real); }

    __m128 m_real;
};

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    void load4(const float* p) { m_quad = _mm_load_ps(p); }

    __m128 m_quad;
};

// src: PC_PDB_2019 0x142019bc0 (hkaPredictiveCompressedAnimation.cpp)
void expandParams(unsigned short& fixed, hkVector4f& scale, hkVector4f& offset, const float*& scalePtr, const float*& offsetPtr,
                  const hkSimdFloat32& fixedScale, const hkSimdFloat32& fixedOffset)
{
    __declspec(align(16)) float fscale[4];
    __declspec(align(16)) float foffset[4];
    for (int i = 0; i < 4; i++)
    {
        if (fixed & 1)
        {
            fixedScale.store1(&fscale[i]);
            fixedOffset.store1(&foffset[i]);
        }
        else
        {
            fscale[i] = *scalePtr++;
            foffset[i] = *offsetPtr++;
        }
        fixed >>= 1;
    }
    scale.load4(fscale);
    offset.load4(foffset);
}
}   // namespace f4m_142019bc0
