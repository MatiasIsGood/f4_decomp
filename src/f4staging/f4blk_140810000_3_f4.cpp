// src/f4staging/f4blk_140810000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include "BaseFormComponent.h"
#include <new>

// @f4 0x140813800
namespace f4m_140813800 {
extern void FUN_141b41ca0(void *);

extern void FUN_141b41e60(void *);

class BSFixedString {
public:
  const char *data;
  unsigned __int64 hashValue() const {
    return reinterpret_cast<unsigned __int64>(data);
  }
  bool equals(const BSFixedString &rhs) const { return data == rhs.data; }

public:
  BSFixedString() { FUN_141b41ca0(this); }

  ~BSFixedString() { FUN_141b41e60(this); }
};

struct SubgraphIdentifier {
  unsigned __int64 identifier;
  unsigned __int64 hashValue() const { return identifier; }
  bool equals(const SubgraphIdentifier &rhs) const {
    return identifier == rhs.identifier;
  }
};

class __declspec(align(16)) NiMatrix3 {
public:
  __m128 rows[3];
  NiMatrix3(const NiMatrix3 &o) {
    rows[0] = o.rows[0];
    rows[1] = o.rows[1];
    rows[2] = o.rows[2];
  }
};
struct NiTransform;
extern const NiTransform DAT_145c08db0;
struct NiTransform {
  NiMatrix3 rotation;
  NiPoint3 translate;
  float scale;
  NiTransform(const NiTransform &other)
      : rotation(other.rotation), scale(1.0f) {
    _mm_store_ps(&translate.x, _mm_load_ps(&other.translate.x));
  }
};

struct SceneEventData {
  NiTransform transform;
  unsigned uiLinkCRC;
  BSFixedString BehaviorGraphName;

