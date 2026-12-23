// src/f4staging/f4blk_141d20000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>

// @f4 0x141d2c2a0
namespace f4m_141d2c2a0 {
extern unsigned char DAT_1461e0900[];
void FUN_141d0dd30(void*, void*, bool);
void FUN_141d0dd50(void*, void*, bool);

struct Owner
{
    uint8_t pad0[0x148];
    void* subobject;
    uint8_t pad150[0x8];
    uint8_t state;
};

void FUN_141d2c2a0(Owner* owner, bool flag)
{
    if (owner->state != 4)
    {
        FUN_141d0dd30(DAT_1461e0900, owner->subobject, flag);
        return;
    }
    FUN_141d0dd50(DAT_1461e0900, owner->subobject, flag);
}
}   // namespace f4m_141d2c2a0

// @f4 0x141d2c2d0
namespace f4m_141d2c2d0 {
struct BSFixedString {
    BSFixedString(const char* text);
    ~BSFixedString();
    const char* QString() const;
    void* data;
};
struct NiAVObject;

struct NiNode {
    virtual void virtual00();
    virtual void virtual01();
    virtual void virtual02();
    virtual void virtual03();
    virtual void virtual04();
    virtual void virtual05();
    virtual void virtual06();
    virtual void virtual07();
    virtual void virtual08();
    virtual void virtual09();
    virtual void virtual0a();
    virtual void virtual0b();
    virtual void virtual0c();
    virtual void virtual0d();
    virtual void virtual0e();
    virtual void virtual0f();
    virtual void virtual10();
    virtual void virtual11();
    virtual void virtual12();
    virtual void virtual13();
    virtual void virtual14();
    virtual void virtual15();
    virtual void virtual16();
    virtual void virtual17();
    virtual void virtual18();
    virtual void virtual19();
    virtual void virtual1a();
    virtual void virtual1b();
    virtual void virtual1c();
    virtual void virtual1d();
    virtual void virtual1e();
    virtual void virtual1f();
    virtual void virtual20();
    virtual void virtual21();
    virtual void virtual22();
    virtual void virtual23();
    virtual void virtual24();
    virtual void virtual25();
    virtual void virtual26();
    virtual void virtual27();
    virtual void virtual28();
    virtual void virtual29();
    virtual void virtual2a();
    virtual void virtual2b();
    virtual void virtual2c();
    virtual void virtual2d();
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void virtual2f();
    virtual void virtual30();
    virtual void virtual31();
    virtual void virtual32();
    virtual void virtual33();
    virtual void virtual34();
    virtual void virtual35();
    virtual void virtual36();
    virtual void virtual37();
    virtual void virtual38();
    virtual void virtual39();
    virtual void virtual3a();
    virtual void virtual3b();
    virtual void virtual3c();
    virtual void DetachChild_2(NiAVObject* child);
    void* field08;
    BSFixedString m_kName;
};

struct StaticString10 {
    char buffer[10];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
    ~StaticString10() { sLen = 0; }
};
struct StaticString128 {
    char buffer[128];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
    ~StaticString128() { sLen = 0; }
};
struct UncullFunctor {};

extern const char DAT_142c4bb83[];
extern const char DAT_142e36d08[];
extern const unsigned char DAT_142e36d10[];
bool FUN_140c9ea80(StaticString128* str, const char* source, size_t count);
StaticString128* FUN_141d2f580(StaticString128* str, const char* suffix);
unsigned int FUN_141d2ec40(NiAVObject* node, UncullFunctor* visitor);

namespace BSGraphics { namespace Utility {
void UndoCombinations(NiNode* apNode);
}}

// src: PC_PDB_2019 0x141d2c2d0
void BSGraphics::Utility::UndoCombinations(NiNode* apNode)
{
    UncullFunctor funcUncullTriShapes;
    {
        StaticString128 scombinedName;

        const char* nodeName = apNode->m_kName.QString();
        scombinedName.pString = 0;
        scombinedName.sLen = 0;
        scombinedName.sMaxLen = 0;
        FUN_140c9ea80(&scombinedName, nodeName, 0);

        StaticString10 combined;
        combined.sLen = 0;
        combined.sMaxLen = 10;
        combined.pString = combined.buffer;
        if (DAT_142e36d10 <= (const unsigned char*)combined.buffer || (const unsigned char*)combined.buffer + 8 <= (const unsigned char*)DAT_142e36d08)
            memcpy_s(combined.buffer, 8, DAT_142e36d08, 8);
        else
            memmove_s(combined.buffer, 8, DAT_142e36d08, 8);
        combined.pString[8] = 0;
        combined.sLen = 8;

        const char* suffix = DAT_142c4bb83;
        if (combined.pString != 0)
            suffix = combined.pString;
        FUN_141d2f580(&scombinedName, suffix);

        const char* combinedText = DAT_142c4bb83;
        if (scombinedName.pString != 0)
            combinedText = scombinedName.pString;

        NiAVObject* pCombined = apNode->GetObjectByName(BSFixedString(combinedText));
        if (pCombined != 0)
            apNode->DetachChild_2(pCombined);

    }
    FUN_141d2ec40((NiAVObject*)apNode, &funcUncullTriShapes);
}
}   // namespace f4m_141d2c2d0

