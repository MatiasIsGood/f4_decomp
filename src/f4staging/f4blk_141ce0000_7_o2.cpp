// src/f4staging/f4blk_141ce0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x141ce70e0
namespace f4m_141ce70e0 {
struct Slot_141ce70e0
{
    uint8_t data[0x20];
};

struct LookupRecord_141ce70e0
{
    uint64_t unk00;     
    uint64_t unk08;     
    uint64_t unk10;     
    uint64_t unk18;     
    uint64_t unk20;     
    uint64_t unk28;     
    uint64_t unk30;     
    uint64_t unk38;     
    uint64_t unk40;     
    uint64_t unk48;     
    uint64_t unk50;     
    uint64_t unk58;     
    uint64_t unk60;     
    uint64_t unk68;     
    uint64_t unk70;     
    uint64_t unk78;     
    uint64_t unk80;     
    uint64_t unk88;     
    uint64_t unk90;     
    uint64_t unk98;     
    uint64_t unka0;     
    uint64_t unka8;     
    uint64_t unkb0;     
    uint64_t unkb8;     
    uint64_t unkc0;     
    uint64_t unkc8;     
    uint64_t unkd0;     
    uint64_t unkd8;     
    uint64_t unke0;     
    uint64_t unke8;     
    uint64_t unkf0;     
    uint64_t unkf8;     
    uint64_t unk100;    
    uint64_t unk108;    
    uint64_t unk110;    
    uint64_t unk118;    
    uint64_t unk120;    
    uint64_t unk128;    
    uint64_t unk130;    
    uint64_t unk138;    
    uint64_t unk140;    
    uint64_t unk148;    
    uint64_t unk150;    
    uint64_t unk158;    
    uint64_t unk160;    
    uint64_t unk168;    
    struct Slot_141ce70e0* baseIndex; 
};

struct Params_141ce70e0
{
    void* first;                       
    void* second;                      
    LookupRecord_141ce70e0* record;    
};

extern uint8_t DAT_1461e0900;

void FUN_141d0ffc0(void* global, void* first, void* second, uint32_t index);

uint32_t FUN_141ce70e0(Params_141ce70e0* params, Slot_141ce70e0* value)
{
    LookupRecord_141ce70e0* record = params->record;
    void* second = params->second;
    uint32_t index = (uint16_t)(value - record->baseIndex);
    void* first = params->first;
    FUN_141d0ffc0(&DAT_1461e0900, first, second, index);
    return index;
}
}   // namespace f4m_141ce70e0

// @f4 0x141ce71b0
namespace f4m_141ce71b0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void FUN_14010d0b0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141ce71b0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141ce71b0

// @f4 0x141ce7240
namespace f4m_141ce7240 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_141ce7240(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141ce7240

// @f4 0x141ce7260
namespace f4m_141ce7260 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_141ce7260(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_141ce7260

// @f4 0x141ce7290
namespace f4m_141ce7290 {
extern void* FUN_141ce72b0(void* destination, const void* source);

// src: reasoned name; delegates copying a pointer array into scratch-backed storage.
void* InitializeScratchArrayFromPointerArray(void* destination, const void* source)
{
    FUN_141ce72b0(destination, source);
    return destination;
}
}   // namespace f4m_141ce7290

// @f4 0x141ce72b0
namespace f4m_141ce72b0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
namespace BSTextureArray {
class MasterTexture;
}

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown141ce72b0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown141ce72b0Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray<BSTextureArray::MasterTexture*> on the heap allocator.
class Unknown141ce72b0Source : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTextureArray::MasterTexture* const* begin() const
    {
        BSTextureArray::MasterTexture* const* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<BSTextureArray::MasterTexture* const*>(data);
        }
        return first;
    }
    BSTextureArray::MasterTexture* const* end() const
    {
        BSTextureArray::MasterTexture* const* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BSTextureArray::MasterTexture* const*>(data) + size;
        }
        return last;
    }
};

