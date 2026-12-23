// src/f4staging/f4blk_141ce0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>

// @f4 0x141ce83a0
namespace f4m_141ce83a0 {
void FUN_141b59d90(void*, int, int);

void* FUN_141ce83a0(void* apArg1)
{
    FUN_141b59d90(apArg1, 0, 0x800);
    return apArg1;
}
}   // namespace f4m_141ce83a0

// @f4 0x141ce8440
namespace f4m_141ce8440 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141ce8440();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141ce8440()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141ce8440

// @f4 0x141ce8470
namespace f4m_141ce8470 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141ce8470();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141ce8470()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141ce8470

// @f4 0x141ce84a0
namespace f4m_141ce84a0 {
struct BSTextureArray_MasterTexture;  // BSTextureArray::MasterTexture
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTextureArray::MasterTexture*, BSTArrayHeapAllocator>
struct BSTextureArray_MasterTexturePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141ce84a0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTextureArray_MasterTexturePtrArray::FUN_141ce84a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141ce84a0

// @f4 0x141ce84e0
namespace f4m_141ce84e0 {
struct BSTextureArray_MasterTexture_VirtualToPhysicalEntry;  // BSTextureArray::MasterTexture::VirtualToPhysicalEntry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>
struct BSTextureArray_MasterTexture_VirtualToPhysicalEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141ce84e0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTextureArray_MasterTexture_VirtualToPhysicalEntryArray::FUN_141ce84e0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141ce84e0

// @f4 0x141ce8520
namespace f4m_141ce8520 {
struct RefBase_141ce8520 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_141ce8520 { RefBase_141ce8520* obj; };

struct ScrapArr_141ce8520 {
    Elem_141ce8520* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_141ce8520();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_141ce8520::FUN_141ce8520() {
    Elem_141ce8520* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_141ce8520

// @f4 0x141ce8640
namespace f4m_141ce8640 {
extern "C" void FUN_141b0f2e0(void* manager, void* block, bool annotate) throw();
extern "C" void FUN_141b0f450(char* buffer, unsigned* fence) throw();
extern "C" void FUN_141b109b0(void* lock) throw();
extern "C" void FUN_141b10c00(void* lock) throw();
extern "C" void FUN_141b10fc0(BSTArrayBase* base) throw();
extern "C" void FUN_141b111f0(void* allocator) throw();
extern "C" void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();
extern "C" void FUN_141b59da0(void* pager) throw();
extern "C" void FUN_141ce5bd0(void* texture) throw();
extern "C" void FUN_141cedd50(void* database, const void* info, void* texture) throw();

extern const unsigned char DAT_142e334d8[];
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void* DAT_14609a148;

struct MasterTextureLayout
{
    struct CursorPage
    {
        unsigned __int64 reserved;
        unsigned __int64 uiPageIndex;
    };

    struct MasterCursor
    {
        CursorPage pageA[7];
        unsigned int uiPosA[7];
        unsigned int uiDepth;
    };

    struct CreationInfo
    {
        unsigned char bytes[0x10];
    };

    struct ArrayStorage
    {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    };

    const unsigned char* vtable;
    char beforeCursor[0x58];
    MasterCursor cursor;
    CreationInfo creationInfo;
    char pager[8];
    char beforeArrays[0x20];
    ArrayStorage virtualToPhysical;
    ArrayStorage virtualPriorized;
    ArrayStorage virtualAvailable;
    void* physicalEntryA;
    void* pFree;
    void* pLRU;
    void* pNext;
    void* lock;
};

struct WriteGuard
{
    void* pLock;

    explicit WriteGuard(void* lock) throw() : pLock(lock)
    {
        FUN_141b109b0(pLock);
    }

    ~WriteGuard() throw()
    {
        if (pLock != nullptr)
        {
            FUN_141b10c00(pLock);
        }
    }
};

// src: PC_PDB_2019 0x141ce8640
extern "C" void FUN_141ce8640(MasterTextureLayout* self)
{
    self->vtable = DAT_142e334d8;

    {
        WriteGuard guard(&self->lock);

        unsigned int depth = self->cursor.uiDepth;
        if (depth != 0)
        {
            unsigned int index = depth - 1;
            do
            {
                self->cursor.pageA[index].uiPageIndex = 0;
                self->cursor.uiPosA[index] = 0;
            } while (index-- != 0);
            self->cursor.uiDepth = 0;
        }

        FUN_141cedd50(DAT_14609a148, &self->creationInfo, self);

        void* physical = self->physicalEntryA;
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, physical, false);
    }

    MasterTextureLayout::ArrayStorage* available = &self->virtualAvailable;
    if (available->allocator.data != nullptr)
    {
        FUN_141b111f0(&available->allocator);
        available->base.size = 0;
    }
    FUN_141b10fc0(&available->base);
    FUN_141b11250(&available->allocator);

    MasterTextureLayout::ArrayStorage* prioritized = &self->virtualPriorized;
    if (prioritized->allocator.data != nullptr)
    {
        FUN_141b111f0(&prioritized->allocator);
        prioritized->base.size = 0;
    }
    FUN_141b10fc0(&prioritized->base);
    FUN_141b11250(&prioritized->allocator);

    MasterTextureLayout::ArrayStorage* mapped = &self->virtualToPhysical;
    if (mapped->allocator.data != nullptr)
    {
        FUN_141b111f0(&mapped->allocator);
        mapped->base.size = 0;
    }
    FUN_141b10fc0(&mapped->base);
    FUN_141b11250(&mapped->allocator);

    FUN_141b59da0(self->pager);
    FUN_141ce5bd0(self);
}
}   // namespace f4m_141ce8640

// @f4 0x141ce87c0
namespace f4m_141ce87c0 {
extern void* DAT_14609a148;
extern void FUN_141b10fc0(void*);
extern void FUN_141b11250(void*);
extern void FUN_141b59da0(void*);
extern void FUN_141ce8520(void*);

namespace BSTextureArray {

struct MasterTexture;

class MasterTextureDB {
public:
    struct Entry {
        uint64_t a;
        uint64_t b;
        uint64_t c;
    };

