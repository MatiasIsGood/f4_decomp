// src/f4staging/f4blk_140680000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <DirectXMath.h>

// @f4 0x1406820d0
namespace f4m_1406820d0 {
struct HashMap_1406820d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140680ec0(HashMap_1406820d0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140681bc0(HashMap_1406820d0* map);

void FUN_1406820d0(HashMap_1406820d0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140680ec0(map, map->entries, keyHash, key, value, &result))
        FUN_140681bc0(map);
}
}   // namespace f4m_1406820d0

// @f4 0x1406821f0
namespace f4m_1406821f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406821f0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406821f0

// @f4 0x140682240
namespace f4m_140682240 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140682240(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140682240

// @f4 0x1406826b0
namespace f4m_1406826b0 {
class CompactingStore
{
public:
    class Accessor
    {
    public:
        Accessor();
        ~Accessor();
        uint64_t unk00;
        uint64_t unk08;
    };
};

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        NiPoint3 out;
        out.x = x - rhs.x;
        out.y = y - rhs.y;
        out.z = z - rhs.z;
        return out;
    }

    NiPoint3 operator*(float s) const
    {
        NiPoint3 out;
        out.x = x * s;
        out.y = y * s;
        out.z = z * s;
        return out;
    }

    NiPoint3& operator+=(const NiPoint3& rhs)
    {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
};

template <typename T>
struct CSArray
{
    T* data;
    uint64_t capacity;
    uint32_t count;

    const T* Data() const
    {
        return count ? data : 0;
    }
};

struct FffTriMorphS
{
    uint64_t unk00;
    uint64_t unk08;
};

struct FffTriStatMorphS : FffTriMorphS
{
    unsigned int firstVtxOffset;
    unsigned int pad14;
    CSArray<unsigned int> vtxIdxList;
};

namespace
{
// src: PC_PDB_2019 0x1406826b0
void ApplyStatisticalMorphToGeometry(
    const FffTriStatMorphS* apMorph,
    float afModifierValue,
    NiPoint3* apVerts,
    NiPoint3* apMorphVerts)
{
    CompactingStore::Accessor whichMeshAccess;
    const unsigned int* pIdxList = apMorph->vtxIdxList.Data();
    unsigned int uiFirst = apMorph->firstVtxOffset;
    for (unsigned int i = 0; i < apMorph->vtxIdxList.count; ++i)
    {
        unsigned int uiIdx = pIdxList[i];
        apVerts[uiIdx] += (apMorphVerts[i + uiFirst] - apMorphVerts[uiIdx]) * afModifierValue;
    }
}
}
}   // namespace f4m_1406826b0

// @f4 0x1406827a0
namespace f4m_1406827a0 {
struct MorphPoint {
  float v[3];
  MorphPoint operator-(const MorphPoint &other) const {
    MorphPoint r = {{v[0] - other.v[0], v[1] - other.v[1], v[2] - other.v[2]}};
    return r;
  }
  MorphPoint operator*(float weight) const {
    MorphPoint r = {{v[0] * weight, v[1] * weight, v[2] * weight}};
    return r;
  }
  MorphPoint &operator+=(const MorphPoint &delta) {
    for (int i = 0; i < 3; ++i)
      v[i] += delta.v[i];
    return *this;
  }
};
struct MorphIndexArray : BSTArrayHeapAllocator, BSTArrayBase {
  const unsigned *begin() const {
    return size ? static_cast<const unsigned *>(data) : 0;
  }
};
struct HeadMorph {
  void *dispatch;
  unsigned references, flags, first;
  MorphIndexArray indices;
};
struct MorphAccess {
  void *owner;
  void *data;
};
extern void FUN_141b16c20(MorphAccess *);
extern void FUN_141b16ce0(MorphAccess *);
void FUN_1406827a0(const HeadMorph *morph, float weight, MorphPoint *points,
                   unsigned count) {
  if (weight >= -1.0f && !(weight > 1.0f)) {
    MorphAccess access;
    FUN_141b16c20(&access);
    const unsigned *indices = morph->indices.begin();
    unsigned first = morph->first;
    for (unsigned i = 0; i < count; ++i) {
      MorphPoint &point = points[indices[i]];
      const MorphPoint &source = points[first + i];
      MorphPoint delta = source - point;
      delta = delta * weight;
      point += delta;
    }
    FUN_141b16ce0(&access);
  }
}
}   // namespace f4m_1406827a0

// @f4 0x140682f50
namespace f4m_140682f50 {
// src: PC_PDB_2019 (WrinkleWeightData, 16 bytes)
struct WrinkleWeightData
{
    unsigned int uiStartVertex;
    unsigned int uiNumVerts;
    float* pfData;
};

namespace
{

// src: PC_PDB_2019 0x140682f50
void ApplyWrinkleWeightsToGeometry(const WrinkleWeightData* apWrinkleData, float afModifierValue, float* apWeights, unsigned int auiNumVerts)
{
    unsigned int uiStart = apWrinkleData->uiStartVertex;
    unsigned int uiEnd = uiStart + apWrinkleData->uiNumVerts;
    DirectX::XMVECTOR vOne = DirectX::g_XMOne;
    float* pfDst = apWeights + uiStart;
    const float* pfSrc = apWrinkleData->pfData;
    DirectX::XMVECTOR vMod = DirectX::XMVectorReplicate(afModifierValue);

    unsigned int uiSimdCount = (uiEnd - uiStart) >> 2;
    for (unsigned int i = 0; i < uiSimdCount; ++i)
    {
        DirectX::XMVECTOR vSrc = _mm_loadu_ps(pfSrc + i * 4);
        DirectX::XMVECTOR vDst = _mm_loadu_ps(pfDst + i * 4);
        DirectX::XMVECTOR vScaled = DirectX::XMVectorMultiply(vSrc, vMod);
        DirectX::XMVECTOR vMax = DirectX::XMVectorMax(vDst, vScaled);
        DirectX::XMVECTOR vClamped = DirectX::XMVectorMin(vMax, vOne);
        _mm_storeu_ps(pfDst + i * 4, vClamped);
    }

    unsigned int uiSrcIndex = uiSimdCount << 2;
    unsigned int uiVertIndex = uiStart + uiSrcIndex;
    for (; uiVertIndex < uiEnd; ++uiVertIndex, ++uiSrcIndex)
    {
        // Q14: the clamp as max then min of the stored weight (read again for the max, as an inline max/min expands):
        // a separate weight local swaps the xmm1/xmm2 roles in the unrolled tail (19 rows)
        const float fScaled = afModifierValue * apWrinkleData->pfData[uiSrcIndex];
        const float fMax = (apWeights[uiVertIndex] > fScaled) ? apWeights[uiVertIndex] : fScaled;
        apWeights[uiVertIndex] = (fMax > 1.0f) ? 1.0f : fMax;
    }
}

}
}   // namespace f4m_140682f50
