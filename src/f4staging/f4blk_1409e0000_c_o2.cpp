// src/f4staging/f4blk_1409e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x1409ec0c0
namespace f4m_1409ec0c0 {
// The object the lookup runs on.  src: reasoned name
struct Object;

// The target record.  src: reasoned name
struct Target;

struct LookupOwner {
    Object* object;  // +0x00
};

// Registers the target with the object.  src: reasoned name
extern "C" void FUN_1409f3a30(Object* object, Target** target);

// Records the resolved object on the target's second part.  src: reasoned name
extern "C" void FUN_1409efae0(void* part, Object** object);

// Registers the target, if there is one.  src: reasoned name
int32_t FUN_1409ec0c0(LookupOwner* self, Target* target)
{
    if (target != NULL)
    {
        Target* local = target;

        Object* object = self->object;
        FUN_1409f3a30(object, &local);

        Object* copy = object;
        FUN_1409efae0(reinterpret_cast<char*>(local) + 8, &copy);
    }

    return 1;
}
}   // namespace f4m_1409ec0c0

// @f4 0x1409ec120
namespace f4m_1409ec120 {
// src: PC_PDB_2019 0x1409ec120
// Real name: <lambda_f3875e8ca8916f1b55a4da74238955a4>::operator()
// Original source file: Game/Interface/BuildABot.cpp

class BSScrapArrayAllocator;

struct BuildABotModEntry
{
	void* pMod;		// 0x00
	uint8_t ucIdx;	// 0x08
};

struct BuildABotModArray
{
	void* pAllocator;				// 0x00
	BuildABotModEntry* pData;		// 0x08
	uint32_t uiCapacity;			// 0x10
	uint32_t _pad14;				// 0x14
	BSTArrayBase arrayBase;			// 0x18
};

int FUN_1409ec120(BuildABotModArray** ppArray, void* arMod, uint8_t ucIdx)
{
	BuildABotModArray* pArray = *ppArray;
	uint32_t uiCapacity = pArray->uiCapacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)pArray);
	uint32_t uiIndex = pArray->arrayBase.AddUninitialized(functor, uiCapacity, 0x10);

	if (uiIndex != (uint32_t)-1)
	{
		BuildABotModEntry* pEntry = pArray->pData + uiIndex;
		if (pEntry)
		{
			pEntry->pMod = arMod;
			pEntry->ucIdx = ucIdx;
		}
	}

	return 1;
}
}   // namespace f4m_1409ec120

// @f4 0x1409ec1a0
namespace f4m_1409ec1a0 {
namespace BGSMod { namespace Attachment { class Mod : public TESForm {}; } }

class BGSConstructibleObject {
public:
    static BGSConstructibleObject* FindRecipe(TESForm const* pForm);
};

typedef BGSMod::Attachment::Mod const* ModPtr;

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    T const& operator[](uint32_t i) const { T const* p = (T const*)data; return *(p + (uint64_t)i); }
};

class BuildABot {
public:
    static bool HasModsWithRecipes(BSTArray<ModPtr, BSTArrayHeapAllocator> const& arModA);
};

// src: PC_PDB_2019 0x1409ec1a0
bool BuildABot::HasModsWithRecipes(BSTArray<ModPtr, BSTArrayHeapAllocator> const& arModA)
{
    bool bFound = false;
    for (uint32_t i = 0; i < arModA.size && !bFound; ++i)
        bFound = (arModA[i] != nullptr) && (BGSConstructibleObject::FindRecipe(arModA[i]) != nullptr);
    return bFound;
}
}   // namespace f4m_1409ec1a0

// @f4 0x1409ec200
namespace f4m_1409ec200 {
void FUN_14281a880(void*, float, int);

int FUN_1409ec200(void* apArg1, void* apArg2)
{
    FUN_14281a880(apArg2, 1.0f, 0);
    return 1;
}
}   // namespace f4m_1409ec200

