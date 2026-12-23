// src/f4staging/f4blk_1417c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>

// @f4 0x1417cb140
namespace f4m_1417cb140 {
// src: PC_PDB_2019 0x1417cb140
// hkDataWorldDict::renameClass, Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp

typedef unsigned long long hkUint64;

class hkDataClassImpl {
public:
    virtual void unk00();
    virtual void unk08();
    virtual const char* getName() const;
};

class hkDataClass {
public:
    const char* getName() const { return m_impl->getName(); }

    hkDataClassImpl* m_impl;
};

class ObjectTracker;

class hkTypeManager {
public:
    void* unk00;
};

class hkDataWorldDict {
public:
    virtual void renameClass(hkDataClass& klass, char const* newName);

    void* m_unk08;
    ObjectTracker* m_tracker;
    void* m_allocator;
    hkTypeManager m_typeManager;
};

class ObjectTracker {
public:
    void* m_unk00;
    void* m_unk08;
    void* m_unk10;
    void* m_unk18;
    void* m_unk20;
    void* m_unk28;
    void* m_unk30;
    void* m_unk38;
    void* m_unk40;
    void* m_unk48;
    void* m_unk50;
    void* m_unk58;
    void* m_unk60;
    void* m_unk68;
    void* m_unk70;
    hkUint64 m_nameMap;
};

hkUint64 FUN_1417c8e30(void const* map, hkUint64 key, hkUint64 def);
void FUN_1417c8ee0(void* map, hkUint64 key, hkUint64 value);
char* FUN_141654fb0(char const* string);
void* FUN_1419365d0(void const* typeManager, char const* name);
void FUN_141936170(void* typeManager, char const* oldName, char const* newName);
void FUN_1417d6800(ObjectTracker* tracker, char const* oldName, char const* newName);

void hkDataWorldDict::renameClass(hkDataClass& klass, char const* newName)
{
    char const* const oldName = klass.getName();
    ObjectTracker* tracker = m_tracker;
    char const* current;

    if (oldName)
    {
        current = (char const*)FUN_1417c8e30(&tracker->m_nameMap, (hkUint64)oldName, 0);
        if (!current)
        {
            current = FUN_141654fb0(oldName);
            FUN_1417c8ee0(&tracker->m_nameMap, (hkUint64)current, (hkUint64)current);
        }
    }
    else
    {
        current = 0;
    }

    if (FUN_1419365d0(&m_typeManager, current))
    {
        FUN_141936170(&m_typeManager, current, newName);
    }

    FUN_1417d6800(m_tracker, current, newName);
}
}   // namespace f4m_1417cb140

// @f4 0x1417cb200
namespace f4m_1417cb200 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0(int);
    virtual void vf1();
    virtual void* vf2(Object*);
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};

void FUN_1417d8500(void*, void*);
void FUN_1419363c0(void*, void*);
void* FUN_1419365d0(void*, void*);

void FUN_1417cb200(Object3* apArg1, Object* apArg2)
{
    void* result = apArg2->m0->vf2(apArg2);
    void* result2 = FUN_1419365d0(&apArg1->m20, result);
    if (result2 != 0)
    {
        FUN_1419363c0(&apArg1->m20, result2);
    }
    Object2* value4 = apArg2->m0;
    apArg2->m0 = 0;
    FUN_1417d8500(apArg1->m10, value4);
    if (--value4->mc == 0)
    {
        value4->vf0(1);
    }
}
}   // namespace f4m_1417cb200

// @f4 0x1417cb280
namespace f4m_1417cb280 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};


void* FUN_1417cb280(void* apArg1, Object* apArg2, int apArg3)
{
    void* value = apArg2->m0;
    apArg2->m0->m20 = apArg3;
    return value;
}
}   // namespace f4m_1417cb280

// @f4 0x1417cb290
namespace f4m_1417cb290 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(Object*, void*);
    uint8_t pad8[0x20];
    Object5* m28; // +0x28
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object5
{
    virtual void vf0(int);
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object6
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_1417d6760(void*, void*, void*);

void FUN_1417cb290(Object6* apArg1, Object* apArg2, Object3* apArg3)
{
    void* result = apArg2->m0->vf4(apArg2, apArg3);
    void* value4 = apArg3->m0;
    Object2* value5 = apArg2->m0;
    if (apArg3->m0 != 0)
    {
        void* value2 = apArg3->m0;
        void* value3 = apArg2->m0;
        ++apArg3->m0->mc;
        value4 = value2;
        value5 = (Object2*)value3;
    }
    if (value5->m28 != 0)
    {
        Object5* value6 = value5->m28;
        if (--value5->m28->mc == 0)
        {
            value6->vf0(1);
        }
    }
    value5->m28 = (Object5*)value4;
    FUN_1417d6760(apArg1->m10, result, apArg2->m0);
}
}   // namespace f4m_1417cb290

