// src/f4staging/f4blk_142030000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x1420390e0
namespace f4m_1420390e0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);

uint64_t * FUN_1420390e0(uint64_t *argument1,uint64_t argument2)
{
  *argument1 = argument2;
  EnterCriticalSection((void *)(argument2));
  return argument1;
}
}   // namespace f4m_1420390e0

// @f4 0x142039100
namespace f4m_142039100 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);

uint64_t * FUN_142039100(uint64_t *argument1,uint64_t argument2)
{
  *argument1 = argument2;
  EnterCriticalSection((void *)(argument2));
  return argument1;
}
}   // namespace f4m_142039100

// @f4 0x142039120
namespace f4m_142039120 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xc0];
    void* mc8; // +0xc8
    void* md0; // +0xd0
};

extern unsigned char DAT_142eae350[];
void FUN_14210e7e0(void*);

void* FUN_142039120(Object* apArg1)
{
    FUN_14210e7e0(apArg1);
    apArg1->m0 = DAT_142eae350;
    apArg1->mc8 = 0;
    apArg1->md0 = 0;
    return apArg1;
}
}   // namespace f4m_142039120

// @f4 0x1420391c0
namespace f4m_1420391c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x90];
    unsigned char m98; // +0x98
};

extern unsigned char DAT_142eae230[];
void FUN_140003110(void*);
void FUN_14211e360(void*, int);