// @f4 0x1409ec230
namespace f4m_1409ec230 {
void FUN_14281a880(void*, float, int);

int FUN_1409ec230(void* apArg1)
{
    FUN_14281a880(apArg1, 1.0f, 0);
    return 1;
}
}   // namespace f4m_1409ec230

// @f4 0x1409ec290
namespace f4m_1409ec290 {
// src: PC_PDB_2019 0x1409ec290

namespace BGSMod {
    namespace Attachment {
        struct Mod;
    }
}

namespace BSContainer {
    enum ForEachResult {
        kContinue = 1,
        kStop = 0
    };
}

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

typedef BSTTuple<const BGSMod::Attachment::Mod*, uint8_t> ModTuple;

class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t pad;
};

template <class T, class Allocator = BSScrapArrayAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? nullptr : (T*)data; }
    const T* begin() const { return empty() ? nullptr : (const T*)data; }
    T* end() { return empty() ? nullptr : (T*)data + size; }
    const T* end() const { return empty() ? nullptr : (const T*)data + size; }
};

typedef BSTArray<ModTuple, BSScrapArrayAllocator> ModScrapArray;

typedef struct {
    const BGSMod::Attachment::Mod* const* apExludedMod;
    void* captured_1;
} InnerClosure;

extern "C" uint32_t FUN_1409ec650(void* closure, const ModTuple* item);

typedef struct {
    ModScrapArray* array;
    void* captured_1;

    BSContainer::ForEachResult operator()(const BGSMod::Attachment::Mod* apExludedMod) const;
} lambda_3981d10734893980a0e46d7b2f8411af;

