// src/f4staging/f4blk_1403d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1403d8010
namespace f4m_1403d8010 {
struct Actor;  // Actor
class ScrapHeap;

// BSTArray<Actor*, BSScrapArrayAllocator>
struct ActorPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ActorPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Actor*));
}
}   // namespace f4m_1403d8010

// @f4 0x1403d8050
namespace f4m_1403d8050 {
struct CELLJobs_AnimatedRefJobData;  // CELLJobs::AnimatedRefJobData

// BSTArray<CELLJobs::AnimatedRefJobData, BSTArrayHeapAllocator>
struct CELLJobs_AnimatedRefJobDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CELLJobs_AnimatedRefJobDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(CELLJobs::AnimatedRefJobData) */);
}
}   // namespace f4m_1403d8050

// @f4 0x1403d8090
namespace f4m_1403d8090 {
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData;  // `TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData
class ScrapHeap;

// BSTArray<`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData, BSScrapArrayAllocator>
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData) */);
}
}   // namespace f4m_1403d8090

// @f4 0x1403d80d0
namespace f4m_1403d80d0 {
struct NiPointerNiNode;  // NiPointer<NiNode>

// BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>
struct NiPointerNiNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiNode>) */);
}
}   // namespace f4m_1403d80d0

// @f4 0x1403d8110
namespace f4m_1403d8110 {
struct NiPointerTESObjectREFR;  // NiPointer<TESObjectREFR>

// BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>
struct NiPointerTESObjectREFRArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerTESObjectREFRArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<TESObjectREFR>) */);
}
}   // namespace f4m_1403d8110

// @f4 0x1403d8150
namespace f4m_1403d8150 {
struct NiPoint3;  // NiPoint3
class ScrapHeap;

// BSTArray<NiPoint3, BSScrapArrayAllocator>
struct NiPoint3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPoint3ArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(NiPoint3) */);
}
}   // namespace f4m_1403d8150

// @f4 0x1403d8190
namespace f4m_1403d8190 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct FUN_1403d8190_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1403d8190(FUN_1403d8190_Struct* self, uint8_t* src, uint32_t index)
{
    memcpy_s(self, 0x10, src + (static_cast<uint64_t>(index) << 4), 0x10);
    uint32_t i = index + 1;
    self->unk10 = *reinterpret_cast<uint64_t*>(src + static_cast<uint64_t>(i) * 8 + 0xa0);
}
}   // namespace f4m_1403d8190

// @f4 0x1403d81e0
namespace f4m_1403d81e0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* initializationState);
class ScrapHeap;
ScrapHeap* FUN_141b0e470(MemoryManager* manager);
void* FUN_141b13f70(ScrapHeap* heap, size_t size, size_t alignment);

// src: thread scrap heap allocation with a fixed size and alignment.
void* Allocate24ByteScrapBlock()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, 24, 8);
}
}   // namespace f4m_1403d81e0

// @f4 0x1403d8230
namespace f4m_1403d8230 {
void* FUN_1403dd400(void);
void FUN_1403d3970(void*);

void FUN_1403d8230(void)
{
    void* result = FUN_1403dd400();
    if (result != 0)
    {
        FUN_1403d3970(result);
    }
}
}   // namespace f4m_1403d8230

// @f4 0x1403d8250
namespace f4m_1403d8250 {
void* FUN_1403dd490(void);
void FUN_1414db1e0(void*);

void FUN_1403d8250(void)
{
    void* result = FUN_1403dd490();
    if (result != 0)
    {
        FUN_1414db1e0(result);
    }
}
}   // namespace f4m_1403d8250

// @f4 0x1403d8270
namespace f4m_1403d8270 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_1403d8270(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_1403d8270

// @f4 0x1403d8300
namespace f4m_1403d8300 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1403d8300()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_1403d8300

// @f4 0x1403d8410
namespace f4m_1403d8410 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair FUN_1403d8410();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::FUN_1403d8410() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_1403d8410

// @f4 0x1403d8480
namespace f4m_1403d8480 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundaryC00_1403d8480(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0xc00) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0xc00);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_1403d8480

