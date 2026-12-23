// src/f4staging/f4blk_1427d0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include <float.h>

// @f4 0x1427d0000
namespace f4m_1427d0000 {
// NiColor
struct NiColor {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<NiColor, BSTArrayHeapAllocator>
struct NiColorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiColor& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t NiColorArray::Add(const NiColor& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiColor));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiColor*>(data)[index]) NiColor(item);
    }
    return index;
}
}   // namespace f4m_1427d0000

// @f4 0x1427d0080
namespace f4m_1427d0080 {
struct NiColor;  // NiColor

// BSTArray<NiColor, BSTArrayHeapAllocator>
struct NiColorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiColorArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(NiColor) */);
}
}   // namespace f4m_1427d0080

// @f4 0x1427d00c0
namespace f4m_1427d00c0 {
struct NiColor;  // NiColor

// BSTArray<NiColor, BSTArrayHeapAllocator>
struct NiColorArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiColorArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1427d00c0

// @f4 0x1427d00f0
namespace f4m_1427d00f0 {
// Does nothing (an empty override or callback).
void FUN_1427d00f0()
{
}
}   // namespace f4m_1427d00f0

// @f4 0x1427d0100
namespace f4m_1427d0100 {
struct Inner_1427d0100
{
    uint8_t unk00[0x48];
    void* value; // 0x48
};

struct Object_1427d0100
{
    void* FUN_1427d0100() const;

    uint8_t unk00[0x58];
    Inner_1427d0100* inner; // 0x58
};

// Returns the inner object's value.
void* Object_1427d0100::FUN_1427d0100() const
{
    return inner->value;
}
}   // namespace f4m_1427d0100

// @f4 0x1427d0110
namespace f4m_1427d0110 {
extern void* DAT_145c0a0b0;

void* FUN_1427d0110()
{
    return DAT_145c0a0b0;
}
}   // namespace f4m_1427d0110

// @f4 0x1427d0120
namespace f4m_1427d0120 {
extern uint8_t DAT_146721bc4;

uint32_t FUN_1427d0120()
{
    return DAT_146721bc4;
}
}   // namespace f4m_1427d0120

// @f4 0x1427d0130
namespace f4m_1427d0130 {
class BSLightingShaderProperty;

unsigned int FUN_1427d0130(const BSLightingShaderProperty*)
{
    return 2u;
}
}   // namespace f4m_1427d0130

// @f4 0x1427d0140
namespace f4m_1427d0140 {
struct NiRTTI;
extern const NiRTTI DAT_146721908;

class BSLightingShaderProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSLightingShaderProperty::GetRTTI() const
{
    return &DAT_146721908;
}
}   // namespace f4m_1427d0140

// @f4 0x1427d0150
namespace f4m_1427d0150 {
// Returns the linked node's position (+0x38) scaled by its scale (+0x8c). Real name unknown.

// src: Gamebryo (NiPoint3)
struct NiPoint3
{
    NiPoint3& operator*=(float s)
    {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    float x, y, z;
};

struct ScaledNode1427d0150
{
    char unk00[0x38];
    NiPoint3 position;   // 38
    char unk44[0x8c - 0x44];
    float scale;         // 8c
};

struct NodeOwner1427d0150
{
    NiPoint3 GetScaledPosition() const;

    char unk00[0x58];
    ScaledNode1427d0150* node;   // 58
};

NiPoint3 NodeOwner1427d0150::GetScaledPosition() const
{
    NiPoint3 result = node->position;
    result *= node->scale;
    return result;
}
}   // namespace f4m_1427d0150

// @f4 0x1427d01a0
namespace f4m_1427d01a0 {
int FUN_1427d01a0(int value) { return value << 8; }
}   // namespace f4m_1427d01a0

// @f4 0x1427d01b0
namespace f4m_1427d01b0 {
uint32_t FUN_1427d01b0(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x83);
}
}   // namespace f4m_1427d01b0

// @f4 0x1427d01c0
namespace f4m_1427d01c0 {
struct UnkObject {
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
    uint32_t unk70;
    int unk74;
};

int FUN_1427d01c0(UnkObject* self) {
    return self->unk74;
}
}   // namespace f4m_1427d01c0

// @f4 0x1427d01d0
namespace f4m_1427d01d0 {
// An object with an unsigned count at +0x4.
struct Counted_1427d01d0
{
	unsigned int unk00;
	unsigned int m_count;  // 04

