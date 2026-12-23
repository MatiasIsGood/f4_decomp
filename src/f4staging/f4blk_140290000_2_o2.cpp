// src/f4staging/f4blk_140290000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include <new>
#include "TESForm.h"
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140292020
namespace f4m_140292020 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_140292020(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    FUN_140292020(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_140292020

// @f4 0x1402920f0
namespace f4m_1402920f0 {
struct Node { void* f0; Node* f8; };
struct List { void* f0; Node* f8; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_140292020(Node* node, int a2, int a3);
// Unlinks the head node, invoking the callback or else destroying and caching it.
void FUN_1402920f0(List* list, void (*cb)(Node*, void*), void* arg3)
{
    Node* node = list->f8;
    if (node) {
        list->f8 = node->f8;
        list->f0 = node->f0;
        node->f8 = 0;
        if (cb) {
            cb(node, arg3);
            return;
        }
        FUN_140292020(node, 0, 0);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, node, 0);
    } else {
        list->f0 = 0;
    }
}
}   // namespace f4m_1402920f0

// @f4 0x140292180
namespace f4m_140292180 {
// src: PC_PDB_2019 0x140292180
class BSSimpleListBase { public: void* pItem; void* pNext; BSSimpleListBase() : pItem(0), pNext(0) {} };

class Deletable {
public:
    virtual void* Destroy(unsigned int flags);
};

struct RegionSlot { Deletable* a; Deletable* b; };
extern RegionSlot DAT_1458e2880[8];   // src: reasoned
extern int DAT_1458e2900;             // src: reasoned

class TESRegionList : public BSSimpleListBase {
public:
    bool bOwnsRegionMemory;
    TESRegionList(bool abOwnsRegionMemory);
    virtual ~TESRegionList();
};

TESRegionList::TESRegionList(bool abOwnsRegionMemory)
{
    bOwnsRegionMemory = abOwnsRegionMemory;
    if (abOwnsRegionMemory) {
        if (DAT_1458e2900 == 0) {
            Deletable** s = &DAT_1458e2880[0].b;
            for (long long n = 8; n != 0; --n, s += 2) {
                Deletable* p = s[-1];
                if (p) { s[-1] = 0; p->Destroy(1); }
                Deletable* q = s[0];
                if (q) { s[0] = 0; q->Destroy(1); }
            }
        }
        ++DAT_1458e2900;
    }
}
}   // namespace f4m_140292180

// @f4 0x1402922d0
namespace f4m_1402922d0 {
class TESRegion; // src: PC_PDB_2019

// src: reasoned name for a list node allocated through the engine heap
class AllocatedRegionNode : public BSSimpleList<TESRegion*> {
public:
    inline explicit AllocatedRegionNode(TESRegion* region)
    {
        m_pkNext = nullptr;
        m_item = region;
    }
};

// src: reasoned name for the inline operations on the region list base
class RegionListOperations : public BSSimpleList<TESRegion*> {
protected:
    typedef BSSimpleList<TESRegion*>* (*Allocator)(TESRegion**, void*);

    bool Contains(TESRegion* const& region) const
    {
        for (const BSSimpleList<TESRegion*>* node = this; node; node = node->m_pkNext) {
            if (node->m_item == region)
                return true;
        }
        return false;
    }

    bool AddHead(TESRegion* const& region, Allocator allocator, void* context)
    {
        if (m_item) {
            BSSimpleList<TESRegion*>* oldHead;
            if (allocator) {
                oldHead = allocator(&m_item, context);
            } else {
                void* storage = MemoryManager::Instance().Allocate(sizeof(AllocatedRegionNode), 0, false);
                oldHead = storage ? new (storage) AllocatedRegionNode(m_item) : nullptr;
            }
            oldHead->m_pkNext = m_pkNext;
            m_pkNext = oldHead;
            m_item = region;
            return true;
        }
        m_item = region;
        return true;
    }
};

// src: PC_PDB_2019 0x1402922d0
class TESRegionList : public RegionListOperations {
public:
    virtual ~TESRegionList();
    bool Add(TESRegion* apRegion);

private:
    bool bOwnsRegionMemory; // src: PC_PDB_2019
};

// src: PC_PDB_2019 0x1402922d0
bool TESRegionList::Add(TESRegion* apRegion)
{
    if (!apRegion)
        return false;
    if (Contains(apRegion))
        return true;
    return AddHead(apRegion, nullptr, nullptr);
}
}   // namespace f4m_1402922d0

// @f4 0x1402923b0
namespace f4m_1402923b0 {
class TESFile;
class TESRegionDataList;
class TESRegionPointList;
class TESWorldSpace;
class TESWeather;
struct NiColor
{
    float r, g, b;
};

// src: PC_PDB_2019 (layout: TESForm at 0, size 0x58)
class TESRegion : public TESForm
{
public:
    TESRegionDataList* pDataList;                    // 0x20
    BSSimpleList<TESRegionPointList*>* pPointLists;  // 0x28
    TESWorldSpace* pWorldSpace;                      // 0x30
    TESWeather* pCurrentWeather;                     // 0x38
    NiColor EmittanceColor;                          // 0x40
    float LODDistanceModifier;                       // 0x4c
    float OcclusionAccuracy;                         // 0x50
};

// MemoryManager::Instance() keeps its object in cbuffer behind uiinitFence (the shared header models the class, not
// its fields); the two protected members are reached by address.
extern unsigned char DAT_1438cc980[];   // 0x1438cc980: MemoryManager::Instance()::cbuffer
extern unsigned int DAT_1438cce00;      // 0x1438cce00: MemoryManager::Instance()::uiinitFence
extern void FUN_141b0f450(unsigned char* apBuffer, unsigned int* apInitFence);  // MemoryManager::UpdateInitState
extern void FUN_141b0f2e0(void* apManager, void* apMemory, bool abAligned);     // MemoryManager::Deallocate
extern TESFile* FUN_140153690(TESForm* apOwner, int aIndex);  // TESForm::GetFile
extern bool FUN_140131f50(TESFile* apFile);                   // TESFile::GetMaster

// Q14: the base list's inline lookup and Remove, as members of a class on the base subobject (the shared header has no
// such member yet): a member call on the base takes this + 8 as it is, an address-of or a cast of this would test this.
// Remove's body is the list's own (its kept copy for TESObjectREFR* compiles to the same instructions).
template <class T>
class TESRegionListNodes : public BSSimpleList<T>
{
public:
    bool Contains(const T& apItem) const
    {
        const BSSimpleList<T>* pNode = this;
        while (pNode)
        {
            if (pNode->m_item == apItem)
                return true;
            pNode = pNode->m_pkNext;
        }
        return false;
    }

    void Remove(T const& apItem, DeallocateFunction apFreeFn, void* apArg)
    {
        if (!apItem)
            return;
        BSSimpleList<T>* pNext = m_pkNext;
        if (!pNext && !m_item)
            return;
        BSSimpleList<T>* pPrev = this;
        BSSimpleList<T>* pCur = this;
        while (pCur)
        {
            if (pCur->m_item == apItem)
                break;
            pPrev = pCur;
            pCur = pCur->m_pkNext;
        }
        if (!pCur)
            return;
        if (pCur == this)
        {
            if (pNext)
            {
                m_pkNext = pNext->m_pkNext;
                m_item = pNext->m_item;
                pNext->m_pkNext = nullptr;
                if (apFreeFn)
                {
                    apFreeFn(pNext, apArg);
                    return;
                }
                pNext->RemoveAll(nullptr, nullptr);
                // Q14: MemoryManager::Instance() spelled out: inside this many guarded exits the compiler keeps a call
                // to it, the game has it expanded here.
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, pNext, false);
            }
            else
            {
                m_item = nullptr;
            }
        }
        else
        {
            pPrev->m_pkNext = pCur->m_pkNext;
            pCur->m_pkNext = nullptr;
            if (apFreeFn)
            {
                apFreeFn(pCur, apArg);
                return;
            }
            pCur->RemoveAll(nullptr, nullptr);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, pCur, false);
        }
    }
};

// src: PC_PDB_2019 (layout: vftable at 0, BSSimpleList at 8, bOwnsRegionMemory at 0x18)
class TESRegionList : public TESRegionListNodes<TESRegion*>
{
public:
    virtual ~TESRegionList();

    TESRegion* Find(unsigned int auiFormID)
    {
        BSSimpleList<TESRegion*>* pNode = this;
        while (pNode)
        {
            if (pNode->m_item && pNode->m_item->iFormID == auiFormID)
                return pNode->m_item;
            pNode = pNode->m_pkNext;
        }
        return nullptr;
    }

    bool RemoveRL(TESRegion* apRegion);

    bool bOwnsRegionMemory;  // 0x18
};

// src: PC_PDB_2019 0x1402923b0
bool TESRegionList::RemoveRL(TESRegion* apRegion)
{
    if (!apRegion)
        return false;

    // Q14: the form id in a named local: as an argument expression the compiler would load it inside Find's loop.
    TESRegion* pRegion = apRegion;
    if (!Contains(apRegion))
    {
        unsigned int uiFormID = apRegion->iFormID;
        pRegion = Find(uiFormID);
    }
    if (pRegion)
    {
        if (bOwnsRegionMemory && FUN_140153690(pRegion, 0) && FUN_140131f50(FUN_140153690(pRegion, 0)))
        {
            pRegion->SetDelete(true);
            return true;
        }

        Remove(pRegion, nullptr, nullptr);
        return true;
    }
    return false;
}
}   // namespace f4m_1402923b0