    struct CursorSlot {
        void* page;
        uint64_t reserved;
    };

    struct CursorType {
        uint64_t tree;
        CursorSlot slots[6];
        uint64_t extra;
        uint32_t indices[7];
        uint32_t depth;

        void Clear() {
            uint32_t i = depth;
            if (i != 0) {
                --i;
                do {
                    slots[i].page = 0;
                    indices[i] = 0;
                } while (i-- != 0);
                depth = 0;
            }
        }
    };

    struct PagerType {
        uint64_t vtable;
        uint64_t field08;
        uint64_t field10;
        uint64_t field18;
        uint64_t field20;
    };

    struct PermanentArray : BSTArrayHeapAllocator, BSTArrayBase {
    };

    struct PendingArray : BSTArrayHeapAllocator, BSTArrayBase {
        void Destroy() {
            if (data != 0) {
                Deallocate();
                size = 0;
            }
            FUN_141b10fc0(&size);
            FUN_141b11250(&data);
        }
    };

    uint64_t singletonPad;
    CursorType Cursor;
    Entry LocalEntry;
    PagerType Pg;
    PermanentArray PermanentMasterA;
    PendingArray PendingMappingsA;
    BSSpinLock Lock;
    uint32_t uiTotalTextures;

    ~MasterTextureDB();
};

// src: PC_PDB_2019 0x141ce87c0
MasterTextureDB::~MasterTextureDB()
{
    Cursor.Clear();
    PendingMappingsA.Destroy();
    FUN_141ce8520(&PermanentMasterA);
    FUN_141b59da0(&Pg);
    DAT_14609a148 = 0;
}

} // namespace BSTextureArray
}   // namespace f4m_141ce87c0

// @f4 0x141ce8b20
namespace f4m_141ce8b20 {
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

void* FUN_141ce8b20(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141ce8b20

// @f4 0x141ce8b90
namespace f4m_141ce8b90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141ce8b90(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141ce8b90

// @f4 0x141ce8be0
namespace f4m_141ce8be0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141ce8be0(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141ce8be0

// @f4 0x141ce8c30
namespace f4m_141ce8c30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141ce8640(void*, int);

void* FUN_141ce8c30(void* apArg1, int apArg2)
{
    FUN_141ce8640(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141ce8c30

// @f4 0x141ce8c90
namespace f4m_141ce8c90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141ce87c0(void*, int);

void* FUN_141ce8c90(void* apArg1, int apArg2)
{
    FUN_141ce87c0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141ce8c90

// @f4 0x141ce8cf0
namespace f4m_141ce8cf0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// BSTextureArray::Texture's destructor, called on the derived object.
void FUN_141ba4af0(void* texture);

namespace BSTextureArray
{
	// src: RTTI (BSTextureArray::StaticTexture, vtable slot 0 is its scalar deleting destructor)
	class StaticTexture
	{
	public:
		virtual ~StaticTexture() { FUN_141ba4af0(this); }

		void* FUN_141ce8cf0(unsigned int flags);
	};

	void* StaticTexture::FUN_141ce8cf0(unsigned int flags)
	{
		this->StaticTexture::~StaticTexture();
		if (flags & 1) {
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			FUN_141b0f2e0(&DAT_1438cc980, this, false);
		}
		return this;
	}
}
}   // namespace f4m_141ce8cf0

// @f4 0x141ce8d50
namespace f4m_141ce8d50 {
struct MemoryManager;
struct StaticTextureIndexed;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141ce6920(StaticTextureIndexed* texture);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t alignment);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

struct StaticTextureIndexed
{
    void* vtable;

    StaticTextureIndexed* FUN_141ce8d50(uint32_t flags);
};

// Scalar deleting destructor: tears the object down and frees its memory when bit 0 of flags is set.
StaticTextureIndexed* StaticTextureIndexed::FUN_141ce8d50(uint32_t flags)
{
    FUN_141ce6920(this);
    if (flags & 1)
    {
        FreeMemory(this);
    }
    return this;
}
}   // namespace f4m_141ce8d50

// @f4 0x141ce8db0
namespace f4m_141ce8db0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141ce5bd0(void*, int);

void* FUN_141ce8db0(void* apArg1, int apArg2)
{
    FUN_141ce5bd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141ce8db0

// @f4 0x141ce8e20
namespace f4m_141ce8e20 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_141ce8e20(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_141ce8e20

// @f4 0x141ce8e80
namespace f4m_141ce8e80 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_141ce8e80(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_141ce8e80(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_141ce8e80

// @f4 0x141ce8ee0
namespace f4m_141ce8ee0 {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned __int64 u10;
	unsigned int u18;
	unsigned int u1c;
};

struct Elem2_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned __int64 u10;
	unsigned int u18;
	unsigned int u1c;
};



unsigned int FUN_141ce8ee0(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x20);
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	unsigned int v2 = (unsigned int)r0;
	if (v1)
	{
	v1->u0 = apArg1->u0;
	v1->u4 = apArg1->u4;
	v1->u8 = apArg1->u8;
	v1->uc = apArg1->uc;
	v1->u10 = apArg1->u10;
	v1->u18 = apArg1->u18;
	v1->u1c = apArg1->u1c;
	}
	return v2;
}
}   // namespace f4m_141ce8ee0

// @f4 0x141ce8f70
namespace f4m_141ce8f70 {
// bstarray-template.h: BSTArray<T, Allocator>, the engine's dynamic array template, written over the shared base
// types of kit include/BSTArray.h (standards Q5: BSTArrayBase, BSTArrayHeapAllocator and BSTArrayAllocatorFunctor
// come from there and are never redefined here).
//
// Layout (PC_PDB_2019 class records: 24 bytes for the heap form, 32 for the scrap form, header bscore/bstarray.h):
//   class BSTArray<T, A> : public A, public BSTArrayBase    A at +0, BSTArrayBase (size) after it
//   BSTArrayHeapAllocator  { void* data; uint32_t capacity; }                     BSTArrayBase at +0x10
//   BSScrapArrayAllocator  { ScrapHeap* heap; void* data; uint32_t capacity; }    BSTArrayBase at +0x18
//
// Member and parameter names are the game's (PC_PDB_2019): Add(aValue) in a const& and an && form, AddUninitialized()
// and DestructItems(aiStartIndex, aiCount) (both private), Clear(abFreeMemory), the copy constructor (out of line).
// Every member is inline, so a function that uses them gets the code the game's compiler inlined. An out-of-line copy
// of a member is matched by explicit instantiation under its real name, e.g.
//   class bhkPhysicsSystem;
//   // src: PC_PDB_2019 0x141d93e40
//   template uint32_t BSTArray<bhkPhysicsSystem*, BSScrapArrayAllocator>::Add(bhkPhysicsSystem* const&);
// (forward declarations are enough for pointer elements), or by a FUN_ wrapper that calls the member.
//
// The base constructors and destructors are out of line in the game, but kit BSTArray.h does not declare them yet, so
// they are called by placeholder (as the kit header says). That is exact for functions WITHOUT an exception frame.
// Functions WITH a frame, and the append sites of rule R1450, need the kit change in the notes at the end.
//
// Needs, before this text: #include "f4_common.h", #include <new>, #include "BSTArray.h".

// ---------------------------------------------------------------------------------------------------------------
// Out-of-line base constructors and destructors (bound in the shared symbol map under their real names).
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator()
void FUN_141b11250(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator() (protected)
void FUN_141b10d00(BSTArrayBase* base);                 // BSTArrayBase::BSTArrayBase()
void FUN_141b10fc0(BSTArrayBase* base);                 // BSTArrayBase::~BSTArrayBase() (protected)

// ---------------------------------------------------------------------------------------------------------------
// The thread scrap-heap allocator. Its constructor is inline in the game (three zero stores); Deallocate is out of
// line (0x141b114b0, bound by name). No destructor runs for it.  src: RTTI (class key), PC_PDB_2019 (Deallocate)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// Allocator-specific halves of the BSTArray constructor and destructor (overloads, so no traits types are needed).
inline void BSTArrayConstructAllocator(BSTArrayHeapAllocator* allocator) { FUN_141b10fd0(allocator); }
inline void BSTArrayConstructAllocator(BSScrapArrayAllocator*) {}
inline void BSTArrayDestroyAllocator(BSTArrayHeapAllocator* allocator) { FUN_141b11250(allocator); }
inline void BSTArrayDestroyAllocator(BSScrapArrayAllocator*) {}

// ---------------------------------------------------------------------------------------------------------------
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // In a constructor body the compiler null-tests `this` before converting it to a base pointer (measured: 53 bytes
    // instead of 32). The base subobject starts at its only member, so its address is taken there instead. This goes
    // away with the kit change (base constructors declared): then the body is empty.
    BSTArray()
    {
        BSTArrayConstructAllocator(this);
        FUN_141b10d00(reinterpret_cast<BSTArrayBase*>(&size));
    }

    ~BSTArray()
    {
        Clear(true);
        FUN_141b10fc0(this);
        BSTArrayDestroyAllocator(this);
    }

    // Out of line in the game (one per element type, bound by its real name where the symbol map has it, e.g.
    // BSTArray<NVFlex::DebrisTemplate*>::BSTArray(const BSTArray&) at 0x140260820).
    BSTArray(const BSTArray& aRhs);

    T& operator[](uint32_t aIndex) const { return static_cast<T*>(this->data)[aIndex]; }

    // push_back: grow by one through the allocator's functor, then copy-construct in place unless the grow failed.
    uint32_t Add(const T& aValue)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xFFFFFFFF) {
            new (&static_cast<T*>(this->data)[index]) T(aValue);
        }
        return index;
    }

    // The rvalue overload. It has no -1 test in the game (0x141ce8f70, 0x1402617d0, 0x141d7a2e0); with no move
    // constructor in T it copy-constructs.
    uint32_t Add(T&& aValue)
    {
        uint32_t index = AddUninitialized();
        new (&static_cast<T*>(this->data)[index]) T(aValue);
        return index;
    }

    // Destroys the items, frees the block only when asked; the size drops to 0 either way (if there is a block).
    void Clear(bool abFreeMemory)
    {
        if (this->data) {
            DestructItems(0, size);
            if (abFreeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    // BSTArrayBase::MoveItems over this array's block and element size.
    void MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
    {
        BSTArrayBase::MoveItems(this->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }

private:
    // The capacity is read before the functor is built: the other order moves `this` to rax (measured, 0x14005f340).
    // (The EH-framed copies, e.g. 0x141d2f7c0, have the other order; they need the kit change anyway.)
    uint32_t AddUninitialized()
    {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }

    // Exactly this loop: a count-down, an end pointer or a do/while each give a different size (measured, 0x14005f400).
    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            item[i].~T();
        }
    }
};

// ---------------------------------------------------------------------------------------------------------------
// Notes
// - Kit change that unlocks the rest (measured with a local copy of the kit header carrying it): declare in
//   kit BSTArray.h
//     BSTArrayHeapAllocator();            protected: ~BSTArrayHeapAllocator();     (0x141b10fd0, 0x141b11250)
//     BSTArrayBase();                     protected: ~BSTArrayBase();              (0x141b10d00, 0x141b10fc0)
//     IAllocatorFunctor: virtual ~IAllocatorFunctor() {}    (the vtables' fourth entry, the scalar deleting dtor)
//   and drop the placeholders here (empty constructor body, destructor body Clear(true) only). Measured: the EH-framed
//   constructor 0x141d23650, destructor 0x141d236d0, scrap destructor 0x142935d80 and Add 0x141d344e0 match; the
//   R1450 append site 0x1402617d0 matches (the functor's base destructor gives the IAllocatorFunctor vtable store);
//   and the non-EH copies 0x140e0d490, 0x141722190, 0x141d93e40, 0x140010660, 0x1406fd5f0 still match (checked
//   without /EHsc, as the verifier does). That covers rule R1450 (1,074 open functions) and the EH-framed users (112).
// - NiPointer<T> elements: the copy constructor that matches the game stores the pointer, re-reads the source,
//   counts, and stores again (0x141da2df0).
// - Near miss: Clear of NiPointer elements (0x14005f380, 0x141da3020): only the register-save slots differ (the game
//   leaves `this`'s home slot unused); not solved by six spellings of Clear and four of DestructItems.


// Gamebryo's intrusive count (+8) and its smart pointer; DeleteThis is virtual slot 1.  src: modding community
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}
    // Copy, then re-read the source (it may alias), count, and store again: the game's code (0x141da2df0).
    NiPointer(const NiPointer& aRhs) : object(aRhs.object)
    {
        T* p = aRhs.object;
        if (p) {
            p->IncRefCount();
        }
        object = p;
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

class BSTextureArray {
public:
    class MasterTexture;
};
class BSTextureArray::MasterTexture : public NiRefObject {
};

// src: PC_PDB_2019 0x141ce8f70
template uint32_t BSTArray<NiPointer<BSTextureArray::MasterTexture>, BSTArrayHeapAllocator>::Add(NiPointer<BSTextureArray::MasterTexture>&&);
}   // namespace f4m_141ce8f70