	int FUN_1427d01d0();
};

// Is the count above zero?
int Counted_1427d01d0::FUN_1427d01d0()
{
	return m_count > 0;
}
}   // namespace f4m_1427d01d0

// @f4 0x1427d01e0
namespace f4m_1427d01e0 {
uint32_t FUN_1427d01e0(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x80);
}
}   // namespace f4m_1427d01e0

// @f4 0x1427d01f0
namespace f4m_1427d01f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_1427d01f0(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1427d01f0

// @f4 0x1427d0200
namespace f4m_1427d0200 {
float FUN_1427d0200(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x1a4);
}
}   // namespace f4m_1427d0200

// @f4 0x1427d0210
namespace f4m_1427d0210 {
uint32_t FUN_1427d0210(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const uint32_t *>(bytes + 0x580);
}
}   // namespace f4m_1427d0210

// @f4 0x1427d0220
namespace f4m_1427d0220 {
struct Obj {
    char m_pad_0x0[0xc0];
    void* m_value;
};

void* FUN_1427d0220(Obj* self) { return self->m_value; }
}   // namespace f4m_1427d0220

// @f4 0x1427d0230
namespace f4m_1427d0230 {
// Stand-in for the object whose byte at +0x7e is read.
struct ByteTarget {
    void* unk00;    // +0x00
    void* unk08;    // +0x08
    void* unk10;    // +0x10
    void* unk18;    // +0x18
    void* unk20;    // +0x20
    void* unk28;    // +0x28
    void* unk30;    // +0x30
    void* unk38;    // +0x38
    void* unk40;    // +0x40
    void* unk48;    // +0x48
    void* unk50;    // +0x50
    void* unk58;    // +0x58
    void* unk60;    // +0x60
    void* unk68;    // +0x68
    void* unk70;    // +0x70
    uint8_t unk78;  // +0x78
    uint8_t unk79;  // +0x79
    uint8_t unk7a;  // +0x7a
    uint8_t unk7b;  // +0x7b
    uint8_t unk7c;  // +0x7c
    uint8_t unk7d;  // +0x7d
    uint8_t unk7e;  // +0x7e
    uint8_t unk7f;  // +0x7f
};

uint8_t FUN_1427d0230(ByteTarget* self)
{
    return self->unk7e;
}
}   // namespace f4m_1427d0230

// @f4 0x1427d0240
namespace f4m_1427d0240 {
// Stand-in for the object whose byte at +0x7d is read.
struct ByteView7d {
    void* unk00;    // +0x00
    void* unk08;    // +0x08
    void* unk10;    // +0x10
    void* unk18;    // +0x18
    void* unk20;    // +0x20
    void* unk28;    // +0x28
    void* unk30;    // +0x30
    void* unk38;    // +0x38
    void* unk40;    // +0x40
    void* unk48;    // +0x48
    void* unk50;    // +0x50
    void* unk58;    // +0x58
    void* unk60;    // +0x60
    void* unk68;    // +0x68
    void* unk70;    // +0x70
    uint8_t unk78;  // +0x78
    uint8_t unk79;  // +0x79
    uint8_t unk7a;  // +0x7a
    uint8_t unk7b;  // +0x7b
    uint8_t unk7c;  // +0x7c
    uint8_t unk7d;  // +0x7d
    uint8_t unk7e;  // +0x7e
    uint8_t unk7f;  // +0x7f
};

uint8_t FUN_1427d0240(ByteView7d* self)
{
    return self->unk7d;
}
}   // namespace f4m_1427d0240

// @f4 0x1427d0250
namespace f4m_1427d0250 {
uint32_t FUN_1427d0250(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x81);
}
}   // namespace f4m_1427d0250

