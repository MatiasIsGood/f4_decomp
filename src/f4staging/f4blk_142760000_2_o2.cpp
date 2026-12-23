// src/f4staging/f4blk_142760000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x142762060
namespace f4m_142762060 {
struct BSTEventSinkBSScript_StatsEvent;  // BSTEventSink<BSScript::StatsEvent>

// BSTArray<BSTEventSink<BSScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSScript_StatsEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSScript_StatsEvent*));
}
}   // namespace f4m_142762060

// @f4 0x1427620a0
namespace f4m_1427620a0 {
struct BSScript_Internal_CodeTasklet;  // BSScript::Internal::CodeTasklet
class ScrapHeap;

// BSTArray<BSScript::Internal::CodeTasklet*, BSScrapArrayAllocator>
struct BSScript_Internal_CodeTaskletPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_Internal_CodeTaskletPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScript_Internal_CodeTasklet*));
}
}   // namespace f4m_1427620a0

// @f4 0x1427620e0
namespace f4m_1427620e0 {
struct BSScript_Internal_CodeTasklet;  // BSScript::Internal::CodeTasklet

// BSTArray<BSScript::Internal::CodeTasklet*, BSTArrayHeapAllocator>
struct BSScript_Internal_CodeTaskletPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_Internal_CodeTaskletPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScript_Internal_CodeTasklet*));
}
}   // namespace f4m_1427620e0

// @f4 0x142762120
namespace f4m_142762120 {
struct BSScript_Internal_FunctionMessage;  // BSScript::Internal::FunctionMessage

// BSTArray<BSScript::Internal::FunctionMessage, BSTArrayHeapAllocator>
struct BSScript_Internal_FunctionMessageArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_Internal_FunctionMessageArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSScript::Internal::FunctionMessage) */);
}
}   // namespace f4m_142762120

// @f4 0x142762160
namespace f4m_142762160 {
struct BSScript_Internal_VirtualMachine_QueuedUnbindRefs;  // BSScript::Internal::VirtualMachine::QueuedUnbindRefs

// BSTArray<BSScript::Internal::VirtualMachine::QueuedUnbindRefs, BSTArrayHeapAllocator>
struct BSScript_Internal_VirtualMachine_QueuedUnbindRefsArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_Internal_VirtualMachine_QueuedUnbindRefsArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSScript::Internal::VirtualMachine::QueuedUnbindRefs) */);
}
}   // namespace f4m_142762160

// @f4 0x1427621a0
namespace f4m_1427621a0 {
struct BSScript_Internal_SuspendedStack;  // BSScript::Internal::SuspendedStack
class ScrapHeap;

// BSTArray<BSScript::Internal::SuspendedStack, BSScrapArrayAllocator>
struct BSScript_Internal_SuspendedStackArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_Internal_SuspendedStackArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSScript::Internal::SuspendedStack) */);
}
}   // namespace f4m_1427621a0

// @f4 0x1427621e0
namespace f4m_1427621e0 {
struct BSScript_Internal_SuspendedStack;  // BSScript::Internal::SuspendedStack

// BSTArray<BSScript::Internal::SuspendedStack, BSTArrayHeapAllocator>
struct BSScript_Internal_SuspendedStackArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_Internal_SuspendedStackArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSScript::Internal::SuspendedStack) */);
}
}   // namespace f4m_1427621e0

