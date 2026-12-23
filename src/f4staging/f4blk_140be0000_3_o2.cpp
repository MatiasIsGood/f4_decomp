// src/f4staging/f4blk_140be0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x140be3200
namespace f4m_140be3200 {
extern uint8_t DAT_142d27ce8[];
void FUN_1420f0490(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t *
FUN_140be3200(uint64_t *argument1,int64_t argument2,uint64_t *argument3,uint64_t argument4,
             uint64_t argument5)

{
  int64_t value1;
  
  value1 = argument2;
  if (argument2 != 0) {
    value1 = argument2 + 0x28;
  }
  FUN_1420f0490((uint64_t)(argument1),(uint64_t)(value1),(uint64_t)(argument4),(uint64_t)(argument5));
  *argument1 = (uint64_t)DAT_142d27ce8;
  argument1[4] = *argument3;
  argument1[5] = argument3[1];
  argument1[6] = argument2;
  return argument1;
}
}   // namespace f4m_140be3200

// @f4 0x140be3270
namespace f4m_140be3270 {
void FUN_141b10d00(void*);

void* FUN_140be3270(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140be3270

// @f4 0x140be32a0
namespace f4m_140be32a0 {
void FUN_140be2c50(void* apThis);

void* FUN_140be32a0(void* apThis)
{
	FUN_140be2c50(apThis);
	return apThis;
}
}   // namespace f4m_140be32a0

// @f4 0x140be32c0
namespace f4m_140be32c0 {
void FUN_141b10d00(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140be32c0(char* arg0)
{
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    FUN_141b10d00((arg0 + 0xB0));
    return arg0;
}
}   // namespace f4m_140be32c0

// @f4 0x140be32f0
namespace f4m_140be32f0 {
void FUN_141b10d00(char*);
void FUN_141b10d50(char*, void*, uint32_t, uint32_t);
extern char DAT_142d28068[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140be32f0(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    FUN_141b10d00((arg0 + 0xB88));
    out1.f0 = DAT_142d28068;
    out1.f8 = arg0;
    FUN_141b10d50((arg0 + 0xB88), &out1, arg1, 0xB8);
    return arg0;
}
}   // namespace f4m_140be32f0

// @f4 0x140be3360
namespace f4m_140be3360 {
void FUN_141b10d00(char*);
void FUN_141b10d50(char*, void*, uint32_t, uint32_t);
extern char DAT_142d19240[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140be3360(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    FUN_141b10d00((arg0 + 0x88));
    out1.f0 = DAT_142d19240;
    out1.f8 = arg0;
    FUN_141b10d50((arg0 + 0x88), &out1, arg1, 8);
    return arg0;
}
}   // namespace f4m_140be3360

// @f4 0x140be33d0
namespace f4m_140be33d0 {
void FUN_141b10d00(char*);
void FUN_141b10d50(char*, void*, uint32_t, uint32_t);
extern char DAT_142d28018[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140be33d0(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    FUN_141b10d00((arg0 + 0x388));
    out1.f0 = DAT_142d28018;
    out1.f8 = arg0;
    FUN_141b10d50((arg0 + 0x388), &out1, arg1, 0x38);
    return arg0;
}
}   // namespace f4m_140be33d0

// @f4 0x140be3440
namespace f4m_140be3440 {
void FUN_141b10d00(char*);
void FUN_141b10d50(char*, void*, uint32_t, uint32_t);
extern char DAT_142d28090[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140be3440(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    FUN_141b10d00((arg0 + 0x28));
    out1.f0 = DAT_142d28090;
    out1.f8 = arg0;
    FUN_141b10d50((arg0 + 0x28), &out1, arg1, 1);
    return arg0;
}
}   // namespace f4m_140be3440

// @f4 0x140be3620
namespace f4m_140be3620 {
extern unsigned char DAT_143782c10[];
extern void* DAT_1458d0898;
extern unsigned char DAT_145a66dd0[];

void FUN_140be6330();
void* FUN_1420419c0(void*);
void FUN_142043cf0(void*, void*, void (*)(), void*);

void* FUN_140be3620(void* object, void* object2)
{
    if (DAT_1458d0898 == 0) {
        DAT_1458d0898 = FUN_1420419c0(DAT_145a66dd0);
    }
    FUN_142043cf0(DAT_1458d0898, DAT_143782c10, FUN_140be6330, object2);
    return object;
}
}   // namespace f4m_140be3620

// @f4 0x140be3750
namespace f4m_140be3750 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140be3750(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        long value3 = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x28)));
    }
    *reinterpret_cast<char**>(arg0) = value2;
    char* value4 = *reinterpret_cast<char**>((arg1 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x8)) = value4;
    char* value5 = *reinterpret_cast<char**>((arg1 + 0x10));
    *reinterpret_cast<char**>((arg0 + 0x10)) = value5;
    char* value6 = *reinterpret_cast<char**>((arg1 + 0x10));
    if (value6 != 0) {
        long value7 = _InterlockedIncrement(reinterpret_cast<long*>((value6 + 0x8)));
    }
    *reinterpret_cast<char**>((arg0 + 0x10)) = value6;
    uint32_t value8 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
    *reinterpret_cast<uint32_t*>((arg0 + 0x18)) = value8;
    uint32_t value9 = *reinterpret_cast<uint32_t*>((arg1 + 0x1C));
    *reinterpret_cast<uint32_t*>((arg0 + 0x1C)) = value9;
    uint32_t value10 = *reinterpret_cast<uint32_t*>((arg1 + 0x20));
    *reinterpret_cast<uint32_t*>((arg0 + 0x20)) = value10;
    uint32_t value11 = *reinterpret_cast<uint32_t*>((arg1 + 0x24));
    *reinterpret_cast<uint32_t*>((arg0 + 0x24)) = value11;
    uint32_t value12 = *reinterpret_cast<uint32_t*>((arg1 + 0x28));
    *reinterpret_cast<uint32_t*>((arg0 + 0x28)) = value12;
    uint32_t value13 = *reinterpret_cast<uint32_t*>((arg1 + 0x2C));
    *reinterpret_cast<uint32_t*>((arg0 + 0x2C)) = value13;
    uint8_t value14 = *reinterpret_cast<uint8_t*>((arg1 + 0x30));
    *reinterpret_cast<uint8_t*>((arg0 + 0x30)) = value14;
    uint8_t value15 = *reinterpret_cast<uint8_t*>((arg1 + 0x31));
    *reinterpret_cast<uint8_t*>((arg0 + 0x31)) = value15;
    return arg0;
}
}   // namespace f4m_140be3750

// @f4 0x140be3c20
namespace f4m_140be3c20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    int m20; // +0x20
    uint8_t pad24[0x4];
    unsigned int m28; // +0x28
    uint8_t pad2c[0x44];
    unsigned char m70; // +0x70
};

extern unsigned char DAT_142d1a078[];
extern unsigned char DAT_142d276b0[];
void FUN_141b10d00(void*);
void FUN_141b41d40(void*, int);
void FUN_1420502b0(void*);

void* FUN_140be3c20(Object* apArg1)
{
    FUN_1420502b0(apArg1);
    apArg1->m0 = DAT_142d1a078;
    FUN_141b41d40(&apArg1->m18, 0);
    apArg1->m20 = 2;
    (&apArg1->m0)[0] = DAT_142d276b0;
    apArg1->m28 = 0x80000000;
    FUN_141b10d00(&apArg1->m70);
    return apArg1;
}
}   // namespace f4m_140be3c20

// @f4 0x140be3cc0
namespace f4m_140be3cc0 {
void FUN_141b41ca0(char*);
void FUN_14210cf40(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140be3cc0(char* arg0)
{
    FUN_14210cf40(arg0);
    FUN_141b41ca0((arg0 + 0x110));
    *reinterpret_cast<uint32_t*>((arg0 + 0x118)) = 0x0;
    *reinterpret_cast<uint8_t*>((arg0 + 0x11C)) = 0x0;
    return arg0;
}
}   // namespace f4m_140be3cc0

// @f4 0x140be3e30
namespace f4m_140be3e30 {
struct BSTTupleFloatBool;  // BSTTuple<float,bool>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSTTuple<float,bool>, BSScrapArrayAllocator>
struct BSTTupleFloatBoolArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140be3e30();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleFloatBoolArrayScrap::FUN_140be3e30()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140be3e30

// @f4 0x140be3e60
namespace f4m_140be3e60 {
struct BSTTupleTESObjectREFRBGSBodyPart;  // BSTTuple<TESObjectREFR*,BGSBodyPart*>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSTTuple<TESObjectREFR*,BGSBodyPart*>, BSScrapArrayAllocator>
struct BSTTupleTESObjectREFRBGSBodyPartArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140be3e60();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleTESObjectREFRBGSBodyPartArrayScrap::FUN_140be3e60()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140be3e60

// @f4 0x140be3e90
namespace f4m_140be3e90 {
// Destructor of a small-buffer array: frees its storage when it has any, clears the count, then runs the
// BSTArrayBase destructor. The top bit of the first field selects the inline storage at +8.
// src: reasoned name unknown; kept as the placeholder.

struct SmallArray140be3e90 {
    uint32_t flags;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[0x40];
    } storage;
    BSTArrayBase base;
};

void FUN_141b11be0(SmallArray140be3e90* array);   // frees the storage
void FUN_141b10fc0(BSTArrayBase* base);           // BSTArrayBase's destructor

void FUN_140be3e90(SmallArray140be3e90* array)
{
    void* data = (array->flags & 0x80000000) ? static_cast<void*>(array->storage.local) : array->storage.heap;
    if (data) {
        FUN_141b11be0(array);
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
}
}   // namespace f4m_140be3e90

// @f4 0x140be3ed0
namespace f4m_140be3ed0 {
struct ScrapArrayAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

struct ScrapArrayStorage {
    ScrapArrayAllocator allocator;
    BSTArrayBase elements;
};

void FUN_141b114b0(ScrapArrayAllocator* allocator);
void FUN_141b10fc0(BSTArrayBase* elements);

// src: reasoned name from releasing the scrap allocation and destroying the array base.
void DestroyScrapArrayStorage(ScrapArrayStorage* array)
{
    if (array->allocator.data) {
        FUN_141b114b0(&array->allocator);
        array->elements.size = 0;
    }
    FUN_141b10fc0(&array->elements);
}
}   // namespace f4m_140be3ed0

// @f4 0x140be3f00
namespace f4m_140be3f00 {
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

