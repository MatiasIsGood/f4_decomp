// src/f4staging/f4blk_1417d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1417db000
namespace f4m_1417db000 {
// src: PC_PDB_2019 0x1417db000
// hkDataObjectNative::isValid

class hkClass
{
public:
    int getNumMembers() const;
};

struct hkClassAccessor
{
    void* m_pObject;            // 0x00
    const hkClass* m_pClass;    // 0x08
};

class hkDataObjectNative
{
public:
    virtual unsigned int reservedSlot();
    virtual unsigned int isValid(int it) const;

private:
    unsigned char m_state[0x08];    // 0x08
    hkClassAccessor m_object;       // 0x10
    unsigned char m_tail[0x10];     // 0x20
};

unsigned int hkDataObjectNative::isValid(int it) const
{
    return static_cast<unsigned int>(it < m_object.m_pClass->getNumMembers());
}
}   // namespace f4m_1417db000

// @f4 0x1417db020
namespace f4m_1417db020 {
void FUN_141938940(void*, void*);

void* FUN_1417db020(void* apArg1, void* apArg2)
{
    FUN_141938940(apArg2, apArg1);
    return apArg2;
}
}   // namespace f4m_1417db020

// @f4 0x1417db040
namespace f4m_1417db040 {
extern void FUN_141938920(uint64_t, uint64_t);

uint64_t FUN_1417db040(uint64_t *argument1,uint64_t argument2)
{
  FUN_141938920((uint64_t)(argument2), (uint64_t)(*argument1));
  return argument2;
}
}   // namespace f4m_1417db040

// @f4 0x1417db060
namespace f4m_1417db060 {
// FUN_1417db060: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4c8;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4c8;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_1417db060(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1417db060(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1417db060(const uint64_t& t);
}   // namespace f4m_1417db060

// @f4 0x1417db0c0
namespace f4m_1417db0c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
    uint8_t pad38[0x10];
    void* m48; // +0x48
};

void* FUN_141932fb0(void*, int, void*, int);

void FUN_1417db0c0(Object* apArg1, int apArg2)
{
    apArg1->m18 = FUN_141932fb0(apArg1->m48, apArg1->m28, apArg1->m30, apArg2);
}
}   // namespace f4m_1417db0c0

// @f4 0x1417db0f0
namespace f4m_1417db0f0 {
struct FormatInfo_1417db0f0 {
    int16_t unk00;
    int16_t unk02;
    int16_t unk04;
    int16_t unk06;
    int16_t unk08;
    int16_t unk0a;
    int16_t unk0c;
    int16_t unk0e;
    int16_t elementSize;
};

struct Object_1417db0f0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(int count);
    char unk08pad[0x10];
    void* buffer;
    char unk20pad[0x08];
    int state;
};
uint16_t* FUN_1417c5180(uint32_t);
void FUN_1416550a0(void*, const uint16_t*, int32_t);

void FUN_1417db0f0(Object_1417db0f0* object, void* source, int count)
{
    if (object->state == 3) {
        object->unk20(count);
        FormatInfo_1417db0f0* info = reinterpret_cast<FormatInfo_1417db0f0*>(FUN_1417c5180(3));
        FUN_1416550a0(object->buffer, reinterpret_cast<const uint16_t*>(source), info->elementSize * count);
    }
}
}   // namespace f4m_1417db0f0

// @f4 0x1417db150
namespace f4m_1417db150 {
// src: PC_PDB_2019 0x1417db150

class hkClassMember
{
public:
    enum Type
    {
        TYPE_VOID = 0,
        TYPE_BOOL,
        TYPE_CHAR
    };

    struct TypeProperties
    {
        char m_pad0[0x10];
        short m_size;
    };

    static const TypeProperties& getClassMemberTypeProperties(Type type);
};

// hkString::memSet at 0x1416550a0, called with the source bytes and a length.
void FUN_1416550a0(void* p, const void* source, int numBytes);

class hkDataArrayImpl
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void setSize(int n);

    void* m_owner;
};

