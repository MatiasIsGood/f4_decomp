// src/f4staging/f4blk_141cf0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"

// @f4 0x141cf06f0
namespace f4m_141cf06f0 {
class NiPlane {
    float normal[3];
    float constant;
public:
    NiPlane();
};

class __declspec(align(16)) NiFrustumPlanes {
    NiPlane m_akCullingPlanes[6];
    unsigned m_uiActivePlanes;
    unsigned m_uiBaseActivePlanes;
public:
    NiFrustumPlanes() : m_uiActivePlanes(63), m_uiBaseActivePlanes(63) {}
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3 &operator=(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};
extern const NiPoint3 DAT_145c08da0;

namespace BSCoreUtils { struct BSCPUFeatures; }
extern const BSCoreUtils::BSCPUFeatures *FUN_141cf2f70();
class NiCamera;

extern void FUN_141b10fd0(BSTArrayHeapAllocator *) throw();
extern void FUN_141b10d00(BSTArrayBase *) throw();
extern bool FUN_141b10ff0(BSTArrayHeapAllocator *, unsigned, unsigned);
extern bool FUN_141b11070(BSTArrayHeapAllocator *, unsigned, unsigned, unsigned, unsigned, unsigned);

struct HeapAllocator : BSTArrayHeapAllocator {
    HeapAllocator() { FUN_141b10fd0(this); }
};
struct ArrayBase : BSTArrayBase {
    ArrayBase() { FUN_141b10d00(this); }
};
template <class T, class Allocator>
class BSTArray : public Allocator, public ArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
public:
    void SetSize(unsigned count) {
        if (count != size) {
            bool resized = true;
            if (count > capacity) {
                if (capacity == 0)
                    resized = FUN_141b10ff0(this, count, sizeof(T));
                else
                    resized = FUN_141b11070(this, count, size, 0, 0, sizeof(T));
                if (!resized)
                    return;
                ConstructDefaultItems(size, count - size);
            } else if (count >= size) {
                ConstructDefaultItems(size, count - size);
            }
        }
        size = count;
    }
};

class BSCompoundFrustum {
public:
    struct FunctionOp {
        int eOp, iPass, iFail;
    };
    BSCompoundFrustum();

    BSTArray<NiFrustumPlanes, HeapAllocator> kPlanes;
    BSTArray<FunctionOp, HeapAllocator> kFunctionOperators;
    NiFrustumPlanes kViewFrustum;
    NiPoint3 kViewPosition;
    const NiCamera *pCamera;
    const BSCoreUtils::BSCPUFeatures *pCPUFeatures;
    int iFreePlane;
    int iFreeOp;
    int iFirstOp;
    bool bSkipViewFrustum;
    bool bPrethreaded;
};

extern void FUN_141cf31e0(void *self, unsigned aiStartIndex, unsigned aiCount);
template <>
inline void BSTArray<NiFrustumPlanes, HeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    FUN_141cf31e0(this, aiStartIndex, aiCount);
}
template <>
inline void BSTArray<BSCompoundFrustum::FunctionOp, HeapAllocator>::ConstructDefaultItems(unsigned, unsigned) {}

// src: PC_PDB_2019 0x141cf06f0
BSCompoundFrustum::BSCompoundFrustum() {
    pCPUFeatures = FUN_141cf2f70();
    iFreePlane = 0;
    iFreeOp = 0;
    kViewPosition = DAT_145c08da0;
    kPlanes.SetSize(4);
    kFunctionOperators.SetSize(10);
    bSkipViewFrustum = false;
    bPrethreaded = false;
    iFirstOp = 0;
    pCamera = 0;
}
}   // namespace f4m_141cf06f0

