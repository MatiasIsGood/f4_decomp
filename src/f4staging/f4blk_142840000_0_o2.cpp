// src/f4staging/f4blk_142840000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <atomic>
#include <intrin.h>
#include <string.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x142840110
namespace f4m_142840110 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_142840110();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::FUN_142840110()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_142840110

// @f4 0x1428401b0
namespace f4m_1428401b0 {
struct Node_1428401b0 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_1428401b0* next;
    };
    uint32_t count;
};

struct Tree_1428401b0;
extern "C" void FUN_14283ebd0(Tree_1428401b0* self, void** child, void* scratch, bool flag);
extern "C" void FUN_141b138c0(Tree_1428401b0* self, void* node);
extern "C" void FUN_141b13890(Tree_1428401b0* self);

struct Tree_1428401b0 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_1428401b0* root;
    Node_1428401b0* freeList;

    void FUN_1428401b0();
};

void Tree_1428401b0::FUN_1428401b0() {
    Node_1428401b0* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                FUN_14283ebd0(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            FUN_14283ebd0(this, p, &scratch, true);
        }
        FUN_141b138c0(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_1428401b0* cur = freeList; cur != nullptr; ) {
        Node_1428401b0* p = cur;
        cur = cur->next;
        FUN_141b138c0(this, p);
    }
    size = 0;
    FUN_141b13890(this);
}
}   // namespace f4m_1428401b0

// @f4 0x142840270
namespace f4m_142840270 {
struct Node_142840270 {
    uint8_t unk00[0x40];
    union {
        void* children[5];
        Node_142840270* next;
    };
    uint32_t count;
};

struct Tree_142840270;
extern "C" void FUN_14283ecb0(Tree_142840270* self, void** child, void* scratch, bool flag);
extern "C" void FUN_141b138c0(Tree_142840270* self, void* node);
extern "C" void FUN_141b13890(Tree_142840270* self);

struct Tree_142840270 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_142840270* root;
    Node_142840270* freeList;

    void FUN_142840270();
};

void Tree_142840270::FUN_142840270() {
    Node_142840270* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                FUN_14283ecb0(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            FUN_14283ecb0(this, p, &scratch, true);
        }
        FUN_141b138c0(this, r);
        cap -= 4;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_142840270* cur = freeList; cur != nullptr; ) {
        Node_142840270* p = cur;
        cur = cur->next;
        FUN_141b138c0(this, p);
    }
    size = 0;
    FUN_141b13890(this);
}
}   // namespace f4m_142840270