class hkDataArrayNative : public hkDataArrayImpl
{
public:
    void* m_world;
    void* m_address;
    int m_arraySize;
    int m_elementStride;
    hkClassMember::Type m_nativeType;
    hkClassMember::Type m_nativeSubType;
    const void* m_class;
    void* m_dataType;
    int m_tupleCount;
    void* m_arrayObject;

    virtual void setAll(char const* v, int n);
};

void hkDataArrayNative::setAll(char const* v, int n)
{
    if (m_nativeType == hkClassMember::TYPE_CHAR)
    {
        setSize(n);
        FUN_1416550a0(m_address, v,
            hkClassMember::getClassMemberTypeProperties(hkClassMember::TYPE_CHAR).m_size * n);
    }
}
}   // namespace f4m_1417db150

// @f4 0x1417db1b0
namespace f4m_1417db1b0 {
struct hkClassMember
{
    enum Type
    {
        TYPE_VOID = 0,
        TYPE_BOOL = 1,
        TYPE_CHAR = 2,
        TYPE_INT8 = 3,
        TYPE_UINT8 = 4
    };
    struct TypeProperties
    {
        char pad[0x10];
        short m_size;
    };
    static const TypeProperties& getClassMemberTypeProperties(Type type);
};

void FUN_1416550a0(void* dst, const unsigned char* src, int n);

struct hkDataWorldNative;
struct hkClass;
namespace hkTypeManager { struct Type; }

class hkDataArrayImpl
{
public:
    unsigned int m_memSizeAndFlags;
    int m_referenceCount;

    virtual void dummy0();
    virtual void dummy1();
    virtual void dummy2();
    virtual void dummy3();
    virtual void setSize(int n);
    virtual void dummy5();
    virtual void dummy6();
    virtual void dummy7();
    virtual void dummy8();
    virtual void dummy9();
    virtual void dummy10();
    virtual void dummy11();
    virtual void dummy12();
    virtual void dummy13();
    virtual void dummy14();
    virtual void dummy15();
    virtual void dummy16();
    virtual void dummy17();
    virtual void dummy18();
    virtual void dummy19();
    virtual void dummy20();
    virtual void dummy21();
    virtual void dummy22();
    virtual void dummy23();
    virtual void dummy24();
    virtual void dummy25();
    virtual void dummy26();
    virtual void dummy27();
    virtual void dummy28();
    virtual void dummy29();
    virtual void dummy30();
    virtual void dummy31();
    virtual void dummy32();
    virtual void dummy33();
    virtual void dummy34();
    virtual void setAll(const unsigned char* v, int n);
};

class hkDataArrayNative : public hkDataArrayImpl
{
public:
    virtual void setAll(const unsigned char* v, int n);

    hkDataWorldNative* m_world;
    void* m_address;
    int m_arraySize;
    int m_elementStride;
    hkClassMember::Type m_nativeType;
    hkClassMember::Type m_nativeSubType;
    const hkClass* m_class;
    hkTypeManager::Type* m_dataType;
    int m_tupleCount;
    void* m_arrayObject;
};

// src: PC_PDB_2019 0x1417db1b0
void hkDataArrayNative::setAll(const unsigned char* v, int n)
{
    hkClassMember::Type type = hkClassMember::TYPE_UINT8;
    if (m_nativeType == hkClassMember::TYPE_BOOL)
    {
        type = hkClassMember::TYPE_BOOL;
    }
    else if (m_nativeType == hkClassMember::TYPE_CHAR)
    {
        type = hkClassMember::TYPE_CHAR;
    }
    if (type == m_nativeType)
    {
        setSize(n);
        FUN_1416550a0(m_address, v, hkClassMember::getClassMemberTypeProperties(type).m_size * n);
    }
}
}   // namespace f4m_1417db1b0

// @f4 0x1417db230
namespace f4m_1417db230 {
struct ItemContext_1417db230 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual uint16_t* unk20(uint32_t arg);
    char unk08pad[0x20];
    uint32_t type;            
    char unk2c[4];
    void* unk30;              
    void* receiver;           
};

