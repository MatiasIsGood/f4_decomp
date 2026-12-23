// src/f4staging/f4blk_140650000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <string.h>

// @f4 0x140657030
namespace f4m_140657030 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_140657030(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140657030

// @f4 0x140657070
namespace f4m_140657070 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140657070(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140657070

// @f4 0x140657200
namespace f4m_140657200 {
uint32_t FUN_140657200(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x14);
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
        if (!(value3 != value2)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x10) = 1;
            return 0;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_140657200

// @f4 0x140657220
namespace f4m_140657220 {
struct Vector3 { float x,y,z; Vector3& FUN_140657220(const Vector3& other); };
Vector3& Vector3::FUN_140657220(const Vector3& other) { x += other.x; y += other.y; z += other.z; return *this; }
}   // namespace f4m_140657220

// @f4 0x140657250
namespace f4m_140657250 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_140658790(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140657250 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls140657250* FUN_140657250(int flags);
};

Cls140657250* Cls140657250::FUN_140657250(int flags)
{
    FUN_140658790(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140657250

// @f4 0x1406572b0
namespace f4m_1406572b0 {
struct Entry;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140656e00(Entry* entry);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

Entry* FUN_1406572b0(Entry* entry, uint32_t flags)
{
    FUN_140656e00(entry);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, entry, false);
    }
    return entry;
}
}   // namespace f4m_1406572b0

// @f4 0x140657310
namespace f4m_140657310 {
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

void* FUN_140657310(void** self, uint32_t flags) {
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
}   // namespace f4m_140657310

// @f4 0x140657380
namespace f4m_140657380 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14064c710(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140657380(void* object, uint32_t flags)
{
    FUN_14064c710(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140657380

// @f4 0x1406573e0
namespace f4m_1406573e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140c7e220(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1406573e0(void* object, uint32_t flags)
{
    FUN_140c7e220(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406573e0

// @f4 0x140657440
namespace f4m_140657440 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140d069d0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140657440(void* object, uint32_t flags)
{
    FUN_140d069d0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140657440

// @f4 0x1406574b0
namespace f4m_1406574b0 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_1406574b0(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_1406574b0

// @f4 0x140657550
namespace f4m_140657550 {
struct NiPointerNiTexture;  // NiPointer<NiTexture>

// BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>
struct NiPointerNiTextureArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiTextureArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiTexture>) */);
}
}   // namespace f4m_140657550

// @f4 0x140657590
namespace f4m_140657590 {
struct Sky_SkyStaticRefData;  // Sky::SkyStaticRefData

// BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>
struct Sky_SkyStaticRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Sky_SkyStaticRefDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(Sky::SkyStaticRefData) */);
}
}   // namespace f4m_140657590

// @f4 0x1406575d0
namespace f4m_1406575d0 {
// Per-thread memory context id.
extern __declspec(thread) int DAT_146a8c9c0;

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state) throw();
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned) throw();

// Sets the thread's memory context for the lifetime of the scope.
struct MemoryContextScope1406575d0 {
    explicit MemoryContextScope1406575d0(int context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope1406575d0() { DAT_146a8c9c0 = saved; }
    int saved;
};

// Allocate `size` bytes from the global heap under memory context 0x58, into `*block`.
void FUN_1406575d0(void** block, uint32_t size)
{
    MemoryContextScope1406575d0 context(0x58);
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    *block = FUN_141b0efd0(DAT_1438cc980, size, 0, false);
}
}   // namespace f4m_1406575d0

// @f4 0x140657660
namespace f4m_140657660 {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

// The container being allocated.
struct Self
{
    void* data;               // 0x00
    ScrapHeap* heap;          // 0x08
    uint32_t size;            // 0x10
};

extern "C" void* DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" __declspec(thread) int32_t DAT_146a8c9c0;

extern "C" void FUN_141b0f450(void* manager, uint32_t* state);
extern "C" void* FUN_141b13f70(ScrapHeap* heap, size_t size, size_t align);

// Allocates the container's storage from the thread scrap heap.
struct ScrapGuard
{
    int32_t old;
    void Begin() { old = DAT_146a8c9c0; DAT_146a8c9c0 = 0x58; }
    void End() { DAT_146a8c9c0 = old; }
};

extern "C" void FUN_140657660(Self* self, uint32_t size)
{
    self->size = size;
    ScrapGuard guard;
    guard.Begin();
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ScrapHeap* heap = ((MemoryManager*)&DAT_1438cc980)->GetThreadScrapHeap();
    self->heap = heap;
    self->data = FUN_141b13f70(heap, size, 8);
    guard.End();
}
}   // namespace f4m_140657660

// @f4 0x140657700
namespace f4m_140657700 {
struct TESRegion;  // TESRegion

// BSTArray<TESRegion*, BSTArrayHeapAllocator>
struct TESRegionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESRegionPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140657700

// @f4 0x140657730
namespace f4m_140657730 {
struct RefBase_140657730 {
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

struct Elem8_140657730 {
    RefBase_140657730* obj;
};
struct Elem16_140657730 {
    RefBase_140657730* obj;
    uint64_t unk08;
};

struct ScrapArr_140657730 {
    Elem8_140657730* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_140657730(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_140657730::FUN_140657730(bool freeMem) {
    Elem8_140657730* p = data;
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
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_140657730

// @f4 0x1406577b0
namespace f4m_1406577b0 {
struct Sky_SkyStaticRefData;  // Sky::SkyStaticRefData

// BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>
struct Sky_SkyStaticRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Sky_SkyStaticRefDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1406577b0

// @f4 0x140657800
namespace f4m_140657800 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern uint64_t DAT_1459dba20;
extern uint32_t DAT_1459dba28;
extern uint32_t DAT_1459dba2c;
extern void FUN_140655860(uint64_t);
extern void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
extern void FUN_141b0f450(uint64_t, uint64_t);

void FUN_140657800(uint64_t argument1)
{
  uint64_t value1;

  if ((DAT_1459dba28 & 1) == 0) {
    DAT_1459dba28 = DAT_1459dba28 | 1;
    DAT_1459dba20 = 0;
  }
  value1 = DAT_1459dba20;
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
  }
  FUN_141b0f2e0((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
  DAT_1459dba20 = 0;
  DAT_1459dba2c = 0;
  FUN_140655860((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140657800

// @f4 0x140657d60
namespace f4m_140657d60 {
struct Heap_140657d60;

void FUN_141b14580(Heap_140657d60* heap, void* block);

struct Block_140657d60
{
    void FUN_140657660(uint32_t size); // allocates
    void Free()
    {
        if (data)
        {
            FUN_141b14580(heap, data);
            data = NULL;
            heap = NULL;
            capacity = 0;
        }
    }
    void Reserve(uint32_t size)
    {
        if (capacity < size)
        {
            Free();
            FUN_140657660(size);
        }
    }

    void*           data;     // 0x00
    Heap_140657d60* heap;     // 0x08
    uint32_t        capacity; // 0x10
};

struct Buffer_140657d60
{
    void FUN_140657d60(const void* source, uint32_t size);

    uint64_t        unk00;
    Block_140657d60 block;    // 0x08
    uint32_t        size;     // 0x20
    uint32_t        position; // 0x24
};

// Replaces the contents with a copy of the source bytes, reallocating when they do not fit, and rewinds.
void Buffer_140657d60::FUN_140657d60(const void* source, uint32_t size)
{
    block.Reserve(size);
    memcpy_s(block.data, size, source, size);
    this->size = size;
    position = 0;
}
}   // namespace f4m_140657d60

// @f4 0x140657df0
namespace f4m_140657df0 {
struct BGSSaveLoadBuffer // src: PDB 1.10.155
{
    char *pBuffer;
};

void __fastcall FUN_1406575d0(BGSSaveLoadBuffer *buf, unsigned int size); // src: PDB 1.10.155 AllocateBuffer

void __fastcall FUN_140657df0(BGSSaveLoadBuffer *buf, const char *apBuffer, unsigned int auiSize) // src: PDB 1.10.155 CopyBuffer
{
    FUN_1406575d0(buf, auiSize);
    memcpy_s(buf->pBuffer, auiSize, apBuffer, auiSize);
}
}   // namespace f4m_140657df0

// @f4 0x140657e40
namespace f4m_140657e40 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, size_t destinationSize, const void* source, size_t count);

// A heap-backed byte buffer: data, owning heap, capacity.
struct Buffer140657e40 {
    void* data;         // 00
    void* heap;         // 08
    uint32_t capacity;  // 10

    void FUN_140657e40(const void* source, uint32_t size);
};
// Free a block from a heap.
void FUN_141b14580(void* heap, void* block);
// Allocate a block of at least `size` bytes.
void FUN_140657660(Buffer140657e40* buffer, uint32_t size);

// Copy `size` bytes from `source` into the buffer, reallocating when it is too small.
void Buffer140657e40::FUN_140657e40(const void* source, uint32_t size)
{
    if (capacity < size)
    {
        if (data != NULL)
        {
            FUN_141b14580(heap, data);
            data = NULL;
            heap = NULL;
            capacity = 0;
        }
        FUN_140657660(this, size);
    }
    memcpy_s(data, size, source, size);
}
}   // namespace f4m_140657e40

// @f4 0x140657ec0
namespace f4m_140657ec0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_140657ec0(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_140657ec0

// @f4 0x140657f90
namespace f4m_140657f90 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* FUN_140657f90(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140657f90

// @f4 0x140657ff0
namespace f4m_140657ff0 {
extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool FUN_140657ff0(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_140657ff0