  SceneEventData() : transform(DAT_145c08db0), uiLinkCRC(0) {}
};

extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
template <class K, class V> struct EventMap {
  struct Node {
    K key;
    V value;
    Node *next;
  };
  unsigned flags, capacity, freeCount, freeIndex;
  Node *sentinel;
  void *allocator;
  Node *entries;
  bool get(const K &key, V &out) const {
    unsigned hash;
    FUN_141b10830(hash, key.hashValue(), 0);
    Node *found = 0;
    if (entries) {
      Node *n = &entries[hash & (capacity - 1)];
      if (n && n->next) {
        do {
          if (n->key.equals(key)) {
            found = n;
            break;
          }
          n = n->next;
        } while (n && n != sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      out = found->value;
    return valid;
  }
};
struct SyncData {
  char arena[0x40];
  EventMap<BSFixedString, SceneEventData *> events;
};
extern EventMap<SubgraphIdentifier, SyncData *> DAT_14374bb78;
inline EventMap<SubgraphIdentifier, SyncData *> *GetSyncDataTable() {
  return &DAT_14374bb78;
}
struct GraphInfo {
  BSFixedString graph, name;
  SubgraphIdentifier id;
  unsigned __int64 flags;
};
class BSScrapArrayAllocator {
public:
  void *heap;
  GraphInfo *data;
  unsigned capacity;
};
extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
extern bool FUN_141b10d50(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void FUN_141b114b0(BSScrapArrayAllocator *) throw();
struct GraphArray : BSScrapArrayAllocator, BSTArrayBase {
  GraphArray() {
    heap = 0;
    data = 0;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f(this);
    FUN_141b10d50(this, f, 5, sizeof(GraphInfo));
  }
  ~GraphArray() {
    if (data) {
      GraphInfo *p = data;
      unsigned n = size;
      if (n) {
        size_t remaining = n;
        do {
          p->~GraphInfo();
          ++p;
        } while (--remaining);
      }
      FUN_141b114b0(this);
      size = 0;
    }
    FUN_141b10fc0(this);
  }
};
class TESObjectREFR {
public:
  struct Methods {
    void *preceding[151];
    void (*graphs)(const TESObjectREFR *, unsigned, GraphArray &);
  };
  Methods *methods;
};
extern bool FUN_140813560(const SubgraphIdentifier &, SceneEventData &,
                          BSFixedString &);
extern void *FUN_140817bd0(SceneEventData *, const SceneEventData *);
// src: PC_PDB_2019 0x140813800
bool GetMatchingSyncEvent(const SubgraphIdentifier &arGraphIdentifier,
                          const TESObjectREFR *apTargetRef,
                          const BSFixedString &arEventName,
                          BSFixedString &arFoundEvent) {
  bool result = false;
  SceneEventData eventData;
  SyncData *sync;
  SceneEventData *event;
  EventMap<SubgraphIdentifier, SyncData *> *table = GetSyncDataTable();
  if (table && table->get(arGraphIdentifier, sync) &&
      sync->events.get(arEventName, event)) {
    FUN_140817bd0(&eventData, event);
    bool matched = false;
    GraphArray graphs;
    apTargetRef->methods->graphs(apTargetRef, 0, graphs);
    for (unsigned i = 0; i < graphs.size && !matched; ++i)
      matched = FUN_140813560(graphs.data[i].id, eventData, arFoundEvent);
    result = true;
  }
  return result;
}
}   // namespace f4m_140813800

// @f4 0x140813a70
namespace f4m_140813a70 {
// The engine's thread-local memory context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Selects a memory context for the current thread and restores the previous one on scope exit.  src: reasoned name
struct AllocatorContext {
    AllocatorContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AllocatorContext() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// src: RTTI (class name)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (type of GetMatchingSyncEvent's first parameter)
struct SubgraphIdentifier {
    uint64_t identifier;
};

// src: PC_PDB_2019 0x140431bf0 (constructor arguments)
struct BGSBehaviorRootData {
    BSFixedString behaviorGraph;
    BSFixedString rootName;
    SubgraphIdentifier identifier;
    bool firstPerson;
};

// The scrap-heap block of a BSScrapArray.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    // src: PC_PDB_2019 0x141b114b0
    void Deallocate();

    void* heap;
    void* data;
    uint32_t capacity;
};

void FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);
void FUN_141b10fc0(BSTArrayBase* base);

// The engine's dynamic array.  src: RTTI (class key)
template <class T, class Allocator>
class BSTArray {
public:
    explicit BSTArray(uint32_t reserveCount)
    {
        FUN_141b10d00(&base);
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        FUN_141b10d50(&base, functor, reserveCount, sizeof(T));
    }

    ~BSTArray()
    {
        T* items = (T*)allocator.data;
        if (items) {
            uint32_t count = base.size;
            if (count) {
                uint64_t remaining = count;
                do {
                    items->~T();
                    ++items;
                } while (--remaining);
            }
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    T* GetData() { return (T*)allocator.data; }

    Allocator allocator;
    BSTArrayBase base;
};

// src: RTTI (class name)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t reserveCount) : BSTArray<T, BSScrapArrayAllocator>(reserveCount) {}
};

// src: RTTI (class name)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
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
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    // src: PC_PDB_2019 0x140430800
    virtual bool GetBehaviorRootData(bool firstPersonOnly, BSScrapArray<BGSBehaviorRootData>& rootData) const;
};

// src: PC_PDB_2019 0x140813800
bool GetMatchingSyncEvent(const SubgraphIdentifier& subgraph, const TESObjectREFR* partner, const BSFixedString& eventName, BSFixedString& matchingEvent);

// src: PC_PDB_2019 0x140813a70
bool GetMatchingSyncEvent(const TESObjectREFR* ref, const BSFixedString& eventName, const TESObjectREFR* partner, BSFixedString& matchingEvent)
{
    AllocatorContext context(0x73);
    bool found = false;
    if (ref && partner) {
        BSScrapArray<BGSBehaviorRootData> rootData(5);
        ref->GetBehaviorRootData(false, rootData);
        for (uint32_t i = 0; i < rootData.base.size && !found; ++i) {
            found = GetMatchingSyncEvent(rootData.GetData()[i].identifier, partner, eventName, matchingEvent);
        }
    }
    return found;
}
}   // namespace f4m_140813a70

// @f4 0x140813d80
namespace f4m_140813d80 {
namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    const char* QString() const;

private:
    BSStringPool::Entry* pData;
};

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();

private:
    void* pAllocator;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int auiSize) const;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

public:
    class iterator
    {
    public:
        iterator(T* apCurrent, Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}

        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T& operator*() const { return *pCurrent; }

        iterator& operator++()
        {
            T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }

    private:
        T* pCurrent;
        Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0), uiSize(0) {}
    ~BSTObjectArena();

    __forceinline iterator end() const
    {
        T* p = pEnd;
        if (pTail && p >= pTail->aItems + N && pTail->pNext)
            p = pTail->pNext->aItems;
        return iterator(p, 0);
    }

    __forceinline iterator begin() const
    {
        return pBegin == pEnd ? end() : iterator(pHead ? pBegin : 0, pHead);
    }

    __forceinline void Add(const T& arItem)
    {
        T* pItem = AddUninitialized();
        if (pItem)
            new (pItem) T(arItem);
    }

private:
    __forceinline T* AddUninitialized()
    {
        if (!pTail || pEnd == pTail->aItems + N) {
            Page* pPage = pFree;
            if (pPage)
                pFree = pPage->pNext;
            else
                pPage = static_cast<Page*>(this->Allocate(sizeof(Page)));

            if (pPage) {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
                pTail = pPage;
                pEnd = pPage->aItems;
            } else {
                pEnd = 0;
                pTail = 0;
            }
            pBegin = pBegin ? pBegin : pEnd;
        }
        ++uiSize;
        return pEnd++;
    }

    Page* pHead;
    Page** ppTail;
    Page* pTail;
    Page* pFree;
    T* pEnd;
    T* pBegin;
    unsigned int uiSize;
};

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> BehaviorRootArena;

class AIProcess
{
public:
    bool GetSubGraphIdleManagerRoots(bool abFirstPerson, BehaviorRootArena& arRoots) const;
};

class BGSBehaviorGraphModel : public BaseFormComponent
{
public:
    virtual const char* GetModel() const;

private:
    char modelData[0x28];
};

class TESRace
{
public:
    char raceData[0x2E8];
    BGSBehaviorGraphModel behaviorGraph[2];
};

enum SEX { SEX_MALE, SEX_FEMALE };

class Actor
{
public:
    SEX GetAnimationSex() const;