struct ScaleData_1417db230 {
    char unk00[0x10];
    uint16_t scale;           
};

uint16_t* FUN_1417c5180(uint32_t index);
void FUN_1416550a0(void* receiver, const uint16_t* source, int32_t scale);

void FUN_1417db230(ItemContext_1417db230* context, const uint16_t* source, uint32_t factor)
{
    if (context->type == 5)
    {
        uint16_t* base = context->unk20(factor);
        uint16_t* scaled = FUN_1417c5180(5);
        FUN_1416550a0(*(void**)((char*)context + 0x18), source, (int32_t)*(int16_t*)((char*)scaled + 0x10) * (int32_t)factor);
    }
}
}   // namespace f4m_1417db230

// @f4 0x1417db290
namespace f4m_1417db290 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int, int);
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x10];
    short m10; // +0x10
};

void FUN_1416550a0(void*, void*, int);
Object2* FUN_1417c5180(int);

void FUN_1417db290(Object* apArg1, void* apArg2, int apArg3)
{
    if (apArg1->m28 == 6)
    {
        apArg1->vf4(apArg3, apArg3);
        FUN_1416550a0(apArg1->m18, apArg2, FUN_1417c5180(6)->m10 * apArg3);
    }
}
}   // namespace f4m_1417db290

// @f4 0x1417db2f0
namespace f4m_1417db2f0 {
struct FormatInfo_1417db2f0 {
    char unk00[0x10];
    int16_t elementSize;   
};

struct Vtable_1417db2f0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    int (*unk20)(void* self, int count);
};

struct Object_1417db2f0 {
    Vtable_1417db2f0* vtable;
    char unk08[0x10];
    void* buffer;
    uint64_t unk20;
    int unk28;
};
uint16_t* FUN_1417c5180(uint32_t);
void FUN_1416550a0(void*,const uint16_t*,int32_t);

void FUN_1417db2f0(Object_1417db2f0* object, void* src, int count)
{
    if (object->unk28 != 7)
        return;

    Vtable_1417db2f0* vtable = object->vtable;
    vtable->unk20(object, count);

    FormatInfo_1417db2f0* info = (FormatInfo_1417db2f0*)FUN_1417c5180(7);
    int size = info->elementSize * count;
    FUN_1416550a0(object->buffer, (const uint16_t*)src, size);
}
}   // namespace f4m_1417db2f0

// @f4 0x1417db350
namespace f4m_1417db350 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int);
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x10];
    short m10; // +0x10
};

void FUN_1416550a0(void*, void*, int);
Object2* FUN_1417c5180(int);

// src: PC_PDB_2019 names this hkDataArrayNative::setAll(const unsigned int*, int); that member name is already bound to
// another overload's address in the shared map, so the placeholder stays
void FUN_1417db350(Object* apArg1, void* apArg2, int apArg3)
{
    if (apArg1->m28 == 8)
    {
        apArg1->vf4(apArg3);
        FUN_1416550a0(apArg1->m18, apArg2, FUN_1417c5180(8)->m10 * apArg3);
    }
}
}   // namespace f4m_1417db350

// @f4 0x1417db3b0
namespace f4m_1417db3b0 {
struct Source_1417db3b0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual uint16_t* unk20(uint32_t value);
    char unk08pad[8];
    void* target;
};

struct Mesh_1417db3b0 {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int kind;
};
void FUN_1416550a0(void*,const uint16_t*,int32_t);
uint16_t* FUN_1417c5180(uint32_t);

void FUN_1417db3b0(Source_1417db3b0* source, void* target, uint32_t scale)
{
    Mesh_1417db3b0* mesh = (Mesh_1417db3b0*)source;
    if (mesh->kind == 0xb) {
        uint16_t* table = source->unk20(scale);
        void* lookup = FUN_1417c5180(0xb);
        FUN_1416550a0(*(void**)((char*)source + 0x18), (const uint16_t*)target, (int16_t)((uint16_t*)lookup)[8] * (int)scale);
    }
}
}   // namespace f4m_1417db3b0