// A BSScrapArray<BSTextureArray::MasterTexture*>.
class Unknown141ce72b0 : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Builds the array as a copy of a heap array.  src: PC_PDB_2019 0x141ce72b0 (converting copy constructor)
    Unknown141ce72b0* FUN_141ce72b0(const Unknown141ce72b0Source& aCopy);

    void InitialReserve(uint32_t count)
    {
        Unknown141ce72b0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10d50(this, functor, count, sizeof(BSTextureArray::MasterTexture*));
    }

    void Add(BSTextureArray::MasterTexture* const& item)
    {
        Unknown141ce72b0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BSTextureArray::MasterTexture*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BSTextureArray::MasterTexture**>(pBuffer) + index) BSTextureArray::MasterTexture*(item);
        }
    }
};

Unknown141ce72b0* Unknown141ce72b0::FUN_141ce72b0(const Unknown141ce72b0Source& aCopy)
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    FUN_141b10d00(this);
    InitialReserve(aCopy.size);
    BSTextureArray::MasterTexture* const* item = aCopy.begin();
    BSTextureArray::MasterTexture* const* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_141ce72b0

// @f4 0x141ce73a0
namespace f4m_141ce73a0 {
namespace BSResource { struct FileID { unsigned int a; unsigned int b; }; struct ID : FileID { unsigned int uiDir; }; }
namespace BSTextureArray
{
class MasterTexture
{
public:
    struct PhysicalEntry
    {
        PhysicalEntry* pPrev;
        PhysicalEntry* pNext;
        unsigned int uiRefCount;
        unsigned int uiVirtualIndex;
        unsigned int uiFlag;
        unsigned int unk1c;
    };
    struct VirtualToPhysicalEntry
    {
        char unk00[0x10];
        PhysicalEntry* pPhysical;
        char unk18[8];
    };
    struct AddFunctor
    {
        BSResource::ID id;
        MasterTexture* pTexture;
    };
    char unk00[0x128];
    VirtualToPhysicalEntry* pVirtualToPhysical;
    char unk130[0x40];
    PhysicalEntry* PhysicalEntryA;
    PhysicalEntry* pFree;
    char unk180[0x1c];
    unsigned int uiUsedSlices;
private:
    unsigned int GetVirtualIndex(const BSResource::ID& arID, bool abCreate);
    unsigned int AddDataToPhysicalEntry(const BSResource::ID& arID, PhysicalEntry* apEntry);
public:
    unsigned int FUN_141ce73a0(const BSResource::ID& arID, const AddFunctor& arActionFunctor);
};
// src: PC_PDB_2019 0x141ce73a0
unsigned int MasterTexture::FUN_141ce73a0(const BSResource::ID& arID, const AddFunctor& arActionFunctor)
{
    unsigned int idx = GetVirtualIndex(arID, false);
    PhysicalEntry* e = pVirtualToPhysical[idx].pPhysical;
    if (!e)
    {
        e = pFree;
        if (e)
        {
            PhysicalEntry* next = e->pNext;
            if (next == e)
                pFree = 0;
            else
            {
                pFree = next;
                next->pPrev = e->pPrev;
                e->pPrev->pNext = next;
            }
            e->uiRefCount = 0;
            e->pNext = 0;
            e->pPrev = 0;
            e->uiFlag = 1;
            ++uiUsedSlices;
            e->uiVirtualIndex = idx;
            (&e->uiRefCount)[0] = 1;
            e->uiFlag = 0;
            pVirtualToPhysical[idx].pPhysical = e;
            return arActionFunctor.pTexture->AddDataToPhysicalEntry(arActionFunctor.id, e);
        }
        return 0xffffffff;
    }
    ++e->uiRefCount;
    return (unsigned short)(((char*)e - (char*)PhysicalEntryA) >> 5);
}
}
}   // namespace f4m_141ce73a0

// @f4 0x141ce7480
namespace f4m_141ce7480 {
// Pooled cache slot; free slots form a circular list.
struct CacheSlot_141ce7480
{
	CacheSlot_141ce7480* prev;	// 00
	CacheSlot_141ce7480* next;	// 08
	int refCount;			// 10
	unsigned int bucket;	// 14
	int pending;			// 18
	int unk1C;