// @f4 0x141d2cc70
namespace f4m_141d2cc70 {
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;

    void GetRGBA(unsigned int *puiRGBA) const
    {
        unsigned int auiColor[4];
        auiColor[1] = static_cast<unsigned int>(g * 255.0f);
        auiColor[2] = static_cast<unsigned int>(b * 255.0f);
        auiColor[3] = static_cast<unsigned int>(a * 255.0f);
        *puiRGBA = (((((auiColor[3] << 8) | (auiColor[2] & 255)) << 8) | (auiColor[1] & 255)) << 8)
            | (static_cast<unsigned int>(r * 255.0f) & 255);
    }
};

namespace BSGraphics {
namespace Utility {

// src: PC_PDB_2019 0x141d2cc70
unsigned __int64 InsertVertexColors(const unsigned char *apSource, unsigned __int64 aDesc,
                                    unsigned int aNumVerts, const NiColorA *apColors,
                                    unsigned char *apDest)
{
    const unsigned int sourceStride = static_cast<unsigned int>(aDesc << 2) & 0x3C;
    const unsigned int destStride = sourceStride + 4;
    unsigned int remaining = destStride * aNumVerts;

    unsigned char *pDest = apDest;
    const unsigned char *pSrc = apSource;
    const NiColorA *pColor = apColors;
    for (unsigned int i = 0; i < aNumVerts; ++i) {
        memcpy_s(pDest, remaining, pSrc, sourceStride);
        pDest += sourceStride;
        pSrc += sourceStride;
        pColor->GetRGBA(reinterpret_cast<unsigned int *>(pDest));
        ++pColor;
        pDest += 4;
        remaining -= sourceStride;
        remaining -= 4;
    }

    return (aDesc & ~0x0F00000FULL) | ((static_cast<unsigned __int64>(sourceStride) | (1ULL << 27)) << 22)
        | (destStride >> 2);
}

}
}
}   // namespace f4m_141d2cc70

// @f4 0x141d2cdb0
namespace f4m_141d2cdb0 {
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;

    void GetRGBA(unsigned int* puiRGBA) const
    {
        unsigned int auiColor[4];
        auiColor[1] = static_cast<unsigned int>(g * 255.0f);
        auiColor[2] = static_cast<unsigned int>(b * 255.0f);
        auiColor[3] = static_cast<unsigned int>(a * 255.0f);
        *puiRGBA = (((((auiColor[3] << 8) | (auiColor[2] & 255)) << 8) | (auiColor[1] & 255)) << 8)
            | (static_cast<unsigned int>(r * 255.0f) & 255);
    }
};

namespace BSGraphics {
namespace Utility {

// src: PC_PDB_2019 0x141d2cdb0
unsigned __int64 InsertSameVertexColorForAllVertices(const unsigned char* apSource, unsigned __int64 aDesc,
                                                     unsigned int aNumVerts, const NiColorA& arColorC,
                                                     unsigned char* apDest)
{
    const unsigned int sourceStride = static_cast<unsigned int>(aDesc << 2) & 0x3C;
    const unsigned int destStride = sourceStride + 4;
    unsigned int remaining = destStride * aNumVerts;

    unsigned char* pDest = apDest;
    const unsigned char* pSrc = apSource;
    for (unsigned int i = 0; i < aNumVerts; ++i) {
        memcpy_s(pDest, remaining, pSrc, sourceStride);
        pDest += sourceStride;
        pSrc += sourceStride;
        arColorC.GetRGBA(reinterpret_cast<unsigned int*>(pDest));
        pDest += 4;
        remaining -= sourceStride;
        remaining -= 4;
    }

    return (aDesc & ~0x0F00000FULL) | ((static_cast<unsigned __int64>(sourceStride) | (1ULL << 27)) << 22)
        | (destStride >> 2);
}

}
}
}   // namespace f4m_141d2cdb0