// @f4 0x1427d0260
namespace f4m_1427d0260 {
// Stand-in for the object whose byte at +0x7f is read.
struct ByteView7f {
    void* unk00;    // +0x00
    void* unk08;    // +0x08
    void* unk10;    // +0x10
    void* unk18;    // +0x18
    void* unk20;    // +0x20
    void* unk28;    // +0x28
    void* unk30;    // +0x30
    void* unk38;    // +0x38
    void* unk40;    // +0x40
    void* unk48;    // +0x48
    void* unk50;    // +0x50
    void* unk58;    // +0x58
    void* unk60;    // +0x60
    void* unk68;    // +0x68
    void* unk70;    // +0x70
    uint8_t unk78;  // +0x78
    uint8_t unk79;  // +0x79
    uint8_t unk7a;  // +0x7a
    uint8_t unk7b;  // +0x7b
    uint8_t unk7c;  // +0x7c
    uint8_t unk7d;  // +0x7d
    uint8_t unk7e;  // +0x7e
    uint8_t unk7f;  // +0x7f
};

uint8_t FUN_1427d0260(ByteView7f* self)
{
    return self->unk7f;
}
}   // namespace f4m_1427d0260

// @f4 0x1427d0270
namespace f4m_1427d0270 {
uint32_t FUN_1427d0270(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x82);
}
}   // namespace f4m_1427d0270

// @f4 0x1427d0280
namespace f4m_1427d0280 {
struct Obj {
    char m_pad_0x0[0x190];
    int m_value;
};

int FUN_1427d0280(Obj* self) { return self->m_value; }
}   // namespace f4m_1427d0280

// @f4 0x1427d0290
namespace f4m_1427d0290 {
struct Inner1427d0290 {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    float value; // 0x80
};

struct Self1427d0290 {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    Inner1427d0290* inner; // 0x58
};

// src: reasoned - reads a float at +0x80 of the object held at +0x58.
float FUN_1427d0290(Self1427d0290* self)
{
    return self->inner->value;
}
}   // namespace f4m_1427d0290

// @f4 0x1427d02a0
namespace f4m_1427d02a0 {
// Returns the 8 bytes stored at offset 0x18 of the object passed in rcx.
void * FUN_1427d02a0(void * object)
{
    return *(void **)((char *)object + 0x18);
}
}   // namespace f4m_1427d02a0

// @f4 0x1427d02b0
namespace f4m_1427d02b0 {
float FUN_1427d02b0(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x1bc);
}
}   // namespace f4m_1427d02b0

// @f4 0x1427d02c0
namespace f4m_1427d02c0 {
// Reader of a 32-bit field at offset 4 of the object in rcx.
class Object
{
public:
    int32_t unk00;
    int32_t value;
};

int32_t FUN_1427d02c0(Object *self)
{
    return self->value;
}
}   // namespace f4m_1427d02c0

// @f4 0x1427d02d0
namespace f4m_1427d02d0 {
struct Inner1427d02d0 {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    float value; // 0x88
};

struct Self1427d02d0 {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    Inner1427d02d0* inner; // 0x58
};

// src: reasoned - reads a float at +0x88 of the object held at +0x58.
float FUN_1427d02d0(Self1427d02d0* self)
{
    return self->inner->value;
}
}   // namespace f4m_1427d02d0

// @f4 0x1427d02e0
namespace f4m_1427d02e0 {
uint32_t FUN_1427d02e0(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0xb1);
}
}   // namespace f4m_1427d02e0

// @f4 0x1427d02f0
namespace f4m_1427d02f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    uint8_t pad34[0x84];
    void* mb8; // +0xb8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void FUN_1427bc3e0(Object*, int, int);

void FUN_1427d02f0(Object* apArg1, void* apArg2)
{
    if ((unsigned __int64)(apArg1->m30 & 0x400000) > 0)
    {
        void* value3 = apArg1->mb8;
        if (DAT_1438cce00 != 2)
        {
            void* value = apArg1->mb8;
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            value3 = value;
        }
        FUN_141b0f2e0(DAT_1438cc980, value3, 0);
    }
    apArg1->mb8 = apArg2;
    FUN_1427bc3e0(apArg1, 0 + 0x16, 0);
}
}   // namespace f4m_1427d02f0

// @f4 0x1427d0370
namespace f4m_1427d0370 {
struct Inner1427d0370 {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    float value; // 0x80
};

struct Self1427d0370 {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    Inner1427d0370* inner; // 0x58
};

// src: reasoned - writes a float at +0x80 of the object held at +0x58.
void FUN_1427d0370(Self1427d0370* self, float value)
{
    self->inner->value = value;
}
}   // namespace f4m_1427d0370

