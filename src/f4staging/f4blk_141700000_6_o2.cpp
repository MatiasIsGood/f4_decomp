// src/f4staging/f4blk_141700000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141706020
namespace f4m_141706020 {
struct ScriptRuntime;
struct ScriptFrame;
struct ScriptStack;

struct ScriptOwner
{
    uint8_t runtimeState[0x80];
    ScriptRuntime* runtime;
};

struct ScriptInvocation
{
    ScriptOwner* owner;
    ScriptRuntime* runtime;
    ScriptStack* stack;
    uint8_t executionState[0x28];
    bool suspended;
};

ScriptFrame* FUN_14173dbe0(ScriptRuntime* runtime, ScriptFrame* frame);
void FUN_14173dc10(ScriptRuntime* runtime, ScriptStack* stack, ScriptFrame* frame,
                   uint32_t instruction, ScriptInvocation* invocation,
                   bool allowCallbacks, bool allowTasks, bool resume);

void FUN_141706020(ScriptInvocation* invocation, ScriptFrame* frame, uint32_t instruction)
{
    ScriptRuntime* runtime = invocation->runtime;
    ScriptStack* stack = invocation->stack;
    if (!runtime)
        runtime = invocation->owner->runtime;

    invocation->stack = 0;
    ScriptFrame* effectiveFrame = FUN_14173dbe0(runtime, frame);
    FUN_14173dc10(runtime, stack, effectiveFrame, instruction, invocation, true, true, true);
    invocation->stack = stack;
    invocation->suspended = false;
}
}   // namespace f4m_141706020

// @f4 0x1417068b0
namespace f4m_1417068b0 {
// Does nothing (an empty override or callback).
void FUN_1417068b0()
{
}
}   // namespace f4m_1417068b0

// @f4 0x1417068c0
namespace f4m_1417068c0 {
// src: reasoned; a stub that reports no value.
int FUN_1417068c0()
{
    return 0;
}
}   // namespace f4m_1417068c0

// @f4 0x1417068d0
namespace f4m_1417068d0 {
namespace
{
struct AnimDBHandle;
struct AssetEntry;
struct AssetArena;
}

void FUN_141b10830(uint32_t& arCRC, uint64_t auiValue, uint32_t auiSeed);
void* FUN_14170ebc0(AssetArena* apArena);
AnimDBHandle& FUN_1416aa2b0(AnimDBHandle* apDest, const AnimDBHandle& arSrc);

namespace
{
struct AnimDBHandle
{
    void* pEntry;

    AnimDBHandle() : pEntry(0) {}
    AnimDBHandle& operator=(const AnimDBHandle& arOther)
    {
        return FUN_1416aa2b0(this, arOther);
    }
};

struct AssetEntry
{
    AssetEntry* pNext;
    AnimDBHandle Handle;
};

struct AssetArena
{
    void* pFirstPage;
    void* pCurrentPage;
    void* pFreeList;
    uint32_t uiAllocatedCount;
    uint32_t uiPageCapacity;
    void* pAllocatorData;
    uint64_t uiReservedA;
    uint64_t uiReservedB;
    uint64_t uiReservedC;

    void* Reserve()
    {
        return FUN_14170ebc0(this);
    }
};

struct BSResourceAssetLoader
{
    void* pVftable;
    void* pContext;
    AssetArena Entries;
    AssetEntry** ppBuckets;
    AssetEntry* pLastEntry;
    uint64_t uiBucketCount;
    uint64_t uiEntryCount;
    bool bInitialized;
    bool bSkipLookup;

    bool AddHandle(AnimDBHandle& arHandle);
};

// src: PC_PDB_2019 0x1417068d0
bool BSResourceAssetLoader::AddHandle(AnimDBHandle& arHandle)
{
    uint32_t uiHash;
    FUN_141b10830(uiHash, reinterpret_cast<uint64_t>(arHandle.pEntry), 0);
    AssetEntry** ppBucket = &ppBuckets[uiHash & 0x1ff];
    bool bAdded = true;
    if (!bSkipLookup)
    {
        for (AssetEntry* pEntry = *ppBucket; pEntry; pEntry = pEntry->pNext)
        {
            if (pEntry->Handle.pEntry == arHandle.pEntry)
            {
                pLastEntry = pEntry;
                bAdded = false;
                break;
            }
        }
    }
    if (bAdded)
    {
        AssetEntry* pNew = new (Entries.Reserve()) AssetEntry;
        pNew->pNext = *ppBucket;
        pNew->Handle = arHandle;
        *ppBucket = pNew;
        pLastEntry = pNew;
    }
    return bAdded;
}
}
}   // namespace f4m_1417068d0

// @f4 0x1417069a0
namespace f4m_1417069a0 {
extern char DAT_145b069e0[];

// The object queried; slot 4 creates a result for (first, second, context).
struct Builder1417069a0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* Create(void* first, void* second, void* context);
    char pad08[0x6a];
    bool succeeded;  // 72
};
void FUN_14170e970(Builder1417069a0* builder, void* argument);

// Create a result from (first, second) into `*result`, pass `argument` on, and report whether it succeeded.
bool FUN_1417069a0(void* first, void* second, Builder1417069a0* builder, void** result, void* argument)
{
    *result = builder->Create(first, second, DAT_145b069e0);
    FUN_14170e970(builder, argument);
    return builder->succeeded;
}
}   // namespace f4m_1417069a0

// @f4 0x141706c60
namespace f4m_141706c60 {
struct Iter_141706c60
{
    char pad[0x70];
};

struct Node_141706c60
{
    char pad[0x40];
    uint16_t index;   // 0x40
    uint8_t pad42;
    uint8_t kind;     // 0x43
};

struct Owner_141706c60
{
    char pad[0x98];
    uint32_t count;   // 0x98
    char pad2[0x1a8 - 0x9c];
    uint16_t total;   // 0x1a8
};

void FUN_141705c30(Iter_141706c60* it, int mode, Owner_141706c60* owner) throw();
Node_141706c60* FUN_141705d60(Iter_141706c60* it) throw();
Node_141706c60* FUN_1416fcbe0() throw();
void FUN_1416351a0(void* p) throw();
void FUN_141635740(Iter_141706c60* it) throw();

void FUN_141706c60(Owner_141706c60* owner)
{
    Iter_141706c60 it;
    FUN_141705c30(&it, 4, owner);
    uint16_t n = 0;
    for (Node_141706c60* node = FUN_141705d60(&it); node; node = FUN_141705d60(&it))
    {
        if (node->kind == 8 && node != FUN_1416fcbe0())
        {
            node->index = n;
            ++n;
        }
    }
    owner->total = n;
    owner->count = 0;
    FUN_1416351a0((char*)&it + 0x40);
    FUN_141635740(&it);
}
}   // namespace f4m_141706c60

// @f4 0x141706d10
namespace f4m_141706d10 {
struct State_141706d10 {
    char unk00[0x58];
    unsigned int count;  // 58
};

struct Object_141706d10 {
    char unk00[0xc8];
    State_141706d10* state;  // c8
};

Object_141706d10* FUN_1417069f0(void* a, void* b);

// src: reasoned; clears the +0x58 counter of the state of what FUN_1417069f0 finds. Name unknown.
Object_141706d10* FUN_141706d10(void* a, void* b)
{
    Object_141706d10* object = FUN_1417069f0(a, b);
    if (object) {
        State_141706d10* state = object->state;
        if (state) {
            state->count = 0;
        }
    }
    return object;
}
}   // namespace f4m_141706d10