// @f4 0x141d2cf80
namespace f4m_141d2cf80 {
extern const __m128 DAT_142c68f70;
extern const __m128 DAT_142e36cb0;
extern const __m128 DAT_142e367e0;

template <unsigned x, unsigned y, unsigned z, unsigned w>
inline __m128 permuteLanes(__m128 a, __m128 b, __m128 selectB) {
  const int lanes = _MM_SHUFFLE(w & 3, z & 3, y & 3, x & 3);
  __m128 left = _mm_shuffle_ps(a, a, lanes);
  __m128 right = _mm_shuffle_ps(b, b, lanes);
  return _mm_or_ps(_mm_and_ps(right, selectB), _mm_andnot_ps(selectB, left));
}

struct MatrixRows {
  __m128 row[4];

  MatrixRows transpose() const {
    __m128 xy = _mm_shuffle_ps(row[0], row[1], 0x44);
    __m128 xyHigh = _mm_shuffle_ps(row[0], row[1], 0xee);
    __m128 zw = _mm_shuffle_ps(row[2], row[3], 0x44);
    __m128 zwHigh = _mm_shuffle_ps(row[2], row[3], 0xee);
    MatrixRows result;
    result.row[0] = _mm_shuffle_ps(xy, zw, 0x88);
    result.row[1] = _mm_shuffle_ps(xy, zw, 0xdd);
    result.row[2] = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    result.row[3] = _mm_shuffle_ps(xyHigh, zwHigh, 0xdd);
    return result;
  }

  MatrixRows compose(const MatrixRows &rhs) const {
    MatrixRows result;
    result.row[0] = rhs.transform(row[0]);
    result.row[1] = rhs.transform(row[1]);
    result.row[2] = rhs.transform(row[2]);
    result.row[3] = rhs.transform(row[3]);
    return result;
  }
  __m128 transform(__m128 v) const {
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), row[0]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), row[1]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), row[2]);
    __m128 w = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), row[3]);
    return _mm_add_ps(_mm_add_ps(x, z), _mm_add_ps(y, w));
  }
};

struct BoneTransform {
  MatrixRows matrix;
  MatrixRows asMatrix() const {
    MatrixRows m = matrix;
    return m;
  }
};

struct BoneRecord {
  __m128 bound;
  BoneTransform transform;
};
struct SkinData {
  void *vtable;
  unsigned int referenceCount;
  unsigned int count;
  BoneRecord *bones;
};
struct BoneScale {
  float x, y, z, alignment;
};
struct SkinWriteContext {
  const BoneScale **scales;
  unsigned int *boneIndex;
  SkinData *skin;
  float **output;
  unsigned int *outputOffset;
};

unsigned int FUN_141d2cf80(SkinWriteContext *context,
                           const BoneTransform *const *bone) {
  if (*bone) {
    __m128 scale = _mm_setzero_ps();
    if (*context->scales) {
      const BoneScale &s = (*context->scales)[*context->boneIndex];
      float values[4] = {s.x, s.y, s.z, 0.0f};
      scale = _mm_loadu_ps(values);
    }
    __m128 uniform = _mm_set1_ps((*bone)->matrix.row[3].m128_f32[3]);
    __m128 active =
        _mm_cmplt_ps(DAT_142c68f70, _mm_shuffle_ps(scale, scale, 0));
    __m128 factor = _mm_or_ps(_mm_and_ps(active, _mm_mul_ps(uniform, scale)),
                              _mm_andnot_ps(active, uniform));
    factor = permuteLanes<0, 1, 2, 7>(factor, DAT_142e367e0, DAT_142e36cb0);
    MatrixRows local = (*bone)->asMatrix().transpose();
    MatrixRows bind = context->skin->bones[*context->boneIndex]
                          .transform.asMatrix()
                          .transpose();
    local.row[0] = _mm_mul_ps(local.row[0], factor);
    local.row[1] = _mm_mul_ps(local.row[1], factor);
    local.row[2] = _mm_mul_ps(local.row[2], factor);
    MatrixRows result = local.compose(bind);
    _mm_store_ps(*context->output + *context->outputOffset, result.row[0]);
    _mm_store_ps(*context->output + (*context->outputOffset + 4),
                 result.row[1]);
    _mm_store_ps(*context->output + (*context->outputOffset + 8),
                 result.row[2]);
  }
  ++*context->boneIndex;
  *context->outputOffset += 12;
  return 1;
}
}   // namespace f4m_141d2cf80
