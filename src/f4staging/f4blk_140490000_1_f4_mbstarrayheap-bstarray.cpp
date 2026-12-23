// src/f4staging/f4blk_140490000_1_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x140491910
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140491910 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
class TESObjectREFR;
class BSTObjectArenaScrapAllocBase
{
    void* scrapHeap;

  public:
    BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase
{
};

template <class T, class Alloc, unsigned N> class BSTObjectArena : private Alloc
{
  public:
    struct Page
    {
        T entries[N];
        Page* next;
    };
    Page* head;
    Page** next;
    Page* tail;
    Page* freePages;
    T* endPos;
    T* beginPos;
    unsigned size;
    BSTObjectArena() : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0), size(0) {}
    ~BSTObjectArena();
    struct Iterator
    {
        T* value;
        Page* page;
        Iterator(T* value, Page* page) : value(value), page(page) {}
        Iterator(const Iterator& rhs) : value(rhs.value), page(rhs.page) {}
        void advance()
        {
            ++value;
            if (value >= page->entries + N)
            {
                page = page->next;
                if (page)
                    value = page->entries;
            }
        }
    };
    Iterator end() const
    {
        T* current = endPos;
        if (tail && current >= tail->entries + N && tail->next)
            current = tail->next->entries;
        return Iterator(current, 0);
    }
    Iterator begin() const { return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head); }
};

typedef BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> DoorArena;
class TESObjectCELL : public TESForm
{
  public:
    void BuildTeleportDoorList(DoorArena&);
};
class TESWorldSpace;
class BGSTerrainManager
{
  public:
    BGSTerrainManager(TESWorldSpace*);
    char terrainState[0x100];
};
class TESClimate : public TESForm
{
};
class BGSLightingTemplate : public TESForm
{
};
class TESWaterForm : public TESForm
{
};
class BGSEncounterZone : public TESForm
{
};
class BGSLocation : public TESForm
{
};
class BGSMusicType : public TESForm
{
};
class TESFile;
extern TESFile* FUN_140153690(const TESForm*, int);
extern void FUN_1401549f0(unsigned&, TESFile*);
extern TESForm* FUN_140152c90(unsigned);
extern void FUN_140153d70(TESForm*, bool);
extern void FUN_140152bc0(TESForm*);
extern __declspec(thread) unsigned DAT_146a8c9c0;
class AutoMemoryContext
{
    unsigned previous;