// @f4 0x1417cb320
namespace f4m_1417cb320 {
struct Result_1417cb320
{
    uint64_t unk00;                       
};

struct LookupContainer_1417cb320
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
};

struct Outer_1417cb320
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    LookupContainer_1417cb320* unk10;     
};

struct TargetObject_1417cb320
{
    virtual void unk00() = 0;                  
    virtual void unk08() = 0;                  
    virtual void unk10() = 0;                  
    virtual void unk18() = 0;                  
    virtual void unk20() = 0;                  
    virtual void unk28() = 0;                  
    virtual void unk30() = 0;                  
    virtual void unk38() = 0;                  
    virtual int unk40(void* arg) = 0;          
};

struct LocalValue_1417cb320
{
    uint64_t value;                       
};

Result_1417cb320* FUN_1417c8e30(uint64_t* entry, void* arg, int flags);
Result_1417cb320* FUN_141654fb0(void* arg);
void FUN_1417c8ee0(uint64_t* entry, Result_1417cb320* first, Result_1417cb320* second);
void FUN_1417d60a0(TargetObject_1417cb320* object, LocalValue_1417cb320* local, Result_1417cb320* result);
void FUN_1417d1b70(TargetObject_1417cb320* object, Result_1417cb320* result, void* arg4, void* arg5);

void FUN_1417cb320(Outer_1417cb320* outer, TargetObject_1417cb320** objectHolder, void* arg3, void* arg4, void* arg5)
{
    TargetObject_1417cb320* object = *objectHolder;
    LookupContainer_1417cb320* container = outer->unk10;
    Result_1417cb320* result;

    if (arg3 != 0) {
        result = FUN_1417c8e30(&container->unk78, arg3, 0);
        if (result == nullptr) {
            result = FUN_141654fb0(arg3);
            FUN_1417c8ee0(&container->unk78, result, result);
        }
    } else {
        result = nullptr;
    }

    if (object->unk40(arg3) != -1) {
        LocalValue_1417cb320 local;
        FUN_1417d60a0(object, &local, result);
    }

    FUN_1417d1b70(object, result, arg4, arg5);
}
}   // namespace f4m_1417cb320

// @f4 0x1417cb9f0
namespace f4m_1417cb9f0 {
struct Object_1417cb9f0;
struct Object2_1417cb9f0;
struct Object3_1417cb9f0;
struct Object4_1417cb9f0;
struct Object5_1417cb9f0;

struct Object_1417cb9f0
{
    void* m0; // +0x0
};

struct Object2_1417cb9f0
{
    uint8_t pad0[0x10];
    Object3_1417cb9f0* m10; // +0x10
};

struct Object3_1417cb9f0
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

struct Object4_1417cb9f0
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    int m48; // +0x48
};

struct Object5_1417cb9f0
{
    void* m0; // +0x0
};

void* FUN_141654fb0(void*);
void* FUN_1417c8e30(void*, void*, int, void*);
void* FUN_1417c8ee0(void*, void*, void*);

void* FUN_1417cb9f0(Object2_1417cb9f0* apArg1, Object_1417cb9f0* apArg2, void* apArg3, void* apArg4)
{
    Object3_1417cb9f0* tracker = apArg1->m10;
    void* arg2Value = (&apArg2->m0)[0];
    void* result2;
    void* value7;
    void* result;
    Object4_1417cb9f0* value11;
    void* value19;
    void* value10;
    if (apArg3)
    {
        result = FUN_1417c8e30(&tracker->m78, apArg3, 0, apArg4);
        if (result != 0)
        {
            value10 = result;
            value11 = (Object4_1417cb9f0*)arg2Value;
            goto L_61;
        }
        result2 = FUN_141654fb0(apArg3);
        FUN_1417c8ee0(&tracker->m78, result2, result2);
        value7 = result2;
    }
    else
    {
        value7 = 0;
    }
    value10 = value7;
    value11 = (Object4_1417cb9f0*)arg2Value;
    L_61: ;
    int value18;
    for (value18 = value11->m48 - 1; value18 >= 0; --value18)
    {
        if (*(void**)((uint8_t*)value11->m40 + ((__int64)value18 << 5)) == value10)
            goto L_93;
    }
    value18 = -1;
    L_93: ;
    value19 = (&value11->m40)[0];
    (*(void**)((uint8_t*)value11->m40 + ((__int64)value18 << 5) + 0x18)) = apArg4;
    return value19;
}
}   // namespace f4m_1417cb9f0

