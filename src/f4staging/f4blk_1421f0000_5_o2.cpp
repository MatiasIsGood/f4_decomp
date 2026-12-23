// src/f4staging/f4blk_1421f0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1421f55a0
namespace f4m_1421f55a0 {
namespace Scaleform {
namespace Render { class ShapeMeshProvider; }
template <class C>
class FixedSizeHash {
public:
    size_t operator()(const C& data) const;
};
}

// src: PC_PDB_2019 0x1421f55a0
template <>
size_t Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider*>::operator()(Scaleform::Render::ShapeMeshProvider* const& data) const {
    const unsigned char* p = reinterpret_cast<const unsigned char*>(&data);
    size_t size = 4;
    size_t h = 5381;
    while (size > 0) {
        size--;
        h = (h * 65599) + p[size];
    }
    return h;
}
}   // namespace f4m_1421f55a0

// @f4 0x1421f55d0
namespace f4m_1421f55d0 {
int64_t FUN_1421f55d0(uint64_t argument1,int64_t argument2)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 8;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + argument2);
  } while (value3 != 0);
  return value2;
}
}   // namespace f4m_1421f55d0

// @f4 0x1421f5600
namespace f4m_1421f5600 {
int64_t FUN_1421f5600(uint64_t argument1,int64_t argument2)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 4;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + argument2);
  } while (value3 != 0);
  return value2;
}
}   // namespace f4m_1421f5600

// @f4 0x1421f5630
namespace f4m_1421f5630 {
uint64_t FUN_1421f5630(void* unused, uint32_t* value)
{
    uint32_t v = *value;
    return (v >> 8) ^ (uint64_t)v;
}
}   // namespace f4m_1421f5630

// @f4 0x1421f5640
namespace f4m_1421f5640 {
namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            unsigned __int64 Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseKey
        {
            const String* pStr;
        };

        struct NoCaseHashFunctor
        {
            unsigned __int64 operator()(const NoCaseKey& data) const;
        };

        DataDesc* GetData() const
        {
            union
            {
                DataDesc* pData;
                unsigned __int64 Bits;
            } u;
            u.Bits = HeapTypeBits & ~static_cast<unsigned __int64>(3);
            return u.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }
        // src: PC_PDB_2019 0x142041380
        unsigned __int64 GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }

        // src: PC_PDB_2019 0x142124630
        static unsigned __int64 BernsteinHashFunctionCIS(const void* pdataIn, unsigned __int64 size, unsigned __int64 seed = 5381);

        unsigned __int64 HeapTypeBits;
    };
}

// src: PC_PDB_2019 0x1421f5640
unsigned __int64 Scaleform::String::NoCaseHashFunctor::operator()(const NoCaseKey& data) const
{
    return BernsteinHashFunctionCIS(data.pStr->ToCStr(), data.pStr->GetSize());
}
}   // namespace f4m_1421f5640

// @f4 0x1421f5670
namespace f4m_1421f5670 {
void FUN_142124630(void* data, uint64_t length, uint32_t seed);

void FUN_1421f5670(void* unused, void** source)
{
    uint64_t value = (uint64_t)*source;
    uint64_t* block = (uint64_t*)((value & 0xfffffffffffffffcULL) + 0xc);
    uint64_t length = *(uint64_t*)((char*)block - 0xc) & 0x7fffffffffffffffULL;
    FUN_142124630(block, length, 0x1505);
}
}   // namespace f4m_1421f5670

// @f4 0x1421f56c0
namespace f4m_1421f56c0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_1421f8670(uint64_t, uint64_t);