	// Unlinked slot with no references.
	void Reset()
	{
		refCount = 0;
		next = 0;
		prev = 0;
	}
};

struct CacheBucket_141ce7480
{
	void* unk00;
	void* unk08;
	CacheSlot_141ce7480* slot;	// 10
	void* unk18;
};

struct SlotCache_141ce7480;

// Request handed in by the caller: two values passed on, plus the cache that owns the slot.
struct SlotRequest_141ce7480
{
	void* first;
	void* second;
	SlotCache_141ce7480* cache;
};

struct SlotRegistry_141ce7480;
extern SlotRegistry_141ce7480 DAT_1461e0900;
void FUN_141d0ffc0(SlotRegistry_141ce7480* registry, void* first, void* second, unsigned int slotIndex);

struct SlotCache_141ce7480
{
	uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
	uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
	uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
	uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
	uint64_t unk100, unk108, unk110, unk118, unk120;
	CacheBucket_141ce7480* buckets;		// 128
	uint64_t unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168;
	CacheSlot_141ce7480* slots;			// 170
	CacheSlot_141ce7480* freeSlots;		// 178
	uint64_t unk180, unk188, unk190;
	uint32_t unk198;
	int usedSlots;				// 19c

	unsigned int FUN_141cec150(const void* key, int flags);
	int FUN_141ce7480(const void* key, SlotRequest_141ce7480* request);
};

// Returns the slot index for key: an existing slot gains a reference, otherwise
// a free slot is taken and registered. Returns -1 when no slot is free.
int SlotCache_141ce7480::FUN_141ce7480(const void* key, SlotRequest_141ce7480* request)
{
	unsigned int bucket = FUN_141cec150(key, 0);
	CacheSlot_141ce7480* slot = buckets[bucket].slot;
	if (!slot) {
		slot = freeSlots;
		if (slot) {
			CacheSlot_141ce7480* next = slot->next;
			if (next == slot) {
				freeSlots = 0;
			} else {
				freeSlots = next;
				next->prev = slot->prev;
				slot->prev->next = next;
			}
			slot->Reset();
			int& state = slot->pending;
			state = 1;
			++usedSlots;
			slot->bucket = bucket;
			slot->refCount = 1;
			state = 0;
			buckets[bucket].slot = slot;
			unsigned short slotIndex = (unsigned short)(slot - request->cache->slots);
			FUN_141d0ffc0(&DAT_1461e0900, request->first, request->second, slotIndex);
			return slotIndex;
		}
		return -1;
	}
	++slot->refCount;
	return (unsigned short)(slot - slots);
}
}   // namespace f4m_141ce7480

// @f4 0x141ce7690
namespace f4m_141ce7690 {
// BSTArray<T, Allocator> itself is not in the shared headers yet.
template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase {
    T& operator[](size_t index) { return static_cast<T*>(this->data)[index]; }
};

struct TextureEntry {
    char pad[0x18];
    uint32_t sortKey;
    char pad2[4];
};

struct TextureOwner {
    char pad[0x128];
    TextureEntry* entries;
};

struct TextureSortLambda {
    TextureOwner* owner;
};

inline void SwapItems(unsigned int& a, unsigned int& b)
{
    unsigned int tmp = a;
    a = b;
    b = tmp;
}

// src: PC_PDB_2019 0x141ce7690
unsigned int ArrayPartitionRecursive(BSTArray<unsigned int, BSTArrayHeapAllocator>& arArray, const TextureSortLambda& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    size_t pivotIndex = aiLowIndex;
    unsigned int& pivotItem = arArray[pivotIndex];
    while (aiLowIndex < aiHighIndex) {
        TextureEntry* entries = arFunctor.owner->entries;
        unsigned int pivot = entries[pivotItem].sortKey;
        while (aiLowIndex < aiHighIndex && entries[arArray[aiHighIndex]].sortKey > pivot)
            --aiHighIndex;
        while (aiLowIndex < aiHighIndex) {
            if (entries[arArray[aiLowIndex]].sortKey > pivot) {
                SwapItems(arArray[aiLowIndex], arArray[aiHighIndex]);
                break;
            }
            ++aiLowIndex;
        }
    }
    unsigned int* pivotSlot = &arArray[pivotIndex];
    unsigned int* highSlot = &arArray[aiHighIndex];
    unsigned int saved = *pivotSlot;
    *pivotSlot = *highSlot;
    *highSlot = saved;
    return aiHighIndex;
}
}   // namespace f4m_141ce7690

