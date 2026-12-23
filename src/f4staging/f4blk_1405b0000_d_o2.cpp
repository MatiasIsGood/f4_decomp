// src/f4staging/f4blk_1405b0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "TESForm.h"
#include <new>

// @f4 0x1405bda10
namespace f4m_1405bda10 {
class Actor1405bda10;

bool FUN_14012e470(Actor1405bda10* actor, void* arg1, void* arg2);
bool FUN_140131330(Actor1405bda10* actor, uint32_t value);
uint32_t FUN_1401312a0(Actor1405bda10* actor);

extern uint8_t DAT_1436d6c08;

class Actor1405bda10
{
public:
    char unk000[0x2a8];
    uint32_t ownerFormID;  // 2A8
};

class Owner1405bda10
{
public:
    bool IsEligibleActor(Actor1405bda10* actor);

    char unk000[0x14];
    uint32_t formID;     // 014
    char unk018[0x248];
    uint32_t required;   // 260
};

// src: reasoned name (checks that the actor passes every requirement and belongs to this form)
bool Owner1405bda10::IsEligibleActor(Actor1405bda10* actor)
{
    if (actor && required && FUN_14012e470(actor, 0, 0) && FUN_140131330(actor, required) &&
        FUN_1401312a0(actor) == DAT_1436d6c08 && actor->ownerFormID == formID)
        return true;
    return false;
}
}   // namespace f4m_1405bda10

// @f4 0x1405bda90
namespace f4m_1405bda90 {
uint64_t FUN_1405c6a90(uint64_t, uint32_t, uint64_t);

extern uint64_t DAT_1458cf080;

uint64_t FUN_1405bda90(uint64_t arg1)
{
    uint64_t outputValue1;
    outputValue1 = arg1;
    const uint64_t value2 = DAT_1458cf080;
    const uint64_t callResult1 = FUN_1405c6a90(value2, 0x2d, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_1405bda90

// @f4 0x1405bdac0
namespace f4m_1405bdac0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
        return eResult;
    }
};

class Actor;

// src: PC_PDB_2019 (TESPackage, 200 bytes)
class TESPackage : public TESForm
{
public:
    bool QualifyAsCurrentPackage(Actor* apActor);
};

// src: PC_PDB_2019 (BGSListForm, 72 bytes: ArrayOfForms at 0x20)
class BGSListForm : public TESForm
{
public:
    BSTArray<TESForm*> ArrayOfForms;
};

// src: PC_PDB_2019 (TESNPC)
class TESNPC
{
public:
    TESPackage* ComputePackage(Actor* apActor, BGSListForm* apFormList);
};

// Finds the first package in a list that qualifies as the actor's current package.
struct FindCurrentPackageFunctor
{
    Actor* pActor;
    TESPackage* pPackage;