// @f4 0x1417db410
namespace f4m_1417db410 {
struct hkClassMember
{
    enum Type
    {
        TYPE_VOID = 0,
        TYPE_BOOL = 1,
        TYPE_CHAR = 2,
        TYPE_INT8 = 3,
        TYPE_UINT8 = 4
    };
    struct TypeProperties
    {
        char pad[0x10];
        short m_size;
    };
    static const TypeProperties& getClassMemberTypeProperties(Type type);
};

void FUN_1416550a0(void* dst, const uint16_t* src, int32_t n);
struct hkBool { char m_bool; };

struct hkDataWorldNative;
struct hkClass;
namespace hkTypeManager { struct Type; }

class hkDataArrayImpl
{
public:
    unsigned int m_memSizeAndFlags;
    int m_referenceCount;

    virtual void dummy0();
    virtual void dummy1();
    virtual void dummy2();
    virtual void dummy3();
    virtual void setSize(int n);
    virtual void dummy5();
    virtual void dummy6();
    virtual void dummy7();
    virtual void dummy8();
    virtual void dummy9();
    virtual void dummy10();
    virtual void dummy11();
    virtual void dummy12();
    virtual void dummy13();
    virtual void dummy14();
    virtual void dummy15();
    virtual void dummy16();
    virtual void dummy17();
    virtual void dummy18();
    virtual void dummy19();
    virtual void dummy20();
    virtual void dummy21();
    virtual void dummy22();
    virtual void dummy23();
    virtual void dummy24();
    virtual void dummy25();
    virtual void dummy26();
    virtual void dummy27();
    virtual void dummy28();
    virtual void dummy29();
    virtual void dummy30();
    virtual void dummy31();
    virtual void dummy32();
    virtual void dummy33();
    virtual void dummy34();
    virtual void setAll(const hkBool* v, int n);
};

class hkDataArrayNative : public hkDataArrayImpl
{
public:
    virtual void setAll(const hkBool* v, int n);

    hkDataWorldNative* m_world;
    void* m_address;
    int m_arraySize;
    int m_elementStride;
    hkClassMember::Type m_nativeType;
    hkClassMember::Type m_nativeSubType;
    const hkClass* m_class;
    hkTypeManager::Type* m_dataType;
    int m_tupleCount;
    void* m_arrayObject;
};

// src: PC_PDB_2019 0x1417db410
void hkDataArrayNative::setAll(const hkBool* v, int n)
{
    if (m_nativeType == hkClassMember::TYPE_BOOL)
    {
        setSize(n);
        FUN_1416550a0(m_address, (const uint16_t*)v, hkClassMember::getClassMemberTypeProperties(hkClassMember::TYPE_BOOL).m_size * n);
    }
}
}   // namespace f4m_1417db410

// @f4 0x1417db470
namespace f4m_1417db470 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int);
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x10];
    short m10; // +0x10
};

void FUN_1416550a0(void*, void*, int);
Object2* FUN_1417c5180(int);

// src: PC_PDB_2019 names this hkDataArrayNative::setAll(const hkHalf*, int); that member name is already bound to
// another overload's address in the shared map, so the placeholder stays
void FUN_1417db470(Object* apArg1, void* apArg2, int apArg3)
{
    if (apArg1->m28 == 0x20)
    {
        apArg1->vf4(apArg3);
        FUN_1416550a0(apArg1->m18, apArg2, FUN_1417c5180(0x20)->m10 * apArg3);
    }
}
}   // namespace f4m_1417db470

