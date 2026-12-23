// src/f4staging/f4blk_140810000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x140814b60
namespace f4m_140814b60 {
class BSFixedString;
extern void FUN_141b41d70(BSFixedString*, const BSFixedString&);
class BSFixedString {
    const char* data;
public:
    BSFixedString(const BSFixedString& rhs) { FUN_141b41d70(this, rhs); }
};

struct TransformSources;
extern void FUN_140816370(TransformSources*, const TransformSources&);
struct TransformSources : BSTArrayHeapAllocator, BSTArrayBase {
    TransformSources(const TransformSources& rhs) { FUN_140816370(this, rhs); }
};

struct __declspec(align(16)) NiPoint4 {
    float m_pt[4];
    NiPoint4() {}
    NiPoint4(const NiPoint4& v) { _mm_store_ps(m_pt, _mm_load_ps(v.m_pt)); }
    NiPoint4& operator=(const NiPoint4& v) {
        _mm_store_ps(m_pt, _mm_load_ps(v.m_pt));
        return *this;
    }
};

struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
    NiMatrix3(const NiMatrix3& other) {
        m_pEntry[0] = other.m_pEntry[0];
        m_pEntry[1] = other.m_pEntry[1];
        m_pEntry[2] = other.m_pEntry[2];
    }
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    union {
        __m128 translationAndScale;
        struct { float x, y, z, m_fScale; };
    };
    NiTransform(const NiTransform& other) : m_Rotate(other.m_Rotate), m_fScale(1.0f) {
        _mm_store_ps(&x, _mm_load_ps(&other.x));
    }
};

struct CharacterData {
    NiTransform InitialMarkMS, CurrentOffsetMS, CurrentTransWS, UpdateDelta;
    BSFixedString sEventName;
    unsigned hRefr;
    TransformSources DeltaTransformSourceA;
    BSFixedString AnimationName;
    float LastFrameZTranslation, LastFrameZDelta;
    unsigned uiStoredCollisionGroup, CharacterStateType;
    bool bMarkComputed, bLead, bAddedToScene, bRemovedEarly, bFlaggedForEarlyRemoval, bForcedTo3rdPerson;
};

template<int Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator;
};

template<int Alignment> class BSTAlignedHeapArrayAllocator<Alignment>::Allocator {
protected:
    void* data;
    unsigned capacity;
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned, unsigned, Arg);
};

template<> template<>
// src: PC_PDB_2019 0x140814b60
void BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<const CharacterData&>(
    unsigned aiStartIndex, unsigned aiCount, const CharacterData& aP0) {
    CharacterData* next = static_cast<CharacterData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) CharacterData(aP0);
}
}   // namespace f4m_140814b60
