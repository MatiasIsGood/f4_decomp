// src/f4staging/f4blk_1420f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1420fb1a0
namespace f4m_1420fb1a0 {
class Allocator_1420fb1a0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void* Query(void* self);     // 0x78
};

extern Allocator_1420fb1a0* DAT_146577eb0;

struct OwnedPair_1420fb1a0
{
    void* f20;
    void* f28;
    void Init(void* o) { f20 = o; f28 = 0; }
};

struct Object_1420fb1a0
{
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    OwnedPair_1420fb1a0 pair;
    void* f30;
    int f38;
    void* f40;
    void* f48;
    int16_t f50;
};

void FUN_1420fb1a0(Object_1420fb1a0* self)
{
    self->f00 = 0;
    void* owner = DAT_146577eb0->Query(self);
    self->f08 = 0;
    self->f10 = 0;
    self->f18 = 0;
    self->pair.Init(owner);
    self->f30 = 0;
    self->f38 = 0;
    self->f40 = 0;
    self->f48 = 0;
    self->f50 = 0;
}
}   // namespace f4m_1420fb1a0

// @f4 0x1420fb200
namespace f4m_1420fb200 {
extern "C" void FUN_1421cc050(void* self);
extern "C" void FUN_14213e730(void* self);
extern "C" void FUN_140003110(void* ptr);

struct Cls_1420fb200 {
    uint8_t unk00[0x40];
    void* unk40;
};

extern "C" Cls_1420fb200* FUN_1420fb200(Cls_1420fb200* self, uint32_t flags)
{
    if (self->unk40 != nullptr) {
        FUN_1421cc050(&self->unk40);
    }
    FUN_14213e730(self);
    if (flags & 1) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1420fb200

// @f4 0x1420fb250
namespace f4m_1420fb250 {
// Tagged pointer: the low byte carries the tag, the full qword the pointer.
struct TaggedRef { uint64_t value; };

// Object being torn down.  src: listing offsets.
struct Target {
    uint8_t unknown00[0x40];    // 0x000
    void* arrayData;            // 0x040
    uint32_t arrayCapacity;     // 0x048
    uint8_t unknown4C[0x44];    // 0x04C
    TaggedRef tagged;           // 0x090
};

struct RefCountBlock {
    long refCount;
};

class GlobalHeap;

extern GlobalHeap* DAT_146577eb0;  // src: Memory::GetGlobalHeap::heap

void FUN_1421cc050(void* allocator);
void FUN_14213e730(Target* object);
void FreeDefaultAlignedAllocation(void* p);  // ?FreeDefaultAlignedAllocation@@YAXPEAX@Z

class GlobalHeap {
public:
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual void vf06() = 0;
    virtual void vf07() = 0;
    virtual void vf08() = 0;
    virtual void vf09() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void Free(void* block) = 0;
};

void* FUN_1420fb250(Target* object, uint32_t flags)
{
    if (reinterpret_cast<const uint8_t&>(object->tagged.value) & 1) {
        RefCountBlock* block = reinterpret_cast<RefCountBlock*>(object->tagged.value & ~static_cast<uint64_t>(1));
        if (_InterlockedDecrement(&block->refCount) == 0) {
            DAT_146577eb0->Free(block);
        }
    }
    if (object->arrayData) {
        FUN_1421cc050(&object->arrayData);
    }
    FUN_14213e730(object);
    if (flags & 1) {
        FreeDefaultAlignedAllocation(object);
    }
    return object;
}
}   // namespace f4m_1420fb250

// @f4 0x1420fb2c0
namespace f4m_1420fb2c0 {
void FUN_140003110(void *object);

extern void *DAT_142eb4830;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1420fb2c0(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142eb4830;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_1420fb2c0

// @f4 0x1420fb2f0
namespace f4m_1420fb2f0 {
extern "C" void FUN_14210ec90(void* ptr);
extern "C" void FUN_140003110(void* ptr);

struct Cls_142075910 {
    void* unk00;
};

extern "C" Cls_142075910* FUN_1420fb2f0(Cls_142075910* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        FUN_14210ec90(self->unk00);
    }
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1420fb2f0

// @f4 0x1420fb330
namespace f4m_1420fb330 {
extern "C" void FUN_14210ec90(void* ptr);
extern "C" void FUN_140003110(void* ptr);

struct Cls_142075910 {
    void* unk00;
};

extern "C" Cls_142075910* FUN_1420fb330(Cls_142075910* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        FUN_14210ec90(self->unk00);
    }
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1420fb330

// @f4 0x1420fb370
namespace f4m_1420fb370 {
extern "C" void FUN_14210ead0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_1420fb370(unsigned int flag);
};

void *ObjectStub::FUN_1420fb370(unsigned int flag)
{
    FUN_14210ead0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_1420fb370

// @f4 0x1420fb3b0
namespace f4m_1420fb3b0 {
extern "C" void FUN_14210ead0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_1420fb3b0(unsigned int flag);
};

void *ObjectStub::FUN_1420fb3b0(unsigned int flag)
{
    FUN_14210ead0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_1420fb3b0

// @f4 0x1420fb3f0
namespace f4m_1420fb3f0 {
extern "C" void FUN_14210eae0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_1420fb3f0(unsigned int flag);
};

void *ObjectStub::FUN_1420fb3f0(unsigned int flag)
{
    FUN_14210eae0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_1420fb3f0

// @f4 0x1420fb430
namespace f4m_1420fb430 {
extern "C" void FUN_14210eae0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_1420fb430(unsigned int flag);
};

void *ObjectStub::FUN_1420fb430(unsigned int flag)
{
    FUN_14210eae0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_1420fb430

// @f4 0x1420fb470
namespace f4m_1420fb470 {
extern "C" void FUN_140003110(void* ptr);
extern "C" void* DAT_146577eb0;

struct RefCounted_1420fb470 {
    uint32_t* refcount;
};

extern "C" RefCounted_1420fb470* FUN_1420fb470(RefCounted_1420fb470* self, uint32_t flags)
{
    uint32_t* rc = self->refcount;
    if (rc != nullptr) {
        if (--*rc == 0) {
            void* mgr = DAT_146577eb0;
            void** vtable = *reinterpret_cast<void***>(mgr);
            reinterpret_cast<void(*)(void*, uint32_t*)>(vtable[0xC])(mgr, rc);
        }
    }
    if (flags & 1) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1420fb470

// @f4 0x1420fb4c0
namespace f4m_1420fb4c0 {
extern "C" void FUN_1421e3eb0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_1420fb4c0(unsigned int flag);
};

void *ObjectStub::FUN_1420fb4c0(unsigned int flag)
{
    FUN_1421e3eb0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_1420fb4c0

// @f4 0x1420fb500
namespace f4m_1420fb500 {
struct Shape;
void FUN_142128e20(Shape* shape);
void FUN_140003110(void* memory);

struct ShapePair
{
    Shape* first;
    Shape* second;

    ShapePair* FUN_1420fb500(uint32_t flags);
};

ShapePair* ShapePair::FUN_1420fb500(uint32_t flags)
{
    if (second)
        FUN_142128e20(second);
    if (first)
        FUN_142128e20(first);
    if (flags & 1)
        FUN_140003110(this);
    return this;
}
}   // namespace f4m_1420fb500

// @f4 0x1420fb550
namespace f4m_1420fb550 {
struct Resource;
void FUN_14210ec90(Resource* resource);

struct ResourceReference
{
    Resource* resource;

    void Release()
    {
        if (resource)
        {
            FUN_14210ec90(resource);
        }
    }
};

struct ResourceBundle
{
    void* dispatch;
    uintptr_t referenceState;
    const void* baseDispatch;
    ResourceReference resources[4];
};

struct ScaleformHeap;
struct HeapDispatch
{
    void* inheritedMethods[12];
    void (*free)(ScaleformHeap* heap, void* storage);
};
struct ScaleformHeap
{
    HeapDispatch* dispatch;
};

extern const void* DAT_142eae6e8[];
extern ScaleformHeap* DAT_146577eb0;
void FUN_14210eae0(ResourceBundle* bundle);

ResourceBundle* FUN_1420fb550(ResourceBundle* bundle, uint32_t flags)
{
    bundle->resources[3].Release();
    bundle->resources[2].Release();
    bundle->resources[1].Release();
    bundle->resources[0].Release();
    bundle->baseDispatch = DAT_142eae6e8;
    FUN_14210eae0(bundle);

    if (flags & 1)
    {
        ScaleformHeap* heap = DAT_146577eb0;
        heap->dispatch->free(heap, bundle);
    }
    return bundle;
}
}   // namespace f4m_1420fb550

// @f4 0x1420fb5d0
namespace f4m_1420fb5d0 {
void FreeDefaultAlignedAllocation(void* block);

// A counted object.
struct Counted {
    void FUN_14210ecb0() throw();
};

// A counted pointer.
struct CountedPointer {
    ~CountedPointer() throw()
    {
        if (object) {
            object->FUN_14210ecb0();
        }
    }

    Counted* object;
};

struct SharedBlock;
void FUN_142141350(SharedBlock* block) throw();

// A block shared by plain count; FUN_142141350 ends it when the last user lets go.
struct SharedBlock {
    void Release() throw()
    {
        if (--useCount == 0) {
            FUN_142141350(this);
        }
    }

    uint64_t unk00;
    uint64_t useCount;
};

// A pointer to a shared block.
struct SharedBlockPointer {
    ~SharedBlockPointer() throw()
    {
        if (block) {
            block->Release();
        }
    }

    SharedBlock* block;
};

// A shared block with two counted objects, allocated with the default aligned allocator.
struct BlockWithObjects {
    void operator delete(void* block) { FreeDefaultAlignedAllocation(block); }

    SharedBlockPointer block;
    CountedPointer first;
    CountedPointer second;
};

// The function at this address is the one the compiler writes for deleting a BlockWithObjects: it ends the three
// members from the last to the first and frees the object when asked to.  Nothing else in this file uses the
// class, so the template below exists only to have that function emitted; it is not game code.
template <class Tag>
void EmitDelete(BlockWithObjects* object)
{
    delete object;
}

template void EmitDelete<int>(BlockWithObjects*);
}   // namespace f4m_1420fb5d0

// @f4 0x1420fb630
namespace f4m_1420fb630 {
extern "C" void FUN_142128e20(void* ptr);
extern "C" void FUN_140003110(void* ptr);

struct Cls_142075610 {
    uint64_t unk00;
    void* unk08;
};

extern "C" Cls_142075610* FUN_1420fb630(Cls_142075610* self, uint32_t flags)
{
    void* ptr = self->unk08;
    if (ptr != nullptr) {
        FUN_142128e20(ptr);
    }
    if (flags & 1) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1420fb630

// @f4 0x1420fb670
namespace f4m_1420fb670 {
struct Object;
class Type_146577eb0;

struct Object
{
	char* p0;
	char pad08[0x8];
	char* p10;
	unsigned __int64 u18;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern char DAT_142eb45e0[];
extern char DAT_142eb4800[];
extern char DAT_142eae6e8[];
extern Type_146577eb0* DAT_146577eb0;
void FUN_14210ec90(unsigned __int64);
void FUN_14210ead0(Object*);

Object* FUN_1420fb670(Object* apThis, unsigned int auiArg1)
{
	apThis->p0 = DAT_142eb45e0;
	apThis->p10 = DAT_142eb4800;
	unsigned __int64 v0 = apThis->u18;
	if (v0)
	{
	FUN_14210ec90(v0);
	}
	apThis->p10 = DAT_142eae6e8;
	FUN_14210ead0(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	DAT_146577eb0->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_1420fb670

// @f4 0x1420fb6e0
namespace f4m_1420fb6e0 {
extern "C" void FUN_1420f94e0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_1420fb6e0(unsigned int flag);
};

void *ObjectStub::FUN_1420fb6e0(unsigned int flag)
{
    FUN_1420f94e0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_1420fb6e0

// @f4 0x1420fb720
namespace f4m_1420fb720 {
extern "C" void FUN_1421cc050(void* bag);
extern "C" void FUN_14213e730(void* self);
extern "C" void FUN_140003110(void* self);
extern void* DAT_146577eb0;

struct RefObj { volatile long count; };
struct Node
{
    char pad0[0x40];
    void* bag;
    char pad48[0x48];
    union {
        uint64_t ref;
        struct { uint8_t flag; uint8_t pad[7]; } b;
    } rf;
};

void* FUN_1420fb720(Node* self, uint32_t flags)
{
    if (self->rf.b.flag & 1)
    {
        RefObj* obj = (RefObj*)(self->rf.ref & ~1ull);
        long r = _InterlockedDecrement(&obj->count);
        if (r == 0)
        {
            void* heap = DAT_146577eb0;
            void** vt = *(void***)heap;
            ((void(*)(void*, void*))vt[12])(heap, obj);
        }
    }
    if (self->bag)
        FUN_1421cc050(&self->bag);
    FUN_14213e730(self);
    if (flags & 1)
        FUN_140003110(self);
    return self;
}
}   // namespace f4m_1420fb720

// @f4 0x1420fb790
namespace f4m_1420fb790 {
// Tree node array with two inline nodes, or a heap block when the low bit of the
// first word is set. // src: PDB 1.10.155
struct TreeNode;

struct TreeNodeArray
{
    // Heap block holding the node array and its refcount. // src: PDB 1.10.155
    struct ArrayData
    {
        long RefCount;
        unsigned __int64 Size;
        TreeNode* pNodes[2];
    };

    union
    {
        TreeNode* pNodes[2];
        unsigned __int64 pData[2];
        unsigned char Tag; // low bit: the array lives in a heap block
    };
};

// State bag held by the node data. // src: PDB 1.10.155
struct StateBag
{
    unsigned __int64 ArraySize;
    void* pData;
};

// Scaleform's global memory heap; only Free is called here. // src: PDB 1.10.155
struct MemoryHeap
{
    virtual void ReleaseMemory();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc();
    virtual void* Alloc_2();
    virtual void* Realloc();
    virtual void Free(void* ptr);
};

// Node data of a render tree root. // src: PDB 1.10.155
struct NodeData
{
    char pad00[0x40];
    StateBag States;        // 0x40
    char pad50[0x40];
    TreeNodeArray Children; // 0x90
};

extern "C" MemoryHeap* DAT_146577eb0;

extern "C" void FUN_1421cc050(StateBag* states);
extern "C" void FUN_14213e730(NodeData* self);
extern "C" void FUN_140003110(void* ptr);

// Name: Scaleform::Render::TreeRoot::NodeData::`scalar deleting destructor'. // src: PDB 1.10.155
NodeData* FUN_1420fb790(NodeData* self, int flags)
{
    if ((self->Children.Tag & 1) != 0)
    {
        TreeNodeArray::ArrayData* pArray =
            (TreeNodeArray::ArrayData*)(self->Children.pData[0] & 0xFFFFFFFFFFFFFFFEuLL);
        if (_InterlockedDecrement(&pArray->RefCount) == 0)
            DAT_146577eb0->Free(pArray);
    }

    StateBag* states = &self->States;
    if (states->ArraySize != 0)
        FUN_1421cc050(states);

    FUN_14213e730(self);
    if ((flags & 1) != 0)
        FUN_140003110(self);
    return self;
}
}   // namespace f4m_1420fb790

// @f4 0x1420fb800
namespace f4m_1420fb800 {
// A heap object reached through its function table; slot 12 frees a block.
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

extern HeapInterface* DAT_146577eb0;

void FUN_1420f8be0(void* member);

// src: reasoned name (frees the owned block, destroys the member at +0x10, then deletes itself when bit 0 is set)
void** DestroyHeapBlockOwner(void** owner, unsigned int flags)
{
    if (owner[0]) {
        DAT_146577eb0->functions[12](DAT_146577eb0, owner[0]);
    }
    FUN_1420f8be0(owner + 2);
    if (flags & 1) {
        DAT_146577eb0->functions[12](DAT_146577eb0, owner);
    }
    return owner;
}
}   // namespace f4m_1420fb800

// @f4 0x1420fb860
namespace f4m_1420fb860 {
extern "C" void FUN_1420f9d50(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_1420fb860(unsigned int flag);
};

void *ObjectStub::FUN_1420fb860(unsigned int flag)
{
    FUN_1420f9d50(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_1420fb860

// @f4 0x1420fb8a0
namespace f4m_1420fb8a0 {
extern "C" void FUN_14210ec90(void* ptr);
extern "C" void FUN_140003110(void* ptr);

struct Cls_142075910 {
    void* unk00;
};

extern "C" Cls_142075910* FUN_1420fb8a0(Cls_142075910* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        FUN_14210ec90(self->unk00);
    }
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1420fb8a0

// @f4 0x1420fb8e0
namespace f4m_1420fb8e0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt2F84By1(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[3041]) & 0x1;
}
}   // namespace f4m_1420fb8e0

// @f4 0x1420fb990
namespace f4m_1420fb990 {
struct Object
{
    uint32_t entries[0x1b];
    uint8_t unknown06c;
    uint8_t index;
};

struct Entry
{
    virtual void unknown000();
    virtual void* unknown008();
};

struct Result
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual bool unknown060();
};

bool FUN_1420fb990(Object* object)
{
    uint8_t index = object->index;
    if (index != 0)
    {
        Entry* entry = (Entry*)&object->entries[index];
        Result* result = (Result*)entry->unknown008();
        return result->unknown060();
    }
    return false;
}
}   // namespace f4m_1420fb990

// @f4 0x1420fb9c0
namespace f4m_1420fb9c0 {
// FUN_1420fb9c0: 37 bytes. Builds a small descriptor and forwards it to the
// constructor helper.

extern "C" void FUN_14220ae40(void* self, int a, unsigned char b, int c,
                              unsigned char d, unsigned char e, unsigned char f);

void FUN_1420fb9c0(void* self, int value, unsigned char flag)
{
    FUN_14220ae40(self, 0, 0, value, 1, 0x80, flag);
}
}   // namespace f4m_1420fb9c0

// @f4 0x1420fb9f0
namespace f4m_1420fb9f0 {
struct ArrayEntry_1420fb9f0 {
    void* object;       // 0x00
    void* owner;        // 0x08
    void* extra;        // 0x10
    uint32_t flags;     // 0x18
    uint32_t pad1C;     // 0x1C
};

struct Array_1420fb9f0 {
    ArrayEntry_1420fb9f0* data; // 0x00
    uint64_t count;             // 0x08
    uint64_t capacity;          // 0x10
};

extern "C" void FUN_142108780(Array_1420fb9f0* arr, Array_1420fb9f0* arr2, uint64_t newCount);
extern "C" void FUN_14210ecb0(void* obj);
extern "C" void FUN_142141350(void* obj);

void FUN_1420fb9f0(void* self, void* extra, void* object, void* owner) {
    Array_1420fb9f0* arr;
    ArrayEntry_1420fb9f0* entry;

    if (object != NULL) {
        ++*(uint64_t*)((char*)object + 8);
    }
    if (owner != NULL) {
        ++*(uint32_t*)((char*)owner + 8);
    }
    if (extra != NULL) {
        ++*(uint32_t*)((char*)extra + 8);
    }

    arr = (Array_1420fb9f0*)((char*)self + 0x3128);
    FUN_142108780(arr, arr, arr->count + 1);

    entry = &arr->data[arr->count - 1];
    if (entry != NULL) {
        if (object != NULL) {
            ++*(uint64_t*)((char*)object + 8);
        }
        entry->object = object;
        if (owner != NULL) {
            ++*(uint32_t*)((char*)owner + 8);
        }
        entry->owner = owner;
        if (extra != NULL) {
            ++*(uint32_t*)((char*)extra + 8);
        }
        entry->extra = extra;
        entry->flags = 0xFFFFFFFF;
    }

    if (extra != NULL) {
        FUN_14210ecb0(extra);
    }
    if (owner != NULL) {
        FUN_14210ecb0(owner);
    }
    if (object != NULL) {
        if (--*(uint64_t*)((char*)object + 8) == 0) {
            FUN_142141350(object);
        }
    }
}
}   // namespace f4m_1420fb9f0

// @f4 0x1420fbad0
namespace f4m_1420fbad0 {
class DispatchInterface1420fbad0_27 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_14210ebf0(uint64_t);
uint64_t FUN_1421088e0(uint64_t, uint64_t, uint64_t);
uint64_t FUN_14210ec90(uint64_t);

uint32_t FUN_1420fbad0(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x2940) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x2940) + 1);
    const uint32_t value271 = *reinterpret_cast<const uint32_t*>(arg1 + 0x2940);
    reinterpret_cast<DispatchInterface1420fbad0_27*>(arg2)->Invoke(value271);
    FUN_14210ebf0(arg2);
    const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg1 + 0x2930);
    FUN_1421088e0(arg1 + 0x2928, arg1 + 0x2928, (value501 + 1));
    const uint64_t value791 = *reinterpret_cast<const uint64_t*>(arg1 + 0x2930);
    const uint64_t value861 = *reinterpret_cast<const uint64_t*>(arg1 + 0x2928);
    if (!(value861 + ((value791 - 1) * 8) == 0)) {
        FUN_14210ebf0(arg2);
        *reinterpret_cast<uint64_t*>(value861 + ((value791 - 1) * 8)) = arg2;
    }
    FUN_14210ec90(arg2);
    const uint32_t value1241 = *reinterpret_cast<const uint32_t*>(arg1 + 0x2940);
    return value1241;
}
}   // namespace f4m_1420fbad0

// @f4 0x1420fbb70
namespace f4m_1420fbb70 {
void FUN_14220ae40(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned char, unsigned char, unsigned char);

void FUN_1420fbb70(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned char auiArg4)
{
	FUN_14220ae40(auiArg0, auiArg1, auiArg2, 0, 1, (unsigned char)auiArg3, (unsigned char)((unsigned char)auiArg4));
}
}   // namespace f4m_1420fbb70

// @f4 0x1420fbba0
namespace f4m_1420fbba0 {
void FUN_14220ae40(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned char, unsigned char, unsigned char);

void FUN_1420fbba0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned char auiArg4)
{
	FUN_14220ae40(auiArg0, auiArg1, auiArg2, 0, 0, (unsigned char)auiArg3, (unsigned char)((unsigned char)auiArg4));
}
}   // namespace f4m_1420fbba0

// @f4 0x1420fbbd0
namespace f4m_1420fbbd0 {
struct Node_1420fbbd0 {
    char pad00[8];
    Node_1420fbbd0* next;   // 0x08
    char pad10[0x10];
    uint32_t id;            // 0x20
};

struct List_1420fbbd0 {
    char pad00[0x20];
    Node_1420fbbd0* head;   // 0x20
    uint32_t counter;       // 0x28
    void FUN_1420fbbd0(Node_1420fbbd0* node);
};

void List_1420fbbd0::FUN_1420fbbd0(Node_1420fbbd0* node)
{
    ++counter;
    node->id = counter;
    Node_1420fbbd0* cur = head;
    if (!cur) {
        head = node;
        return;
    }
    while (cur->next)
        cur = cur->next;
    cur->next = node;
}
}   // namespace f4m_1420fbbd0

// @f4 0x1420fbc10
namespace f4m_1420fbc10 {
// List node: next@+8, prev@+0x10, payload ptr@+0x20.
struct Node90 {
    uint64_t unk00;
    void* f08;              // next
    void* f10;              // prev
    char pad1[8];           // Q4 debt
    void* f20;              // payload
};

// Payload target: dword at +0x20.
struct Dst90 {
    char pad1[0x20];        // Q4 debt
    int f20;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls1420fbc10 {
public:
    char pad1[0x28];        // Q4 debt
    volatile int f28;       // +0x28 counter (volatile: inc + separate reload)

    void FUN_1420fbc10(Node90* p2);
};

void Cls1420fbc10::FUN_1420fbc10(Node90* p2)
{
    f28++;
    ((Dst90*)p2->f20)->f20 = f28;
    Node90* cur = *(Node90**)((char*)this + 0x2f90);
    if (!cur) {
        *(Node90**)((char*)this + 0x2f90) = p2;
        return;
    }
    while (cur->f08) {
        cur = (Node90*)cur->f08;
    }
    cur->f08 = p2;
    p2->f10 = cur;
}
}   // namespace f4m_1420fbc10

// @f4 0x1420fbc60
namespace f4m_1420fbc60 {
void FUN_14220aea0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

void FUN_1420fbc60(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_14220aea0(auiArg0, auiArg1, auiArg2, auiArg3, 0);
}
}   // namespace f4m_1420fbc60

// @f4 0x1420fbc80
namespace f4m_1420fbc80 {
void FUN_14220aea0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

void FUN_1420fbc80(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_14220aea0(auiArg0, auiArg1, auiArg2, auiArg3, 0x80);
}
}   // namespace f4m_1420fbc80

// @f4 0x1420fbd90
namespace f4m_1420fbd90 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01(__int64);
};
struct VObject2 {
    virtual void Unk_00(int);
};

__int64 FUN_142058bd0(__int64, __int64, __int64);
void FUN_1420cd9e0(__int64, __int64, __int64);

void FUN_1420fbd90(__int64 obj, __int64 obj2, __int64 obj3)
{
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value;
    __int64 ptr4;
    __int64 ptr5;
    __int64 value2;
    __int64 ptr6;
    ptr = obj + 10488;
    ptr2 = obj3;
    ptr3 = *(__int64*)ptr;
    if (ptr3 != 0) {
        value = FUN_142058bd0(ptr, obj2, (unsigned int)*(int*)((char*)*(__int64*)obj2 + 0x1c) & *(__int64*)((char*)ptr3 + 8));
        if (value >= 0) {
            ptr4 = ptr3 + ((value + (value << 1) + 3) << 3);
            if (ptr4 != 0) {
                ptr5 = *(__int64*)((char*)ptr4 + 8);
                if (ptr5 != 0) {
                    value2 = *(__int64*)((char*)ptr2 + 8);
                    ptr6 = ptr5;
                    again:
                    if (*(__int64*)((char*)ptr6 + 8) != value2) {
                        ptr6 = *(__int64*)((char*)ptr6 + 0x10);
                        if (ptr6 != 0) goto again;
                        *(__int64*)((char*)ptr2 + 0x10) = *(__int64*)((char*)ptr5 + 0x10);
                        *(__int64*)((char*)ptr5 + 0x10) = obj3;
                        goto done;
                    }
                    ((VObject*)ptr6)->Unk_01(ptr2);
                    if (obj3 == 0) goto done;
                    ((VObject2*)obj3)->Unk_00(1);
                    goto done;
                }
            }
        }
    }
    FUN_1420cd9e0(ptr, obj2, (__int64)&obj3);
    done:
    return;
}
}   // namespace f4m_1420fbd90