// @f4 0x1417db4d0
namespace f4m_1417db4d0 {
struct Obj_1417db4d0 {
    virtual void unk00();                       
    virtual void unk08();                       
    virtual void unk10();                       
    virtual void unk18();                       
    virtual void unk20(uint32_t value);         
    char pad08[0x10];                           
    void* target;                               
    char pad20[0x08];                           
    uint32_t kind;                              
};

struct TypeInfo_1417db4d0 {
    char unk00[0x10];                           
    int16_t scale;                              
};
uint16_t* FUN_1417c5180(uint32_t);
void FUN_1416550a0(void*, const uint16_t*, int32_t);

void FUN_1417db4d0(Obj_1417db4d0* obj, void* context, uint32_t multiplier)
{
    if (obj->kind == 9) {
        obj->unk20(multiplier);
        TypeInfo_1417db4d0* info = reinterpret_cast<TypeInfo_1417db4d0*>(FUN_1417c5180(9));
        FUN_1416550a0(obj->target, reinterpret_cast<const uint16_t*>(context), (int32_t)info->scale * (int32_t)multiplier);
    }
}
}   // namespace f4m_1417db4d0

// @f4 0x1417db530
namespace f4m_1417db530 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int, int);
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x10];
    short m10; // +0x10
};

void FUN_1416550a0(void*, void*, int);
Object2* FUN_1417c5180(int);

void FUN_1417db530(Object* apArg1, void* apArg2, int apArg3)
{
    if (apArg1->m28 == 0xa)
    {
        apArg1->vf4(apArg3, apArg3);
        FUN_1416550a0(apArg1->m18, apArg2, FUN_1417c5180(0xa)->m10 * apArg3);
    }
}
}   // namespace f4m_1417db530

// @f4 0x1417db590
namespace f4m_1417db590 {
class hkDataArrayImpl;

// src: PC_PDB_2019 (hkDataArrayNative), 80 bytes
class hkDataArrayNative {
public:
    virtual void setArray(int index, hkDataArrayImpl* val);
};

// The base native array stores nothing.
// src: PC_PDB_2019 0x1417db590
void hkDataArrayNative::setArray(int index, hkDataArrayImpl* val)
{
}
}   // namespace f4m_1417db590

// @f4 0x1417db5a0
namespace f4m_1417db5a0 {
// src: PC_PDB_2019 0x1417db5a0

class hkClass;
class hkDataWorldNative;

namespace hkTypeManager
{
struct Type;
}

// The member kinds of the reflection classes.
class hkClassMember
{
public:
    enum Type
    {
        TYPE_VOID
    };
};

// A 16-bit floating point value.
class hkHalf
{
public:
    short m_value; // 0x00
};

// The reflection helpers that write one element of a native array.
class hkVariantDataUtil
{
public:
    static void setHalf(hkClassMember::Type type, void* p, hkHalf val);
};

class hkDataArrayNative
{
public:
    virtual void setHalf(int index, hkHalf val);

private:
    unsigned char unknown_08[8];      // 0x00: native array implementation state
    hkDataWorldNative* m_world;       // 0x10
    void* m_address;                  // 0x18
    int m_arraySize;                  // 0x20
    int m_elementStride;              // 0x24
    hkClassMember::Type m_nativeType; // 0x28
    hkClassMember::Type m_nativeSubType; // 0x2c
    const hkClass* m_class;           // 0x30
    hkTypeManager::Type* m_dataType;  // 0x38
    int m_tupleCount;                 // 0x40
    void* m_arrayObject;              // 0x48
};

// Writes the half at an index of the array with the array's own element kind.
void hkDataArrayNative::setHalf(int index, hkHalf val)
{
    hkVariantDataUtil::setHalf(m_nativeType, static_cast<char*>(m_address) + index * m_elementStride, val);
}
}   // namespace f4m_1417db5a0

