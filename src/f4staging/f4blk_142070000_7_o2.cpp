// src/f4staging/f4blk_142070000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142077030
namespace f4m_142077030 {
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
extern unsigned char DAT_142eaf388[];

void* FUN_142077030(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eaf388;
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077030

// @f4 0x142077070
namespace f4m_142077070 {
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
void FUN_14206c490(void*, int);

void* FUN_142077070(void* apArg1, int apArg2)
{
    FUN_14206c490(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077070

// @f4 0x1420770b0
namespace f4m_1420770b0 {
struct Manager_14207ff40;

struct RefCountedBlock_1420770b0
{
    uint64_t unk00;
    long refCount;   
};

struct Vtable_1420770b0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Free(void* object);
};

struct Object_1420770b0
{
    void* vtable;                    
    uint64_t unk08;
    uint64_t unk10;
    RefCountedBlock_1420770b0* block; 
};

extern Vtable_1420770b0 DAT_142eb0d88;
extern Manager_14207ff40* DAT_146577eb0;

Object_1420770b0* FUN_1420770b0(Object_1420770b0* object, int flags)
{
    uintptr_t blockAddr = (uintptr_t)object->block & ~(uintptr_t)3;
    object->vtable = &DAT_142eb0d88;

    long* refCount = (long*)(blockAddr + 8);
    if (_InterlockedDecrement(refCount) == 0)
        (*reinterpret_cast<Vtable_1420770b0**>(&DAT_146577eb0))->Free((void*)blockAddr);

    if (flags & 1)
        (*reinterpret_cast<Vtable_1420770b0**>(&DAT_146577eb0))->Free(object);

    return object;
}
}   // namespace f4m_1420770b0

// @f4 0x142077110
namespace f4m_142077110 {
struct Manager_14207ff40;

extern void* DAT_142eb1fd8;
extern Manager_14207ff40* DAT_146577eb0;

extern "C" void FUN_14210ec90(void* object);
extern "C" void FUN_142272810(void* object);

struct Manager_142077110
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* object);
};

struct OwnedObject_142077110
{
    void* vftable;      
    uint64_t unk08;     
    uint64_t unk10;     
    uint64_t unk18;     
    uint64_t unk20;     
    void* owner;        
    uint64_t unk30;     
    uint64_t unk38;     
    uint64_t unk40;     
};

OwnedObject_142077110* FUN_142077110(OwnedObject_142077110* object, uint32_t flags)
{
    object->vftable = &DAT_142eb1fd8;

    void* owner = object->owner;
    if (owner != 0)
        FUN_14210ec90(owner);

    FUN_142272810(object);

    if (flags & 1)
    {
        Manager_142077110* manager = (Manager_142077110*)DAT_146577eb0;
        manager->unk60(object);
    }

    return object;
}
}   // namespace f4m_142077110

// @f4 0x142077170
namespace f4m_142077170 {
struct Object;
struct Object2;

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

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

extern Object* DAT_146577eb0;

void* FUN_142077170(Object2* apArg1, int apArg2)
{
    DAT_146577eb0->vf12(apArg1->m10);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077170

// @f4 0x1420771c0
namespace f4m_1420771c0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_140003110(uint64_t);

int64_t FUN_1420771c0(int64_t argument1,uint32_t argument2)
{
  ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(*(uint64_t *)(argument1 + 0x20)));
  ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(*(uint64_t *)(argument1 + 8)));
  if ((argument2 & 1) != 0) {
    FUN_140003110((uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace f4m_1420771c0

// @f4 0x142077210
namespace f4m_142077210 {
struct Object;
struct Object2;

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

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x10];
    void* m28; // +0x28
    uint8_t pad30[0x10];
    void* m40; // +0x40
};

extern Object* DAT_146577eb0;

void* FUN_142077210(Object2* apArg1, int apArg2)
{
    DAT_146577eb0->vf12(apArg1->m40);
    DAT_146577eb0->vf12(apArg1->m28);
    DAT_146577eb0->vf12(apArg1->m10);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077210

// @f4 0x142077280
namespace f4m_142077280 {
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
void FUN_14206c900(void*, int);

void* FUN_142077280(void* apArg1, int apArg2)
{
    FUN_14206c900(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077280

// @f4 0x1420772c0
namespace f4m_1420772c0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    void* m38; // +0x38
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
extern unsigned char DAT_142eb0d90[];
void FUN_14210ec90(void*, int);

void* FUN_1420772c0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb0d90;
    if (apArg1->m38 != 0)
    {
        FUN_14210ec90(apArg1->m38, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1420772c0

// @f4 0x142077310
namespace f4m_142077310 {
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
void FUN_14206ca20(void*, int);

void* FUN_142077310(void* apArg1, int apArg2)
{
    FUN_14206ca20(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077310

// @f4 0x142077350
namespace f4m_142077350 {
void FUN_140003110(void*);
void FUN_14206ccf0(void*, int);

void* FUN_142077350(void* apArg1, int apArg2)
{
    FUN_14206ccf0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077350

// @f4 0x142077380
namespace f4m_142077380 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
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
void FUN_142067720(void*, int);
void FUN_14206bfe0(void*);

void* FUN_142077380(Object* apArg1, int apArg2)
{
    FUN_142067720(&apArg1->m28, apArg2);
    FUN_14206bfe0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077380

// @f4 0x142077420
namespace f4m_142077420 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142eaff20[];
extern void FUN_140003110(uint64_t);
extern void FUN_14213e730(uint64_t);
extern void FUN_1421cc050(uint64_t);

uint64_t * FUN_142077420(uint64_t *argument1,uint32_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142eaff20);
  value1 = argument1[0x12];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x10)))((uint64_t)(value1 + 0x10));
  }
  if (argument1[8] != 0) {
    FUN_1421cc050((uint64_t)(argument1 + 8));
  }
  FUN_14213e730((uint64_t)(argument1));
  if ((argument2 & 1) != 0) {
    FUN_140003110((uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace f4m_142077420

// @f4 0x142077490
namespace f4m_142077490 {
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
void FUN_14206ce30(void*, int);

void* FUN_142077490(void* apArg1, int apArg2)
{
    FUN_14206ce30(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077490

// @f4 0x1420774d0
namespace f4m_1420774d0 {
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
extern unsigned char DAT_142eaff70[];

void* FUN_1420774d0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eaff70;
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1420774d0

// @f4 0x142077510
namespace f4m_142077510 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void FUN_140003110(void*);
void FUN_14206dde0(void*, int);
void FUN_1421aca00(void*);

void* FUN_142077510(Object* apArg1, int apArg2)
{
    FUN_14206dde0(&apArg1->m10, apArg2);
    if (apArg1->m0 != 0)
    {
        void* value2 = apArg1->m0;
        if (--apArg1->m0->m18 == 0)
        {
            FUN_1421aca00(value2);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077510

// @f4 0x142077560
namespace f4m_142077560 {
// void* Scaleform::GFx::AS3::Slots::Pair::`scalar deleting destructor'(unsigned int)
// src: PC_PDB_2019 0x142077560
void FreeDefaultAlignedAllocation(void* p); // operator delete

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    char pad[0x18];
    int RefCount;
};

namespace AS3 {

class SlotInfo
{
public:
    ~SlotInfo() throw();
    char pad[0x20];
};

namespace Slots {

// The key: a string node pointer released when the pair is destroyed.
struct Key
{
    ASStringNode* pNode;
    void* pad;
    ~Key()
    {
        if (pNode)
            pNode->Release();
    }
};

struct Pair
{
    Key First;
    SlotInfo Second;
};

}}}}

void* FUN_142077560(Scaleform::GFx::AS3::Slots::Pair* p, unsigned int flags)
{
    p->~Pair();
    if (flags & 1)
        FreeDefaultAlignedAllocation(p);
    return p;
}
}   // namespace f4m_142077560

// @f4 0x1420775b0
namespace f4m_1420775b0 {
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
void FUN_14206ba40(void*, int);

void* FUN_1420775b0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1420775b0

// @f4 0x1420775f0
namespace f4m_1420775f0 {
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
void FUN_14206cfd0(void*, int);

void* FUN_1420775f0(void* apArg1, int apArg2)
{
    FUN_14206cfd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1420775f0

// @f4 0x142077630
namespace f4m_142077630 {
void FUN_140003110(void*);
void FUN_14210eae0(void*, int);

void* FUN_142077630(void* apArg1, int apArg2)
{
    FUN_14210eae0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077630

// @f4 0x142077660
namespace f4m_142077660 {
void FUN_140003110(void*);
void FUN_14210eae0(void*, int);

void* FUN_142077660(void* apArg1, int apArg2)
{
    FUN_14210eae0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077660

// @f4 0x142077690
namespace f4m_142077690 {
void FUN_140003110(void*);
void FUN_14210ead0(void*, int);

void* FUN_142077690(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077690

// @f4 0x1420776c0
namespace f4m_1420776c0 {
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

void* FUN_1420776c0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eafc20;
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1420776c0

// @f4 0x142077700
namespace f4m_142077700 {
namespace Scaleform { namespace GFx { namespace AS3 {

template <unsigned N> class RefCountBaseGC
{
    void ReleaseInternal() const;
public:
    void Release()
    {
        if (RefCount & 0x3FFFFF) {
            --RefCount;
            ReleaseInternal();
        }
    }
    char pad00[0x20];
    uint32_t RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328> {};

class STPtr
{
public:
    ~STPtr()
    {
        GASRefCountBase* p = pObject;
        if (p) {
            uintptr_t v = (uintptr_t)p & ~(uintptr_t)6;
            if (v & 1)
                pObject = (GASRefCountBase*)(v + ((uintptr_t)((uint32_t)(uintptr_t)pObject & 6) - 1));
            else
                ((GASRefCountBase*)v)->Release();
        }
    }
    static void operator delete(void* p) { ::operator delete(p); }
    void* FUN_142077700(uint32_t flags);
    GASRefCountBase* pObject;
};

// src: PC_PDB_2019 0x142077700
void* STPtr::FUN_142077700(uint32_t flags)
{
    this->STPtr::~STPtr();
    if (flags & 1)
        operator delete(this);
    return this;
}

} } }
}   // namespace f4m_142077700

// @f4 0x142077760
namespace f4m_142077760 {
struct Object;
struct Object2;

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

struct Object2
{
    void* m0; // +0x0
};

extern Object* DAT_146577eb0;

void* FUN_142077760(Object2* apArg1, int apArg2)
{
    DAT_146577eb0->vf12(apArg1->m0);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077760

// @f4 0x1420777b0
namespace f4m_1420777b0 {
struct Manager_14207ff40;

struct Allocator_1420777b0 {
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

extern Manager_14207ff40* DAT_146577eb0;

void FUN_1420674f0(void* p);
void FUN_1420672e0(void* p);
void FUN_14210ead0(void* p);

struct Object_1420777b0 {
    char unk00[0x18];
    char sub18[0x18];          
    char sub30[0x38];          
    void* unk68;               
};

Object_1420777b0* FUN_1420777b0(Object_1420777b0* object, int flags)
{
    void* ptr = object->unk68;
    if (ptr != 0)
        (*reinterpret_cast<Allocator_1420777b0**>(&DAT_146577eb0))->Free(ptr);

    FUN_1420674f0(&object->sub30);
    FUN_1420672e0(&object->sub18);
    FUN_14210ead0(object);

    if (flags & 1)
        (*reinterpret_cast<Allocator_1420777b0**>(&DAT_146577eb0))->Free(object);

    return object;
}
}   // namespace f4m_1420777b0

// @f4 0x142077820
namespace f4m_142077820 {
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

void* FUN_142077820(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077820

// @f4 0x142077860
namespace f4m_142077860 {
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
void FUN_14206dd60(void*, int);

void* FUN_142077860(void* apArg1, int apArg2)
{
    FUN_14206dd60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077860

// @f4 0x1420778a0
namespace f4m_1420778a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0xf0];
    void* m110; // +0x110
    void* m118; // +0x118
    Object2* m120; // +0x120
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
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
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
extern unsigned char DAT_142eb1960[];
extern unsigned char DAT_142eb1d48[];
void FUN_14210ecb0(void*);
void FUN_1421aca00(void*, int);
void FUN_142208840(void*);

void* FUN_1420778a0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb1960;
    apArg1->m18 = DAT_142eb1d48;
    void* value = apArg1->m120;
    if (--apArg1->m120->m18 == 0)
    {
        FUN_1421aca00(value, apArg2);
    }
    if (apArg1->m118 != 0)
    {
        FUN_14210ecb0(apArg1->m118);
    }
    if (apArg1->m110 != 0)
    {
        FUN_14210ecb0(apArg1->m110);
    }
    FUN_142208840(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1420778a0

// @f4 0x142077930
namespace f4m_142077930 {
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
void FUN_14206df00(void*, int);

void* FUN_142077930(void* apArg1, int apArg2)
{
    FUN_14206df00(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077930

// @f4 0x142077970
namespace f4m_142077970 {
struct Manager_14207ff40;

extern uint8_t DAT_142eb0e08;
extern Manager_14207ff40* DAT_146577eb0;

void FUN_1421aca00(void* object);

struct RefCounted_142077970
{
    char pad00[0x18];
    long refCount;      
};

struct Object_142077970
{
    void* vtable;                  
    RefCounted_142077970* ref;     
};

struct Deleter_142077970
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* object);
};

Object_142077970* FUN_142077970(Object_142077970* object, int flags)
{
    object->vtable = &DAT_142eb0e08;

    RefCounted_142077970* ref = object->ref;
    if (--ref->refCount == 0)
        FUN_1421aca00(ref);

    if (flags & 1)
    {
        Deleter_142077970* deleter = (Deleter_142077970*)DAT_146577eb0;
        deleter->unk60(object);
    }

    return object;
}
}   // namespace f4m_142077970

// @f4 0x1420779c0
namespace f4m_1420779c0 {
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
void FUN_14206dff0(void*, int);

void* FUN_1420779c0(void* apArg1, int apArg2)
{
    FUN_14206dff0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1420779c0

// @f4 0x142077a00
namespace f4m_142077a00 {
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
String* FUN_142077a00(String* self, unsigned int flags)
{
    DataDesc* d = (DataDesc*)(self->HeapTypeBits & ~(uint64_t)3);
    if (_InterlockedDecrement(reinterpret_cast<long*>(&d->RefCount)) == 0)
        DAT_146577eb0->Free(d);
    if (flags & 1)
        operator delete(self);
    return self;
}
}   // namespace f4m_142077a00

// @f4 0x142077a50
namespace f4m_142077a50 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    void* m20; // +0x20
};

void FUN_140003110(void*);
void FUN_14210ec90(void*);

void* FUN_142077a50(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        FUN_14210ec90(apArg1->m20);
    }
    if (apArg1->m18 != 0)
    {
        FUN_14210ec90(apArg1->m18);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077a50

// @f4 0x142077aa0
namespace f4m_142077aa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eb0d70[];
void FUN_140003110(Object*, unsigned char);

void* FUN_142077aa0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eb0d70;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_142077aa0

// @f4 0x142077ad0
namespace f4m_142077ad0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eb0d70[];
void FUN_140003110(Object*, unsigned char);

void* FUN_142077ad0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eb0d70;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_142077ad0

// @f4 0x142077b00
namespace f4m_142077b00 {
void FUN_140003110(void*);
void FUN_14206e100(void*, int);

void* FUN_142077b00(void* apArg1, int apArg2)
{
    FUN_14206e100(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077b00

// @f4 0x142077b30
namespace f4m_142077b30 {
struct Object;
struct Object2;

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

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

extern Object* DAT_146577eb0;

void* FUN_142077b30(Object2* apArg1, int apArg2)
{
    DAT_146577eb0->vf12(apArg1->m18);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077b30

// @f4 0x142077b80
namespace f4m_142077b80 {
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
void FUN_14206e3c0(void*, int);

void* FUN_142077b80(void* apArg1, int apArg2)
{
    FUN_14206e3c0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077b80

// @f4 0x142077bc0
namespace f4m_142077bc0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* DAT_146577eb0;
extern "C" void FUN_1420c6790(RCntPtr* p);
extern "C" void FUN_14206e3c0(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

// src: PC_PDB_2019 0x142077bc0
Traits* target_142077bc0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    FUN_14206e3c0(self);
    if (flags & 1) {
        DAT_146577eb0->Free(self);
    }
    return self;
}
}   // namespace f4m_142077bc0

// @f4 0x142077c30
namespace f4m_142077c30 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xc0];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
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
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
extern unsigned char DAT_142eaf630[];
void FUN_14206e3c0(void*);
void FUN_1420c6790(void*, int);

void* FUN_142077c30(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eaf630;
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    FUN_14206e3c0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077c30

// @f4 0x142077cb0
namespace f4m_142077cb0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t DAT_142eb3fd0[];
extern int64_t * DAT_146577eb0;
extern void FUN_14206bcd0(uint64_t);
extern void FUN_14208f7d0(uint64_t, uint64_t);

uint64_t * FUN_142077cb0(uint64_t *argument1,uint32_t argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142eb3fd0);
  FUN_14208f7d0((uint64_t)(argument1[5] & 0xfffffffffffffffe), (uint64_t)(argument1));
  FUN_14206bcd0((uint64_t)(argument1));
  if ((argument2 & 1) != 0) {
    ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace f4m_142077cb0

// @f4 0x142077d10
namespace f4m_142077d10 {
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

void* FUN_142077d10(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077d10

// @f4 0x142077d40
namespace f4m_142077d40 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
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
void FUN_14210ec90(void*, int);
void FUN_14216ae10(void*);

void* FUN_142077d40(Object* apArg1, int apArg2)
{
    if (apArg1->m48 != 0)
    {
        FUN_14210ec90(apArg1->m48, apArg2);
    }
    FUN_14216ae10(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077d40

// @f4 0x142077d90
namespace f4m_142077d90 {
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
void FUN_14206e5c0(void*, int);

void* FUN_142077d90(void* apArg1, int apArg2)
{
    FUN_14206e5c0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077d90

// @f4 0x142077dd0
namespace f4m_142077dd0 {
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
void FUN_14206ed80(void*, int);

void* FUN_142077dd0(void* apArg1, int apArg2)
{
    FUN_14206ed80(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077dd0

// @f4 0x142077e10
namespace f4m_142077e10 {
struct Manager_14207ff40;

extern void* DAT_142eafb00;
extern Manager_14207ff40* DAT_146577eb0;

void FUN_1420679a0(void* p);
void FUN_142083ff0(void* p);
void FUN_1420693e0(void* p);
void FUN_14206bfe0(void* p);

struct Object_142077e10
{
    void* vtable;              
    char unk08[0x28];
    char unk30[0x10];
    char unk40[0x08];
};

Object_142077e10* FUN_142077e10(Object_142077e10* object, int flags)
{
    object->vtable = &DAT_142eafb00;
    FUN_1420679a0(&object->unk40);
    FUN_142083ff0(&object->unk30);
    FUN_1420693e0(&object->unk30);
    FUN_14206bfe0(object);
    if (flags & 1)
    {
        void* manager = DAT_146577eb0;
        void** vtable = *reinterpret_cast<void***>(manager);
        reinterpret_cast<void (*)(void*, Object_142077e10*)>(vtable[0x60 / 8])(manager, object);
    }
    return object;
}
}   // namespace f4m_142077e10

// @f4 0x142077e80
namespace f4m_142077e80 {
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
void FUN_14206ee50(void*, int);

void* FUN_142077e80(void* apArg1, int apArg2)
{
    FUN_14206ee50(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077e80

// @f4 0x142077ec0
namespace f4m_142077ec0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14208f620(uint64_t, uint64_t);

int64_t FUN_142077ec0(int64_t argument1,uint32_t argument2)
{
  FUN_14208f620((uint64_t)(*(uint64_t *)(argument1 + 8)), (uint64_t)(*(uint64_t *)(argument1 + 0x10)));
  ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(*(uint64_t *)(argument1 + 8)));
  if ((argument2 & 1) != 0) {
    ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace f4m_142077ec0

// @f4 0x142077f10
namespace f4m_142077f10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint32_t m0; // +0x0
    uint8_t pad4[0x4];
    Object2* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf10();
    virtual void vf9();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
void FUN_140003110(void*);
void FUN_1420c6890(void*, int);

void* FUN_142077f10(Object* apArg1, int apArg2)
{
    if (((int)(apArg1->m0 & 0x1f)) > 9)
    {
        if ((((uint8_t)((&apArg1->m0)[0] >> 9) & 1)) != 0)
        {
            void* __restrict value3;
            value3 = apArg1->m8;
            if (--apArg1->m8->m0 == 0)
            {
                DAT_146577eb0->vf12(value3);
            }
            apArg1->m8 = 0;
            apArg1->m0 &= -0x220;
            (&apArg1->m10)[0] = 0;
            apArg1->m18 = 0;
        }
        else
        {
            FUN_1420c6890(apArg1, apArg2);
        }
    }
    if ((1 & apArg2) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142077f10

// @f4 0x142077f90
namespace f4m_142077f90 {
extern "C" void FUN_140a01cd0(void* object);
extern "C" void FUN_140003110(void* ptr);

struct Value_142077f90
{
    void* pObjectInterface;
    uint32_t Type;
    uint32_t pad14;
    uint64_t mValue;
    uint64_t DataAux;
};

// src: PC_PDB_2019 0x142077f90
void* FUN_142077f90(Value_142077f90* object, unsigned int flags)
{
    uint32_t type = object->Type;
    uint32_t shifted = type >> 6;
    uint8_t managed = (uint8_t)shifted;
    if ((managed & 1) != 0)
        FUN_140a01cd0(object);
    object->Type = 0;
    if ((flags & 1) != 0)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_142077f90

// @f4 0x142077fe0
namespace f4m_142077fe0 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void Free(void* apMemory);
};
}
extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {
class CTraits {
public:
    virtual ~CTraits();
};
class Void : public CTraits {
public:
    void* FUN_142077fe0(unsigned int auiFlags);   // Void::`vector deleting destructor'
};
}}}}

// Void's deleting destructor: runs ~CTraits (Void adds nothing to destroy) and frees through the global heap.
void* Scaleform::GFx::AS3::InstanceTraits::Void::FUN_142077fe0(unsigned int auiFlags) {
    this->CTraits::~CTraits();
    if (auiFlags & 1)
        DAT_146577eb0->Free(this);
    return this;
}
}   // namespace f4m_142077fe0