// @f4 0x1427d0380
namespace f4m_1427d0380 {
class MemoryManager;
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiCloningProcess;

// src: RTTI (.?AVBSFadeNode@@); the fields this function copies
struct BSFadeNodeCloneView {
    uint8_t unk000[0x108];
    uint64_t flags;      // 108 (NiAVObject flags)
    uint8_t unk110[0xc];
    uint8_t unk11C;      // 11C
    uint8_t unk11D[0x7b];
    uint32_t unk198;     // 198
    uint32_t unk19C;     // 19C
};

BSFadeNodeCloneView* FUN_1427d04c0(void* memory);   // the constructor; returns the object
void FUN_141b984c0(BSFadeNodeCloneView* object, BSFadeNodeCloneView* clone, NiCloningProcess& process);  // copies the members

// src: Gamebryo (NiAVObject flag updates on a flags word)
inline void SetFadeNodeFlags(uint64_t& flags, uint64_t bits) throw() { flags |= bits; }
inline void ClearFadeNodeFlags(uint64_t& flags, uint64_t bits) throw() { flags &= ~bits; }

// src: RTTI (slot 26 of BSFadeNode's vtable) and Gamebryo (CreateClone): a new BSFadeNode on the engine heap (0x1c0 bytes, 16-byte aligned) with the base members, the +0x198/+0x19C/+0x11C fields copied and flag bits 15, 37 and 49 cleared, then 14 and 29 set.
BSFadeNodeCloneView* CreateClone(BSFadeNodeCloneView* object, NiCloningProcess& process)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x1c0, 0x10, true);
    BSFadeNodeCloneView* clone = memory ? FUN_1427d04c0(memory) : 0;
    FUN_141b984c0(object, clone, process);
    ClearFadeNodeFlags(clone->flags, 0x0002002000008000ull);
    clone->unk198 = object->unk198;
    clone->unk19C = object->unk19C;
    clone->unk11C = object->unk11C;
    SetFadeNodeFlags(clone->flags, 0x20004000);
    return clone;
}
}   // namespace f4m_1427d0380

// @f4 0x1427d0450
namespace f4m_1427d0450 {
// src: PC_PDB_2019 0x1427d0450
void FUN_141b984c0(void* self, void* dest, void* clone);

struct Node
{
    uint8_t pad[0x108];
    volatile uint64_t flags;
    uint8_t pad2[0xc];
    uint8_t f11c;
    uint8_t pad3[0x79];
    uint32_t f198;
    uint32_t f19c;
    void CopyMembers(Node* dest, void* clone);
};

void Node::CopyMembers(Node* pDest, void* arCloneData)
{
    FUN_141b984c0(this, pDest, arCloneData);
    pDest->flags &= 0xfffdffdfffff7fffULL;
    pDest->f198 = this->f198;
    pDest->f19c = this->f19c;
    pDest->f11c = this->f11c;
    pDest->flags |= 0x20004000ULL;
}
}   // namespace f4m_1427d0450