    void FUN_140be3f00();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140be3f00()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140be3f00

// @f4 0x140be3f30
namespace f4m_140be3f30 {
struct Object
{
    uint8_t unknown000[0xb0];
    uint8_t unknown0b0;
};

void FUN_140be5f20(Object* object, bool flag);
void FUN_141b10fc0(uint8_t* field);

void FUN_140be3f30(Object* object)
{
    FUN_140be5f20(object, true);
    FUN_141b10fc0(&object->unknown0b0);
}
}   // namespace f4m_140be3f30

// @f4 0x140be3f60
namespace f4m_140be3f60 {
void FUN_140be5fe0(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_140be3f60(void* apArg1)
{
    FUN_140be5fe0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_140be3f60

// @f4 0x140be3f90
namespace f4m_140be3f90 {
struct VATSMenuPrivate_TargetHeading;  // VATSMenuPrivate::TargetHeading
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<VATSMenuPrivate::TargetHeading, BSTArrayHeapAllocator>
struct VATSMenuPrivate_TargetHeadingArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140be3f90();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void VATSMenuPrivate_TargetHeadingArray::FUN_140be3f90()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140be3f90

// @f4 0x140be3fd0
namespace f4m_140be3fd0 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0xb78];
    uint32_t value;
};

void FUN_140be6580(Object* object, int zero, uint32_t value);
void FUN_141b11be0(Object* object);
void FUN_141b10fc0(uint32_t* value);

void FUN_140be3fd0(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        FUN_140be6580(object, 0, object->value);
        FUN_141b11be0(object);
        object->value = 0;
    }
    FUN_141b10fc0(&object->value);
}
}   // namespace f4m_140be3fd0