    BSContainer::ForEachResult operator()(TESForm* apForm)
    {
        TESPackage* pCurrent = static_cast<TESPackage*>(apForm);
        if (pCurrent && pCurrent->QualifyAsCurrentPackage(pActor))
        {
            pPackage = pCurrent;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x1405bdac0
TESPackage* TESNPC::ComputePackage(Actor* apActor, BGSListForm* apFormList)
{
    TESPackage* pPackage = 0;
    if (apFormList)
    {
        FindCurrentPackageFunctor kFunctor = { apActor, 0 };
        apFormList->ArrayOfForms.ForEach(kFunctor);
        pPackage = kFunctor.pPackage;
    }
    return pPackage;
}
}   // namespace f4m_1405bdac0

// @f4 0x1405bdb50
namespace f4m_1405bdb50 {
// src: PC_PDB_2019 0x1405bdb50 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_143733ce0;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
bool FUN_14292bbe0(uint8_t*);
int32_t FUN_1405a2560(uint8_t*);
uint8_t FUN_1401304d0(uint8_t*);
uint8_t* FUN_140153690(uint8_t*, int32_t);
uint8_t* FUN_141b0efd0(uint8_t*, uint64_t, uint32_t, bool);
void FUN_1402a48e0(uint8_t*, uint8_t*);
void FUN_1402aa9c0(uint8_t*);
void FUN_141b0f2e0(uint8_t*, uint8_t*, bool);
void FUN_141b0f450(uint8_t*, uint8_t*);
void FUN_141b10d00(uint8_t*);
void FUN_141b10fc0(uint8_t*);
void FUN_141b10fd0(uint8_t*);
void FUN_141b111f0(uint8_t*);
void FUN_141b11250(uint8_t*);

void FUN_1405bdb50(uint8_t* self, bool a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint8_t* v8;
    uint64_t v9;
    uint64_t v10;
    uint8_t* v11;
    uint64_t v12;
    uint8_t* v13;
    uint64_t v14;
    uint8_t* v15;
    uint64_t v16;
    uint64_t v17;
    uint8_t* v18;
    uint8_t* r0;
    uint64_t t1;
    int32_t r2;
    uint8_t* r3;
    uint8_t r4;
    bool r5;
    uint64_t t6;
    uint64_t t7;
    uint64_t t8;
    if (((uint8_t)((uint8_t)(*(uint32_t*)(self + 0x10) >> (uint8_t)0xe) & (uint8_t)0x1) != (uint8_t)0x0)) {
        if ((*(uint64_t*)(self + 0x300) != (uint64_t)0)) {
            FUN_1402aa9c0((uint8_t*)*(uint64_t*)(self + 0x300));
            v1 = (uint8_t*)(uint32_t)(uint8_t)a1;
        } else {
            if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
            }
            r0 = FUN_141b0efd0(DAT_1438cc980, (uint64_t)(0 + 0x18), 0, false);
            if (((uint64_t)r0 != (uint64_t)0)) {
                FUN_141b10fd0(r0);
                FUN_141b10d00((r0 + 0x10));
                if ((*(uint64_t*)(r0) != (uint64_t)0)) {
                    *(uint32_t*)(r0 + 0x10) = 0;
                }
                *(uint32_t*)(r0 + 0x10) = 0;
                v0 = r0;
            } else {
                v0 = 0;
            }
            *(uint64_t*)(self + 0x300) = (uint64_t)v0;
            v1 = v0;
        }
        t1 = *(uint64_t*)(self + 0x1b8);
        if ((t1 != (uint64_t)0)) {
            r2 = FUN_1405a2560(self);
            if ((*(uint64_t*)(((uint8_t*)(uint8_t*)t1 + (int64_t)r2 * 8) + 0x698) != (uint64_t)0)) {
                v2 = *(uint64_t*)(((uint8_t*)(uint8_t*)t1 + (int64_t)r2 * 8) + 0x698);
                v3 = *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(((uint8_t*)(uint8_t*)t1 + (int64_t)r2 * 8) + 0x698));
            } else {
                v2 = (uint64_t)0;
                v3 = 0;
            }
            v4 = t1;
            v5 = v3;
        } else {
            v4 = (uint64_t)0;
            v5 = 0;
        }
        FUN_1402a48e0((uint8_t*)*(uint64_t*)(self + 0x300), (uint8_t*)v5);
        return;
    } else {
        r3 = FUN_140153690(self, (int32_t)((uint32_t)a1 | 0xffffffffu));
        if (((uint8_t)(uint8_t)a1 != (uint8_t)0x0)) {
            if (((uint8_t)((uint8_t)(*(uint32_t*)(self + 0x70) >> (uint8_t)0x2) & (uint8_t)0x1) == (uint8_t)0x0)) {
                if ((DAT_143733ce0 != (uint8_t)0x0)) {
                    r4 = FUN_1401304d0(r3);
                    if ((r4 != (uint8_t)0x0)) {
                        r5 = FUN_14292bbe0((r3 + 0x70));
                        if (((uint8_t)r5 != (uint8_t)0x0)) {
                            t6 = *(uint64_t*)(self + 0x300);
                            if ((t6 != (uint64_t)0)) {
                                FUN_1402aa9c0((uint8_t*)t6);
                                if ((*(uint64_t*)((uint8_t*)(uint8_t*)t6) != (uint64_t)0)) {
                                    FUN_141b111f0((uint8_t*)t6);
                                    *(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x10) = 0;
                                }
                                FUN_141b10fc0((uint8_t*)(t6 + (uint64_t)0x10));
                                FUN_141b11250((uint8_t*)t6);
                                if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                                    FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
                                }
                                FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)t6, false);
                                v6 = t6;
                            } else {
                                v6 = (uint64_t)0;
                            }
                            *(uint64_t*)(self + 0x300) = (uint64_t)0;
                            v7 = v6;
                            v8 = 0;
                        } else {
                            v7 = (uint64_t)(uint32_t)(uint8_t)a1;
                            v8 = r3;
                        }
                        v10 = v7;
                        v11 = v8;
                    } else {
                        t7 = *(uint64_t*)(self + 0x300);
                        if ((t7 != (uint64_t)0)) {
                            FUN_1402aa9c0((uint8_t*)t7);
                            if ((*(uint64_t*)((uint8_t*)(uint8_t*)t7) != (uint64_t)0)) {
                                FUN_141b111f0((uint8_t*)t7);
                                *(uint32_t*)((uint8_t*)(uint8_t*)t7 + 0x10) = 0;
                            }
                            FUN_141b10fc0((uint8_t*)(t7 + (uint64_t)0x10));
                            FUN_141b11250((uint8_t*)t7);
                            if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                                FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
                            }
                            FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)t7, false);
                            v9 = t7;
                        } else {
                            v9 = (uint64_t)0;
                        }
                        *(uint64_t*)(self + 0x300) = (uint64_t)0;
                        v10 = v9;
                        v11 = 0;
                    }
                    v12 = v10;
                    v13 = v11;
                } else {
                    v12 = (uint64_t)(uint32_t)(uint8_t)a1;
                    v13 = r3;
                }
                v14 = v12;
                v15 = v13;
            } else {
                v14 = (uint64_t)(uint32_t)(uint8_t)a1;
                v15 = r3;
            }
            v17 = v14;
            v18 = v15;
        } else {
            t8 = *(uint64_t*)(self + 0x300);
            if ((t8 != (uint64_t)0)) {
                FUN_1402aa9c0((uint8_t*)t8);
                if ((*(uint64_t*)((uint8_t*)(uint8_t*)t8) != (uint64_t)0)) {
                    FUN_141b111f0((uint8_t*)t8);
                    *(uint32_t*)((uint8_t*)(uint8_t*)t8 + 0x10) = 0;
                }
                FUN_141b10fc0((uint8_t*)(t8 + (uint64_t)0x10));
                FUN_141b11250((uint8_t*)t8);
                if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                    FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
                }
                FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)t8, false);
                v16 = t8;
            } else {
                v16 = (uint64_t)0;
            }
            *(uint64_t*)(self + 0x300) = (uint64_t)0;
            v17 = v16;
            v18 = 0;
        }
        return;
    }
}
}   // namespace f4m_1405bdb50