// @f4 0x1403d84f0
namespace f4m_1403d84f0 {
struct StreamChunk
{
    uint8_t payload[512];
    uint8_t* nextPayload;
};

struct StreamIterator
{
    uint8_t* position;
    StreamChunk* chunk;

    StreamIterator(uint8_t* position, StreamChunk* chunk) : position(position), chunk(chunk) {}
    StreamIterator(const StreamIterator& other) : position(other.position), chunk(other.chunk) {}
};

struct ChunkStream
{
    size_t length;
    StreamChunk* firstChunk;
    StreamChunk* lastChunk;
    StreamChunk* writeChunk;
    size_t capacity;
    uint8_t* readPosition;
    uint8_t* writePosition;

    StreamIterator FUN_1403d84f0() const;
};

inline uint8_t* NextReadablePosition(uint8_t* position, StreamChunk* chunk)
{
    if (chunk && position >= chunk->payload + sizeof(chunk->payload))
    {
        uint8_t* next = chunk->nextPayload;
        if (next)
            position = next;
    }
    return position;
}

StreamIterator ChunkStream::FUN_1403d84f0() const
{
    uint8_t* end = writePosition;
    uint8_t* position = readPosition;
    return end == position
        ? StreamIterator(NextReadablePosition(position, writeChunk), 0)
        : StreamIterator(firstChunk ? end : 0, firstChunk);
}
}   // namespace f4m_1403d84f0