void* FUN_1420391c0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eae230;
    FUN_14211e360(&apArg1->m98, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1420391c0

// @f4 0x142039210
namespace f4m_142039210 {
struct ResourceState;
struct ResourceDispatch;
extern const ResourceDispatch DAT_142eae230;

struct Resource
{
    const ResourceDispatch* dispatch;

    ResourceState* State()
    {
        return reinterpret_cast<ResourceState*>(reinterpret_cast<uint8_t*>(this) + 0x98);
    }

    Resource* FUN_142039210(uint32_t deleteFlags);
};

void FUN_14211e360(ResourceState* state);
void FUN_140003110(void* allocation);

Resource* Resource::FUN_142039210(uint32_t deleteFlags)
{
    dispatch = &DAT_142eae230;
    FUN_14211e360(State());
    if (deleteFlags & 1)
        FUN_140003110(this);
    return this;
}
}   // namespace f4m_142039210

// @f4 0x142039260
namespace f4m_142039260 {
void FUN_14211e430(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142039260(void* apArg1, int apArg2)
{
    FUN_14211e430(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142039260

// @f4 0x142039290
namespace f4m_142039290 {
class hkDefaultImage;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

extern char* DAT_14657c2a0;  // the image manager (its critical section at +0x8)

// src: RTTI (slot 49 of hkDefaultImage's vtable); the function's name is not known. Adds a reference to the image
// (+0x20) under the manager's critical section.
void FUN_142039290(hkDefaultImage* object)
{
    char* manager = DAT_14657c2a0;
    EnterCriticalSection(manager + 8);
    ++*reinterpret_cast<int*>(reinterpret_cast<char*>(object) + 0x20);
    LeaveCriticalSection(manager + 8);
}
}   // namespace f4m_142039290

// @f4 0x142039780
namespace f4m_142039780 {
// Always true (a trivial override).
bool FUN_142039780()
{
    return true;
}
}   // namespace f4m_142039780

// @f4 0x142039790
namespace f4m_142039790 {
extern void* DAT_14657c2a0;
void FUN_14211e430(void*);

void FUN_142039790()
{
    if (DAT_14657c2a0 != 0)
    {
        FUN_14211e430(DAT_14657c2a0);
        DAT_14657c2a0 = 0;
    }
}
}   // namespace f4m_142039790

// @f4 0x1420397c0
namespace f4m_1420397c0 {
// Does nothing (an empty override or callback).
void FUN_1420397c0()
{
}
}   // namespace f4m_1420397c0

// @f4 0x142039890
namespace f4m_142039890 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

struct Pool_142039890 {
    char pad00[8];
    char lock[0x28];            // 0x08 CRITICAL_SECTION
};

struct Params_142039890 {
    uint64_t data[6];           // 0x00
    uint64_t flag;              // 0x30
    uint64_t tail;              // 0x38
};

struct Node_142039890;

extern Pool_142039890* DAT_14657c2a0;
extern Node_142039890* DAT_146577eb0;
Node_142039890* FUN_14211e560(Pool_142039890* pool, const char* name, void* owner, Params_142039890* params);

Node_142039890* FUN_142039890(const Params_142039890& source)
{
    Pool_142039890* pool = DAT_14657c2a0;
    if (!pool)
        return 0;
    EnterCriticalSection(pool->lock);
    if (DAT_146577eb0) {
        LeaveCriticalSection(pool->lock);
        return 0;
    }
    Params_142039890 params = source;
    params.flag = 1;
    DAT_146577eb0 = FUN_14211e560(DAT_14657c2a0, "Global", 0, &params);
    LeaveCriticalSection(pool->lock);
    return DAT_146577eb0;
}
}   // namespace f4m_142039890

// @f4 0x142039940
namespace f4m_142039940 {
struct ScaleformHeap;
struct HeapSettings
{
    uint32_t flags;
    uint64_t alignment;
    uint64_t granularity;
    uint64_t reserve;
    uint64_t directAllocationThreshold;
    uint64_t limit;
    uint64_t heapId;
    uint64_t arena;
};

ScaleformHeap* FUN_142039890(const HeapSettings& settings);

ScaleformHeap* FUN_142039940()
{
    HeapSettings settings;
    settings.arena = 0;
    settings.flags = 8;
    settings.alignment = 16;
    settings.granularity = 0x4000;
    settings.reserve = 0x4000;
    settings.directAllocationThreshold = 0x40000;
    settings.limit = 0;
    settings.heapId = 1;
    return FUN_142039890(settings);
}
}   // namespace f4m_142039940

// @f4 0x142039990
namespace f4m_142039990 {
// Does nothing (an empty override or callback).
void FUN_142039990()
{
}
}   // namespace f4m_142039990

// @f4 0x1420399a0
namespace f4m_1420399a0 {
extern void (*DAT_142c17538)(void);

void FUN_1420399a0(void)
{
    DAT_142c17538();
    return;
}
}   // namespace f4m_1420399a0

// @f4 0x1420399b0
namespace f4m_1420399b0 {
extern void (*DAT_142c17538)(void);

void FUN_1420399b0(void)
{
    DAT_142c17538();
    return;
}
}   // namespace f4m_1420399b0

// @f4 0x1420399c0
namespace f4m_1420399c0 {
struct Node_1420399c0 {
    void* unk00;                         
    Node_1420399c0* child[2];            
};

Node_1420399c0* FUN_1420399c0(Node_1420399c0** root, uint64_t key)
{
    Node_1420399c0* best = 0;
    uint64_t bestDist = (uint64_t)-1;
    Node_1420399c0* node = *root;

    if (node != 0) {
        Node_1420399c0* candidate = 0;
        uint64_t shiftedKey = key;

        for (;;) {
            uint64_t diff = (uint64_t)node - key;
            if ((uint64_t)node >= key && diff < bestDist) {
                best = node;
                bestDist = diff;
                if (diff == 0)
                    return node;
            }
            Node_1420399c0* right = node->child[1];
            uint64_t bit = shiftedKey >> 63;
            node = node->child[bit];
            if (right != 0 && right != node)
                candidate = right;
            if (node == 0)
                break;
            shiftedKey += shiftedKey;
        }

        while (candidate != 0) {
            uint64_t diff = (uint64_t)candidate - key;
            if ((uint64_t)candidate >= key && diff < bestDist) {
                bestDist = diff;
                best = candidate;
            }
            uint64_t index = (candidate->child[0] == 0);
            candidate = candidate->child[index];
        }
    }

    return best;
}
}   // namespace f4m_1420399c0

// @f4 0x142039a80
namespace f4m_142039a80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10;
};

struct Object2
{
    uint8_t pad0[0x98];
    unsigned char m98;
    uint8_t pad99[0x27];
    unsigned char mc0;
    uint8_t padc1[0x7];
    void* mc8;
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct Object4
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object5
{
    uint8_t pad0[0x98];
    unsigned char m98;
    uint8_t pad99[0x27];
    unsigned char mc0;
    uint8_t padc1[0x7];
    void* mc8;
};

struct Object6
{
    uint8_t pad0[0x30];
    void* m30;
};

extern void* DAT_14657c2a0;
extern void* DAT_142c17530;
extern void* DAT_142c17538;
Object4* FUN_1420399c0(void*, void*);
Object* FUN_14211e9c0(uintptr_t, void*);
void FUN_14211ef80(void*, Object4*, void*, bool);
void FUN_14211f020(void*, Object*, void*, int);

void FUN_142039a80(void* apArg1, void* apArg2)
{
    Object* result;
    Object2* value2;
    Object3* value8;
    Object4* result7;
    Object5* sub;
    void* value24;

    if (apArg2 == 0)
        return;

    result = FUN_14211e9c0((uintptr_t)DAT_14657c2a0, apArg2);
    if (result != 0)
    {
        value2 = result->m10;
        if (value2->mc0 != 0)
        {
            ((void (__stdcall*)(void*))DAT_142c17538)(&value2->m98);
            FUN_14211f020(value2->mc8, result, apArg2, 0);
            ((void (__stdcall*)(void*))DAT_142c17530)(&value2->m98);
        }
        else
        {
            FUN_14211f020(value2->mc8, result, apArg2, 0);
        }
        value24 = value2;
    }
    else
    {
        value8 = (Object3*)DAT_14657c2a0;
        ((void (__stdcall*)(void*))DAT_142c17538)(&value8->m8);
        result7 = FUN_1420399c0((uint8_t*)DAT_14657c2a0 + 0x48, apArg2);
        sub = (Object5*)(((uintptr_t)result7->m18) & 0xfffffffffffffffc);
        ((void (__stdcall*)(void*))DAT_142c17530)(&value8->m8);

        if (sub->mc0 != 0)
        {
            ((void (__stdcall*)(void*))DAT_142c17538)(&sub->m98);
            value8 = (Object3*)DAT_14657c2a0;
            ((void (__stdcall*)(void*))DAT_142c17538)(&value8->m8);
            FUN_14211ef80(sub->mc8, result7, apArg2, true);
            ((void (__stdcall*)(void*))DAT_142c17530)(&value8->m8);
            ((void (__stdcall*)(void*))DAT_142c17530)(&sub->m98);
        }
        else
        {
            value8 = (Object3*)DAT_14657c2a0;
            ((void (__stdcall*)(void*))DAT_142c17538)(&value8->m8);
            FUN_14211ef80(sub->mc8, result7, apArg2, true);
            ((void (__stdcall*)(void*))DAT_142c17530)(&value8->m8);
        }
        value24 = sub;
    }

    if (apArg2 == ((Object6*)value24)->m30)
    {
        void** vtable = *(void***)value24;
        ((void (__fastcall*)(void*))vtable[8])(value24);
    }
}
}   // namespace f4m_142039a80

// @f4 0x142039c00
namespace f4m_142039c00 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" void* DAT_14657c2a0;

struct Cls_142039c00 {
    void* vtable;
    uint8_t unk08[0x18];
};

extern "C" void FUN_142039c00(void* a, void* b, void* c)
{
    void* rbx = DAT_14657c2a0;
    EnterCriticalSection(reinterpret_cast<uint8_t*>(rbx) + 8);
    void* rax = DAT_14657c2a0;
    void* rcx = *reinterpret_cast<void**>(rax);
    void* fn = *reinterpret_cast<void**>(rcx);
    reinterpret_cast<void(__fastcall*)(void*, void*, void*, int)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(fn) + 0x20))(rcx, b, c, 8);
    LeaveCriticalSection(reinterpret_cast<uint8_t*>(rbx) + 8);
}
}   // namespace f4m_142039c00

