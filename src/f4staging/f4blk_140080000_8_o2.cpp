// src/f4staging/f4blk_140080000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <new>

// @f4 0x140088060
namespace f4m_140088060 {
extern "C" void* FUN_1400436a0(void* a, uint8_t x);
void FUN_140088060(void* a, int* b)
{
    void* r = FUN_1400436a0(a, 0x19);
    if (r) *(int*)((char*)r + 0x24) = *b;
}
}   // namespace f4m_140088060

// @f4 0x140088090
namespace f4m_140088090 {
extern "C" void* FUN_1400436a0(void* a, uint8_t x);
void FUN_140088090(void* a, uint32_t v)
{
    uint32_t t = v;
    void* r = FUN_1400436a0(a, 0x19);
    if (r) *(uint32_t*)((char*)r + 0x20) = t;
}
}   // namespace f4m_140088090

// @f4 0x140088300
namespace f4m_140088300 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool alignedBlock) throw();

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class BSExtraData;
class ExtraLeveledItem;
class ExtraDataList;

BSExtraData* FUN_1400436a0(ExtraDataList* list, uint8_t type) throw();
void FUN_140042fa0(ExtraDataList* list, BSExtraData* extra) throw();
ExtraLeveledItem* FUN_1400b8e60(ExtraLeveledItem* extra, uint32_t levItemFormID) throw();

class BSExtraData
{
public:
    void*        vtable;    // 00
    BSExtraData* next;      // 08
    uint16_t     flags;     // 10
    uint8_t      type;      // 12
};

// src: RTTI (ExtraLeveledItem, extra data type 0x2E).
class ExtraLeveledItem : public BSExtraData
{
public:
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    uint32_t levItemFormID;  // 18
};

class ExtraDataList
{
public:
    void SetLeveledItem(uint32_t levItemFormID);
};

// Reasoned name: updates or adds the ExtraLeveledItem entry of the list.
void ExtraDataList::SetLeveledItem(uint32_t levItemFormID)
{
    MemoryContextScope scope(0x5e);
    ExtraLeveledItem* extra = (ExtraLeveledItem*)FUN_1400436a0(this, 0x2e);
    if (!extra)
    {
        ExtraLeveledItem* memory = (ExtraLeveledItem*)ExtraLeveledItem::operator new(sizeof(ExtraLeveledItem));
        FUN_140042fa0(this, memory ? FUN_1400b8e60(memory, levItemFormID) : 0);
    }
    else
        extra->levItemFormID = levItemFormID;
}
}   // namespace f4m_140088300

// @f4 0x1400883d0
namespace f4m_1400883d0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct BSExtraData {
    void* vtable;
    BSExtraData* next;
    uint8_t type;
    void* owner;       // +0x18
};

class ExtraDataList {
public:
    BSExtraData* GetByType(uint8_t type);
};

class ExtraOwner_FUN_1400b8ef0 : public BSExtraData {
public:
    ExtraOwner_FUN_1400b8ef0(void* owner) throw();
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
};
extern void FUN_140042fa0(ExtraDataList* list, BSExtraData* extra);
extern void FUN_140043ea0(ExtraDataList* list, uint8_t type);

void FUN_1400883d0(ExtraDataList* list, void* owner)
{
    ContextSave context(0x5e);
    if (owner) {
        BSExtraData* existing = list->GetByType(0xb);
        if (!existing) {
            ExtraOwner_FUN_1400b8ef0* created = new ExtraOwner_FUN_1400b8ef0(owner);
            FUN_140042fa0(list, created);
        } else {
            existing->owner = owner;
        }
    } else {
        FUN_140043ea0(list, 0xb);
    }
    context.Restore();
}
}   // namespace f4m_1400883d0

// @f4 0x140088830
namespace f4m_140088830 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern "C" unsigned DAT_1467347b4;

// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.

// ExtraDataList::GetExtraData  // src: PDB 1.10.155
extern void* FUN_1400436a0(void* aList, unsigned char aType);
// ExtraDataList::AddExtra  // src: PDB 1.10.155
extern void FUN_140042fa0(void* aList, void* aExtra);
// ExtraDataList::RemoveExtra  // src: PDB 1.10.155
extern void FUN_140043ea0(void* aList, unsigned char aType);
// ExtraRagDollData::ExtraRagDollData  // src: PDB 1.10.155
extern void* FUN_1400b8f40(void* aMemory);
// RagDollData::RagDollData  // src: PDB 1.10.155
extern void* FUN_1401e3110(void* aMemory);
// RagDollData::Copy  // src: PDB 1.10.155
extern void FUN_1401e32d0(void* aThis, void* apRagData);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern void* FUN_141b0efd0(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f450(void* aBuffer, void* aFence);

struct ExtraRagDollData
{
    char pad[0x18];
    void* pRagDollData; // src: PDB 1.10.155
};

// Saves the thread-local marker on construction; the caller restores it when done.
struct Marker
{
    int saved;
    Marker() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x5e; }
};

// FUN_140088830 - ExtraDataList::SetRagDollDataFromCopy  // src: PC_PDB_2019 0x140088830
void FUN_140088830(void* aList, void* apRagData)
{
    Marker marker;

    if (apRagData != nullptr)
    {
        void* found = FUN_1400436a0(aList, 0x14);
        ExtraRagDollData* extra;
        if (found == nullptr)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
            void* ragData = nullptr;
            if (memory)
                extra = (ExtraRagDollData*)FUN_1400b8f40(memory);
            else
                extra = nullptr;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            void* ragMemory = FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
            if (ragMemory)
                ragData = FUN_1401e3110(ragMemory);
            extra->pRagDollData = ragData;
            FUN_140042fa0(aList, extra);
        }
        else
        {
            extra = (ExtraRagDollData*)found;
        }
        FUN_1401e32d0(extra->pRagDollData, apRagData);
        DAT_146a8c9c0 = marker.saved;
    }
    else
    {
        FUN_140043ea0(aList, 0x14);
        DAT_146a8c9c0 = marker.saved;
    }
}
}   // namespace f4m_140088830