// @f4 0x1402925f0
namespace f4m_1402925f0 {
// TESRegionList::Clear  // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" void FUN_1402931e0(void* a1, void* a2, void* a3);
extern "C" void FUN_141b0f450(void* a1, void* a2);
extern "C" void FUN_141b0f2e0(void* a1, void* a2, void* a3);

struct TESRegion
{
    void** vtable;
};

struct RegionListNode
{
    TESRegion* m_item;         // 0x00
    RegionListNode* m_pkNext;  // 0x08
};

struct TESRegionList
{
    void* vftable;                // 0x00
    TESRegion* m_item;            // 0x08
    RegionListNode* m_pkNext;     // 0x10
    bool bOwnsRegionMemory;       // 0x18
};

void FUN_1402925f0(TESRegionList* regionList)
{
    TESRegion* region = regionList->m_item;
    if (region == nullptr)
        return;

    for (; region != nullptr; region = regionList->m_item)
    {
        RegionListNode* node = regionList->m_pkNext;
        if (node != nullptr)
        {
            regionList->m_pkNext = node->m_pkNext;
            regionList->m_item = node->m_item;
            node->m_pkNext = nullptr;
            FUN_1402931e0(node, nullptr, nullptr);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, node, nullptr);
        }
        else
        {
            regionList->m_item = nullptr;
        }

        if (regionList->bOwnsRegionMemory && region != nullptr)
            ((void (*)(TESRegion*, int))region->vtable[0])(region, 1);
    }
}
}   // namespace f4m_1402925f0