// @f4 0x142039d10
namespace f4m_142039d10 {
class CriticalSectionGuard {
    CRITICAL_SECTION* lock_;
public:
    explicit CriticalSectionGuard(CRITICAL_SECTION* lock) : lock_(lock) { EnterCriticalSection(lock_); }
    ~CriticalSectionGuard() { LeaveCriticalSection(lock_); }
};

uint64_t FUN_142039d10(uint64_t arg1)
{
    CriticalSectionGuard lockGuard(reinterpret_cast<CRITICAL_SECTION*>(arg1 + 0x98));
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc8);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(value291 + 0x230);
    return value391;
}
}   // namespace f4m_142039d10

// @f4 0x142039da0
namespace f4m_142039da0 {
// Layout of the root memory statistics block  // src: PDB 1.10.155
struct RootStats
{
    unsigned __int64 SysMemFootprint;
    unsigned __int64 SysMemUsedSpace;
    unsigned __int64 PageMapFootprint;
    unsigned __int64 PageMapUsedSpace;
    unsigned __int64 BookkeepingFootprint;
    unsigned __int64 BookkeepingUsedSpace;
    unsigned __int64 DebugInfoFootprint;
    unsigned __int64 DebugInfoUsedSpace;
    unsigned __int64 UserDebugFootprint;
    unsigned __int64 UserDebugUsedSpace;
};

// Virtual table of the Scaleform memory heap  // src: PDB 1.10.155
struct MemoryHeapMH
{
    virtual void dtr_MemoryHeap() = 0;
    virtual void CreateArena() = 0;
    virtual void DestroyArena() = 0;
    virtual void ArenaIsEmpty() = 0;
    virtual void CreateHeap() = 0;
    virtual void SetLimitHandler() = 0;
    virtual void SetLimit() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void Alloc() = 0;
    virtual void Alloc_2() = 0;
    virtual void Realloc() = 0;
    virtual void Free() = 0;
    virtual void AllocAutoHeap() = 0;
    virtual void AllocAutoHeap_2() = 0;
    virtual void GetAllocHeap() = 0;
    virtual void GetUsableSize() = 0;
    virtual void AllocSysDirect() = 0;
    virtual void FreeSysDirect() = 0;
    virtual void GetStats() = 0;
    virtual unsigned __int64 GetFootprint() = 0;
    virtual unsigned __int64 GetTotalFootprint() = 0;
    virtual unsigned __int64 GetUsedSpace() = 0;
    virtual unsigned __int64 GetTotalUsedSpace() = 0;
    virtual void GetRootStats(RootStats *) = 0;
    virtual void VisitMem() = 0;
    virtual void VisitRootSegments() = 0;
    virtual void VisitHeapSegments() = 0;
    virtual void SetTracer() = 0;
    virtual void destroyItself() = 0;
    virtual void ultimateCheck() = 0;
    virtual void releaseCachedMem() = 0;
    virtual void dumpMemoryLeaks() = 0;
    virtual void checkIntegrity() = 0;
    virtual void getUserDebugStats(RootStats *) = 0;
};

// FUN_142039da0  // src: PDB 1.10.155 Scaleform::MemoryHeapMH::GetRootStats
void FUN_142039da0(MemoryHeapMH *apHeap, RootStats *apStats)
{
    apStats->UserDebugFootprint = 0;
    apStats->UserDebugUsedSpace = 0;
    apHeap->getUserDebugStats(apStats);
    apStats->DebugInfoFootprint = 0;
    apStats->DebugInfoUsedSpace = 0;
    apStats->SysMemFootprint = apHeap->GetTotalFootprint() + apStats->DebugInfoFootprint + apStats->UserDebugFootprint;

    apStats->SysMemUsedSpace = apHeap->GetTotalUsedSpace() + apStats->DebugInfoFootprint + apStats->UserDebugFootprint;
    apStats->PageMapFootprint = 0;
    apStats->PageMapUsedSpace = 0;
    apStats->BookkeepingFootprint = 0;
    apStats->BookkeepingUsedSpace = 0;
}
}   // namespace f4m_142039da0