    char referenceData[0x300];
    AIProcess* pCurrentProcess;
    char processData[0x110];
    TESRace* pRace;
};

struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};

void FUN_1414a5bd0(SubgraphIdentifier* apIdentifier);

namespace AnimationSystemUtils
{
    bool GetPotentialFirstPersonProject(const char* apProject, BSFixedString& arProject);
}

namespace BSSubBehaviorUtils
{
    bool CreateID(const char* apRoot, SubgraphIdentifier& arIdentifier);
}

// src: PC_PDB_2019 0x140813d80
bool IsFirstPersonGraph(const Actor& arActor, const SubgraphIdentifier& arGraphIdentifier)
{
    bool bFound = false;
    BehaviorRootArena behaviorRootA;
    if (arActor.pCurrentProcess)
        arActor.pCurrentProcess->GetSubGraphIdleManagerRoots(true, behaviorRootA);

    BSFixedString sfirstBehaviorProject;
    const TESRace* pRace = arActor.pRace;
    const char* pProject = pRace->behaviorGraph[arActor.GetAnimationSex()].GetModel();
    if (AnimationSystemUtils::GetPotentialFirstPersonProject(pProject, sfirstBehaviorProject))
        behaviorRootA.Add(sfirstBehaviorProject);

    SubgraphIdentifier graphIdentifier;
    FUN_1414a5bd0(&graphIdentifier);
    for (BehaviorRootArena::iterator it = behaviorRootA.begin(), itEnd = behaviorRootA.end();
         it != itEnd && !bFound; ++it) {
        bFound = BSSubBehaviorUtils::CreateID((*it).QString(), graphIdentifier) &&
                 arGraphIdentifier.ulIdentifier == graphIdentifier.ulIdentifier;
    }
    return bFound;
}
}   // namespace f4m_140813d80