// @f4 0x141cf08a0
namespace f4m_141cf08a0 {
struct Array
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Pair
{
    Array first;
    Array second;
};

void FUN_141b10fc0(BSTArrayBase *base);
void FUN_141b11250(BSTArrayHeapAllocator *allocator);

void FUN_141cf08a0(Pair *pair)
{
    if (pair->first.allocator.data) {
        pair->first.allocator.Deallocate();
        pair->first.base.size = 0;
    }
    if (pair->second.allocator.data) {
        pair->second.allocator.Deallocate();
        pair->second.base.size = 0;
    }
    if (pair->second.allocator.data) {
        pair->second.allocator.Deallocate();
        pair->second.base.size = 0;
    }
    FUN_141b10fc0(&pair->second.base);
    FUN_141b11250(&pair->second.allocator);
    if (pair->first.allocator.data) {
        pair->first.allocator.Deallocate();
        pair->first.base.size = 0;
    }
    FUN_141b10fc0(&pair->first.base);
    FUN_141b11250(&pair->first.allocator);
}
}   // namespace f4m_141cf08a0

// @f4 0x141cf0930
namespace f4m_141cf0930 {
// src: PC_PDB_2019 0x141cf0930
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;

struct ContextGuard {
    unsigned int uiPrevious;
    ContextGuard() throw() : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x18; }
    ~ContextGuard() throw() { DAT_146a8c9c0 = uiPrevious; }
};
struct SpinCount { unsigned int ui; };

extern volatile long DAT_14609a294;   // BSCompoundFrustum::CacheLock
extern bool DAT_14609a270;
extern unsigned int DAT_14384efbc;

struct MemoryManager {
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);
protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
public:
    static MemoryManager& GetSingleton();
};
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class BSCompoundFrustum;
extern BSCompoundFrustum DAT_14609a2a0[];

class BSCompoundFrustum {
public:
    BSCompoundFrustum();
    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    static BSCompoundFrustum* Allocate() throw();
    unsigned char data[0xd0];
};

BSCompoundFrustum* BSCompoundFrustum::Allocate() throw()
{
    ContextGuard guard;
    SpinCount kSpin = { 0 };
    while (_InterlockedCompareExchange(&DAT_14609a294, 1, 0) != 0)
    {
        if (kSpin.ui < 10000)
        {
            ++kSpin.ui;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    _mm_mfence();

    BSCompoundFrustum* pResult;
    if (DAT_14609a270 && DAT_14384efbc)
    {
        unsigned long uiindex = 0;
        _BitScanReverse(&uiindex, DAT_14384efbc);
        DAT_14384efbc &= ~(1u << uiindex);
        pResult = &DAT_14609a2a0[uiindex];
    }
    else
        pResult = new BSCompoundFrustum;

    _mm_mfence();
    _InterlockedExchange(&DAT_14609a294, 0);
    return pResult;
}
}   // namespace f4m_141cf0930

// @f4 0x141cf0a50
namespace f4m_141cf0a50 {
extern "C" volatile long DAT_14609a294;
extern "C" unsigned char DAT_14609a2a0[];
extern "C" uint32_t DAT_14384efbc;
extern "C" MemoryManager DAT_1438cc980;
extern "C" int32_t DAT_1438cce00;
extern "C" void FUN_141cf08a0(void* block);
extern "C" void FUN_141b0f450(MemoryManager* manager, int32_t* state);
extern "C" void (__stdcall* DAT_142c175b8)(uint32_t milliseconds);
struct PoolBlock { unsigned char bytes[0xd0]; };
extern "C" void FUN_141cf0a50(PoolBlock* block)
{
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(&DAT_14609a294, 1, 0) != 0)
    {
        if (spins < 10000)
        {
            ++spins;
            DAT_142c175b8(0);
        }
        else
        {
            DAT_142c175b8(1);
        }
    }
    _mm_mfence();

    uintptr_t difference = (uintptr_t)block - (uintptr_t)DAT_14609a2a0;
    uintptr_t index = difference / sizeof(PoolBlock);
    if (index < 0x20)
    {
        DAT_14384efbc |= 1u << index;
    }
    else if (block != 0)
    {
        FUN_141cf08a0(block);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(block, false);
    }

    _mm_mfence();
    _InterlockedExchange(&DAT_14609a294, 0);
}
}   // namespace f4m_141cf0a50