// @f4 0x1405bdd00
namespace f4m_1405bdd00 {
class MemoryManager;

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // allocates from the heap

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_141b10fd0(void* allocator) throw();   // the heap allocator's constructor
void FUN_141b10d00(uint32_t* size) throw();    // the array base's constructor

// A list built for a reference (0x18 bytes).
struct DD00List {
    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10

    __forceinline DD00List()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base.size);
        if (allocator.data) {
            base.size = 0;
        }
        base.size = 0;
    }
};

// What a kind's holder holds first.
struct DD00Holder {
    void* first;   // 00
};

// The owner of the holders: one per kind at +0x698.
struct DD00Owner {
    char unk000[0x698];        // 000
    DD00Holder* holders[1];    // 698
};

// The reference: its owner at +0x1B8 and its list at +0x300.
struct DD00Reference {
    char unk000[0x1B8];        // 000
    DD00Owner* owner;          // 1B8
    char unk1C0[0x140];        // 1C0
    DD00List* list;            // 300
};

int32_t FUN_1405a2560(DD00Reference* reference);                                     // the reference's kind
void FUN_1402a4980(DD00List* list, void* source, uint16_t unk1, float unk2, uint32_t unk3);  // fills the list
void FUN_1405cdee0(DD00List* list, uint32_t flags);                                  // deletes the list