// @f4 0x1402926b0
namespace f4m_1402926b0 {
struct Item1402926b0 {
    uint8_t unk00[0x14];
    uint32_t id;
};

// A node of a singly linked list whose first node is stored inline.
struct ListNode1402926b0 {
    Item1402926b0* item;
    ListNode1402926b0* next;
};

struct Owner1402926b0 {
    void* unk00;
    ListNode1402926b0 items;
};

// The item with the id in the owner's list, or nothing.
Item1402926b0* FUN_1402926b0(Owner1402926b0* owner, uint32_t id)
{
    if (!owner)
        return nullptr;
    for (ListNode1402926b0* node = &owner->items; node; node = node->next) {
        Item1402926b0* item = node->item;
        if (item && item->id == id)
            return item;
    }
    return nullptr;
}
}   // namespace f4m_1402926b0

// @f4 0x1402926e0
namespace f4m_1402926e0 {
extern char DAT_142c4bb83[];
extern "C" void* FUN_140292710(void* self, const char* s);

void* FUN_1402926e0(void* self, const char** p)
{
    if (!p)
        return nullptr;
    const char* r = *p;
    const char* s = r ? r : DAT_142c4bb83;
    return FUN_140292710(self, s);
}
}   // namespace f4m_1402926e0

// @f4 0x140292710
namespace f4m_140292710 {
class NamedForm {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual const char* GetName();
};

// A singly linked list node.  src: modding community (BSSimpleList)
struct NamedNode {
    NamedForm* item;
    NamedNode* next;
};

struct NamedList {
    uint64_t unk00;
    NamedNode head;
};

// Returns the list's form named name (case-insensitive), or null.
NamedForm* FUN_140292710(NamedList* list, const char* name) {
    NamedNode* node = list ? &list->head : 0;
    if (name && node) {
        do {
            NamedForm* item = node->item;
            if (item && !_stricmp(item->GetName(), name)) {
                return node->item;
            }
            node = node->next;
        } while (node);
    }
    return 0;
}
}   // namespace f4m_140292710