// @f4 0x141cf0b40
namespace f4m_141cf0b40 {
struct FrustumPoint {
    float x, y, z;
    FrustumPoint& operator=(const FrustumPoint& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct FrustumPlane {
    FrustumPoint normal;
    float constant;
};
struct FrustumPlaneSet {
    FrustumPlane planes[6];
    unsigned activePlanes, state[3];
    FrustumPlaneSet& operator=(const FrustumPlaneSet& other) {
        for (unsigned i = 0; i < 6; ++i) planes[i] = other.planes[i];
        activePlanes = other.activePlanes;
        for (unsigned i = 0; i < 3; ++i) state[i] = other.state[i];
        return *this;
    }
};
struct FrustumOp {
    int operation, onPass, onFail;
};
struct FrustumPlaneArray {
    FrustumPlaneSet* entries;
    unsigned capacity, growth, size;
};
struct FrustumOpArray {
    FrustumOp* entries;
    unsigned capacity, growth, size;
};
struct CompoundFrustum {
    FrustumPlaneArray planeSets;
    FrustumOpArray ops;
    FrustumPlaneSet viewPlanes;
    FrustumPoint viewPosition;
    float cache[5];
    unsigned freePlane, freeOp, initialOp;
    bool viewEnabled, prethreaded;
};
extern void FUN_141cf3330(FrustumOpArray*, unsigned);
extern void FUN_141cf33c0(FrustumPlaneArray*, unsigned);

void FUN_141cf0b40(const CompoundFrustum* src, CompoundFrustum* dest) {
    dest->freeOp = src->freeOp;
    dest->freePlane = src->freePlane;
    dest->initialOp = src->initialOp;
    dest->viewPosition = src->viewPosition;
    dest->viewPlanes = src->viewPlanes;
    dest->prethreaded = src->prethreaded;
    FUN_141cf3330(&dest->ops, src->ops.size);
    for (unsigned i = 0; i < src->ops.size; ++i) {
        dest->ops.entries[i].operation = src->ops.entries[i].operation;
        dest->ops.entries[i].onPass = src->ops.entries[i].onPass;
        dest->ops.entries[i].onFail = src->ops.entries[i].onFail;
    }
    FUN_141cf33c0(&dest->planeSets, src->planeSets.size);
    for (unsigned i = 0; i < src->planeSets.size; ++i)
        dest->planeSets.entries[i] = src->planeSets.entries[i];
}
}   // namespace f4m_141cf0b40

// @f4 0x141cf0e40
namespace f4m_141cf0e40 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Object_141cf0e40
{
    void* unk00;             
    uint64_t unk08;          
    uint32_t unk10;          
    uint32_t unk14;          
    void* unk18;             
    uint64_t unk20;          
    uint32_t unk28;          
    uint32_t unk2c;          
    uint8_t unk30[0x70];     
    float unkA0;             
    float unkA4;             
    float unkA8;             
    uint8_t unkAC[4];        
    void* unkB0;             
    uint8_t unkB8[8];        
    void* unkC0;             
    uint32_t unkC8;          
    uint16_t unkCC;          
};

void FUN_141cf0e40(Object_141cf0e40* object)
{
    object->unkC0 = 0;
    object->unkA0 = DAT_145c08da0;
    object->unkA4 = DAT_145c08da4;
    object->unkA8 = DAT_145c08da8;
    if (object->unk00 != 0)
        object->unk10 = 0;
    if (object->unk18 != 0)
        object->unk28 = 0;
    object->unkCC = 0;
    object->unkC8 = 0;
    object->unkB0 = 0;
}
}   // namespace f4m_141cf0e40

// @f4 0x141cf0eb0
namespace f4m_141cf0eb0 {
bool FUN_141cf0ed0(void* a, void* part);

struct Object_141cf0eb0 {
    char unk00[0xb0];
    char part[0xc];   // b0
    int count;        // bc
};

// src: reasoned; FUN_141cf0ed0 on the +0xb0 part when the count is set, else false. Name unknown.
bool FUN_141cf0eb0(void* a, Object_141cf0eb0* object)
{
    if (object->count) {
        return FUN_141cf0ed0(a, object->part);
    }
    return false;
}
}   // namespace f4m_141cf0eb0

// @f4 0x141cf0ed0
namespace f4m_141cf0ed0 {
// src: PC_PDB_2019
class NiBound
{
public:
    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

// src: PC_PDB_2019
class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: PC_PDB_2019, with plane storage and active mask inferred from their use
class __declspec(align(16)) NiFrustumPlanes
{
public:
    NiPlane m_akPlanes[6];
    uint32_t m_uiActivePlanes;
};

// src: PC_PDB_2019 (array type and allocator)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* Items() { return static_cast<T*>(this->data); }
};

class NiCamera;
namespace BSCoreUtils
{
struct BSCPUFeatures;
}

// src: PC_PDB_2019
class BSCompoundFrustum
{
public:
    bool Process(const NiBound& aBound);

protected:
    // src: PC_PDB_2019 0x141cf34e0
    bool TestNotContained(const NiBound& aBound, NiFrustumPlanes& aPlanes);

