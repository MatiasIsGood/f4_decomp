// src/f4staging/f4blk_141bb0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x141bb2e20
namespace f4m_141bb2e20 {
extern __declspec(thread) int32_t DAT_146a8c9c0;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    int32_t saved;
};

struct MemAccess;
class MemoryManager {
public:
    friend struct MemAccess;
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
    friend class BSSkin;
    friend class NiObject;
};

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

struct MemAccess {
    static void Update() { MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); }
};
class BSSkin;
class NiObject {
public:
    virtual void Slot0();
    char pad[8];
};

class BSSkin {
public:
    class Instance : public NiObject {
    public:
        Instance() throw();
        static NiObject* CreateObject();
        static void* operator new(size_t size) {
            if (DAT_1438cce00 != 2)
                MemAccess::Update();
            return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0x10, true);
        }
        char pad2[0xc0 - 16];
    };
};

// src: PC_PDB_2019 0x141bb2e20
NiObject* BSSkin::Instance::CreateObject()
{
    MemoryContextScope scope(0x3d);
    return new BSSkin::Instance();
}
}   // namespace f4m_141bb2e20

// @f4 0x141bb2eb0
namespace f4m_141bb2eb0 {
class NiObject {
public:
    virtual ~NiObject();
    uint64_t refCount;
protected:
    NiObject();
};

void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator {
public:
    BSTArray() { FUN_141b10fd0(this); FUN_141b10d00(&base); }
    BSTArrayBase base;
};

template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    T* pObject;
};

class NiAVObject;
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};



extern const __m128 DAT_145c08db0;
extern const __m128 DAT_145c08dc0;
extern const __m128 DAT_145c08dd0;
extern const __m128 DAT_145c08de0;

class NiMatrix3 {
public:
    NiMatrix3() {
        _mm_store_ps(&m_pEntry[0].m128_f32[0], _mm_load_ps(&DAT_145c08db0.m128_f32[0]));
        _mm_store_ps(&m_pEntry[1].m128_f32[0], _mm_load_ps(&DAT_145c08dc0.m128_f32[0]));
        _mm_store_ps(&m_pEntry[2].m128_f32[0], _mm_load_ps(&DAT_145c08dd0.m128_f32[0]));
    }
    __m128 m_pEntry[3];
};
class NiTransform {
public:
    NiTransform() : m_fScale(1.0f) { m_Translate = DAT_145c08de0; }
    NiMatrix3 m_Rotate;
    union { __m128 m_Translate; struct { float x, y, z, m_fScale; }; };
};

namespace BSSkin {
class BoneData;

class Instance : public NiObject {
public:
    Instance();
    virtual ~Instance();

    BSTArray<const NiAVObject*> BoneA;
    BSTArray<const NiTransform*> BoneTransA;
    NiPointer<BoneData> spBoneData;
    const NiAVObject* pRootParent;
    NiPoint3A* pScaleA;
    struct SpinLockInit : BSSpinLock {
        SpinLockInit() { owningThread = 0; lockCount = 0; }
    } ProcessingBonesLock;
    NiTransform kPivotOriginOffset;
    void* pvBoneMatrices;
    void* pvPrevBoneMatrices;
    unsigned int uiNumMatrices;
    unsigned int uiNumRegisters;
    unsigned int uiAllocatedSize;
    unsigned int uiFrameID;
};

// src: PC_PDB_2019 0x141bb2eb0
Instance::Instance()
    : pRootParent(0)
    , pScaleA(0)
    , pvBoneMatrices(0)
    , pvPrevBoneMatrices(0)
    , uiNumMatrices(0)
    , uiNumRegisters(0)
    , uiAllocatedSize(0)
    , uiFrameID(~0U)
{
}
}
}   // namespace f4m_141bb2eb0