// @f4 0x140292780
namespace f4m_140292780 {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint64_t FUN_14028da80(uint64_t, uint32_t);

uint8_t FUN_140292780(int64_t argument1,uint32_t argument2,char argument3)
{
  int64_t *value1;
  char value2;
  int64_t *value3;

  if (argument1 != 0) {
    for (value1 = (int64_t *)(argument1 + 8); (value1 != (int64_t *)0x0 && (*value1 != 0));
        value1 = (int64_t *)value1[1]) {
      value3 = (int64_t *)FUN_14028da80((uint64_t)(*(uint64_t *)(*value1 + 0x20)), (uint32_t)(argument2));
      if ((value3 != (int64_t *)0x0) &&
         ((argument3 == '\0' || (value2 = (char)(((Callback1R)(*(uint64_t *)(*value3 + 0x38))))((uint64_t)(value3)), value2 != '\0')))) {
        return 1;
      }
    }
  }
  return 0;
}
}   // namespace f4m_140292780

// @f4 0x140292850
namespace f4m_140292850 {
struct Local18;
struct Arg2;

struct Local18
{
	float f0;
	float f4;
};

struct Arg2
{
	float f0;
	float f4;
};

void FUN_140296780(void*);
void FUN_140292930(unsigned __int64, unsigned int, void*, unsigned __int64);

void FUN_140292850(unsigned __int64 auiArg0, unsigned int auiArg1, Arg2* apArg2, unsigned __int64 auiArg3)
{
	Local18 kLocal18;
	FUN_140296780(&kLocal18);
	float v0 = apArg2->f0;
	float v1 = apArg2->f4;
	kLocal18.f0 = v0;
	kLocal18.f4 = v1;
	FUN_140292930(auiArg0, (unsigned int)auiArg1, &kLocal18, auiArg3);
}
}   // namespace f4m_140292850