// @f4 0x1427d0a00
namespace f4m_1427d0a00 {
void FUN_141b10fc0(BSTArrayBase* base) throw();
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b989c0(void* node) throw();
void FUN_1427d28d0(void* node) throw();
void FUN_1427d2db0(void* array) throw();

// The 16-byte-aligned heap block of a BSTArray (Deallocate and destructor differ from the plain heap allocator).
// src: reasoned name
struct BSTAlignedHeapArrayAllocator {
    void* data;
    uint32_t capacity;
};

void FUN_141b11720(BSTAlignedHeapArrayAllocator* allocator) throw();
void FUN_141b11790(BSTAlignedHeapArrayAllocator* allocator) throw();

// A BSTArray<T, BSTArrayHeapAllocator> as its destructor sees it.  src: reasoned name (BSTArray layout from BSTArray.h)
struct HeapArray {
    ~HeapArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A BSTArray on the aligned heap allocator.  src: reasoned name
struct AlignedHeapArray {
    ~AlignedHeapArray() throw()
    {
        if (allocator.data) {
            FUN_141b11720(&allocator);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11790(&allocator);
    }

    BSTAlignedHeapArrayAllocator allocator;
    BSTArrayBase base;
};

// The flattened geometry data array of a fade node (its own AddUninitialized is bound).  src: symbol map
struct BSFadeNode_FlattenedGeometryDataArray {
    ~BSFadeNode_FlattenedGeometryDataArray() throw() { FUN_1427d2db0(this); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct NiTransform {
    float rotate[3][4];
    float translate[3];
    float scale;
};

struct NiBound {
    float center[3];
    float radius;
};

// NiNode as its subclasses' destructors see it; the destructor itself is out of line.  src: modding community (layout)
class __declspec(novtable) NiNode {
public:
    virtual ~NiNode() throw() { FUN_141b989c0(this); }

    uint32_t refCount;          // 08
    const char* name;           // 10
    void* controllers;          // 18
    void* extraData;            // 20
    NiNode* parent;             // 28
    NiTransform local;          // 30
    NiTransform world;          // 70
    NiTransform previousWorld;  // B0
    NiBound worldBound;         // F0
    void* collisionObject;      // 100
    uint64_t flags;             // 108
    void* userData;             // 110
    float fadeAmount;           // 118
    uint32_t multType;          // 11C
    BSTArrayHeapAllocator children;  // 120 (BSTArray<NiPointer<NiAVObject>>, destroyed by the out-of-line NiNode destructor)
    BSTArrayBase childCount;         // 130
    BSSpinLock childrenLock;    // 138
};

// src: RTTI
class BSFadeNode : public NiNode {
public:
    virtual ~BSFadeNode() throw();

    float currentFade;                                     // 140
    float currentDecalFade;                                // 144
    void* culler;                                          // 148
    HeapArray geometry;                                    // 150
    BSFadeNode_FlattenedGeometryDataArray flattenedData;   // 168
    AlignedHeapArray flattenedGeometry;                    // 180
};

// src: RTTI (class); the destructor releases the fade data before the member arrays
BSFadeNode::~BSFadeNode() throw()
{
    FUN_1427d28d0(this);
}
}   // namespace f4m_1427d0a00

// @f4 0x1427d0ab0
namespace f4m_1427d0ab0 {
// The block of settings this routine resets.  src: reasoned name
struct Settings {
    char pad000[0x108];
    volatile uint64_t flags;  // +0x108
    char pad110[0x0c];
    uint8_t option;       // +0x11c
    uint8_t category;     // +0x11d
    uint8_t mode;         // +0x11e
    uint8_t bitMask;      // +0x11f
    char pad120[0x1c];
    float ratio;          // +0x13c
    char pad140[0x58];
    float limitA;         // +0x198
    float limitB;         // +0x19c
    float factorX;        // +0x1a0
    float factorY;        // +0x1a4
    void* referenceA;     // +0x1a8
    uint32_t count;       // +0x1b0
    float rate;           // +0x1b4
    void* referenceB;     // +0x1b8
};

extern "C" uint8_t DAT_1438c4e44;
extern "C" uint8_t DAT_1438c4fc0;

// Puts the settings back to their defaults, taking the two global flags into
// account.  src: reasoned name
void ResetSettingsDefaults(Settings* self)
{
    self->limitA = FLT_MAX;
    self->limitB = FLT_MAX;
    self->option = 0;

    if (DAT_1438c4e44 != 0) {
        self->factorX = 0.0f;
        self->factorY = 0.0f;
        self->flags &= ~0x2000000000ULL;
        self->mode = (DAT_1438c4fc0 != 0) ? 3 : 1;
    } else {
        self->factorY = 1.0f;
        self->factorX = 1.0f;
        self->flags |= 0x2000000000ULL;
        self->mode = 3;
    }

    self->referenceA = 0;
    self->flags &= ~(0x2000000000000ULL | 0x8000ULL);
    self->referenceB = 0;
    self->ratio = 1.0f;
    self->bitMask = 0xf;
    self->category = 2;
    self->count = 0;
    self->rate = 1.0f;
    self->flags |= 0x100000000ULL | 0x4000ULL;
}
}   // namespace f4m_1427d0ab0