// @f4 0x1417cbab0
namespace f4m_1417cbab0 {
int64_t * FUN_1417cbab0(uint64_t argument1,int64_t *argument2,int64_t *argument3)
{
  int64_t value1;

  value1 = *argument3;
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace f4m_1417cbab0

// @f4 0x1417cbad0
namespace f4m_1417cbad0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_1417d68f0(void*, void*, void*);

void FUN_1417cbad0(Object3* apArg1, Object2* apArg2, Object* apArg3)
{
    FUN_1417d68f0(apArg1->m10, apArg2->m0, apArg3->m0);
}
}   // namespace f4m_1417cbad0

// @f4 0x1417cbaf0
namespace f4m_1417cbaf0 {
struct OutArray_1417cbaf0 {
    void* data;
    int size;
    int capacity;
};

// src: PC_PDB_2019 0x1417cbaf0 (hkDataWorldDict::findObjectsByExactClass; name unverified)
extern "C" void FUN_1417d39b0(void* tracker, const char* className, int a, int b, OutArray_1417cbaf0* out);

void FUN_1417cbaf0(void* self, const char* className, OutArray_1417cbaf0* out)
{
    void* tracker = *(void**)((char*)self + 0x10);
    out->size = 0;
    FUN_1417d39b0(tracker, className, 1, 1, out);
}
}   // namespace f4m_1417cbaf0

// @f4 0x1417cbb20
namespace f4m_1417cbb20 {
struct ObjectTracker {
    unsigned long long opaque;
};

struct DataArray {
    void* data;   // +0x00
    int count;    // +0x08
};

struct DataWorldDict {
    unsigned long long pad00;  // +0x00
    unsigned long long pad08;  // +0x08
    ObjectTracker* m_tracker;  // +0x10
};

extern void FUN_1417d39b0(ObjectTracker* tracker, const char* className,
                          int zero, int one, DataArray* objectsOut);

// src: PC_PDB_2019 0x1417cbb20
void FUN_1417cbb20(const DataWorldDict* self, const char* className,
                   DataArray* objectsOut)
{
    ObjectTracker* tracker = self->m_tracker;
    DataArray* out = objectsOut;
    out->count = 0;
    FUN_1417d39b0(tracker, className, 0, 1, out);
}
}   // namespace f4m_1417cbb20

// @f4 0x1417cbb50
namespace f4m_1417cbb50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Creates the dictionary-world array implementation that stores elements of a given type.

extern unsigned long DAT_145b02960;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
};

// Per-thread allocator set: the stack allocator object, then the temp and heap allocators.
struct hkMemoryRouter
{
    char stackAllocator[0x50];
    hkMemoryAllocator* temp;
    hkMemoryAllocator* heap;
};

inline void* AllocateBlock(int32_t numBytes)
{
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    return router->heap->BlockAlloc(numBytes);
}

enum SubType
{
    kSubType_Void = 0,
    kSubType_Invalid = 1,
    kSubType_Byte = 2,
    kSubType_Real = 3,
    kSubType_Int = 4,
    kSubType_Cstring = 5,
    kSubType_Class = 6,
    kSubType_Pointer = 7,
    kSubType_Array = 8,
    kSubType_Tuple = 9
};

struct DataType
{
    int32_t subType;
    DataType* parent;
};

int32_t FUN_141935b60(const DataType* type);
const char* FUN_141935b80(const DataType* type);

class hkDataClassImpl;
class hkDataObjectImpl;

class hkDataWorldDict
{
public:
    virtual ~hkDataWorldDict();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual hkDataClassImpl* FindClass(const char* name);
};

template <typename T>
struct hkArray
{
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    hkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}
};

class hkDataRefCounted
{
public:
    hkDataRefCounted() : memSizeAndRefCount(0xffff0000), externalCount(0) {}
    virtual ~hkDataRefCounted();

    uint32_t memSizeAndRefCount;
    int32_t externalCount;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void SetSize(int32_t size);
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void SetArray(int32_t index, hkDataArrayImpl* value);
};

template <typename T>
struct BasicArrayImplementation : public hkDataArrayImpl
{
    BasicArrayImplementation(hkDataWorldDict* world, const DataType* type) : world(world), type(type) {}

    hkArray<T> values;
    hkDataWorldDict* world;
    const DataType* type;
};

struct ArrayArrayImplementation : public BasicArrayImplementation<hkDataArrayImpl*>
{
    ArrayArrayImplementation(hkDataWorldDict* world, const DataType* type) : BasicArrayImplementation(world, type) {}
};

struct ByteArrayImplementation : public BasicArrayImplementation<unsigned char>
{
    ByteArrayImplementation(hkDataWorldDict* world, const DataType* type) : BasicArrayImplementation(world, type) {}
};