// @f4 0x1428403d0
namespace f4m_1428403d0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_142841100(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1428403d0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_142841100(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1428403d0

// @f4 0x142840490
namespace f4m_142840490 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_142841110(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_142840490(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_142841110(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_142840490

// @f4 0x142840780
namespace f4m_142840780 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_142840780(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142840780

// @f4 0x1428407d0
namespace f4m_1428407d0 {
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

void* FUN_1428407d0(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1428407d0

// @f4 0x142840820
namespace f4m_142840820 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142843260(void*, int);

void* FUN_142840820(void* apArg1, int apArg2)
{
    FUN_142843260(apArg1, apArg2);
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
}   // namespace f4m_142840820

// @f4 0x142840880
namespace f4m_142840880 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_142840880(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_142840880

// @f4 0x1428408d0
namespace f4m_1428408d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1428408d0(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_1428408d0

// @f4 0x142840920
namespace f4m_142840920 {
// Constructors of the two parts of a BSTArray sub-object (not declared in the shared header yet).
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// Virtual tables of the array's allocator functor and of its base interface.
extern const void* const DAT_142c4a948[];
extern const void* const DAT_142c496c8[];

// One BSTArray<ShapeEntry, BSTArrayHeapAllocator> of the descriptor entry.
struct DescShapeArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    __forceinline void Init() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

// BSMeshCombiner::DescEntry  src: PDB 1.10.155
struct DescEntry {
    unsigned __int64 uldesc;
    DescShapeArray shapes[3];
    unsigned int uiNumVerts;
    float fExtraLeafAnimData[2];
    bool bHasExtraLeafAnimData;

    __forceinline void Init() {
        uldesc = 0;
        DescShapeArray* pShape = shapes;
        for (int n = 2; n >= 0; --n, ++pShape)
            pShape->Init();
        uiNumVerts = 0;
        bHasExtraLeafAnimData = false;
        fExtraLeafAnimData[0] = 0.0f;
        fExtraLeafAnimData[1] = 0.0f;
    }
};

// The array that owns the descriptor entries: its heap block, its slot count, its element count.
struct DescEntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Allocator functor handed to AddUninitialized; the last store drops it back to the base interface.
struct DescAllocatorFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;

    DescAllocatorFunctor(BSTArrayHeapAllocator* a) : vtable(DAT_142c4a948), allocator(a) {}
};

// BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>::Add  src: PDB 1.10.155
unsigned int FUN_142840920(DescEntryArray* array)
{
    DescAllocatorFunctor functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                                      array->allocator.capacity, sizeof(DescEntry));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFFu) {
        DescEntry* entry = static_cast<DescEntry*>(array->allocator.data) + index;
        if (entry)
            entry->Init();
    }
    return index;
}
}   // namespace f4m_142840920

// @f4 0x142840a00
namespace f4m_142840a00 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	Type3_0* p0;
	unsigned short u8;
	char pad0a[0x2];
	unsigned int uc;
};

struct Elem2_0
{
	Type3_0* p0;
	unsigned short u8;
	char pad0a[0x2];
	unsigned int uc;
};

struct Type3_0
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int FUN_142840a00(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->p0 = apArg1->p0;
	Type3_0* v3 = (Type3_0*)apArg1->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->p0 = v3;
	v2->u8 = (unsigned short)apArg1->u8;
	v2->uc = apArg1->uc;
	}
	}
	return v1;
}
}   // namespace f4m_142840a00

// @f4 0x142840a90
namespace f4m_142840a90 {
struct BSMeshCombiner_DescEntry;  // BSMeshCombiner::DescEntry

// BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>
struct BSMeshCombiner_DescEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMeshCombiner_DescEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 96  /* sizeof(BSMeshCombiner::DescEntry) */);
}
}   // namespace f4m_142840a90

// @f4 0x142840ad0
namespace f4m_142840ad0 {
struct BSMeshCombiner_ShapeEntry;  // BSMeshCombiner::ShapeEntry

// BSTArray<BSMeshCombiner::ShapeEntry, BSTArrayHeapAllocator>
struct BSMeshCombiner_ShapeEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMeshCombiner_ShapeEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSMeshCombiner::ShapeEntry) */);
}
}   // namespace f4m_142840ad0