// @f4 0x1417db5c0
namespace f4m_1417db5c0 {
extern void FUN_1419327c0(uint64_t, uint64_t);

void FUN_1417db5c0(int64_t argument1,int argument2)
{
  FUN_1419327c0((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace f4m_1417db5c0

// @f4 0x1417db5e0
namespace f4m_1417db5e0 {
extern void FUN_1419327c0(uint64_t, uint64_t, uint64_t);

void FUN_1417db5e0(int64_t argument1,int argument2,int argument3)
{
  FUN_1419327c0((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)), (uint64_t)((int64_t)argument3));
  return;
}
}   // namespace f4m_1417db5e0

// @f4 0x1417db600
namespace f4m_1417db600 {
extern void FUN_1419326c0(uint64_t, uint64_t);

void FUN_1417db600(int64_t argument1,int argument2)
{
  FUN_1419326c0((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace f4m_1417db600

// @f4 0x1417db620
namespace f4m_1417db620 {
// addr: 0x1417db620
// src: reasoned from the variant array resize call and member layout

struct Registry_1417db620;
struct Class_1417db620;

enum MemberType_1417db620
{
    MEMBERTYPE_VOID_1417db620 = 0
};

void* FUN_141932eb0(const Registry_1417db620* reg, void* arr, MemberType_1417db620 type, const Class_1417db620* cls, int size);

struct ArrayOwner_1417db620
{
    char pad00[0x20];
    const Registry_1417db620* registry;
};

class ArrayImpl_1417db620
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int getSize();

    void* unk08_;
    ArrayOwner_1417db620* owner;
    void* data;
    void* unk20_;
    MemberType_1417db620 type;
    const Class_1417db620* cls;
    void* unk38_;
    void* unk40_;
    void* arrayPtr;
};

void FUN_1417db620(ArrayImpl_1417db620* self, int size)
{
    if (size != self->getSize())
    {
        const Registry_1417db620* reg = self->owner->registry;
        self->data = FUN_141932eb0(reg, self->arrayPtr, self->type, self->cls, size);
    }
}
}   // namespace f4m_1417db620

// @f4 0x1417db670
namespace f4m_1417db670 {
extern void FUN_141932890(uint64_t, uint64_t);

void FUN_1417db670(int64_t argument1,int argument2)
{
  FUN_141932890((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace f4m_1417db670

// @f4 0x1417db690
namespace f4m_1417db690 {
class hkClass;
class hkDataWorldNative;

class hkClassMember
{
public:
    enum Type
    {
        TYPE_VOID = 0
    };
};

namespace hkTypeManager
{
    struct Type;
}

class hkVariantDataUtil
{
public:
    static void setReals(hkClassMember::Type type, int tupleSize, const float* src, void* dst, int numReals = -1);
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

class hkDataArrayImpl : public hkReferencedObject
{
public:
    virtual void setVec(int index, const float* val) = 0;
};

class hkDataArrayNative : public hkDataArrayImpl
{
public:
    virtual void setVec(int index, const float* val);

    hkDataWorldNative*  m_world;
    void*               m_address;
    int                 m_arraySize;
    int                 m_elementStride;
    hkClassMember::Type m_nativeType;
    hkClassMember::Type m_nativeSubType;
    const hkClass*      m_class;
    hkTypeManager::Type* m_dataType;
    int                 m_tupleCount;
    void*               m_arrayObject;
};

// src: PC_PDB_2019 0x1417db690
void hkDataArrayNative::setVec(int index, const float* val)
{
    void* addr = static_cast<char*>(m_address) + index * m_elementStride;
    hkVariantDataUtil::setReals(m_nativeType, m_tupleCount, val, addr);
}
}   // namespace f4m_1417db690

// @f4 0x1417db800
namespace f4m_1417db800 {
extern void* DAT_145b02b90;

void FUN_1417db840(void* self, void* value, uint32_t index);

struct Provider_1417db800
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void* unk28();
};

void FUN_1417db800(void* self, uint32_t index)
{
    Provider_1417db800* provider = (Provider_1417db800*)DAT_145b02b90;
    void* value = provider->unk28();
    return FUN_1417db840(self, value, index);
}
}   // namespace f4m_1417db800

// @f4 0x1417dbac0
namespace f4m_1417dbac0 {
typedef uint64_t (*Callback1R)(uint64_t);
extern int64_t * DAT_145b02b90;
extern void FUN_1417dbb30(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1417dbac0(uint64_t argument1,uint32_t argument2)
{
  int64_t *value1;
  uint64_t value2;
  uint64_t value3;

  value1 = DAT_145b02b90;
  value2 = ((Callback1R)(*(uint64_t *)(*DAT_145b02b90 + 0x20)))((uint64_t)(DAT_145b02b90));
  value3 = ((Callback1R)(*(uint64_t *)(*value1 + 0x28)))((uint64_t)(value1));
  FUN_1417dbb30((uint64_t)(argument1), (uint64_t)(value3), (uint64_t)(value2), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_1417dbac0

// @f4 0x1417dbc10
namespace f4m_1417dbc10 {
class hkTypeManager
{
public:
	struct Type;

	Type* makePointer(Type* type);
	Type* addClass(const char* name);
	Type* makeTuple(Type* type, int size);

	uint8_t unk00[0x10];
	Type* m_homogeneousClass;  // 10
	Type* m_builtInTypes[8];   // 18
};

class hkClassMember
{
public:
	enum Type {};
};

struct BasicTypeInfo
{
	uint8_t m_kind;       // 00
	uint8_t m_subType;    // 01
	uint8_t m_tupleSize;  // 02
	uint8_t pad03;        // 03
};

extern const BasicTypeInfo DAT_142dc9ab0[];  // per hkClassMember::Type

class hkDataObjectUtil
{
public:
	static hkTypeManager::Type* getBasicType(hkTypeManager& typeManager, hkClassMember::Type type, const char* typeName);
};

// src: PC_PDB_2019 0x1417dbc10
hkTypeManager::Type* hkDataObjectUtil::getBasicType(hkTypeManager& typeManager, hkClassMember::Type type, const char* typeName)
{
	const BasicTypeInfo& info = DAT_142dc9ab0[type];
	switch (info.m_kind) {
	case 1:
		return typeManager.m_builtInTypes[info.m_subType];
	case 4:
		{
			const unsigned subType = info.m_subType;
			const int tupleSize = info.m_tupleSize;
			return typeManager.makeTuple(typeManager.m_builtInTypes[subType], tupleSize);
		}
	case 5:
		if (typeName)
			return typeManager.makePointer(typeManager.addClass(typeName));
		return typeManager.makePointer(typeManager.m_homogeneousClass);
	case 6:
		return typeManager.addClass(typeName);
	case 7:
		return typeManager.makePointer(typeManager.m_homogeneousClass);
	default:
		return 0;
	}
}
}   // namespace f4m_1417dbc10

// @f4 0x1417dbcd0
namespace f4m_1417dbcd0 {
class hkClass
{
public:
    const char* getName() const;
};
namespace hkClassMember
{
enum Type { TYPE_VOID };
}
class hkTypeManager
{
public:
    struct Type;
};
namespace hkDataObjectUtil
{
hkTypeManager::Type* getTypeFromMemberTypeClassName(hkTypeManager& typeManager, hkClassMember::Type mtype, hkClassMember::Type stype, const char* className, int count);
hkTypeManager::Type* getTypeFromMemberType(hkTypeManager& typeManager, hkClassMember::Type mtype, hkClassMember::Type stype, hkClass const* klass, int count);
}
// src: PC_PDB_2019 0x1417dbcd0
hkTypeManager::Type* hkDataObjectUtil::getTypeFromMemberType(hkTypeManager& typeManager, hkClassMember::Type mtype, hkClassMember::Type stype, hkClass const* klass, int count)
{
    hkTypeManager::Type* pType;
    if (klass)
        pType = getTypeFromMemberTypeClassName(typeManager, mtype, stype, klass->getName(), count);
    else
        pType = getTypeFromMemberTypeClassName(typeManager, mtype, stype, 0, count);
    return pType;
}
}   // namespace f4m_1417dbcd0

// @f4 0x1417dbe50
namespace f4m_1417dbe50 {
extern char DAT_14382a4d0;

void* FUN_14193cd40(void* local);
void FUN_14193cd70(void* context, void* object);
void FUN_1417dd4a0(void* local, void* data);

void* FUN_1417dbe50(void* object)
{
    uint8_t buffer[0x20];

    void* context = FUN_14193cd40(&buffer[0x00]);
    FUN_14193cd70(context, object);

    FUN_1417dd4a0(&buffer[0x10], &DAT_14382a4d0);

    return object;
}
}   // namespace f4m_1417dbe50