// @f4 0x140088a50
namespace f4m_140088a50 {
uint64_t FUN_1400436a0(uint64_t, uint8_t);

uint64_t FUN_140088a50(uint64_t arg1)
{
    const uint64_t callResult1 = FUN_1400436a0(arg1, 0x19);
    if (!(callResult1 == 0)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x2a);
        return static_cast<uint64_t>(static_cast<uint32_t>(value2));
    }
    return callResult1;
}
}   // namespace f4m_140088a50

// @f4 0x140088a80
namespace f4m_140088a80 {
extern void* FUN_1400436a0(void*, uint8_t);

void FUN_140088a80(void* self, uint8_t value)
{
    uint8_t v = value;
    void* p = FUN_1400436a0(self, 0x19);
    if (p)
        *(uint8_t*)((char*)p + 0x28) = v;
}
}   // namespace f4m_140088a80

// @f4 0x140088ab0
namespace f4m_140088ab0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140088ab0
{
    explicit ScopedMemoryContext_140088ab0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140088ab0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class BSExtraData
{
public:
    virtual ~BSExtraData() throw();
    BSExtraData* pNext;
    uint16_t flags;
    uint8_t type;
};

class ExtraDistantData : public BSExtraData
{
public:
    ExtraDistantData() throw();
    NiPoint3 vNormal;       // 0x18
};

class ExtraDataList
{
public:
    void SetDistantDataNormal(const NiPoint3& aNormal);
    BSExtraData* GetExtraData(uint8_t type) const throw();
    BSExtraData* AddExtra(BSExtraData* extra) throw();
};

// src: PC_PDB_2019 0x140088ab0
void ExtraDataList::SetDistantDataNormal(const NiPoint3& aNormal)
{
    ScopedMemoryContext_140088ab0 scope(0x5e);
    ExtraDistantData* extra = (ExtraDistantData*)GetExtraData(0x13);
    if (!extra)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x28, 0, false);
        extra = memory ? new (memory) ExtraDistantData() : 0;
        AddExtra(extra);
    }
    extra->vNormal.x = aNormal.x;
    extra->vNormal.y = aNormal.y;
    extra->vNormal.z = aNormal.z;
}
}   // namespace f4m_140088ab0

// @f4 0x140088b90
namespace f4m_140088b90 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned DAT_1467347b4;

// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.
extern __declspec(thread) int DAT_146a8c9c0;

// ExtraDataList::GetExtraData  // src: PDB 1.10.155
extern void* FUN_1400436a0(void* aList, unsigned char aType);
// ExtraDataList::AddExtra  // src: PDB 1.10.155
extern void FUN_140042fa0(void* aList, void* aExtra);
// ExtraDataList::RemoveExtra  // src: PDB 1.10.155
extern void FUN_140043ea0(void* aList, unsigned char aType);
// ExtraDistantData::ExtraDistantData  // src: PDB 1.10.155
extern void* FUN_1400b9a80(void* aMemory);
// ExtraDistantData::UpdateFromLand  // src: PDB 1.10.155
extern void FUN_1400b9af0(void* aExtra, void* apLand, const void* aCoord);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern void* FUN_141b0efd0(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f450(void* aBuffer, void* aFence);

// Saves the thread-local marker on construction; the caller restores it when done.
struct Marker
{
    int saved;
    Marker() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x5e; }
};

// FUN_140088b90 - ExtraDataList::UpdateDistantData  // src: PDB 1.10.155
void FUN_140088b90(void* aList, void* apLand, const void* aCoord)
{
    Marker marker;

    if (apLand != nullptr)
    {
        void* extra = FUN_1400436a0(aList, 0x13);
        if (extra == nullptr)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(DAT_1438cc980, 0x28, 0, false);
            if (memory)
                extra = FUN_1400b9a80(memory);
            else
                extra = nullptr;
            FUN_140042fa0(aList, extra);
        }
        FUN_1400b9af0(extra, apLand, aCoord);
    }
    else
    {
        FUN_140043ea0(aList, 0x13);
    }

    DAT_146a8c9c0 = marker.saved;
}
}   // namespace f4m_140088b90

// @f4 0x140088d60
namespace f4m_140088d60 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140088d60
{
    explicit ScopedMemoryContext_140088d60(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140088d60() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct BSExtraData
{
    char pad00[0x18];
    uint32_t value;         // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

class ExtraOutfitItem : public BSExtraData
{
public:
    ExtraOutfitItem(uint32_t item) throw();
};

struct Source_140088d60
{
    char pad00[0x14];
    uint32_t item;          // 0x14
};

void FUN_140042fa0(ExtraDataList* list, BSExtraData* extra) throw();

void FUN_140088d60(ExtraDataList* list, Source_140088d60* source)
{
    ScopedMemoryContext_140088d60 scope(0x5e);
    BSExtraData* extra = list->GetByType(0x8e);
    if (!extra)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
        extra = memory ? new (memory) ExtraOutfitItem(source->item) : 0;
        FUN_140042fa0(list, extra);
    }
    else
    {
        extra->value = source->item;
    }
}
}   // namespace f4m_140088d60