// src: reasoned name (rebuilds a reference's list; the real name is not known yet).
// When the owner has a holder for the reference's kind: makes the reference's list on first use, fills it from the
// holder's first entry, and deletes it again when it stays empty.
void FUN_1405bdd00(DD00Reference* reference, uint16_t unk1, float unk2, uint32_t unk3)
{
    DD00Owner* owner = reference->owner;
    if (!owner) {
        return;
    }
    DD00Holder* holder = owner->holders[FUN_1405a2560(reference)];
    if (!holder) {
        return;
    }
    void* first = holder->first;
    if (!first) {
        return;
    }
    if (!reference->list) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(DD00List), 0, false);
        reference->list = memory ? new (memory) DD00List : NULL;
    }
    if (reference->list) {
        FUN_1402a4980(reference->list, first, unk1, unk2, unk3);
    }
    if (reference->list && !reference->list->base.size) {
        FUN_1405cdee0(reference->list, 1);
        reference->list = NULL;
    }
}
}   // namespace f4m_1405bdd00

// @f4 0x1405bde40
namespace f4m_1405bde40 {
extern "C" int32_t FUN_1405a2560(void* self);

struct TESNPC_1405bde40 {
    uint8_t unk000[0x1b8];
    void* unk1b8;
};

extern "C" void* FUN_1405bde40(TESNPC_1405bde40* self)
{
    void* obj = self->unk1b8;
    if (obj != nullptr) {
        int32_t sex = FUN_1405a2560(self);
        void** slot = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + static_cast<int64_t>(sex) * 8 + 0x698);
        void* result = *slot;
        if (result != nullptr) {
            return *reinterpret_cast<void**>(result);
        }
    }
    return nullptr;
}
}   // namespace f4m_1405bde40

// @f4 0x1405bde80
namespace f4m_1405bde80 {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern char DAT_143715828[];

extern "C" {
    void FUN_141b0f450(void* apBuffer, uint32_t* apFence);
    void* FUN_141b0efd0(void* apThis, uint64_t aSize, uint32_t aAlign, bool abAligned);
    void FUN_141b0f2e0(void* apThis, void* apMemory, bool abAligned);
    void FUN_1405cc030(void* apTable);
    void FUN_1405c5420(void* apSource, void* apDest);
}

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

struct Map
{
    char pad0[0xc];
    volatile uint32_t size;
    uint32_t capacity;
    uint32_t f14;
    void* f18;
    char pad20[0x10];
    void* f28;

    Map(void* apInit)
    {
        *(uint64_t*)((char*)this + 0xc) = 0;
        *(uint32_t*)((char*)this + 0x14) = 0;
        *(void**)((char*)this + 0x18) = apInit;
        *(uint64_t*)((char*)this + 0x28) = 0;
    }
};

struct NPC
{
    char pad[0x2f8];
    Map* morphMap;
};

// src: PC_PDB_2019 0x1405bde80
void CopyMorphSlidersFrom(NPC* apThis, const Map* apSource)
{
    if (apSource->size != apSource->capacity)
    {
        void* zero = 0;
        if (!apThis->morphMap)
        {
            MemoryManager& mgr = MemoryManager::GetSingleton();
            void* memory = FUN_141b0efd0(&mgr, 0x30, 0, false);
            Map* map = memory ? new (memory) Map(DAT_143715828) : (Map*)zero;
            apThis->morphMap = map;
        }
        FUN_1405c5420((void*)apSource, apThis->morphMap);
        return;
    }
    Map* old = apThis->morphMap;
    if (old)
    {
        FUN_1405cc030((char*)old + 8);
        MemoryManager::GetSingleton();
        FUN_141b0f2e0(DAT_1438cc980, old, false);
        apThis->morphMap = 0;
    }
}
}   // namespace f4m_1405bde80