// @f4 0x142840b10
namespace f4m_142840b10 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void FUN_142840b10(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace f4m_142840b10

// @f4 0x142840b60
namespace f4m_142840b60 {
struct Source_142840b60 {
    char items[4][0x10];  // 00
    void* extras[5];      // 40
};
struct Object_142840b60 {
    char item[0x10];  // 00
    void* extra;      // 10
};

// Copies item index of the source and the extra after it.
void FUN_142840b60(Object_142840b60* object, const Source_142840b60* source, uint32_t index)
{
    memcpy_s(object->item, 0x10, source->items[index], 0x10);
    object->extra = source->extras[index + 1];
}
}   // namespace f4m_142840b60

// @f4 0x142840bb0
namespace f4m_142840bb0 {
struct BSPackedCombinedGeomDataExtra_ShapeData;  // BSPackedCombinedGeomDataExtra::ShapeData

// BSTArray<BSPackedCombinedGeomDataExtra::ShapeData, BSTArrayHeapAllocator>
struct BSPackedCombinedGeomDataExtra_ShapeDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPackedCombinedGeomDataExtra_ShapeDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142840bb0

// @f4 0x142840be0
namespace f4m_142840be0 {
extern void FUN_14283ebd0(void* self, void* a2, uint32_t* a3, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_142840be0(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    FUN_14283ebd0(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_142840be0

// @f4 0x142840c40
namespace f4m_142840c40 {
extern void FUN_14283ebd0(void* self, void* a2, uint32_t* a3, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_142840c40(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    FUN_14283ebd0(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_142840c40

// @f4 0x142840ca0
namespace f4m_142840ca0 {
extern void FUN_14283ebd0(void* self, void* a2, uint32_t* a3, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_142840ca0(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    FUN_14283ebd0(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_142840ca0

// @f4 0x142840d00
namespace f4m_142840d00 {
extern void FUN_14283ecb0(void* self, void* a2, uint32_t* a3, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_142840d00(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    FUN_14283ecb0(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x40);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_142840d00

// @f4 0x142840df0
namespace f4m_142840df0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142840df0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142840df0

// @f4 0x142840e30
namespace f4m_142840e30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142840e30(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142840e30

// @f4 0x142840e70
namespace f4m_142840e70 {
void FUN_141b138c0(void);

void FUN_142840e70(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        FUN_141b138c0();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_142840e70

// @f4 0x142840eb0
namespace f4m_142840eb0 {
struct Item_142840eb0 {
    char pad00[0x40];
    Item_142840eb0* next;  // 40
    char pad48[0x20];
    uint32_t state;        // 68
};
struct Pool_142840eb0 {
    char pad00[0xc];
    int32_t used;              // 0C
    char pad10[8];
    Item_142840eb0* free;      // 18
};
void FUN_141b138c0(Pool_142840eb0* pool, Item_142840eb0* item);

// Returns the item: released through FUN_141b138c0 when discarding, else pushed on the free list.
void FUN_142840eb0(Pool_142840eb0* pool, Item_142840eb0* item, bool discard)
{
    if (discard) {
        FUN_141b138c0(pool, item);
        pool->used -= 4;
        return;
    }
    Item_142840eb0* head = pool->free;
    item->state = 0;
    item->next = head;
    pool->free = item;
}
}   // namespace f4m_142840eb0

// @f4 0x142840f20
namespace f4m_142840f20 {
class NiRTTI;
class BSPackedCombinedGeomDataExtra;
extern const NiRTTI DAT_146723170;

// src: RTTI identifies the receiver of FUN_142840f20. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSPackedCombinedGeomDataExtra_GetRTTI(const BSPackedCombinedGeomDataExtra*)
{
    return &DAT_146723170;
}
}   // namespace f4m_142840f20

// @f4 0x142840f30
namespace f4m_142840f30 {
class BSPackedCombinedGeomDataExtra;

bool FUN_142840f30(const BSPackedCombinedGeomDataExtra*)
{
    return true;
}
}   // namespace f4m_142840f30

// @f4 0x142840f40
namespace f4m_142840f40 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void FUN_142840f40(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_142840f40

// @f4 0x142840fc0
namespace f4m_142840fc0 {
// FUN_142840fc0: copies a run of entries from another set into this one: the 16-byte parts (from +0) and the 8-byte
// parts (from +0x48) of the given count, starting at the given positions on each side. The set and its parts are
// private stand-ins in own words (four entries per part array, as the offsets give).

struct WidePart
{
    uint8_t unknown000[0x10];
};

struct NarrowPart
{
    uint8_t unknown000[0x8];
};

struct EntrySet
{
    void FUN_142840fc0(uint32_t index, const EntrySet& source, uint32_t sourceIndex, uint32_t count);

    WidePart wide[4];
    uint8_t unknown040[0x8];
    NarrowPart narrow[4];
};

void EntrySet::FUN_142840fc0(uint32_t index, const EntrySet& source, uint32_t sourceIndex, uint32_t count)
{
    if (count)
    {
        memcpy_s(&wide[index], count * sizeof(WidePart), &source.wide[sourceIndex], count * sizeof(WidePart));
        memcpy_s(&narrow[index], count * sizeof(NarrowPart), &source.narrow[sourceIndex], count * sizeof(NarrowPart));
    }
}
}   // namespace f4m_142840fc0