// @f4 0x1402928c0
namespace f4m_1402928c0 {
struct Local18;
struct Arg2;

struct Local18
{
	float f0;
	float f4;
};

struct Arg2
{
	float f0;
	float f4;
};

void FUN_140296780(void*);
void FUN_140292930(unsigned __int64, unsigned int, void*, unsigned __int64);

void FUN_1402928c0(unsigned __int64 auiArg0, unsigned int auiArg1, Arg2* apArg2, unsigned __int64 auiArg3)
{
	Local18 kLocal18;
	FUN_140296780(&kLocal18);
	float v0 = apArg2->f0;
	float v1 = apArg2->f4;
	kLocal18.f0 = v0;
	kLocal18.f4 = v1;
	FUN_140292930(auiArg0, (unsigned int)auiArg1, &kLocal18, auiArg3);
}
}   // namespace f4m_1402928c0

// @f4 0x140292930
namespace f4m_140292930 {
class TESRegionPoint;
class TESRegionPointList;
class TESWorldSpace;
class TESRegionDataList;

enum REGION_DATA_ID {};

template <class T> struct ListIterator {
    BSSimpleList<T>* node;

    operator bool() const { return node != 0; }
    T operator*() const { return node->m_item; }
    ListIterator& operator++() {
        node = node->m_pkNext;
        return *this;
    }
};

class TESRegion : public TESForm {
public:
    bool TestFlag(unsigned int bit) const {
        return (static_cast<unsigned char>(iFormFlags >> bit) & 1) != 0;
    }
    TESRegionDataList* pDataList;
    BSSimpleList<TESRegionPointList*>* pPointLists;
    TESWorldSpace* pWorldSpace;
};

class TESRegionData {
public:
    virtual ~TESRegionData();
    virtual bool LoadRegionData(void*);
    virtual void Initialize(void*);
    virtual unsigned GetID() const;
    virtual TESRegionData* Copy() const;
    virtual TESRegionData* Blend(const TESRegionData*) const;
    virtual void BlendInto(const TESRegionData*, unsigned int);
    bool bOverride;
    bool bIgnore;
    unsigned char cPriority;
};

typedef BSSimpleList<TESRegion*> RegionNode;
// Each detached node runs its destructor before the allocator releases its memory.
extern void FUN_140292ec0(RegionNode*);
class TESRegionDataList {
public:
    TESRegionData* Find(REGION_DATA_ID);
};

class TESRegionPointList {
public:
    bool IsInsideRegion(const TESRegionPoint*) const;
};

template <class List> static __forceinline void ClearRegionNodes(List& head) {
    while (head.m_pkNext) {
        RegionNode* next = head.m_pkNext->m_pkNext;
        head.m_pkNext->m_pkNext = 0;
        RegionNode* node = head.m_pkNext;
        if (node) {
            FUN_140292ec0(node);
            MemoryManager::Instance().Deallocate(node, false);
        }
        head.m_pkNext = next;
    }
    head.m_item = 0;
}

class TESRegionList : public RegionNode {
public:
    static void* operator new(size_t bytes) throw() {
        return MemoryManager::Instance().Allocate(bytes, 0, false);
    }
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    static RegionNode Empty() {
        RegionNode head = {0, 0};
        return head;
    }
    explicit TESRegionList(bool own) : RegionNode(Empty()), bOwnsRegionMemory(own) {}
    bool Add(TESRegion*);
    virtual ~TESRegionList();
    bool bOwnsRegionMemory;
    TESRegionData* GetDerivedData(REGION_DATA_ID aeFind, TESRegionPoint* apPoint,
                                  const TESWorldSpace* apWorldSpace);
};

static inline bool SameRegions(const TESRegionList* cached, const TESRegionList* current) {
    const RegionNode* a = cached;
    const RegionNode* b = current;
    if (a && b) {
        do {
            if (a->m_item != b->m_item)
                return false;
            a = a->m_pkNext;
            b = b->m_pkNext;
        } while (a && b);
        return !a && !b;
    }
    return false;
}

struct DerivedRegionCache {
    TESRegionData* data;
    TESRegionList* regions;
};
extern DerivedRegionCache DAT_1458e2880[];

// src: PC_PDB_2019 0x140292930
TESRegionData* TESRegionList::GetDerivedData(REGION_DATA_ID aeFind, TESRegionPoint* apPoint,
                                             const TESWorldSpace* apWorldSpace) {
    TESRegionData* highest = 0;
    TESRegionData* result = 0;
    unsigned short priority = 0;
    bool overriding = false;
    ListIterator<TESRegion*> current = {this};
    TESRegionList* regions = new TESRegionList(false);
    for (; current && *current; ++current) {
        TESRegion* region = *current;
        if (region->TestFlag(5) || (apWorldSpace && apWorldSpace != region->pWorldSpace))
            continue;
        TESRegionData* data = region->pDataList->Find(aeFind);
        if (!data || data->bIgnore)
            continue;
        if (apPoint) {
            ListIterator<TESRegionPointList*> area = {region->pPointLists};
            for (; area && *area; ++area) {
                if ((*area)->IsInsideRegion(apPoint)) {
                    regions->Add(region);
                    break;
                }
            }
        } else {
            regions->Add(region);
        }
    }

    if (DAT_1458e2880[aeFind].data && DAT_1458e2880[aeFind].regions &&
        SameRegions(DAT_1458e2880[aeFind].regions, regions)) {
        ClearRegionNodes(*regions);
        delete regions;
        result = DAT_1458e2880[aeFind].data;
    } else {
        TESRegionData* oldData = DAT_1458e2880[aeFind].data;
        if (oldData) {
            DAT_1458e2880[aeFind].data = 0;
            delete oldData;
        }
        TESRegionList* oldRegions = DAT_1458e2880[aeFind].regions;
        if (oldRegions) {
            DAT_1458e2880[aeFind].regions = 0;
            delete oldRegions;
        }

        ListIterator<TESRegion*> it = {regions};
        while (it && *it) {
            TESRegionData* data = (*it)->pDataList->Find(aeFind);
            if (!data) {
                ++it;
                continue;
            }
            if (data->bOverride) {
                overriding = true;
                if (result) {
                    delete result;
                    result = 0;
                }
                if (data->cPriority > priority) {
                    highest = data;
                    priority = data->cPriority;
                }
            } else if (!overriding) {
                if (result) {
                    unsigned int count = 0;
                    for (RegionNode* item = regions; item; item = item->m_pkNext)
                        if (item->m_item)
                            ++count;
                    result->BlendInto(data, count);
                } else {
                    result = data->Copy();
                }
            }
            ++it;
        }

        if (overriding)
            result = highest->Copy();
        if (result) {
            delete DAT_1458e2880[aeFind].data;
            DAT_1458e2880[aeFind].data = result;
            if (DAT_1458e2880[aeFind].regions) {
                ClearRegionNodes<RegionNode>(*DAT_1458e2880[aeFind].regions);
                delete DAT_1458e2880[aeFind].regions;
            }
            DAT_1458e2880[aeFind].regions = regions;
            regions = 0;
        }

        if (regions) {
            ClearRegionNodes<RegionNode>(*regions);
            delete regions;
        }
    }
    return result;
}
}   // namespace f4m_140292930

// @f4 0x140292dd0
namespace f4m_140292dd0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140292dd0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140292dd0

// @f4 0x140292e60
namespace f4m_140292e60 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140292e60(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140292e60

// @f4 0x140292e80
namespace f4m_140292e80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140292e80(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140292e80

// @f4 0x140292ec0
namespace f4m_140292ec0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_140292ec0(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_140292ec0(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140292ec0

// @f4 0x140292f60
namespace f4m_140292f60 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_1402931e0(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140292f60 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls140292f60* FUN_140292f60(int flags);
};

Cls140292f60* Cls140292f60::FUN_140292f60(int flags)
{
    FUN_1402931e0(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140292f60

// @f4 0x140292fc0
namespace f4m_140292fc0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140292230(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140292fc0(void* object, uint32_t flags)
{
    FUN_140292230(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140292fc0
