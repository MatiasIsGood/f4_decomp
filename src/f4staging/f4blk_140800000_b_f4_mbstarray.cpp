// src/f4staging/f4blk_140800000_b_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSTAlignedHeapArrayAllocatorBase.h"
#include "BSTEventSink.h"

// @f4 0x14080bf60
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14080bf60 {
#define BSTARRAY_SPECIAL_MEMBERS

struct BSTransformDeltaEvent;
struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;
    BSIntrusiveRefCounted() : uiRefCount(0) {}
};

// The allocator base constructor is out of line in the game and the shared header declares none,
// so it is called through its address.
extern void FUN_141b114f0(BSTAlignedHeapArrayAllocatorBase* self);
extern const void* DAT_142c6b140[];

struct AlignedAllocator {
    BSTAlignedHeapArrayAllocatorBase base;
    AlignedAllocator() { FUN_141b114f0(&base); }
};

// The game's functor for this array is a plain two-word object: its vtable and the allocator it works on.
struct AlignedFunctor {
    const void* const* vtable;
    AlignedAllocator* allocator;
};

// Element of the scene array: only its size (0x150) matters here.
struct CharacterData {
    char data[0x150];
};

class CharacterArray : public AlignedAllocator, public BSTArrayBase {
public:
    explicit CharacterArray(unsigned int auiCount) {
        AlignedFunctor functor;
        functor.vtable = DAT_142c6b140;
        functor.allocator = this;
        InitialReserve(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), auiCount, sizeof(CharacterData));
    }
};

struct HandleAllocator {
    unsigned int uiCapacity;
    unsigned int uiPad;
    char local[8];
    HandleAllocator() : uiCapacity(0x80000000) {}
};
// Small array of two handles: capacity word, inline buffer, then the element count; padded so the lock after it starts on 8 bytes.
class __declspec(align(8)) HandleSmallArray : public HandleAllocator, public BSTArrayBase {};

// The lock's constructor is the game's own out-of-line one; its second word is volatile.
struct BSReadWriteLock {
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
    BSReadWriteLock() throw();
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
extern const NiMatrix3 DAT_145c08db0;
extern const NiPoint4 DAT_145c08de0;

struct NiTransform {
    NiMatrix3 m_Rotate;
    float x, y, z, m_fScale;
    NiTransform() : m_Rotate(DAT_145c08db0), m_fScale(1.0f) {
        _mm_store_ps(&x, _mm_load_ps(DAT_145c08de0.m_pt));
    }
};

class BGSSynchronizedAnimationInstance : public BSTEventSink<BSTransformDeltaEvent>, public BSIntrusiveRefCounted {
public:
    explicit BGSSynchronizedAnimationInstance(unsigned int auiNumCharactersInScene);
    CharacterArray CurSceneCharactersA;
    HandleSmallArray AllSceneCharactersA;
    BSReadWriteLock CharacterALock;
    CharacterData* pLeadCharacter;
    NiTransform LeadOffsetMS;
    float fSceneLocalTimeOffset;
    float fTotalSyncTime;
    unsigned int uiFramesSinceProcessed;
    unsigned int uiNumCharactersInScene;
    unsigned int uiCurrentNumCharactersInScene;
    unsigned int uiCharacterUpdated;
    unsigned __int64 uiStartTime;
    unsigned int uiProcessEventsLockCount;
};

// src: PC_PDB_2019 0x14080bf60
BGSSynchronizedAnimationInstance::BGSSynchronizedAnimationInstance(unsigned int auiNumCharactersInScene)
    : CurSceneCharactersA(auiNumCharactersInScene), CharacterALock(BSReadWriteLock()), pLeadCharacter(0), fSceneLocalTimeOffset(0.0f), fTotalSyncTime(0.0f),
      uiFramesSinceProcessed(0), uiNumCharactersInScene(auiNumCharactersInScene), uiCurrentNumCharactersInScene(0),
      uiCharacterUpdated(0), uiStartTime(0), uiProcessEventsLockCount(0)
{
}
}   // namespace f4m_14080bf60
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