uint64_t * FUN_1421f56c0(uint64_t *argument1,uint32_t argument2)
{
  FUN_1421f8670((uint64_t)(*argument1), (uint64_t)(argument1[1]));
  ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(*argument1));
  if ((argument2 & 1) != 0) {
    ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace f4m_1421f56c0

// @f4 0x1421f5710
namespace f4m_1421f5710 {
typedef void (*Callback1V)(uint64_t);
extern void FUN_140003110(uint64_t);

int64_t FUN_1421f5710(int64_t argument1,uint32_t argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 8);
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x10)))((uint64_t)(value1 + 0x10));
  }
  if ((argument2 & 1) != 0) {
    FUN_140003110((uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace f4m_1421f5710

// @f4 0x1421f5750
namespace f4m_1421f5750 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

void FUN_140003110(Object*);
void FUN_142128e20(void*, int);

Object* FUN_1421f5750(Object* apArg1, int apArg2)
{
    if (apArg1->m8 == 0)
    {
        if (apArg1->m10 != 0)
        {
            FUN_142128e20(apArg1->m10, apArg2);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5750

// @f4 0x1421f5790
namespace f4m_1421f5790 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object2*);
};


extern Object3* DAT_146577eb0;
void FUN_140003110(Object*);

Object* FUN_1421f5790(Object* apArg1, int apArg2)
{
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m8) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        DAT_146577eb0->vf12(sub);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5790

// @f4 0x1421f57e0
namespace f4m_1421f57e0 {
// src: reasoned
struct Heap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};
struct DataDesc { uint64_t a; int32_t RefCount; };
extern Heap* DAT_146577eb0;
struct String {
    uint64_t HeapTypeBits;
};
String* FUN_1421f57e0(String* self, unsigned int flags)
{
    DataDesc* d = (DataDesc*)(self->HeapTypeBits & ~(uint64_t)3);
    if (_InterlockedDecrement(reinterpret_cast<long*>(&d->RefCount)) == 0)
        DAT_146577eb0->Free(d);
    if (flags & 1)
        operator delete(self);
    return self;
}
}   // namespace f4m_1421f57e0

// @f4 0x1421f5830
namespace f4m_1421f5830 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_140003110(void*);
void FUN_142128e20(void*, int);

void* FUN_1421f5830(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        FUN_142128e20(apArg1->m0, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5830

// @f4 0x1421f5870
namespace f4m_1421f5870 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_1421f5870(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5870

// @f4 0x1421f58b0
namespace f4m_1421f58b0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_1421f58b0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f58b0

// @f4 0x1421f58f0
namespace f4m_1421f58f0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_1421f58f0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f58f0

// @f4 0x1421f5930
namespace f4m_1421f5930 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_1421f5930(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5930

// @f4 0x1421f5970
namespace f4m_1421f5970 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_1421f5970(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5970

// @f4 0x1421f59b0
namespace f4m_1421f59b0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_1421f59b0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f59b0

// @f4 0x1421f59f0
namespace f4m_1421f59f0 {
// src: reasoned
struct Heap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};
struct DataDesc { uint64_t a; int32_t RefCount; };
extern Heap* DAT_146577eb0;
struct String {
    uint64_t HeapTypeBits;
};
String* FUN_1421f59f0(String* self, unsigned int flags)
{
    DataDesc* d = (DataDesc*)(self->HeapTypeBits & ~(uint64_t)3);
    if (_InterlockedDecrement(reinterpret_cast<long*>(&d->RefCount)) == 0)
        DAT_146577eb0->Free(d);
    if (flags & 1)
        operator delete(self);
    return self;
}
}   // namespace f4m_1421f59f0

// @f4 0x1421f5a40
namespace f4m_1421f5a40 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object2*);
};


extern Object3* DAT_146577eb0;
void FUN_140003110(Object*);
void FUN_142128e20(void*, int);

Object* FUN_1421f5a40(Object* apArg1, int apArg2)
{
    if (apArg1->m8 == 0 && apArg1->m10 != 0)
    {
        FUN_142128e20(apArg1->m10, apArg2);
    }
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m0) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        DAT_146577eb0->vf12(sub);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5a40

// @f4 0x1421f5aa0
namespace f4m_1421f5aa0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_1421f3530(void*, int);

void* FUN_1421f5aa0(void* apArg1, int apArg2)
{
    FUN_1421f3530(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5aa0

// @f4 0x1421f5ae0
namespace f4m_1421f5ae0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eafc20[];

void* FUN_1421f5ae0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eafc20;
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5ae0

// @f4 0x1421f5b20
namespace f4m_1421f5b20 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_1421f5b20(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5b20

// @f4 0x1421f5b60
namespace f4m_1421f5b60 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_140003110(void*);
void FUN_14210ec90(void*, int);

void* FUN_1421f5b60(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        FUN_14210ec90(apArg1->m8, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5b60

// @f4 0x1421f5ba0
namespace f4m_1421f5ba0 {
struct MemoryManager_1421f7e50;
struct Object_1421f3d80;

struct RefCounted_1421f5ba0
{
    uint32_t unk00;         
    uint32_t unk04;         
    uint32_t refCount;      
};

struct Object_1421f5ba0
{
    uint64_t unk00;         
    uint64_t unk08;         
    uint64_t unk10;         
    void* unk18;            
    uint64_t unk20;         
    void* unk28;            
};

struct Allocator_1421f5ba0
{
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Free(void* ptr);
};

extern MemoryManager_1421f7e50* DAT_146577eb0;

void FUN_14210ec90(void* ptr);
void FUN_14210ead0(Object_1421f3d80*);

Object_1421f5ba0* FUN_1421f5ba0(Object_1421f5ba0* object, int flags)
{
    if (object->unk28)
        FUN_14210ec90(object->unk28);
    if (object->unk18)
        FUN_14210ec90(object->unk18);

    RefCounted_1421f5ba0* ref = (RefCounted_1421f5ba0*)(object->unk10 & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&ref->refCount) == 0)
        (*reinterpret_cast<Allocator_1421f5ba0**>(&DAT_146577eb0))->Free(ref);

    FUN_14210ead0(reinterpret_cast<Object_1421f3d80*>(object));

    if (flags & 1)
        (*reinterpret_cast<Allocator_1421f5ba0**>(&DAT_146577eb0))->Free(object);

    return object;
}
}   // namespace f4m_1421f5ba0

// @f4 0x1421f5c20
namespace f4m_1421f5c20 {
void FUN_140003110(void *object);

extern void *DAT_142eca020;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1421f5c20(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142eca020;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_1421f5c20

// @f4 0x1421f5c50
namespace f4m_1421f5c50 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
void FUN_14210ead0(void*);
void FUN_14210ec90(void*, int);
void FUN_142128e20(void*);

void* FUN_1421f5c50(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        FUN_14210ec90(apArg1->m18, apArg2);
    }
    if (apArg1->m10 != 0)
    {
        FUN_142128e20(apArg1->m10);
    }
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5c50

// @f4 0x1421f5cb0
namespace f4m_1421f5cb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eca020[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1421f5cb0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eca020;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421f5cb0

// @f4 0x1421f5ce0
namespace f4m_1421f5ce0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    void* m50; // +0x50
};

extern unsigned char DAT_142eba370[];
extern unsigned char DAT_142eca4a0[];
void FUN_140003110(void*);
void FUN_14210ec90(void*, int);

void* FUN_1421f5ce0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eca4a0;
    if (apArg1->m50 != 0)
    {
        FUN_14210ec90(apArg1->m50, apArg2);
    }
    apArg1->m0 = DAT_142eba370;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5ce0

// @f4 0x1421f5d30
namespace f4m_1421f5d30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eca150[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1421f5d30(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eca150;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421f5d30

// @f4 0x1421f5d60
namespace f4m_1421f5d60 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct ImportData;
struct StringDataDesc;
struct MemoryHeap;

struct ImportData
{
    uint8_t pad0[0x18];
    void* SourceUrl; // StringLH
};

struct StringDataDesc
{
    uint8_t pad0[0x8];
    long RefCount; // +0x8
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* Free(StringDataDesc*);
};


extern MemoryHeap* DAT_146577eb0;
void* FUN_140003110(ImportData*);
void* FUN_1421344c0(ImportData*);

// src: PC_PDB_2019 0x1421f5d60 (Scaleform::GFx::ImportData scalar deleting destructor)
ImportData* ImportData_ScalarDeletingDestructor(ImportData* self, int flags)
{
    StringDataDesc* sub = (StringDataDesc*)(((unsigned __int64)self->SourceUrl) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->RefCount) == 0)
    {
        DAT_146577eb0->Free(sub);
    }
    FUN_1421344c0(self);
    if ((flags & 1) != 0)
    {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1421f5d60

// @f4 0x1421f5db0
namespace f4m_1421f5db0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eca020[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1421f5db0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eca020;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421f5db0

// @f4 0x1421f5de0
namespace f4m_1421f5de0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_1421f39f0(void*, int);

void* FUN_1421f5de0(void* apArg1, int apArg2)
{
    FUN_1421f39f0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5de0

// @f4 0x1421f5e20
namespace f4m_1421f5e20 {
// Scaleform::GFx::MovieDataDef::LoadTaskDataBase::`scalar deleting destructor'
// src: PDB 1.10.155

// Scaleform::Memory::pGlobalHeap: the heap the game frees its objects through.
extern void* DAT_146577eb0;

// Scaleform::RefCountImplCore::~RefCountImplCore (PDB 1.10.155)
void FUN_14210ead0(void* object);

// Stand-in for the game's heap interface; the slot this unit calls is 0x60 (Free).
class MemoryHeap {
public:
    virtual void*  Alloc(size_t size, size_t align) = 0;
    virtual void*  Realloc(void* oldPtr, size_t size) = 0;
    virtual size_t GetUsableSize(void* ptr) = 0;
    virtual size_t GetTotalFootprint() = 0;
    virtual size_t GetUsedSpace() = 0;
    virtual size_t GetTotalSize() = 0;
    virtual size_t GetTotalAllocated() = 0;
    virtual void*  GetBase() = 0;
    virtual void   ReportMemory(void* reportType) = 0;
    virtual void   GetHeapStats(void* stats) = 0;
    virtual void   SetHeapLimit(size_t limit) = 0;
    virtual void   WalkHeap(void* visitor) = 0;
    virtual void   Free(void* ptr) = 0;         // +0x60
};

inline MemoryHeap* GetGlobalHeap()
{
    return static_cast<MemoryHeap*>(DAT_146577eb0);
}

// One entry of the task list the destructor tears down.
struct TaskNode {
    TaskNode* pNext;                            // +0x00
};

class LoadTaskDataBase {
public:
    void*     pVTable;                          // +0x00
    int32_t   refCount;                         // +0x08
    uint32_t  loadFlags;                        // +0x0c
    void*     pMovieDataDef;                    // +0x10
    void*     pLoaderImpl;                      // +0x18
    TaskNode* pTaskList;                        // +0x20
};

void* FUN_1421f5e20(LoadTaskDataBase* object, unsigned int flags)
{
    while (object->pTaskList)
    {
        TaskNode* pNext = object->pTaskList->pNext;
        GetGlobalHeap()->Free(object->pTaskList);
        object->pTaskList = pNext;
    }

    FUN_14210ead0(object);

    if (flags & 1)
        GetGlobalHeap()->Free(object);

    return object;
}
}   // namespace f4m_1421f5e20

// @f4 0x1421f5ea0
namespace f4m_1421f5ea0 {
struct MemoryManager_1421f7e50;
struct Object_1421f3d80;

extern void* DAT_142eca278;
extern MemoryManager_1421f7e50* DAT_146577eb0;

void FUN_14203f030(void* object);
void FUN_14203ee80(void* object);
void FUN_14210ead0(Object_1421f3d80*);

struct Object_1421f5ea0
{
    void* vtable;              
    char unk08[0x08];
    char unk10[0x28];
    char unk38[0x08];
};

Object_1421f5ea0* FUN_1421f5ea0(Object_1421f5ea0* self, int flags)
{
    self->vtable = &DAT_142eca278;
    FUN_14203f030(&self->unk38);
    FUN_14203ee80(&self->unk10);
    FUN_14210ead0((Object_1421f3d80*)self);

    if (flags & 1)
    {
        void* manager = DAT_146577eb0;
        void** vtbl = *(void***)manager;
        ((void(__fastcall*)(void*, Object_1421f5ea0*))vtbl[0x60 / 8])(manager, self);
    }

    return self;
}
}   // namespace f4m_1421f5ea0

// @f4 0x1421f5f00
namespace f4m_1421f5f00 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_1421f3dc0(void*, int);

void* FUN_1421f5f00(void* apArg1, int apArg2)
{
    FUN_1421f3dc0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5f00

// @f4 0x1421f5f40
namespace f4m_1421f5f40 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_1421f3f10(void*, int);

void* FUN_1421f5f40(void* apArg1, int apArg2)
{
    FUN_1421f3f10(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5f40

// @f4 0x1421f5f80
namespace f4m_1421f5f80 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eae6e8[];
extern unsigned char DAT_142eafc20[];

void* FUN_1421f5f80(Object* apArg1, unsigned char apArg2)
{
    apArg1->m18 = DAT_142eae6e8;
    apArg1->m0 = DAT_142eafc20;
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5f80

// @f4 0x1421f5fc0
namespace f4m_1421f5fc0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_1421f3fa0(void*, int);

void* FUN_1421f5fc0(void* apArg1, int apArg2)
{
    FUN_1421f3fa0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5fc0