// @f4 0x142762220
namespace f4m_142762220 {
struct BSTSmartPointerBSScript_ArrayBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::Array,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSScript::Array,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSScript_ArrayBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSScript_ArrayBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSScript::Array,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_142762220

// @f4 0x142762260
namespace f4m_142762260 {
struct BSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_142762260

// @f4 0x1427622a0
namespace f4m_1427622a0 {
struct BSTSmartPointerBSScript_Internal_Anonymous_namespace_ScriptNodeBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::Internal::`anonymous_namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSScript::Internal::`anonymous_namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSScript_Internal_Anonymous_namespace_ScriptNodeBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSScript_Internal_Anonymous_namespace_ScriptNodeBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSScript::Internal::`anonymous_namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1427622a0

// @f4 0x1427622e0
namespace f4m_1427622e0 {
struct BSTSmartPointerBSScript_StructBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSScript_StructBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSScript_StructBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1427622e0

// @f4 0x142762320
namespace f4m_142762320 {
struct Std_unique_ptrBSScript_Internal_VirtualMachine_PendingLatentReturn;  // std::unique_ptr<BSScript::Internal::VirtualMachine::PendingLatentReturn>

// BSTArray<std::unique_ptr<BSScript::Internal::VirtualMachine::PendingLatentReturn>, BSTArrayHeapAllocator>
struct Std_unique_ptrBSScript_Internal_VirtualMachine_PendingLatentReturnArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Std_unique_ptrBSScript_Internal_VirtualMachine_PendingLatentReturnArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(std::unique_ptr<BSScript::Internal::VirtualMachine::PendingLatentReturn>) */);
}
}   // namespace f4m_142762320

// @f4 0x142762360
namespace f4m_142762360 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

struct Block;
int32_t FUN_1426ed210(Block* block);
void FUN_1426ebfa0(Block* block);

struct Slot {
    Block* block;
    void* next;
};

void FUN_142762360(Slot* self, void** table, uint32_t index)
{
    Block* block = self->block;
    if (block) {
        if (FUN_1426ed210(block) == 0) {
            FUN_1426ebfa0(block);
            HeapFree(block);
        }
    }
    memcpy_s(self, sizeof(void*), &table[index], sizeof(void*));
    void** second = table + 6;
    self->next = second[index + 1];
}
}   // namespace f4m_142762360

// @f4 0x142762410
namespace f4m_142762410 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_142762410(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_142762410

// @f4 0x142762460
namespace f4m_142762460 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_142762460(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_142762460

// @f4 0x1427624b0
namespace f4m_1427624b0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1427624b0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1427624b0

// @f4 0x142762500
namespace f4m_142762500 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_142762500(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 32;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_142762500

// @f4 0x142762550
namespace f4m_142762550 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_142762550(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 32;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_142762550

// @f4 0x1427625a0
namespace f4m_1427625a0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1427625a0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1427625a0

// @f4 0x1427625f0
namespace f4m_1427625f0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1427625f0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1427625f0

// @f4 0x142762640
namespace f4m_142762640 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_142762640(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_142762640

// @f4 0x142762690
namespace f4m_142762690 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_142762690(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_142762690

// @f4 0x1427627c0
namespace f4m_1427627c0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary300_1427627c0(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x300) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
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
}   // namespace f4m_1427627c0

// @f4 0x142762ba0
namespace f4m_142762ba0 {
struct BSTEventSinkBSScript_StatsEvent;  // BSTEventSink<BSScript::StatsEvent>

// BSTArray<BSTEventSink<BSScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSScript_StatsEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142762ba0

// @f4 0x142762bd0
namespace f4m_142762bd0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_142762bd0(bool enable);
};

void NiCamera::FUN_142762bd0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142762bd0

// @f4 0x142762c00
namespace f4m_142762c00 {
struct BSScript_Internal_CodeTasklet;  // BSScript::Internal::CodeTasklet

// BSTArray<BSScript::Internal::CodeTasklet*, BSTArrayHeapAllocator>
struct BSScript_Internal_CodeTaskletPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSScript_Internal_CodeTaskletPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142762c00

// @f4 0x142762c30
namespace f4m_142762c30 {
struct ArrayEntry;

struct ArrayStorage {
    ArrayEntry* entries;
    uint32_t capacity;
};

struct EntryArray {
    ArrayStorage storage;
    uint32_t count;
};

void FUN_142763ea0(EntryArray*, uint32_t first, uint32_t count);
void FUN_141b111f0(ArrayStorage*);

void FUN_142762c30(EntryArray* array, bool releaseStorage)
{
    if (array->storage.entries) {
        FUN_142763ea0(array, 0, array->count);
        if (releaseStorage)
            FUN_141b111f0(&array->storage);
        array->count = 0;
    }
}
}   // namespace f4m_142762c30

// @f4 0x142762c70
namespace f4m_142762c70 {
struct Object_142762c70;
uint32_t FUN_1426ed210(Object_142762c70*) throw();
void FUN_1426ebfa0(Object_142762c70*) throw();

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

struct Entry_142762c70
{
    Object_142762c70* object;
    void* extra;
};

struct ObjectArray_142762c70
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void FUN_142762c70(uint8_t freeBlock);
};

void ObjectArray_142762c70::FUN_142762c70(uint8_t freeBlock)
{
    Entry_142762c70* data = (Entry_142762c70*)allocator.data;
    if (data)
    {
        uint32_t count = entries.size;
        if (count)
        {
            Entry_142762c70* e = data;
            uint64_t i = count;
            do
            {
                Object_142762c70* o = e->object;
                if (o && FUN_1426ed210(o) == 0)
                {
                    FUN_1426ebfa0(o);
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    DAT_1438cc980.Deallocate(o, false);
                }
                ++e;
                --i;
            } while (i != 0);
        }
        if (freeBlock)
            allocator.Deallocate();
        entries.size = 0;
    }
}
}   // namespace f4m_142762c70

// @f4 0x142762d30
namespace f4m_142762d30 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state) throw();

// Reference-counted payload with a non-virtual destructor and heap delete.
struct SharedData_FUN_142703a20 {
    volatile long refCount;

    ~SharedData_FUN_142703a20() throw();

    static void operator delete(void* memory) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Deallocate(memory, false);
    }
};

// Reference-counted object with a virtual destructor.
class RefObject_142762d30 {
public:
    virtual ~RefObject_142762d30() throw();

    volatile long refCount;
};

struct SuspendedStack_142762d30 {
    SharedData_FUN_142703a20* stack;
    RefObject_142762d30* object;
};

struct ScrapArray_142762d30 : BSScrapArrayAllocator {
    uint32_t size;                  // 0x18

    void FUN_142762d30(bool abFreeMemory);
};

void ScrapArray_142762d30::FUN_142762d30(bool abFreeMemory)
{
    if (data) {
        SuspendedStack_142762d30* e = (SuspendedStack_142762d30*)data;
        if (size) {
            uint64_t i = size;
            do {
                RefObject_142762d30* o = e->object;
                if (o && _InterlockedDecrement(&o->refCount) == 0)
                    delete o;
                SharedData_FUN_142703a20* d = e->stack;
                if (d && _InterlockedDecrement(&d->refCount) == 0)
                    delete d;
                ++e;
            } while (--i != 0);
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_142762d30

// @f4 0x142762e00
namespace f4m_142762e00 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct Object_142762e00;
struct Object2_142762e00;
struct Object3_142762e00;
struct Object4_142762e00;

struct Object_142762e00
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2_142762e00
{
    Object4_142762e00* m0; // +0x0
    Object3_142762e00* m8; // +0x8
};

struct Object3_142762e00
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct Object4_142762e00
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b111f0(Object_142762e00*);
void* FUN_142703a20(void*);

// BSTArray<BSScript::Internal::SuspendedStack,BSTArrayHeapAllocator>::Clear in the 2019 PC symbols; placeholder name kept (template: BSTArray<BSScript::Internal::SuspendedStack,BSTArrayHeapAllocator>::Clear)
void FUN_142762e00(Object_142762e00* apArg1, unsigned char apArg2)
{
    Object2_142762e00* value14 = (Object2_142762e00*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2_142762e00* value12 = (Object2_142762e00*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            Object2_142762e00* cur = (Object2_142762e00*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value11;
            do
            {
                if (cur->m8 != 0)
                {
                    Object3_142762e00* value5 = cur->m8;
                    if (_InterlockedDecrement((long*)&cur->m8->m8) == 0)
                    {
                        value5->vf0(1);
                    }
                }
                value11 = cur->m0;
                if (cur->m0 != 0)
                {
                    void* value7 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m0) == 0)
                    {
                        FUN_142703a20(value7);
                        if (DAT_1438cce00 != 2)
                        {
                            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                        }
                        FUN_141b0f2e0(DAT_1438cc980, value7, 0);
                    }
                    value11 = value7;
                }
                cur = (Object2_142762e00*)((uint8_t*)cur + 0x10);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value12 = cur;
        }
        if (apArg2 != 0)
        {
            FUN_141b111f0(apArg1);
        }
        apArg1->m10 = 0;
        value14 = value12;
    }
}
}   // namespace f4m_142762e00

// @f4 0x142762ed0
namespace f4m_142762ed0 {
// Finalises one element before it is freed.  src: reasoned name
extern "C" void FUN_142718050(void* obj);

// Memory-manager precondition hook.  src: reasoned name
extern "C" void FUN_141b0f450(void* heap, void* state);

// Memory-manager shutdown state.  src: reasoned name
extern "C" uint32_t DAT_1438cce00;

// Memory-manager singleton.  src: reasoned name
extern "C" char DAT_1438cc980[];

// Element holding an atomic reference count at +0.  src: reasoned name
struct RefObj {
    volatile long refcount;
};

// Array of element pointers with a deallocating owner.  src: reasoned name
struct FreeArray : BSTArrayHeapAllocator {
    uint32_t size;      // +0x10
};

// Releases every element and optionally frees the block.  src: reasoned name
void FUN_142762ed0(FreeArray* self, bool freeMemory)
{
    void** data = (void**)self->data;
    if (data) {
        uint32_t count = self->size;
        if (count) {
            uint64_t remaining = count;
            do {
                RefObj* obj = (RefObj*)*data;
                if (obj) {
                    if (_InterlockedDecrement(&obj->refcount) == 0) {
                        FUN_142718050(obj);
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        ((MemoryManager*)&DAT_1438cc980)->Deallocate(obj, false);
                    }
                }
                ++data;
            } while (--remaining);
        }
        if (freeMemory)
            self->Deallocate();
        self->size = 0;
    }
}
}   // namespace f4m_142762ed0

// @f4 0x142762f80
namespace f4m_142762f80 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_142762f80(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_142762f80
