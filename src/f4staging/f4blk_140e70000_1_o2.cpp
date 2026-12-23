// src/f4staging/f4blk_140e70000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140e71040
namespace f4m_140e71040 {
// src: reasoned (a reference-counted object, deleting destructor in slot 0)
struct Object_140e71040
{
    virtual void DeleteThis(uint32_t free); // slot 0

    volatile long refCount; // 0x08
};

// src: reasoned
struct Target_140e71040
{
    uint8_t           unk000[0x100];
    Object_140e71040* current; // 0x100
};

// src: reasoned
struct Owner_140e71040
{
    bool FUN_140e71040(Object_140e71040* const* object);

    uint64_t          unk00;
    Target_140e71040* target; // 0x08
};

// Makes the object the target's current object; false when there is no target.
bool Owner_140e71040::FUN_140e71040(Object_140e71040* const* object)
{
    Target_140e71040* t = target;
    if (t)
    {
        Object_140e71040* created = *object;
        Object_140e71040* old = t->current;
        if (created != old)
        {
            if (created)
                _InterlockedIncrement(&created->refCount);
            t->current = created;
            if (old && _InterlockedExchangeAdd(&old->refCount, -1) - 1 == 0)
                old->DeleteThis(1);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140e71040

// @f4 0x140e710a0
namespace f4m_140e710a0 {
struct Cls_140e710a0 {
    uint8_t unk00[8];
    void* unk08;
};

struct RefCounted_140e710a0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool FUN_140e710a0(Cls_140e710a0* self, void** slot)
{
    void* rax = self->unk08;
    void* rcx = *slot;
    if (rax != nullptr) {
        rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x258);
        if (rax != rcx) {
            if (rax != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted_140e710a0*>(rax)->refCount);
            }
            *slot = rax;
            if (rcx != nullptr) {
                if (_InterlockedDecrement(&reinterpret_cast<RefCounted_140e710a0*>(rcx)->refCount) == 0) {
                    void** vtbl = *reinterpret_cast<void***>(rcx);
                    reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
                }
            }
        }
    } else {
        if (rcx != nullptr) {
            *slot = nullptr;
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_140e710a0*>(rcx)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
            }
        }
    }
    return *slot != nullptr;
}
}   // namespace f4m_140e710a0

// @f4 0x140e71130
namespace f4m_140e71130 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x258];
    Object3* m258; // +0x258
    void* m260; // +0x260
};

struct Object3
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct Object4
{
    Object5* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x7c];
    unsigned char m88; // +0x88
};


void* FUN_140e84f30(void*);