// @f4 0x141ce7770
namespace f4m_141ce7770 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_141ce7690(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_141ce7770(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_141ce7690(range, items, low, high);
        if (split != 0) {
            FUN_141ce7770(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_141ce7770

// @f4 0x141ce7860
namespace f4m_141ce7860 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_141ce7690(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_141ce7770(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_141ce7860(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_141ce7690(list, key, 0, last);
            if (found != 0) {
                FUN_141ce7770(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_141ce7770(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_141ce7860

// @f4 0x141ce7900
namespace f4m_141ce7900 {
// src: reasoned name
struct Owner;

// A 0x800-byte block whose last dword holds flags.  src: reasoned name
struct Block {
    char unknown000[0x7fc];
    uint32_t flags;
};

bool FUN_141b59db0(Owner* owner, Block** block, void** cursor, uint32_t* isNew);

// The walk position.  src: reasoned name
struct WalkState141ce7900 {
    Block* block;
    void* cursor;
    WalkState141ce7900() : block(0) {}
};

// Walks an owner's blocks.  src: reasoned name
struct BlockWalker141ce7900 {
    Owner* owner;
    WalkState141ce7900 state;
    uint32_t index;
    uint32_t count;

    BlockWalker141ce7900(Owner* owner);
};

BlockWalker141ce7900::BlockWalker141ce7900(Owner* owner)
    : owner(owner), index(0), count(0)
{
    state.cursor = 0;
    Block* first = 0;
    uint32_t isNew = 0;
    bool found = FUN_141b59db0(this->owner, &first, &state.cursor, &isNew);
    state.block = first;
    if (isNew)
        first->flags = 0x80000000;
    count += found;
}
}   // namespace f4m_141ce7900

// @f4 0x141ce7970
namespace f4m_141ce7970 {
// src: reasoned name
struct Owner;

// A 0x800-byte block whose last dword holds flags.  src: reasoned name
struct Block {
    char unknown000[0x7fc];
    uint32_t flags;
};

bool FUN_141b59db0(Owner* owner, Block** block, void** cursor, uint32_t* isNew);

// The walk position.  src: reasoned name
struct WalkState141ce7970 {
    Block* block;
    void* cursor;
    WalkState141ce7970() : block(0) {}
};

// Walks an owner's blocks.  src: reasoned name
struct BlockWalker141ce7970 {
    Owner* owner;
    WalkState141ce7970 state;
    uint32_t index;
    uint32_t count;

    BlockWalker141ce7970(Owner* owner);
};

BlockWalker141ce7970::BlockWalker141ce7970(Owner* owner)
    : owner(owner), index(0), count(0)
{
    state.cursor = 0;
    Block* first = 0;
    uint32_t isNew = 0;
    bool found = FUN_141b59db0(this->owner, &first, &state.cursor, &isNew);
    state.block = first;
    if (isNew)
        first->flags = 0x80000000;
    count += found;
}
}   // namespace f4m_141ce7970

// @f4 0x141ce79e0
namespace f4m_141ce79e0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141ce79e0: construct the array allocator and base, then return it.
void* FUN_141ce79e0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141ce79e0

// @f4 0x141ce7a00
namespace f4m_141ce7a00 {
void* FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void* FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// An array of 32-byte records, built on the stack or inside another object.
class RecordArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Builds the array with room for the requested number of records and returns it.
RecordArray* FUN_141ce7a00(RecordArray* array, uint32_t initialCapacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->base, &reserve, initialCapacity, 32);
    return array;
}
}   // namespace f4m_141ce7a00

// @f4 0x141ce7a60
namespace f4m_141ce7a60 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141ce7a60: construct the array allocator and base, then return it.
void* FUN_141ce7a60(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141ce7a60

// @f4 0x141ce7cb0
namespace f4m_141ce7cb0 {
struct BSReadWriteLock;
BSReadWriteLock FUN_141b10910() throw();
struct BSReadWriteLock {
  unsigned uiWriterThread;
  volatile unsigned uiLock;
  BSReadWriteLock() {}
};

void FUN_141b10fd0(BSTArrayHeapAllocator *) throw();
void FUN_141b10d00(BSTArrayBase *) throw();
extern bool FUN_141b59db0(void *self, void *&arpPage,
                          unsigned __int64 &aruiRootPageIndex,
                          unsigned int &aruiFresh) throw();
extern bool FUN_141b10d50(BSTArrayBase *self, void *arFunctor,
                          unsigned int auiReserveSize, unsigned int auiElemSize) throw();
extern void FUN_141b59d90(void *self, unsigned a, unsigned b) throw();
extern bool FUN_141d35a40(unsigned int auiFormat) throw();
extern void FUN_141cec6b0(void *self);

template <class T> struct BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  BSTArray() {
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&count);
  }
  BSTArray(unsigned n) {
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f(&allocator);
    FUN_141b10d50(&count, &f, n, sizeof(T));
  }
};

struct BSTextureArray {
  struct Info {
    unsigned a, b, c, d;
    Info() {}
    Info(const Info &o) : a(o.a), b(o.b), c(o.c), d(o.d) {}
  };
  class Texture {
  protected:
    Texture(const Info &arInfo) throw();
  public:
    virtual ~Texture() throw();
    char pad[0x3a];
    unsigned char flag0 : 1;
    unsigned char isSRGB : 1;
    char pad2[0x1d];
  };
  struct PagerType {
    char b[8];
    PagerType() { FUN_141b59d90(this, 0, 0x800); }
  };
  struct Tree {
    struct Head { PagerType *pg; void *root; } head;
    unsigned __int64 rootIdx;
    unsigned h, n;
    Tree(PagerType *p) : rootIdx(0), h(0), n(0) {
      Head init = {p, 0};
      head = init;
      void *page = 0;
      unsigned fresh = 0;
      bool b = FUN_141b59db0(head.pg, page, rootIdx, fresh);
      head.root = page;
      if (fresh)
        *(unsigned *)((char *)page + 0x7fc) = 0x80000000;
      n += b;
    }
  };
  struct Cursor {
    unsigned __int64 a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13;
    void *b[3];
    unsigned __int64 c;
    Cursor()
        : a0(0), a1(0), a2(0), a3(0), a4(0), a5(0), a6(0), a7(0), a8(0), a9(0),
          a10(0), a11(0), a12(0), a13(0), c(0) { memset(b, 0, sizeof(b)); }
  };
  struct VirtualToPhysicalEntry {
    char b[32];
  };
  struct PhysicalEntry;
  class MasterTexture;
};

class BSTextureArray::MasterTexture : public BSTextureArray::Texture {
public:
  MasterTexture(const Info &arInfo);
  virtual ~MasterTexture() throw();
private:
  void Initialize() throw();
public:

  Cursor cursor;
  Info CreationInfo;
  PagerType Pg;
  Tree IDToVirtualTree;
  BSTArray<VirtualToPhysicalEntry> VirtualToPhysicalA;
  BSTArray<unsigned> VirtualPriorizedA;
  BSTArray<unsigned> VirtualAvailableA;
  PhysicalEntry *PhysicalEntryA;
  PhysicalEntry *pFree;
  PhysicalEntry *pLRU;
  MasterTexture *pNext;
  BSReadWriteLock Lock;
  unsigned uiTotalEntry;
  unsigned uiUsedSlices;
  bool bMappingPending;
};

static inline unsigned MaxEntries(BSTextureArray::Info i) {
  return 0x10000000u / ((i.a * i.b * 3) >> 1);
}

static inline unsigned Cap(unsigned m) { return m < 0x200 ? m : 0x200; }

// src: PC_PDB_2019 0x141ce7cb0
BSTextureArray::MasterTexture::MasterTexture(const Info &arInfo)
    : Texture(arInfo), CreationInfo(arInfo), IDToVirtualTree(&Pg),
      VirtualToPhysicalA(Cap(MaxEntries(arInfo))),
      VirtualPriorizedA(VirtualToPhysicalA.allocator.capacity),
      pFree(0), pLRU(0), pNext(0), Lock(FUN_141b10910()),
      uiTotalEntry(Cap(MaxEntries(arInfo))), uiUsedSlices(0), bMappingPending(false) {
  isSRGB = FUN_141d35a40(arInfo.c);
  Initialize();
}
}   // namespace f4m_141ce7cb0