// @f4 0x1403d8560
namespace f4m_1403d8560 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_1403d8560(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1403d8560

// @f4 0x1403d85d0
namespace f4m_1403d85d0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_1403d85d0(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1403d85d0

// @f4 0x1403d8640
namespace f4m_1403d8640 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_1403d8640(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1403d8640

// @f4 0x1403d86b0
namespace f4m_1403d86b0 {
struct QueueRecord
{
    void* payload;
};

struct QueuePage
{
    QueueRecord records[32];
    QueuePage* next;
};

struct QueueIterator
{
    QueueRecord* record;
    QueuePage* page;

    QueueIterator(QueueRecord* position, QueuePage* owner)
        : record(owner ? position : 0), page(owner) {}

    explicit QueueIterator(QueueRecord* finish) : record(finish), page(0) {}
};

struct PagedQueue
{
    QueuePage** appendLink;
    QueuePage* firstPage;
    QueuePage* freePages;
    QueuePage* lastPage;
    QueuePage* recycledPages;
    QueueRecord* writeCursor;
    QueueRecord* readCursor;

    QueueRecord* EndPosition(QueueRecord* finish) const
    {
        if (lastPage && finish >= lastPage->records + 32 && lastPage->next)
        {
            finish = lastPage->next->records;
        }
        return finish;
    }

    QueueIterator FUN_1403d86b0() const;
};

QueueIterator PagedQueue::FUN_1403d86b0() const
{
    QueueRecord* position = readCursor;
    QueueRecord* finish = writeCursor;
    const QueueIterator& iterator = position == finish
        ? QueueIterator(EndPosition(finish))
        : QueueIterator(position, firstPage);
    return iterator;
}
}   // namespace f4m_1403d86b0

// @f4 0x1403d8720
namespace f4m_1403d8720 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair FUN_1403d8720();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::FUN_1403d8720() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_1403d8720

// @f4 0x1403d8970
namespace f4m_1403d8970 {
struct PhysicsObject;

struct Point3
{
    float x;
    float y;
    float z;
};

struct PhysicsVector
{
    float x;
    float y;
    float z;
    float w;
};

extern float DAT_1459d6c00;
void FUN_141db5110(PhysicsObject* object, const PhysicsVector& value);

void FUN_1403d8970(PhysicsObject* object, const Point3& position)
{
    const float scale = DAT_1459d6c00;
    const PhysicsVector value = { scale * position.x, scale * position.y, scale * position.z, 0.0f };
    FUN_141db5110(object, value);
}
}   // namespace f4m_1403d8970

// @f4 0x1403d89c0
namespace f4m_1403d89c0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1403d89c0(bool enable);
};

void NiCamera::FUN_1403d89c0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1403d89c0

// @f4 0x1403d89f0
namespace f4m_1403d89f0 {
// Reference-counted collision object: vtable at offset 0, intrusive count at offset 8 // src: PDB 1.10.155
struct bhkNPCollisionObjectBase
{
    virtual void FirstVirtual() {}
    virtual void ReleaseRef() {}
    long uiRefCount;
};

// NiPointer<bhkNPCollisionObjectBase> is a raw pointer // src: PDB 1.10.155
// BSTuple<NiPointer<bhkNPCollisionObjectBase>,unsigned int> is 16 bytes
struct BSTTuple_NiPointer_bhkNPCollisionObjectBase_uint
{
    bhkNPCollisionObjectBase* pPtr;
    unsigned int value;
};

// BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>,unsigned int>,BSScrapArrayAllocator> // src: PDB 1.10.155
struct BSTArray_Tuple
{
    void* allocator;
    BSTTuple_NiPointer_bhkNPCollisionObjectBase_uint* pBuffer;
    unsigned __int64 reserved;
    unsigned int iSize;
};

// BSScrapArrayAllocator::Deallocate // src: PDB 1.10.155
void FUN_141b114b0(BSTArray_Tuple* apArray);

// BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>,unsigned int>,BSScrapArrayAllocator>::Clear // src: PDB 1.10.155
void FUN_1403d89f0(BSTArray_Tuple* this_, bool abFreeMemory)
{
    BSTTuple_NiPointer_bhkNPCollisionObjectBase_uint* pBuffer = this_->pBuffer;
    if (pBuffer != nullptr)
    {
        if (this_->iSize != 0)
        {
            unsigned __int64 i = this_->iSize;
            do
            {
                bhkNPCollisionObjectBase* pObject = pBuffer->pPtr;
                if (pObject != nullptr)
                {
                    long oldCount = _InterlockedDecrement(&pObject->uiRefCount);
                    if (oldCount == 0)
                        pObject->ReleaseRef();
                }
                ++pBuffer;
            } while (--i != 0);
        }
        if (abFreeMemory)
            FUN_141b114b0(this_);
        this_->iSize = 0;
    }
}
}   // namespace f4m_1403d89f0

// @f4 0x1403d8a70
namespace f4m_1403d8a70 {
struct RefBase_1403d8a70 {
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

struct Elem24_1403d8a70 {
    RefBase_1403d8a70* obj;
    uint64_t unk08;
    uint64_t unk10;
};

struct ScrapArr_1403d8a70 {
    Elem24_1403d8a70* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_1403d8a70(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1403d8a70::FUN_1403d8a70(bool freeMem) {
    Elem24_1403d8a70* p = data;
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
}   // namespace f4m_1403d8a70

// @f4 0x1403d8af0
namespace f4m_1403d8af0 {
struct LOADED_CELL_DATA_AnimatedRefObject;  // LOADED_CELL_DATA::AnimatedRefObject

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void LOADED_CELL_DATA_AnimatedRefObjectArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1403d8af0

// @f4 0x1403d8b20
namespace f4m_1403d8b20 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1403d8b20(bool enable);
};

void NiCamera::FUN_1403d8b20(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1403d8b20

// @f4 0x1403d8b50
namespace f4m_1403d8b50 {
struct RefBase_1403d8b50 {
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

struct Elem8_1403d8b50 {
    RefBase_1403d8b50* obj;
};
struct Elem16_1403d8b50 {
    RefBase_1403d8b50* obj;
    uint64_t unk08;
};

struct ScrapArr_1403d8b50 {
    Elem8_1403d8b50* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_1403d8b50(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1403d8b50::FUN_1403d8b50(bool freeMem) {
    Elem8_1403d8b50* p = data;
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
}   // namespace f4m_1403d8b50

// @f4 0x1403d8bd0
namespace f4m_1403d8bd0 {
// A handle-counted object: the low ten bits of the count at +8 are the references.
struct HandleRefObject
{
	virtual ~HandleRefObject();
	virtual void DeleteThis();

	volatile long refCount;

	void DecRef()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
			DeleteThis();
	}
};

// The object the array points at; its handle-counted base sits at +0x20.
struct FormBase
{
	virtual ~FormBase();

	void* unk08;
	void* unk10;
	void* unk18;
};

struct Reference : FormBase, HandleRefObject
{
};

// A counted pointer to a reference.
struct ReferencePtr
{
	~ReferencePtr()
	{
		if (object)
			object->DecRef();
	}

	Reference* object;
};

// An array of counted pointers (the allocator's block at +0, the count at +0x10).
struct ReferencePtrArray_1403d8bd0
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	void FUN_1403d8bd0(bool a_freeMemory);
};

// Drops every element and empties the array; frees the block too when asked.
void ReferencePtrArray_1403d8bd0::FUN_1403d8bd0(bool a_freeMemory)
{
	ReferencePtr* items = static_cast<ReferencePtr*>(allocator.data);
	if (items)
	{
		uint32_t count = base.size;
		for (uint32_t i = 0; i < count; ++i)
			items[i].~ReferencePtr();
		if (a_freeMemory)
			allocator.Deallocate();
		base.size = 0;
	}
}
}   // namespace f4m_1403d8bd0

// @f4 0x1403d8c60
namespace f4m_1403d8c60 {
extern "C" void FUN_141b138c0(void* arena, void* page);

// BSTObjectArena<T>::Clear  // src: modding community
class BSTObjectArena {
public:
    struct Elem {
        uint8_t data[8];
    };

    struct Page {
        Elem items[64];
        Page* next;
    };

    void* vftable;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Elem* cur;
    Elem* end;
    uint32_t count;

    void FUN_1403d8c60(bool freePages);
};

void BSTObjectArena::FUN_1403d8c60(bool freePages) {
    while (count != 0) {
        ++end;
        Page* h = head;
        if (end >= h->items + 64) {
            Page* nextPage = h->next;
            if (h == tail) {
                cur = nullptr;
                end = nullptr;
                tailNext = &head;
                tail = nullptr;
            } else {
                end = nextPage->items;
            }
            if (freePages) {
                FUN_141b138c0(this, h);
            } else {
                h->next = freeList;
                freeList = head;
            }
            head = nextPage;
        }
        --count;
    }

    while (head != nullptr) {
        Page* nextPage = head->next;
        if (head == tail) {
            cur = nullptr;
            end = nullptr;
            tailNext = &head;
            tail = nullptr;
        } else {
            end = nextPage->items;
        }
        if (freePages) {
            FUN_141b138c0(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nextPage;
    }

    tail = nullptr;
    cur = nullptr;
    end = nullptr;
    tailNext = &head;

    if (freePages) {
        while (freeList != nullptr) {
            Page* nextFree = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = nextFree;
        }
    }
}
}   // namespace f4m_1403d8c60

// @f4 0x1403d8f20
namespace f4m_1403d8f20 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: PC_PDB_2019 0x141b14580
    void Deallocate(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: PC_PDB_2019 (class name)
template <uint32_t ALIGN>
struct BSTObjectArenaScrapAlignAlloc {
    void Deallocate(void* block) { heap->Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A Havok body's construction info (0x60 bytes, read from the page size).  src: PC_PDB_2019 (class name); layout src: reasoned
struct hknpBodyCinfo {
    uint8_t bytes[0x60];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    // BSTObjectArena::ClearFront  // src: PC_PDB_2019 0x1403d9870
    void ClearFront(bool freePage);
    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x1403d8f20
template <>
void BSTObjectArena<hknpBodyCinfo, BSTObjectArenaScrapAlignAlloc<16>, 32>::Clear(bool freePages)
{
    while (size) {
        ClearFront(freePages);
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace f4m_1403d8f20