    // src: PC_PDB_2019 (type), reasoned names for the opcode and branch destinations
    struct FunctionOp
    {
        int opcode;
        uint32_t onTrue;
        uint32_t onFalse;
    };

    // src: reasoned names for the terminal and plane-test operations
    enum
    {
        Accept = 2,
        Reject = 3,
        TestOverlap = 7,
        TestContainment = 8
    };

    BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator> kPlanes;
    BSTArray<FunctionOp, BSTArrayHeapAllocator> kFunctionOperators;
    NiFrustumPlanes kViewFrustum;
    NiPoint3 kViewPosition;
    const NiCamera* pCamera;
    const BSCoreUtils::BSCPUFeatures* pCPUFeatures;
    int iFreePlane;
    int iFreeOp;
    int iFirstOp;
    bool bSkipViewFrustum;
    bool bPrethreaded;
};

// src: reasoned name for testing a bound against the frustum's active planes
static inline bool OverlapsActivePlanes(const NiBound& aBound, const NiFrustumPlanes& planes)
{
    bool passed = true;
    if (planes.m_uiActivePlanes)
    {
        const NiPlane* plane = planes.m_akPlanes;
        int planeIndex = 0;
        uint32_t planeBit = 1;
        do
        {
            if (planeBit & planes.m_uiActivePlanes)
            {
                const NiPoint3& center = aBound.m_kCenter;
                const NiPoint3& normal = plane->m_kNormal;
                const float distance = normal.x * center.x + normal.y * center.y +
                                       normal.z * center.z - plane->m_fConstant;
                if (!(distance > -aBound.m_fRadius))
                    break;
            }
            planeBit = _rotl(planeBit, 1);
            ++planeIndex;
            ++plane;
        } while (planeIndex < 6);
        passed = planeIndex == 6;
    }
    return passed;
}

// src: PC_PDB_2019 0x141cf0ed0
bool BSCompoundFrustum::Process(const NiBound& aBound)
{
    bool passed = true;
    if (iFreeOp > 0)
    {
        uint32_t opIndex = iFirstOp;
        const FunctionOp* ops = kFunctionOperators.Items();
        const FunctionOp* op = &ops[opIndex];
        int opcode = op->opcode;
        while (opcode != Accept)
        {
            if (opcode == Reject)
                break;

            switch (opcode)
            {
            case TestContainment:
                passed = TestNotContained(aBound, kPlanes.Items()[static_cast<uint32_t>(ops[opIndex + 1].opcode)]);
                break;
            case TestOverlap:
            {
                const NiFrustumPlanes& planes = kPlanes.Items()[static_cast<uint32_t>(ops[opIndex + 1].opcode)];
                passed = OverlapsActivePlanes(aBound, planes);
                break;
            }
            default:
                passed = false;
                break;
            }

            if (passed)
                opIndex = op->onTrue;
            else
                opIndex = op->onFalse;

            op = &ops[opIndex];
            opcode = op->opcode;
        }
        passed = ops[opIndex].opcode == Accept;
    }
    return passed;
}
}   // namespace f4m_141cf0ed0