  public:
    AutoMemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemoryContext() { DAT_146a8c9c0 = previous; }
};
typedef BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> DoorCache;
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> DoorAllocator;
static inline void Clear(DoorCache& cache)
{
    if (cache.QBuffer())
    {
        cache.Deallocate();
        cache.size = 0;
    }
}
static inline void Reserve(DoorCache& cache, unsigned count)
{
    unsigned capacity = cache.QAllocSize();
    cache.SetAllocSize(DoorAllocator(&cache), capacity, count, sizeof(TESObjectREFR*));
}
static inline void Append(DoorCache& cache, TESObjectREFR* door)
{
    unsigned capacity = cache.QAllocSize();
    unsigned index = cache.AddUninitialized(DoorAllocator(&cache), capacity, sizeof(TESObjectREFR*));
    if (index != ~0u)
    {
        TESObjectREFR** slot = static_cast<TESObjectREFR**>(cache.QBuffer()) + index;
        if (slot)
            new (slot) TESObjectREFR*(door);
    }
}
struct CellMapData
{
    struct Entry
    {
        int key;
        TESObjectCELL* value;
        Entry* next;
    };
    char hashState[0xc];
    unsigned capacity;
    char scatterState[0x18];
    Entry* entries;
    static bool IsEmpty(Entry* current, Entry* limit) { return current < limit && !current->next; }
    struct Iterator
    {
        Entry* current;
        Entry* limit;
        void SkipEmpty()
        {
            while (IsEmpty(current, limit))
                ++current;
        }
        void advance()
        {
            ++current;
            SkipEmpty();
        }
    };
    Iterator begin() const
    {
        Iterator i = {0, 0};
        if (entries)
        {
            i.current = entries;
            i.limit = entries + capacity;
            i.SkipEmpty();
        }
        return i;
    }
    Entry* end() const { return entries ? entries + capacity : 0; }
};
class TESFullName : public BaseFormComponent
{
  public:
    BSFixedString strFullName;
};
class TESTexture : public BaseFormComponent
{
  public:
    BSFixedString TextureName;
};
class TESWorldSpace : public TESForm, public TESFullName, public TESTexture
{
  public:
    CellMapData CellMap;
    TESObjectCELL* pPersistentCell;
    BGSTerrainManager* pTerrainManager;
    TESClimate* pClimate;
    unsigned char cFlags;
    unsigned short sParentUseFlags;
    char worldData[0x148 - 0x8c];
    DoorCache TeleportDoorCache;
    char portalData[0x188 - 0x160];
    TESWorldSpace* pParentWorld;
    BGSLightingTemplate* pLightingTemplate;
    TESWaterForm* pWorldWater;
    TESWaterForm* pLODWater;
    char mapData[0x1d0 - 0x1a8];
    BGSMusicType* pMusicType;
    char offsetData[0x228 - 0x1d8];
    BGSEncounterZone* pEncounterZone;
    BGSLocation* pLocation;
    void InitItemImpl() override;
    TESForm* Resolve(unsigned& id)
    {
        FUN_1401549f0(id, FUN_140153690(this, -1));
        return FUN_140152c90(id);
    }
    template <class T> void ResolveTyped(T*& field, unsigned& id)
    {
        id = static_cast<unsigned>(reinterpret_cast<size_t>(field));
        if (id)
        {
            T* resolved = dynamic_cast<T*>(Resolve(id));
            if (!resolved)
                GetFormEditorIDLength();
            field = resolved;
        }
    }
};
// src: PC_PDB_2019 0x140491910
void TESWorldSpace::InitItemImpl()
{
    AutoMemoryContext context(0x68);
    if (!static_cast<bool>((iFormFlags >> 3) & 1))
    {
        unsigned tempint;
        ResolveTyped(pClimate, tempint);
        tempint = static_cast<unsigned>(reinterpret_cast<size_t>(pLightingTemplate));
        if (tempint)
        {
            TESForm* f = Resolve(tempint);
            if (f && f->cFormType == 0x70)
                pLightingTemplate = static_cast<BGSLightingTemplate*>(f);
            else
                pLightingTemplate = 0;
        }
        ResolveTyped(pEncounterZone, tempint);
        tempint = static_cast<unsigned>(reinterpret_cast<size_t>(pLocation));
        if (tempint)
        {
            TESForm* f = Resolve(tempint);
            if (f && f->cFormType == 0x6b)
                pLocation = static_cast<BGSLocation*>(f);
            else
            {
                GetFormEditorIDLength();
                pLocation = 0;
            }
        }
        ResolveTyped(pWorldWater, tempint);
        ResolveTyped(pLODWater, tempint);
        ResolveTyped(pMusicType, tempint);
        tempint = static_cast<unsigned>(reinterpret_cast<size_t>(pParentWorld));
        if (tempint)
        {
            TESWorldSpace* parent = dynamic_cast<TESWorldSpace*>(Resolve(tempint));
            if (!parent)
                GetFormEditorIDLength();
            pParentWorld = parent;
            if (!parent)
                sParentUseFlags = 0;
        }
        FUN_140153d70(this, true);
    }
    pTerrainManager =
        new (MemoryManager::Instance().Allocate(sizeof(BGSTerrainManager), 0, false)) BGSTerrainManager(this);
    CellMapData::Iterator it = CellMap.begin();
    CellMapData::Entry* end = CellMap.end();
    for (; it.current != end; it.advance())
        if (it.current && it.current->value)
            FUN_140152bc0(it.current->value);
    TESObjectCELL* cell = pPersistentCell;
    if (cell)
    {
        if (!static_cast<bool>((cell->iFormFlags >> 3) & 1))
            FUN_140152bc0(cell);
        DoorArena doors;
        cell->BuildTeleportDoorList(doors);
        Clear(TeleportDoorCache);
        Reserve(TeleportDoorCache, doors.size);
        DoorArena::Iterator door = doors.begin();
        DoorArena::Iterator last = doors.end();
        for (; door.value != last.value; door.advance())
            Append(TeleportDoorCache, *door.value);
    }
}
}   // namespace f4m_140491910
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