bool FUN_140e71130(Object* apArg1, Object4* apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object3* value2 = apArg1->m8->m258;
        if (apArg1->m8->m258 != 0)
        {
            void* value = apArg1->m8->m258;
            _InterlockedIncrement((long*)&apArg1->m8->m258->m8);
            value2 = (Object3*)value;
        }
        if ((void*)apArg2->m0 != (void*)apArg1->m8->m258)
        {
            void* value6 = apArg2->m0;
            Object2* value7 = apArg1->m8;
            Object3* value8 = apArg1->m8->m258;
            if (apArg2->m0 != 0)
            {
                void* value3 = apArg1->m8;
                void* value4 = apArg2->m0;
                void* value5 = apArg1->m8->m258;
                _InterlockedIncrement((long*)&apArg2->m0->m8);
                value6 = value4;
                value7 = (Object2*)value3;
                value8 = (Object3*)value5;
            }
            value7->m258 = (Object3*)value6;
            if (value8 != 0)
            {
                long result = _InterlockedExchangeAdd((long*)&value8->m8, -1);
                if ((result - 1) == 0)
                {
                    value8->vf0(1);
                }
            }
        }
        if (apArg2->m0 != 0)
        {
            apArg1->m8->m260 = &apArg2->m0->m88;
        }
        else
        {
            if (value2 == 0)
            {
                return true;
            }
            apArg1->m8->m260 = 0;
            FUN_140e84f30(apArg1->m8);
        }
        if (value2 != 0)
        {
            if (_InterlockedDecrement((long*)&value2->m8) == 0)
            {
                value2->vf0(1);
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140e71130

// @f4 0x140e71230
namespace f4m_140e71230 {
// The part's value at +0x260.  src: reasoned name
struct Part {
    char unknown000[0x260];
    void* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void* FUN_140e71230() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_140e71230() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e71230

// @f4 0x140e71250
namespace f4m_140e71250 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object2* pMiddleHigh;
};

struct Object2
{
    uint8_t pad0[0x2b8];
    Object3* subgraphs;
    uint8_t pad2c0[0x10];
    int flags0;
    uint8_t pad2d4[0x4];
    void* ptr0;
    uint8_t pad2e0[0x8];
    int count0;
    uint8_t pad2ec[0x4];
    int flags1;
    uint8_t pad2f4[0x4];
    void* ptr1;
    uint8_t pad300[0x8];
    int count1;
    uint8_t pad30c[0x4];
    int flags2;
    uint8_t pad314[0x4];
    void* ptr2;
    uint8_t pad320[0x8];
    int count2;
    uint8_t pad32c[0x4];
    int flags3;
    uint8_t pad334[0x4];
    void* ptr3;
    uint8_t pad340[0x8];
    int count3;
};

struct Object3
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

struct Object4
{
    int flags;
    uint8_t pad4[0x4];
    void* ptr;
    uint8_t pad10[0x8];
    int count;
};

extern "C" void FUN_140f91ee0(void*, void*, int);
extern "C" void FUN_141b11be0(void*);

static inline void ReleaseArray(Object4* arr)
{
    void* p;
    if ((arr->flags & 0x80000000) != 0)
    {
        p = (uint8_t*)arr + 8;
    }
    else
    {
        p = arr->ptr;
    }
    if (p != 0)
    {
        FUN_141b11be0(arr);
        arr->count = 0;
    }
}

void FUN_140e71250(Object* apArg1, void* arActor)
{
    Object* self = apArg1;
    void* actor = arActor;
    Object2* data = self->pMiddleHigh;
    if (data != 0)
    {
        FUN_140f91ee0(actor, data->subgraphs, 0);
        data = self->pMiddleHigh;
        FUN_140f91ee0(actor, (uint8_t*)data->subgraphs + 0x40, 0);
        data = self->pMiddleHigh;
        ReleaseArray((Object4*)((uint8_t*)data + 0x2d0));
        data = self->pMiddleHigh;
        ReleaseArray((Object4*)((uint8_t*)data + 0x2f0));
        data = self->pMiddleHigh;
        ReleaseArray((Object4*)((uint8_t*)data + 0x310));
        data = self->pMiddleHigh;
        ReleaseArray((Object4*)((uint8_t*)data + 0x330));
    }
}
}   // namespace f4m_140e71250

// @f4 0x140e71390
namespace f4m_140e71390 {
// addr: 0x140e71390
// src: public symbols, PC_PDB_2019 0x140e71390 (AIProcess::AddSubGraphIdleManagerRoot)

struct BSFixedString_140e71390
{
    void* pData;
};

struct SubgraphIdentifier_140e71390
{
    uint64_t ulIdentifier;
};

struct SubGraphIdleRootData_140e71390
{
    BSFixedString_140e71390 root;             // 00
    SubgraphIdentifier_140e71390 identifier;  // 08
    uint8_t count;                            // 10
};

struct SubGraphIdleRootArray_140e71390 : public BSTArrayHeapAllocator, public BSTArrayBase
{
    SubGraphIdleRootData_140e71390* items() { return static_cast<SubGraphIdleRootData_140e71390*>(data); }
    SubGraphIdleRootData_140e71390& operator[](uint32_t i) { return items()[i]; }
};

// SubGraphIdleRootData identifier comparison
bool FUN_140e86160(SubGraphIdleRootData_140e71390* apData, const SubgraphIdentifier_140e71390& arIdentifier);

// BSTArray<SubGraphIdleRootData>::Add(identifier, root, forFirst)
uint32_t FUN_140e885b0(SubGraphIdleRootArray_140e71390* apArray, const SubgraphIdentifier_140e71390& arIdentifier, const BSFixedString_140e71390& arBehaviorRoot, bool abForFirst);

struct MiddleHighProcessData_140e71390
{
    __forceinline uint32_t FindSubGraphIdleRoot(const SubgraphIdentifier_140e71390& arIdentifier)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t n = SubGraphIdleRoots.size;
        for (uint32_t i = 0; i < n && index == 0xFFFFFFFF; i++) {
            if (FUN_140e86160(&SubGraphIdleRoots[i], arIdentifier))
                index = i;
        }
        return index;
    }

    uint8_t unk000[0x268];
    SubGraphIdleRootArray_140e71390 SubGraphIdleRoots;  // 268
};

struct AIProcess_140e71390
{
    bool FUN_140e71390(const BSFixedString_140e71390& arBehaviorRoot, bool abForFirst, const SubgraphIdentifier_140e71390& arIdentifier);

    void* pMiddleLow;                              // 00
    MiddleHighProcessData_140e71390* pMiddleHigh;  // 08
};

// AIProcess::AddSubGraphIdleManagerRoot
bool AIProcess_140e71390::FUN_140e71390(const BSFixedString_140e71390& arBehaviorRoot, bool abForFirst, const SubgraphIdentifier_140e71390& arIdentifier)
{
    MiddleHighProcessData_140e71390* pMH = pMiddleHigh;
    if (pMH) {
        uint32_t index = pMH->FindSubGraphIdleRoot(arIdentifier);
        if (index == 0xFFFFFFFF)
            index = FUN_140e885b0(&pMH->SubGraphIdleRoots, arIdentifier, arBehaviorRoot, abForFirst);
        if (index < pMiddleHigh->SubGraphIdleRoots.size) {
            pMiddleHigh->SubGraphIdleRoots[index].count++;
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_140e71390

// @f4 0x140e71490
namespace f4m_140e71490 {
// src: PC_PDB_2019 0x140e71490
struct Actor;
struct SubgraphIdentifier { unsigned __int64 ulIdentifier; };

struct IdleRootData {
    char pad[0x11];
    unsigned char count;
    char pad2[6];
};

struct SubgraphData {
    char pad0[0x268];
    IdleRootData* m_pData;
    char pad1[8];
    unsigned int m_uiCount;
};

extern "C" bool FUN_140e86160(IdleRootData* p, SubgraphIdentifier const& id);
extern "C" void FUN_140e724a0(void* p, Actor const& a, SubgraphIdentifier const& i);

class AIProcess {
public:
    void* pMiddleLow;
    void* pMiddleHigh;
    bool ActivateSubGraphIdleManagerRoot(Actor const& arActor, SubgraphIdentifier const& arIdentifier);
};

bool AIProcess::ActivateSubGraphIdleManagerRoot(Actor const& arActor, SubgraphIdentifier const& arIdentifier)
{
    SubgraphData* pData = (SubgraphData*)pMiddleHigh;
    bool result = false;
    if (0 != pData)
    {
        unsigned int count = (&pData->m_uiCount)[0];
        uint32_t index;
        index = 0xffffffff;
        unsigned int i = 0;
        while (i < count && index == 0xffffffff)
        {
            IdleRootData* __restrict base = (&pData->m_pData)[0];
            IdleRootData* __restrict entry = &base[i];
            if (FUN_140e86160(entry, arIdentifier))
                index = i;
            ++i;
        }
        if (index < (&pData->m_uiCount)[0])
        {
            unsigned __int64 offset = 24 * (unsigned __int64)index;
            IdleRootData* base = pData->m_pData;
            auto t1 = (char*)base;
            IdleRootData* __restrict entry = (IdleRootData*)(t1 + offset);
            if (!(&entry->count)[0])
                FUN_140e724a0(this, arActor, arIdentifier);
            auto t2 = (SubgraphData*)pMiddleHigh;
            ++(t2)->m_pData[index].count;
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_140e71490

// @f4 0x140e717f0
namespace f4m_140e717f0 {
struct SubGraphIdleRootVtbl {
  void (*OnRemove)(void*, uint32_t);
  void (*OnShift)(void*, uint32_t, uint32_t);
  void (*OnCleanup)(void*);
};

struct SubGraphIdleRootData {
  SubGraphIdleRootVtbl* vtbl;
  uint64_t manager;
  uint64_t root;
  uint32_t flags;
  uint32_t state;
};

struct SubGraphIdleRootArray {
  SubGraphIdleRootData* data;
  uint32_t capacity;
  uint32_t size;
};

struct IdleRootPredicate {
  bool operator()(const SubGraphIdleRootData& item) const {
    return item.manager == 0 && item.root == 0 && (item.flags & 1) != 0;
  }
};

void FUN_140e88790(SubGraphIdleRootArray* arr, const IdleRootPredicate& pred, bool ordered)
{
  uint32_t i = 0;
  while (i < arr->size) {
    SubGraphIdleRootData& cur = arr->data[i];
    if (pred(cur)) {
      if (cur.vtbl) {
        switch (cur.state) {
        case 0:
          cur.vtbl->OnRemove(&cur, 0);
          break;
        case 1:
          cur.vtbl->OnRemove(&cur, 1);
          cur.vtbl->OnCleanup(&cur);
          break;
        case 2:
          cur.vtbl->OnShift(&cur, i, arr->size);
          cur.vtbl->OnRemove(&cur, 2);
          break;
        case 3:
          cur.vtbl->OnCleanup(&cur);
          cur.vtbl->OnShift(&cur, i, arr->capacity);
          break;
        default:
          cur.vtbl->OnRemove(&cur, cur.state);
          break;
        }
      }
      uint32_t last = arr->size - 1;
      if (ordered) {
        if (i < last) {
          memmove(&arr->data[i], &arr->data[i + 1], (size_t)(last - i) * sizeof(SubGraphIdleRootData));
          for (uint32_t j = i; j < last; ++j) {
            if (arr->data[j].vtbl) {
              arr->data[j].vtbl->OnShift(&arr->data[j], j, last);
            }
          }
        }
      } else {
        if (i < last) {
          arr->data[i] = arr->data[last];
          if (arr->data[i].vtbl) {
            arr->data[i].vtbl->OnShift(&arr->data[i], i, last);
          }
        }
      }
      memset(&arr->data[last], 0, sizeof(SubGraphIdleRootData));
      arr->size = last;
    } else {
      ++i;
    }
  }
}

struct MiddleLowProcess {
  uint8_t pad[0x268];
  SubGraphIdleRootArray idleRoots;
};

struct AIProcessHolder {
  uint8_t pad[8];
  MiddleLowProcess* middleLow;
};

void FUN_140e717f0(AIProcessHolder* self)
{
  MiddleLowProcess* middleLow = self->middleLow;
  if (middleLow) {
    FUN_140e88790(&middleLow->idleRoots, IdleRootPredicate(), true);
  }
}
}   // namespace f4m_140e717f0

// @f4 0x140e71820
namespace f4m_140e71820 {
// src: PC_PDB_2019 0x140e71820 (Game/AI/AIProcess_MiddleHigh.cpp)
// AIProcess::GetSubGraphIdleManagerRoots: collects (remapped) the idle manager roots of the active sub graphs for the
// first or third person, newest first; returns whether any was found.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arRHS) throw();
    ~BSFixedString() throw();

    void* pData;
};

namespace BehaviorNameRemappingSingleton
{
    bool GetRemappedBehaviorName(BSFixedString& arName) throw();
}

class AIProcess;

struct BSTObjectArenaScrapAlloc
{
};

// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, N>, reduced)
template <class T, class Allocator, unsigned int N>
class BSTObjectArena
{
    friend class AIProcess;

    void* Reserve() throw();
};

// src: PC_PDB_2019 (sub graph data of MiddleHighProcessData, reduced: 0x18 bytes)
struct SubGraphData
{
    void* pGraph;                      // +0x00
    BSFixedString IdleManagerRoot;     // +0x08
    unsigned char ucActiveCount;       // +0x10
    bool bUnk11;                       // +0x11
    bool bFirstPerson;                 // +0x12
};

// BSTArray<SubGraphData>
struct SubGraphArray140e71820 : BSTArrayHeapAllocator, BSTArrayBase
{
    SubGraphData& operator[](unsigned int i) { return ((SubGraphData*)data)[i]; }
};

// src: PC_PDB_2019 (MiddleHighProcessData, reduced)
struct MiddleHighProcessData
{
    char unk000[0x268];
    SubGraphArray140e71820 SubGraphA;   // +0x268
};

// src: PC_PDB_2019 (AIProcess, reduced)
class AIProcess
{
public:
    bool GetSubGraphIdleManagerRoots(bool abForFirst,
                                     BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arBehaviorRootA) const
        throw();

    void* pMiddleLow;                    // +0x00
    MiddleHighProcessData* pMiddleHigh;  // +0x08
};

bool AIProcess::GetSubGraphIdleManagerRoots(bool abForFirst,
                                            BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arBehaviorRootA)
    const throw()
{
    bool bFound = false;
    if (pMiddleHigh)
    {
        for (int i = pMiddleHigh->SubGraphA.size - 1; i >= 0; --i)
        {
            if (pMiddleHigh->SubGraphA[i].bFirstPerson == abForFirst && pMiddleHigh->SubGraphA[i].ucActiveCount > 0)
            {
                BSFixedString idleRootName(pMiddleHigh->SubGraphA[i].IdleManagerRoot);
                BehaviorNameRemappingSingleton::GetRemappedBehaviorName(idleRootName);
                new (arBehaviorRootA.Reserve()) BSFixedString(idleRootName);
                bFound = true;
            }
        }
    }
    return bFound;
}
}   // namespace f4m_140e71820

// @f4 0x140e71fe0
namespace f4m_140e71fe0 {
struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase() throw();
    ~BSTObjectArenaScrapAllocBase() throw();
    void *pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    void *Allocate(unsigned auiSize) const throw();
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T items[N];
        Page *next;
    };
    struct iterator {
        T *cur;
        Page *page;
        iterator(const iterator &o) : cur(o.cur), page(o.page) {}
        iterator(T *c, Page *p) : cur(c), page(p) {}
        bool operator!=(const iterator &o) const { return cur != o.cur; }
        T &operator*() const { return *cur; }
        void operator++() {
            ++cur;
            if (cur >= page->items + N) {
                page = page->next;
                if (page)
                    cur = page->items;
            }
        }
    };

    BSTObjectArena() : head(0), tailNext(&head), tail(0), freePages(0), pEnd(0), pBegin(0), size(0) {}
    ~BSTObjectArena() { Clear(true); }
    void Clear(bool) throw();

    T *EndCursor() const {
        T *e = pEnd;
        if (tail && e >= tail->items + N) {
            Page *n = tail->next;
            if (n)
                e = n->items;
        }
        return e;
    }
    iterator end() const { return iterator(EndCursor(), 0); }
    iterator begin() const { return pBegin == pEnd ? iterator(EndCursor(), 0) : iterator(head ? pBegin : 0, head); }
    __forceinline void Push(const T &arValue) {
        if (!tail || pEnd == tail->items + N) {
            Page *p = freePages;
            if (p)
                freePages = p->next;
            else
                p = static_cast<Page *>(this->Allocate(sizeof(Page)));
            if (p) {
                p->next = 0;
                *tailNext = p;
                tailNext = &p->next;
                tail = p;
            } else {
                tail = 0;
            }
            pEnd = reinterpret_cast<T *>(tail);
            if (!pBegin)
                pBegin = pEnd;
        }
        T *slot = pEnd++;
        ++size;
        new (slot) T(arValue);
    }

    Page *head;
    Page **tailNext;
    Page *tail;
    Page *freePages;
    T *pEnd;
    T *pBegin;
    unsigned size;
};

struct SubGraphData {
    unsigned char animationData[0x50];
    unsigned type;
    unsigned char attachmentData[0x1c];
    SubGraphData(const SubGraphData &) throw();
};
struct SubgraphIdentifier {
    unsigned __int64 value;
    SubgraphIdentifier(unsigned __int64) throw();
};
struct SubgraphHandle;
template <class T>
struct SubgraphArray {
    unsigned capacity;
    union {
        T *heap;
        unsigned __int64 local[2];
    };
    unsigned size;
    T *data() { return capacity & 0x80000000u ? reinterpret_cast<T*>(local) : heap; }
};
typedef BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32> SubgraphArena;
struct MiddleHighProcessData {
    char processState[0x2b8];
    SubgraphArray<SubgraphHandle> *subGraphHandles;
    char arrayState[0x10];
    SubgraphArray<SubgraphIdentifier> currentDefaultSubGraphID, requestedDefaultSubGraphID, currentWeaponSubGraphID, requestedWeaponSubGraphID;
};
class Actor;
class BSAnimationGraphManager;
extern void FUN_140f91f80(void *, void *) throw();
extern bool FUN_140f963f0(const Actor &, const BSAnimationGraphManager &, const SubgraphArena &, const int &, SubgraphArray<SubgraphHandle> &) throw();
extern bool FUN_140e66750(void *, void *) throw();
extern bool FUN_140e6e190(void *, unsigned) throw();
class AIProcess {
    void *pMiddleLow;
    MiddleHighProcessData *pMiddleHigh;
public:
    bool ApplyLoadedButToBeReplacedRootData(const Actor &, const BSAnimationGraphManager &, const SubgraphArena &);
};
// src: PC_PDB_2019 0x140e71fe0
bool AIProcess::ApplyLoadedButToBeReplacedRootData(const Actor &arActor, const BSAnimationGraphManager &arAnimationGraphManagerC,
                                                   const SubgraphArena &arSavedLoadedButToBeReplacedSubgraphDataA) {
    if (pMiddleHigh && arSavedLoadedButToBeReplacedSubgraphDataA.size) {
        SubgraphArena savedActiveButReleasedMTSubgraphDataA;
        SubgraphArena savedActiveButReleasedWeaponSubgraphDataA;
        for (const auto &entry : arSavedLoadedButToBeReplacedSubgraphDataA) {
            switch (entry.type) {
                case 0: savedActiveButReleasedMTSubgraphDataA.Push(entry); break;
                case 1: savedActiveButReleasedWeaponSubgraphDataA.Push(entry); break;
            }
        }
        if (savedActiveButReleasedMTSubgraphDataA.size && pMiddleHigh->subGraphHandles[0].size) {
            FUN_140f91f80(&pMiddleHigh->subGraphHandles[1], &pMiddleHigh->subGraphHandles[0]);
            if (FUN_140f963f0(arActor, arAnimationGraphManagerC, savedActiveButReleasedMTSubgraphDataA, 0, pMiddleHigh->subGraphHandles[0])) {
                FUN_140e66750(&pMiddleHigh->currentDefaultSubGraphID, &pMiddleHigh->requestedDefaultSubGraphID);
                FUN_140e6e190(&pMiddleHigh->currentDefaultSubGraphID, pMiddleHigh->subGraphHandles[0].size);
                for (unsigned i = 0; i < pMiddleHigh->currentDefaultSubGraphID.size; ++i)
                    pMiddleHigh->currentDefaultSubGraphID.data()[i] = SubgraphIdentifier(0);
            } else {
                FUN_140f91f80(&pMiddleHigh->subGraphHandles[1], &pMiddleHigh->subGraphHandles[0]);
            }
        }
        if (savedActiveButReleasedWeaponSubgraphDataA.size && pMiddleHigh->subGraphHandles[2].size) {
            FUN_140f91f80(&pMiddleHigh->subGraphHandles[3], &pMiddleHigh->subGraphHandles[2]);
            if (FUN_140f963f0(arActor, arAnimationGraphManagerC, savedActiveButReleasedWeaponSubgraphDataA, 0, pMiddleHigh->subGraphHandles[2])) {
                FUN_140e66750(&pMiddleHigh->currentWeaponSubGraphID, &pMiddleHigh->requestedWeaponSubGraphID);
                FUN_140e6e190(&pMiddleHigh->currentWeaponSubGraphID, pMiddleHigh->subGraphHandles[2].size);
                for (unsigned i = 0; i < pMiddleHigh->currentDefaultSubGraphID.size; ++i)
                    pMiddleHigh->currentWeaponSubGraphID.data()[i] = SubgraphIdentifier(0);
            } else {
                FUN_140f91f80(&pMiddleHigh->subGraphHandles[3], &pMiddleHigh->subGraphHandles[2]);
            }
        }
    }
    return false;
}
}   // namespace f4m_140e71fe0