// @f4 0x1405bdf80
namespace f4m_1405bdf80 {
enum class SkinRegion : uint32_t {
    Head = 0,
    Chest = 1,
    Arm = 2,
    Abdomen = 3,
    LowerBody = 4
};

struct SkinNodeName {
    const char* text;
};

struct SkinRegionEntry {
    SkinNodeName name;
    SkinRegion region;
    SkinRegionEntry* next;
};

struct SkinRegionMap {
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const SkinRegionEntry* chainEnd;
    size_t allocatorState;
    SkinRegionEntry* entries;
};

struct SkinNodeKeyPolicy {};

extern SkinRegionMap DAT_1437156d0;

SkinNodeName* FUN_141b41d40(SkinNodeName* name, const char* text);
void FUN_141b41e60(SkinNodeName* name);
void FUN_141b10830(uint32_t* hash, const char* text, uint32_t seed);
bool FUN_1405ca050(SkinRegionMap* lookup, SkinRegionEntry* entries, uint32_t hash,
                   const SkinNodeName& name, const SkinRegion& region, const SkinNodeKeyPolicy& policy);
void FUN_1405d19a0(SkinRegionMap* lookup);

void FUN_1405bdf80()
{
    SkinNodeName name;

    {
        const SkinRegion region = SkinRegion::Head;
        const SkinNodeName* key = FUN_141b41d40(&name, "Head_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Head;
        const SkinNodeName* key = FUN_141b41d40(&name, "Face_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Head;
        const SkinNodeName* key = FUN_141b41d40(&name, "Neck1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = FUN_141b41d40(&name, "Neck_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = FUN_141b41d40(&name, "chest_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = FUN_141b41d40(&name, "LBreast_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = FUN_141b41d40(&name, "RBreast_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = FUN_141b41d40(&name, "Chest_Rear_Skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = FUN_141b41d40(&name, "Chest_Upper_Skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = FUN_141b41d40(&name, "Neck_Low_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = FUN_141b41d40(&name, "Spine2_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = FUN_141b41d40(&name, "UpperBelly_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = FUN_141b41d40(&name, "Spine2_Rear_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Abdomen;
        const SkinNodeName* key = FUN_141b41d40(&name, "Spine1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Abdomen;
        const SkinNodeName* key = FUN_141b41d40(&name, "Belly_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Abdomen;
        const SkinNodeName* key = FUN_141b41d40(&name, "Spine1_Rear_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = FUN_141b41d40(&name, "LArm_ForeArm3_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = FUN_141b41d40(&name, "LArm_ForeArm2_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = FUN_141b41d40(&name, "LArm_ForeArm1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = FUN_141b41d40(&name, "LArm_UpperTwist2_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = FUN_141b41d40(&name, "LArm_UpperFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = FUN_141b41d40(&name, "LArm_UpperTwist1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = FUN_141b41d40(&name, "LArm_UpperArm_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = FUN_141b41d40(&name, "LArm_CollarBone_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = FUN_141b41d40(&name, "LArm_ShoulderFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = FUN_141b41d40(&name, "RArm_ForeArm3_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = FUN_141b41d40(&name, "RArm_ForeArm2_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = FUN_141b41d40(&name, "RArm_ForeArm1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = FUN_141b41d40(&name, "RArm_UpperTwist2_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = FUN_141b41d40(&name, "RArm_UpperFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = FUN_141b41d40(&name, "RArm_UpperTwist1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = FUN_141b41d40(&name, "RArm_UpperArm_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = FUN_141b41d40(&name, "RArm_CollarBone_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = FUN_141b41d40(&name, "RArm_ShoulderFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = FUN_141b41d40(&name, "LLeg_Calf_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = FUN_141b41d40(&name, "LLeg_Calf_Low_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = FUN_141b41d40(&name, "LLeg_Thigh_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = FUN_141b41d40(&name, "LLeg_Thigh_Low_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = FUN_141b41d40(&name, "LLeg_Thigh_Fat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = FUN_141b41d40(&name, "RLeg_Calf_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = FUN_141b41d40(&name, "RLeg_Calf_Low_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = FUN_141b41d40(&name, "RLeg_Thigh_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = FUN_141b41d40(&name, "RLeg_Thigh_Low_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        SkinNodeName detailName;
        const SkinNodeName* key = FUN_141b41d40(&detailName, "RLeg_Thigh_Fat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&detailName);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = FUN_141b41d40(&name, "Pelvis_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        SkinNodeName detailName;
        const SkinNodeName* key = FUN_141b41d40(&detailName, "RButtFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&detailName);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = FUN_141b41d40(&name, "LButtFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        SkinNodeName detailName;
        const SkinNodeName* key = FUN_141b41d40(&detailName, "Pelvis_Rear_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        FUN_141b10830(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!FUN_1405ca050(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            FUN_1405d19a0(&DAT_1437156d0);

        FUN_141b41e60(&detailName);
    }
}
}   // namespace f4m_1405bdf80