struct RealArrayImplementation : public BasicArrayImplementation<float>
{
    RealArrayImplementation(hkDataWorldDict* world, const DataType* type) : BasicArrayImplementation(world, type) {}
};

struct CstringArrayImplementation : public BasicArrayImplementation<char*>
{
    CstringArrayImplementation(hkDataWorldDict* world, const DataType* type) : BasicArrayImplementation(world, type) {}
};

struct PointerArrayImplementation : public BasicArrayImplementation<hkDataObjectImpl*>
{
    PointerArrayImplementation(hkDataWorldDict* world, const DataType* type) : BasicArrayImplementation(world, type) {}
};

struct VecArrayImplementation : public hkDataArrayImpl
{
    VecArrayImplementation(hkDataWorldDict* world, const DataType* type) : world(world), type(type) {}

    hkArray<float> values;
    hkDataWorldDict* world;
    const DataType* type;
};

struct VariableIntArrayImplementation : public hkDataArrayImpl
{
    VariableIntArrayImplementation(hkDataWorldDict* world) : world(world), lastIndex(0), wide(false) {}

    hkDataWorldDict* world;
    int32_t lastIndex;
    hkArray<int32_t> narrowValues;
    hkArray<int64_t> wideValues;
    bool wide;
};

hkDataArrayImpl* FUN_1417cd4e0(void* memory, hkDataWorldDict* world, hkDataArrayImpl* elements, int32_t tupleSize);
hkDataArrayImpl* FUN_1417cd830(void* memory, hkDataWorldDict* world, const DataType* type, hkDataClassImpl* klass,
                               int32_t size);

hkDataArrayImpl* FUN_1417cbb50(hkDataWorldDict* world, const DataType* type, int32_t size)
{
    switch (type->subType)
    {
    case kSubType_Array:
    {
        void* memory = AllocateBlock(sizeof(ArrayArrayImplementation));
        ArrayArrayImplementation* arrays = memory ? new (memory) ArrayArrayImplementation(world, type) : 0;
        arrays->SetSize(size);
        for (int32_t i = 0; i < size; ++i)
        {
            hkDataArrayImpl* element = FUN_1417cbb50(world, type->parent, 0);
            arrays->SetArray(i, element);
        }
        return arrays;
    }
    case kSubType_Tuple:
    {
        const DataType* elementType = type->parent;
        if (elementType->subType == kSubType_Real)
        {
            void* memory = AllocateBlock(sizeof(VecArrayImplementation));
            return memory ? new (memory) VecArrayImplementation(world, type) : 0;
        }
        hkDataArrayImpl* elements = FUN_1417cbb50(world, elementType, 0);
        void* memory = AllocateBlock(0x30);
        return memory ? FUN_1417cd4e0(memory, world, elements, FUN_141935b60(type)) : 0;
    }
    case kSubType_Int:
    {
        void* memory = AllocateBlock(sizeof(VariableIntArrayImplementation));
        return memory ? new (memory) VariableIntArrayImplementation(world) : 0;
    }
    case kSubType_Cstring:
    {
        void* memory = AllocateBlock(sizeof(CstringArrayImplementation));
        return memory ? new (memory) CstringArrayImplementation(world, type) : 0;
    }
    case kSubType_Real:
    {
        void* memory = AllocateBlock(sizeof(RealArrayImplementation));
        return memory ? new (memory) RealArrayImplementation(world, type) : 0;
    }
    case kSubType_Byte:
    {
        void* memory = AllocateBlock(sizeof(ByteArrayImplementation));
        return memory ? new (memory) ByteArrayImplementation(world, type) : 0;
    }
    case kSubType_Pointer:
    {
        const DataType* targetType = type->parent;
        if (FUN_141935b80(targetType) && !world->FindClass(FUN_141935b80(targetType)))
            return 0;
        void* memory = AllocateBlock(sizeof(PointerArrayImplementation));
        return memory ? new (memory) PointerArrayImplementation(world, type) : 0;
    }
    case kSubType_Class:
    {
        hkDataClassImpl* klass = world->FindClass(FUN_141935b80(type));
        if (!klass)
            return 0;
        void* memory = AllocateBlock(0x40);
        return memory ? FUN_1417cd830(memory, world, type, klass, size) : 0;
    }
    }
    return 0;
}
}   // namespace f4m_1417cbb50

// @f4 0x1417cbf70
namespace f4m_1417cbf70 {
uint64_t FUN_1417cbf70(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    if (!(static_cast<int32_t>(value1) < static_cast<int32_t>(static_cast<uint32_t>(arg2)))) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        return value2;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_1417cbf70