BSContainer::ForEachResult lambda_3981d10734893980a0e46d7b2f8411af::operator()(const BGSMod::Attachment::Mod* apExludedMod) const
{
    InnerClosure closure;
    closure.apExludedMod = &apExludedMod;
    closure.captured_1 = this->captured_1;

    for (const auto& item : *this->array) {
        if (FUN_1409ec650(&closure, &item) != BSContainer::kContinue) {
            break;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1409ec290

// @f4 0x1409ec340
namespace f4m_1409ec340 {
struct BSGeometry {
  virtual void Destroy() = 0;
  virtual void DeleteThis() = 0;
  volatile long references;
};
struct BSFixedString;
struct ModExtra {
  char extraData[0x28];
  unsigned modID;
  unsigned char index;
};
struct Mod;
extern BSFixedString DAT_146542bd8;
extern ModExtra *FUN_141b97a10(BSGeometry *, const BSFixedString &);
extern Mod *FUN_14003ca20(unsigned);
extern void FUN_1409e89c0(BSGeometry *);
extern void FUN_14281a880(BSGeometry *, float, bool);
extern void FUN_141b10830(unsigned *, const void *, unsigned);
extern float DAT_145a5f8a0;
struct QueueAllocator {
  void *heap;
};
template <class T> struct ChunkQueue {
  struct Chunk {
    T entries[32];
    Chunk *next;
  };
  struct Iterator {
    T *entry;
    Chunk *block;
    Iterator(T *p, Chunk *c) : entry(p), block(c) {}
    T &operator*() const { return *entry; }
    bool operator!=(const Iterator &other) const {
      return entry != other.entry;
    }
    Iterator &operator++() {
      if (++entry >= block->entries + 32) {
        block = block->next;
        if (block)
          entry = block->entries;
      }
      return *this;
    }
  };
  QueueAllocator allocator;
  Chunk *head, **tailLink, *tail, *freeBlocks;
  T *write, *read;
  unsigned count;
  Iterator end() const {
    T *limit = write;
    if (tail && limit >= tail->entries + 32 && tail->next)
      limit = tail->next->entries;
    return Iterator(limit, 0);
  }
  Iterator begin() const {
    return read == write ? end() : Iterator(head ? read : 0, head);
  }
};
struct GeometrySet;
void FUN_1409f6330(GeometrySet *);
struct GeometrySet {
  struct Entry {
    Entry(BSGeometry *value, Entry *link) : key(value) {
      if (value)
        _InterlockedIncrement(&value->references);
      key = value;
      next = link;
    }
    BSGeometry *key;
    Entry *next;
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned hash(BSGeometry *key) {
    unsigned result;
    FUN_141b10830(&result, key, 0);
    return result;
  }
  Entry *bucket(unsigned value) const {
    return entries + (static_cast<size_t>(value) & (capacity - 1));
  }
  bool contains(Entry *p, BSGeometry *key) const {
    do {
      if (p->key == key)
        return true;
      p = p->next;
    } while (p != sentinel);
    return false;
  }
};

extern GeometrySet DAT_143759b40;
struct ModAndIndex {
  Mod *mod;
  unsigned char index;
};
struct lambda_87b840ec8ae3dde552d1244bb67683b9 {
  ModAndIndex selected;
  void *context;
  bool *highlighted;
  ChunkQueue<ModAndIndex> *mods;
  int operator()(BSGeometry *apGeom) const;
};
// src: PC_PDB_2019 0x1409ec340
int lambda_87b840ec8ae3dde552d1244bb67683b9::operator()(
    BSGeometry *apGeom) const {
  if (apGeom) {
    ModExtra *extra = FUN_141b97a10(apGeom, DAT_146542bd8);
    if (extra) {
      Mod *mod = FUN_14003ca20(extra->modID);
      if (selected.mod == mod && selected.index == extra->index) {
        *highlighted = true;
        FUN_1409e89c0(apGeom);
      } else {
        unsigned char index = extra->index;
        unsigned found = ~0u, i = 0;
        for (const ModAndIndex &item : *mods) {
          if (item.mod == mod && item.index == index) {
            found = i;
            break;
          }
          ++i;
        }
        if (found != ~0u) {
          FUN_14281a880(apGeom, DAT_145a5f8a0, false);
          _InterlockedIncrement(&apGeom->references);
          unsigned value = GeometrySet::hash(apGeom);
          for (;;) {
            GeometrySet::Entry *cells = DAT_143759b40.entries;
            if (cells) {
              unsigned mask = DAT_143759b40.capacity - 1;
              GeometrySet::Entry *home = DAT_143759b40.bucket(value);
              if (!home->next) {
                new (home) GeometrySet::Entry(apGeom, DAT_143759b40.sentinel);
                --DAT_143759b40.freeCount;
                break;
              }
              if (DAT_143759b40.contains(home, apGeom))
                break;
              GeometrySet::Entry *slot = 0;
              if (DAT_143759b40.freeCount) {
                do {
                  DAT_143759b40.freeIndex =
                      (DAT_143759b40.freeIndex - 1) & mask;
                  GeometrySet::Entry *entry = cells + DAT_143759b40.freeIndex;
                  if (!entry->next)
                    slot = entry;
                } while (!slot);
                --DAT_143759b40.freeCount;
                GeometrySet::Entry *prev =
                    cells + (size_t(DAT_143759b40.hash(home->key)) &
                             (DAT_143759b40.capacity - 1));
                if (home == prev) {
                  new (slot) GeometrySet::Entry(apGeom, home->next);
                  home->next = slot;
                } else {
                  while (prev->next != home)
                    prev = prev->next;
                  memcpy_s(slot, sizeof(GeometrySet::Entry), home,
                           sizeof(GeometrySet::Entry));
                  prev->next = slot;
                  new (home) GeometrySet::Entry(apGeom, DAT_143759b40.sentinel);
                }
                break;
              }
            }
            FUN_1409f6330(&DAT_143759b40);
          }
          if (!_InterlockedDecrement(&apGeom->references))
            apGeom->DeleteThis();
        }
      }
    }
  }
  return 0;
}
}   // namespace f4m_1409ec340

// @f4 0x1409ec650
namespace f4m_1409ec650 {
// Name fixed by the shared functor's RTTI/vtable mangling; declaration only.
class BSScrapArrayAllocator;

class Target_1409ec650 {
public:
    void* unk00;
};

class Owner_1409ec650 {
public:
    Target_1409ec650* unk00;
    void* unk08;
};

class Arg_1409ec650 {
public:
    void* unk00;
    uint8_t unk08;
};

// The array handle embedded in the allocator block below (Q5 flagged stand-in).
class Arr_1409ec650 {
public:
    uint32_t unk00;
    uint32_t unk04;
};

// Allocator block: two pointers, a count, a filler dword, and the array at +0x18 (Q5 flagged).
class ScrapAlloc_1409ec650 {
public:
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    Arr_1409ec650 unk18;
};

extern void* DAT_145a5f8a8;

extern void* FUN_1409e9350(void*, void*, uint8_t);
extern void FUN_141b10d00(void*);
extern void FUN_141b10d50(void*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t);
extern void FUN_1409e8db0(void*, void*);
extern void FUN_1409ef940(void*, void*);
extern void FUN_141b114b0(void*);
extern void FUN_141b10fc0(void*);

// Returns 1 on every path: guard on the expected target, then queue and process the entry.
int FUN_1409ec650(Owner_1409ec650* owner, Arg_1409ec650* arg)
{
    if (arg->unk00 == owner->unk00->unk00) {
        void* entry = FUN_1409e9350(DAT_145a5f8a8, arg->unk00, arg->unk08);
        if (entry) {
            ScrapAlloc_1409ec650 alloc;
            alloc.unk00 = 0;
            alloc.unk08 = 0;
            alloc.unk10 = 0;
            FUN_141b10d00(&alloc.unk18);
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(
                reinterpret_cast<BSScrapArrayAllocator*>(&alloc));
            FUN_141b10d50(&alloc.unk18, functor, 0x14, 0x10);
            FUN_1409e8db0(entry, &alloc);
            void* copied = owner->unk08;
            FUN_1409ef940(&alloc, &copied);
            if (alloc.unk08 != 0) {
                FUN_141b114b0(&alloc);
                alloc.unk18.unk00 = 0;
            }
            FUN_141b10fc0(&alloc.unk18);
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1409ec650

// @f4 0x1409ec770
namespace f4m_1409ec770 {
// src: reasoned name. A word and a byte.
struct WordAndByte {
    void* word;    // 00
    uint8_t byte;  // 08
};

WordAndByte* FUN_1409f67a0(void* table);  // the slot to fill (null when none)

// src: reasoned name. A holder of the table.
struct TableHolder {
    void* table;  // 00
};

// src: reasoned name (one instance of a visitor template). Copies the value into the table's slot, if any; always
// asks for more.
uint32_t FUN_1409ec770(TableHolder* holder, const WordAndByte* value)
{
    WordAndByte* slot = FUN_1409f67a0(holder->table);
    if (slot) {
        slot->word = value->word;
        slot->byte = value->byte;
    }
    return 1;
}
}   // namespace f4m_1409ec770

// @f4 0x1409eccf0
namespace f4m_1409eccf0 {
// FUN_1409eccf0: the build-a-bot twin of the ExamineMenu loose-mod lambda 0x140b256e0 (src: PC_PDB_2019 for the
// sibling; this one's lambda and parameter names are reasoned). Lambdas get compiler-made names, so the closure is spelled out as a struct and the
// call operator keeps its address name. For each mod on the examined item that has a loose-mod item (and is not
// tagged with the default object keyword at 0xb18), gives the player that loose mod unless the item already
// carries the same mod at the same rank.

class TESForm;
class BSExtraData;
class TESBoundObject;
class TESObjectMISC;
class BGSKeyword;
struct INSTANCE_FILTER;

// src: PC_PDB_2019 (BGSTypedKeywordValueArray<4>::HasKeyword)
template <int N>
class BGSTypedKeywordValueArray
{
public:
    bool HasKeyword(BGSKeyword* apKeyword) const;
};

namespace BGSMod
{
    namespace Attachment
    {
        // src: PC_PDB_2019 (BGSMod::Attachment::Mod::GetLooseMod)
        class Mod
        {
        public:
            TESObjectMISC* GetLooseMod() const;

            char unk00[0xb0];
            BGSTypedKeywordValueArray<4> kKeywords;   // b0
        };
    }
}

// src: PC_PDB_2019 (BGSDefaultObjectManager, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance)
class BGSDefaultObjectManager
{
public:
    char unk000[0xb18];
    BGSKeyword* pModNoLooseModKeyword;   // b18 (reasoned name)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    ExtraDataList();
    ~ExtraDataList();

    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void SetModRank(unsigned int auiRank);

    volatile long iRefCount;        // 00
    BSExtraData* pHead;             // 08
    BSExtraData** ppTail;           // 10
    unsigned char* pPresence;       // 18
    unsigned int uiLockOwner;       // 20
    volatile long iLockCount;       // 24
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount, BSTSmartPointer)
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->iRefCount);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->iRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
            delete pObject;
    }

    BSTSmartPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
                _InterlockedIncrement(&apObject->iRefCount);
            T* pOld = pObject;
            pObject = apObject;
            if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
                delete pOld;
        }
        return *this;
    }

    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (TESObjectREFR::AddInventoryItem)
class TESObjectREFR
{
public:
    void AddInventoryItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList> aspExtra, unsigned int auiCount,
                          TESObjectREFR* apOldContainer, const INSTANCE_FILTER* apFilter, const TESObjectREFR* apNewContainer);
};

extern TESObjectREFR* DAT_145aa4388;   // the player

// Callback state of the mod walk: finds whether the item already has this mod at this rank.
struct HasModAtRankFunctor
{
    const BGSMod::Attachment::Mod& rMod;
    const unsigned char& rRank;
    bool& rbFound;
};

// Wrapper the mod walk builds around a callback (skip flag, callback).
struct ModIndexDataVisitor
{
    const bool& rbSkipDisabled;
    HasModAtRankFunctor& rFunctor;
};



// The callback the mod walk is handed (a reference to the visitor).
struct BuildABotModFunctor
{
    ModIndexDataVisitor& rVisitor;
};

// src: PC_PDB_2019 (BGSObjectInstanceExtra::ForEachModIndexData<BuildABotModFunctor>)
class BGSObjectInstanceExtra
{
public:
    template <class F>
    void ForEachModIndexData(const F& arFunctor) const;

    void ForEachMod(HasModAtRankFunctor& aFunctor, bool abSkipDisabled = false) const
    {
        ModIndexDataVisitor kVisitor = { abSkipDisabled, aFunctor };
        BuildABotModFunctor kFunctor = { kVisitor };
        ForEachModIndexData(kFunctor);
    }
};

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct BuildABotAddLooseModFunctor
{
    BGSObjectInstanceExtra*& rpInstanceExtra;

    BSContainer::ForEachResult FUN_1409eccf0(const BGSMod::Attachment::Mod& arMod, unsigned char acRank, unsigned char acNewRank) const throw();
};

BSContainer::ForEachResult BuildABotAddLooseModFunctor::FUN_1409eccf0(const BGSMod::Attachment::Mod& arMod, unsigned char acRank, unsigned char acNewRank) const throw()
{
    bool bfound = false;
    TESObjectMISC* pLooseMod = arMod.GetLooseMod();
    if (pLooseMod && !arMod.kKeywords.HasKeyword(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pModNoLooseModKeyword))
    {
        HasModAtRankFunctor kFunctor = { arMod, acRank, bfound };
        rpInstanceExtra->ForEachMod(kFunctor);
        if (!bfound)
        {
            BSTSmartPointer<ExtraDataList> spExtra;
            spExtra = new ExtraDataList;
            spExtra->SetModRank(acNewRank);
            DAT_145aa4388->AddInventoryItem((TESBoundObject*)pLooseMod, spExtra, 1, 0, 0, 0);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1409eccf0

// @f4 0x1409ecef0
namespace f4m_1409ecef0 {
extern uint8_t DAT_145a5f8a6;

uint32_t FUN_1409ecef0()
{
    return DAT_145a5f8a6;
}
}   // namespace f4m_1409ecef0
