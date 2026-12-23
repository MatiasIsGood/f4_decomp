// src/f4staging/f4blk_142190000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1421971e0
namespace f4m_1421971e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    int m40; // +0x40
    unsigned char m44; // +0x44
    uint8_t pad45[3];
    void* m48; // +0x48
};

extern unsigned char DAT_142ec11e0[];
void FUN_142060270(Object2*, void*) throw();
Object2* FUN_142080150(void*, void*) throw();
void* FUN_1421971e0(Object* apArg1, void* apArg2)
{
    Object2* __restrict result;
    result = FUN_142080150(apArg2, apArg2);
    if (0 != result)
    {
        FUN_142060270(result, apArg2);
        apArg1->m0 = result;
        result->m0 = DAT_142ec11e0;
        result->m40 = 0;
        result->m44 = 0;
        result->m48 = 0;
        return apArg1;
    }
    apArg1->m0 = result;
    return apArg1;
}
}   // namespace f4m_1421971e0

// @f4 0x142197260
namespace f4m_142197260 {
// src: PC_PDB_2019 0x142197260 (declaration types; members are read and written at byte offsets)

struct VM142197260;
struct Domain142197260 { uint8_t pad00[0x20]; uint32_t RefCount; void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffffu; } };
struct Traits142197260 {
    uint8_t pad00[0x80];
    VM142197260* pVM;
    VM142197260& GetVM() const { return *pVM; }
};
extern const void* const DAT_142ec2a70[];
Domain142197260* FUN_1420a6360(VM142197260&) throw();
uint8_t* FUN_142080150(uint8_t*);
void FUN_142060270(void*, uint8_t*) throw();
void FUN_142122ec0(void*) throw();

struct Base142197260 {
    const void* vt;
    uint8_t pad08[0x20];
    Traits142197260* pTraits;
    uint8_t pad30[0x10];
    Base142197260(uint8_t* t) { FUN_142060270(this, t); }
    Traits142197260& GetTraits() const { return *pTraits; }
    VM142197260& GetVM() const { return GetTraits().GetVM(); }
};
struct Obj142197260 : Base142197260 {
    Domain142197260* VMDomain;
    uint8_t m48[8];
    uint64_t m50;
    uint64_t m58;
    uint64_t m60;
    Obj142197260(uint8_t* t) : Base142197260(t) {
        vt = DAT_142ec2a70;
        VMDomain = FUN_1420a6360(GetVM());
        if (VMDomain) VMDomain->AddRef();
        FUN_142122ec0(m48);
        m50 = 0;
        m58 = 0;
        m60 = 0;
    }
};

struct Pickable142197260 {
    Obj142197260* pV;
    explicit Pickable142197260(Obj142197260* p) : pV(p) {}
};

Pickable142197260 FUN_142197260(uint8_t* a1)
{
    return Pickable142197260(new (FUN_142080150(a1)) Obj142197260(a1));
}
}   // namespace f4m_142197260

// @f4 0x142197310
namespace f4m_142197310 {
void *FUN_142080150(void *key);
void *FUN_1421658f0(void *parent, void *key);

void **FUN_142197310(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_1421658f0(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_142197310

// @f4 0x142197360
namespace f4m_142197360 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void* FUN_142080150(void*);
void* FUN_1420a68f0(void*, void*, int, int);
void* FUN_142165fc0(void*, void*, void*);

void* FUN_142197360(void* apArg1, Object* apArg2, void* apArg3, int apArg4, void* apArg5, void* apArg6)
{
    void* result = FUN_1420a68f0(apArg3, apArg6, apArg4, apArg4);
    void* result2 = FUN_142080150(result);
    if (result2 != 0)
    {
        void* result3 = FUN_142165fc0(result2, result, apArg5);
        apArg2->m0 = result3;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_142197360

// @f4 0x1421973d0
namespace f4m_1421973d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void* FUN_142080150(void*, void*, void*);
void* FUN_142166240(void*, void*);

void* FUN_1421973d0(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = FUN_142080150(apArg3, apArg2, apArg3);
    if (result != 0)
    {
        void* result2 = FUN_142166240(result, apArg1);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_1421973d0

// @f4 0x142197420
namespace f4m_142197420 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec2d90[];
void FUN_142060270(Object*, void*);
Object* FUN_142080150(void*, void*);

void* FUN_142197420(void* apArg1, Object2* apArg2)
{
    Object* result = FUN_142080150(apArg1, apArg2);
    if (result != 0)
    {
        FUN_142060270(result, apArg1);
        result->m40 = 0;
        result->m0 = DAT_142ec2d90;
        apArg2->m0 = result;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_142197420

// @f4 0x142197490
namespace f4m_142197490 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebea60[];
void FUN_142060270(Object2*, void*);
Object2* FUN_142080150(void*, void*, void*);

void* FUN_142197490(void* apArg1, Object* apArg2, void* apArg3)
{
    Object2* result = FUN_142080150(apArg3, apArg2, apArg3);
    if (result != 0)
    {
        FUN_142060270(result, apArg3);
        apArg2->m0 = result;
        result->m0 = DAT_142ebea60;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_142197490

// @f4 0x142197500
namespace f4m_142197500 {
// src: PC_PDB_2019 0x142197500 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142ebfd90[];
uint8_t* FUN_142080150(uint8_t*);
void FUN_142060270(uint8_t*, uint8_t*);

uint8_t* FUN_142197500(uint8_t* self, uint8_t* a1, uint8_t* a2, uint8_t* a3, uint8_t* a4)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* r0;
    uint64_t t1;
    uint32_t t2;
    r0 = FUN_142080150(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        FUN_142060270(r0, a2);
        *(uint64_t*)(r0) = (uint64_t)DAT_142ebfd90;
        t1 = *(uint64_t*)(a3);
        *(uint64_t*)(r0 + 0x40) = t1;
        *(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x18) = (*(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x18) + 1);
        *(uint64_t*)(r0 + 0x48) = (uint64_t)a4;
        if (((uint64_t)a4 != (uint64_t)0)) {
            t2 = *(uint32_t*)((uint8_t*)(uint8_t*)a4 + 0x20);
            *(uint32_t*)((uint8_t*)(uint8_t*)a4 + 0x20) = ((t2 + 1) & 0x8fbfffffu);
            v0 = (uint8_t*)((t2 + 1) & 0x8fbfffffu);
        } else {
            v0 = DAT_142ebfd90;
        }
        *(uint64_t*)(a1) = (uint64_t)r0;
        v1 = r0;
        v2 = v0;
    } else {
        *(uint64_t*)(a1) = (uint64_t)0;
        v1 = 0;
        v2 = 0;
    }
    return a1;
}
}   // namespace f4m_142197500

// @f4 0x142197590
namespace f4m_142197590 {
void *FUN_142080150(void *key);
void *FUN_1421675a0(void *parent, void *key);

void **FUN_142197590(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_1421675a0(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_142197590

// @f4 0x1421975e0
namespace f4m_1421975e0 {
extern "C" const void* const DAT_142ec0860[];
extern "C" void FUN_142122ec0(void* self);

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

class String
{
public:
    __declspec(nothrow) String();

private:
    void* pNode;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits { class Traits; }

class Instance
{
public:
    __declspec(nothrow) Instance(InstanceTraits::Traits& traits);
    const void* const* vtable;

private:
    char instanceState[0x38];
};

namespace Instances { namespace fl { class RegExp; } }

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
class RegExp : public Object
{
public:
    static Pickable<Instances::fl::RegExp> MakeInstance(RegExp& t);
};
}
}

namespace Instances
{
namespace fl
{
class RegExp : public Instance
{
public:
    __forceinline explicit RegExp(InstanceTraits::Traits& traits) : Instance(traits)
    {
        field40 = 0;
        field48 = -1;
        const void* const** vt = (const void* const**)this;
        *vt = DAT_142ec0860;
        field4c = 0;
        FUN_142122ec0(strBuf);
        field58 = 0;
        field5c = 0;
        field60 = 0x800;
        field64 = 0;
    }

private:
    __int64 field40;
    int field48;
    int field4c;
    char strBuf[8];
    char field58;
    char pad59[3];
    int field5c;
    int field60;
    char field64;
};
}
}

namespace InstanceTraits
{
namespace fl
{
// src: PC_PDB_2019 0x1421975e0
Pickable<Instances::fl::RegExp> RegExp::MakeInstance(RegExp& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl::RegExp>(
        storage ? new (storage) Instances::fl::RegExp(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_1421975e0

// @f4 0x142197680
namespace f4m_142197680 {
extern "C" const void* const DAT_142ec1950[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    char nodeState[0x18];
    unsigned long RefCount;
};

struct ASString
{
    ASStringNode* pNode;

    ASString& operator=(const ASString& other)
    {
        pNode = other.pNode;
        ++pNode->RefCount;
        return *this;
    }
};

class MemoryHeap
{
public:
    virtual void slot08() {}
    virtual void slot10() {}
    virtual void slot18() {}
    virtual void slot20() {}
    virtual void slot28() {}
    virtual void slot30() {}
    virtual void slot38() {}
    virtual void slot40() {}
    virtual void slot48() {}
    virtual void slot50() {}
    virtual void* Alloc(unsigned int size, unsigned int flags) { return 0; }
};

struct VM
{
    char vmState[0x30];
    MemoryHeap* pHeap;
};

namespace AS3
{
class Traits
{
public:
    char traitsState[0x80];
    VM* pVM;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
}

class Instance
{
public:
    __declspec(nothrow) explicit Instance(InstanceTraits::Traits& traits);

    const void* const* vtable;
    char instanceState[0x20];
    AS3::Traits* pTraits;
    char instanceTail[0x10];
};

namespace Instances
{
namespace fl
{
class Object : public AS3::Instance
{
public:
    __forceinline explicit Object(InstanceTraits::Traits& traits) : AS3::Instance(traits) {}
};

template <class T>
class SPtr
{
public:
    SPtr& operator=(T* value)
    {
        p = value;
        if (p)
        {
            unsigned int* counter = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(p) + 0x20);
            unsigned int next = *counter + 1;
            *counter = next & 0x8fbfffff;
        }
        return *this;
    }

private:
    T* p;
};

class XML : public Object
{
public:
    __forceinline explicit XML(InstanceTraits::Traits& traits) : Object(traits)
    {
        ((const void**)this)[0] = DAT_142ec1950;
    }

    ASString Text;
    SPtr<XML> Parent;
};
}
}

namespace InstanceTraits
{
namespace fl
{
class XML : public Object
{
public:
    Pickable<Instances::fl::XML> MakeInstance(InstanceTraits::Traits& t, const ASString& n, Instances::fl::XML* p);
};

// src: PC_PDB_2019 0x142197680
Pickable<Instances::fl::XML> XML::MakeInstance(InstanceTraits::Traits& t, const ASString& n, Instances::fl::XML* p)
{
    void* storage = this->pVM->pHeap->Alloc(0x50, 0);
    if (storage)
    {
        Instances::fl::XML* obj = new (storage) Instances::fl::XML(t);
        obj->Text = n;
        obj->Parent = p;
        return Pickable<Instances::fl::XML>(obj);
    }
    return Pickable<Instances::fl::XML>(0);
}
}
}
}
}
}
}   // namespace f4m_142197680

// @f4 0x142197720
namespace f4m_142197720 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

void FUN_1420b71c0(void*, void*);

void* FUN_142197720(Object* apArg1, void* apArg2)
{
    FUN_1420b71c0(apArg2, apArg1->m28);
    return apArg2;
}
}   // namespace f4m_142197720

// @f4 0x142197740
namespace f4m_142197740 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0;
    uint8_t pad8[0x38];
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    uint8_t pad0[0x48];
    Object5* m48;
    unsigned char m50;
};

struct Object4
{
    Object6* m0;
};

struct Object5
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18;
};

extern unsigned char DAT_142ec25a0[];
void FUN_142060270(Object*, void*);
Object* FUN_142080150(void*, void*, void*);
void* FUN_1420d1a30(void*, void*);
void* FUN_1420d1b30(void*, void*);
void FUN_1421aca00(void*);

void* FUN_142197740(void* apThis, Object2* t, void* target_obj, void* target_prop, Object4* target_ns, void* apArg6)
{
    Object* result = (Object*)(FUN_142080150(target_obj, t, target_obj));
    if (result != 0)
    {
        FUN_142060270(result, target_obj);
        result->m0 = DAT_142ec25a0;
        result->m40 = 0;
        result->m48 = 0;
        result->m50 = 0;
        result->m58 = 0;
        result->m60 = 0;
        result->m68 = 0;
    }
    else
    {
        result = 0;
    }
    t->m0 = (Object3*)result;
    FUN_1420d1b30(&result->m40, target_prop);
    Object3* value10 = t->m0;
    Object6* value9 = target_ns->m0;
    if (value10->m48 != 0)
    {
        void* value7 = value10->m48;
        if (--value10->m48->m18 == 0)
        {
            FUN_1421aca00(value7);
        }
    }
    value10->m48 = (Object5*)value9;
    if (value9 != 0)
    {
        ++value9->m18;
    }
    FUN_1420d1a30(&t->m0->m50, apArg6);
    return t;
}
}   // namespace f4m_142197740

// @f4 0x142197810
namespace f4m_142197810 {
extern void FUN_142197740(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_142197810(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5)
{
  FUN_142197740((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5));
  return argument2;
}
}   // namespace f4m_142197810

// @f4 0x142197aa0
namespace f4m_142197aa0 {
extern void FUN_1420b7230(uint64_t, uint64_t);
extern void FUN_142197740(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_1421aca00(uint64_t);

uint64_t FUN_142197aa0(int64_t argument1,uint64_t argument2)
{
  int *value1;
  uint64_t value2;
  int64_t value3;
  int64_t value4;
  int64_t home8;

  value2 = *(uint64_t *)(argument1 + 0x28);
  value3 = *(int64_t *)(argument1 + 0x50);
  if (((value3 == 0) || (*(int64_t *)(argument1 + 0x40) == 0)) ||
     (value4 = *(int64_t *)(argument1 + 0x48), value4 == 0)) {
    FUN_1420b7230((uint64_t)(argument2), (uint64_t)(value2));
  }
  else {
    *(int *)(value4 + 0x18) = *(int *)(value4 + 0x18) + 1;
    home8 = value4;
    FUN_142197740((uint64_t)(value2), (uint64_t)(argument2), (uint64_t)(value2), (uint64_t)(*(uint64_t *)(argument1 + 0x40)), (uint64_t)(&home8), (uint64_t)(value3));
    value1 = (int *)(value4 + 0x18);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      FUN_1421aca00((uint64_t)(value4));
      return argument2;
    }
  }
  return argument2;
}
}   // namespace f4m_142197aa0

// @f4 0x142197b30
namespace f4m_142197b30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x80];
    Object2* m80; // +0x80
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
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
    virtual void* vf10(int, int, void*);
};

struct Object4
{
    void* m0; // +0x0
};

void* FUN_142168130(void*, void*, void*, void*, void*, void*);

void* FUN_142197b30(Object* apArg1, Object4* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, void* apArg7)
{
    void* result = apArg1->m80->m30->vf10(0 + 0x60, 0, apArg4);
    if (result != 0)
    {
        void* result2 = FUN_142168130(result, apArg3, apArg4, apArg5, apArg6, apArg7);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_142197b30

// @f4 0x142197bc0
namespace f4m_142197bc0 {
// src: reasoned names for the XML and XMLComment dispatch tables
extern const uintptr_t DAT_142ec1950;
extern const uintptr_t DAT_142ec23d0;

namespace Scaleform
{
// src: PC_PDB_2019, Scaleform heap allocation interface
struct AllocInfo;
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapSlot1();
    virtual void HeapSlot2();
    virtual void HeapSlot3();
    virtual void HeapSlot4();
    virtual void HeapSlot5();
    virtual void HeapSlot6();
    virtual void HeapSlot7();
    virtual void HeapSlot8();
    virtual void HeapSlot9();
    virtual void* Alloc(size_t size, const AllocInfo* info = nullptr);
};

// src: PC_PDB_2019, ownership transfer result
template <class T>
class Pickable
{
public:
    Pickable() {}
    explicit Pickable(T* object) : pV(object) {}

private:
    T* pV;
};

// src: reasoned name for constructing an ownership transfer result
template <class T>
Pickable<T> MakePickable(T* object)
{
    return Pickable<T>(object);
}

namespace GFx
{
// src: PC_PDB_2019, string node and handle; node layout inferred from its reference count
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
};

class ASConstString
{
protected:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    void Initialize(const ASString& text)
    {
        pNode = text.pNode;
        pNode->AddRef();
    }
};

namespace AS3
{
// src: reasoned partial VM layout for retrieving the allocation heap
class VM
{
    uintptr_t vmHeader0;
    uintptr_t vmHeader1;
    uintptr_t vmHeader2;
    uintptr_t vmHeader3;
    uintptr_t vmHeader4;
    uintptr_t vmHeader5;
    MemoryHeap* pHeap;

public:
    MemoryHeap* GetMemoryHeap() const { return pHeap; }
};

// src: reasoned partial layout for the VM link in the traits base
class Traits
{
    uintptr_t traitsHeader0;
    uintptr_t traitsHeader1;
    uintptr_t traitsHeader2;
    uintptr_t traitsHeader3;
    uintptr_t traitsHeader4;
    uintptr_t traitsHeader5;
    uintptr_t traitsHeader6;
    uintptr_t traitsHeader7;
    uintptr_t traitsHeader8;
    uintptr_t traitsHeader9;
    uintptr_t traitsHeader10;
    uintptr_t traitsHeader11;
    uintptr_t traitsHeader12;
    uintptr_t traitsHeader13;
    uintptr_t traitsHeader14;
    uintptr_t traitsHeader15;
    VM* pVM;

public:
    VM& GetVM() const { return *pVM; }
};

namespace InstanceTraits
{
// src: PC_PDB_2019, instance traits inherit the AS3 traits base
class Traits : public AS3::Traits
{};
}

// src: PC_PDB_2019 for the constructor; reference count and dispatch inferred from initialization
class Instance
{
public:
    explicit Instance(InstanceTraits::Traits& traits) throw();

    void AddRef()
    {
        const uint32_t referenceMask = 0x8FBFFFFF;
        RefCount = (RefCount + 1) & referenceMask;
    }

protected:
    const uintptr_t* pVtable;

private:
    uintptr_t instanceHeader1;
    uintptr_t instanceHeader2;
    uintptr_t instanceHeader3;
    uint32_t RefCount;
    uint32_t instanceHeaderFlags;
    uintptr_t instanceHeader5;
    uintptr_t instanceHeader6;
    uintptr_t instanceHeader7;
};

// src: PC_PDB_2019 for the smart pointer; retention inferred from XML parent initialization
template <class T>
class SPtr
{
public:
    void Initialize(T* object)
    {
        pObject = object;
        if (object)
            object->AddRef();
    }

private:
    T* pObject;
};

namespace Instances
{
namespace fl
{
// src: PC_PDB_2019, XML object inheritance and member layout
class Object : public Instance
{};

class XML : public Object
{
public:
    void InitializeText(const ASString& text)
    {
        pVtable = &DAT_142ec1950;
        Text.Initialize(text);
    }

    void InitializeParent(XML* parent)
    {
        Parent.Initialize(parent);
    }

private:
    ASString Text;
    SPtr<XML> Parent;
};

class XMLComment : public XML
{
public:
    void SetCommentDispatch() { pVtable = &DAT_142ec23d0; }
};
}
}

namespace InstanceTraits
{
namespace fl
{
class XML : public Traits
{
public:
    Pickable<Instances::fl::XMLComment> MakeInstanceComment(Traits& t, const ASString& n,
                                                            Instances::fl::XML* p);
};
}
}
}
}
}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142197bc0
Pickable<Instances::fl::XMLComment> InstanceTraits::fl::XML::MakeInstanceComment(
    Traits& t, const ASString& n, Instances::fl::XML* p)
{
    typedef Instances::fl::XMLComment Comment;
    Pickable<Comment> result;
    Comment* comment = static_cast<Comment*>(GetVM().GetMemoryHeap()->Alloc(sizeof(Comment)));
    if (comment)
    {
        new (static_cast<Instance*>(comment)) Instance(t);
        comment->InitializeText(n);
        comment->InitializeParent(p);
        result = MakePickable(comment);
        comment->SetCommentDispatch();
    }
    else
    {
        result = Pickable<Comment>(nullptr);
    }
    return result;
}
}   // namespace f4m_142197bc0

// @f4 0x142197c70
namespace f4m_142197c70 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
template <class T>
class Pickable
{
public:
    Pickable(T* p) : pV(p) {}
    T* pV;
};

struct AllocInfo;

class MemoryHeap
{
public:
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
    virtual void* vf10(unsigned __int64 size, const AllocInfo* info);
};

namespace GFx {
class ASString;

namespace AS3 {
namespace Instances {
namespace fl {
class Namespace;
class XMLElement;
class XML;
}
}

struct Object2
{
    uint8_t pad0[0x30];
    MemoryHeap* m30;
};

namespace InstanceTraits {
class Traits;

namespace fl {
class XML
{
public:
    Pickable<Instances::fl::XMLElement> MakeInstanceElement(Traits& t, Instances::fl::Namespace& ns, ASString& n, Instances::fl::XML* p);
    uint8_t pad0[0x80];
    Object2* m80;
};
}
}
}
}
}

Scaleform::GFx::AS3::Instances::fl::XMLElement* FUN_142168280(void*, Scaleform::GFx::AS3::InstanceTraits::Traits*, Scaleform::GFx::AS3::Instances::fl::Namespace*, Scaleform::GFx::ASString*, Scaleform::GFx::AS3::Instances::fl::XML*);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
namespace fl {
// src: PC_PDB_2019 0x142197c70
Pickable<Instances::fl::XMLElement> XML::MakeInstanceElement(Traits& t, Instances::fl::Namespace& ns, ASString& n, Instances::fl::XML* p)
{
    void* mem = m80->m30->vf10(0xa0, 0);
    if (mem != 0)
    {
        return Pickable<Instances::fl::XMLElement>(FUN_142168280(mem, &t, &ns, &n, p));
    }
    return Pickable<Instances::fl::XMLElement>(0);
}
}
}
}
}
}
}   // namespace f4m_142197c70

// @f4 0x142197d00
namespace f4m_142197d00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x80];
    Object2* m80; // +0x80
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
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
    virtual void* vf10(int, int, void*);
};

struct Object4
{
    void* m0; // +0x0
};

void* FUN_142168590(void*, void*, void*, void*, void*);

void* FUN_142197d00(Object* apArg1, Object4* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6)
{
    void* result = apArg1->m80->m30->vf10(0 + 0x58, 0, apArg4);
    if (result != 0)
    {
        void* result2 = FUN_142168590(result, apArg3, apArg4, apArg5, apArg6);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_142197d00

// @f4 0x142197d90
namespace f4m_142197d90 {

// src: reasoned names for the XML and XMLText dispatch tables
extern const uintptr_t DAT_142ec1950;
extern const uintptr_t DAT_142ec2050;

namespace Scaleform
{
// src: PC_PDB_2019, Scaleform heap allocation interface
struct AllocInfo;
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapSlot1();
    virtual void HeapSlot2();
    virtual void HeapSlot3();
    virtual void HeapSlot4();
    virtual void HeapSlot5();
    virtual void HeapSlot6();
    virtual void HeapSlot7();
    virtual void HeapSlot8();
    virtual void HeapSlot9();
    virtual void* Alloc(size_t size, const AllocInfo* info = nullptr);
};

// src: PC_PDB_2019, ownership transfer result
template <class T>
class Pickable
{
public:
    Pickable() {}
    explicit Pickable(T* object) : pV(object) {}

private:
    T* pV;
};

// src: reasoned name for constructing an ownership transfer result
template <class T>
Pickable<T> MakePickable(T* object)
{
    return Pickable<T>(object);
}

namespace GFx
{
// src: PC_PDB_2019, string node and handle; node layout inferred from its reference count
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
};

class ASConstString
{
protected:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    void Initialize(const ASString& text)
    {
        pNode = text.pNode;
        pNode->AddRef();
    }
};

namespace AS3
{
// src: reasoned partial VM layout for retrieving the allocation heap
class VM
{
    uintptr_t vmHeader0;
    uintptr_t vmHeader1;
    uintptr_t vmHeader2;
    uintptr_t vmHeader3;
    uintptr_t vmHeader4;
    uintptr_t vmHeader5;
    MemoryHeap* pHeap;

public:
    MemoryHeap* GetMemoryHeap() const { return pHeap; }
};

// src: reasoned partial layout for the VM link in the traits base
class Traits
{
    uintptr_t traitsHeader0;
    uintptr_t traitsHeader1;
    uintptr_t traitsHeader2;
    uintptr_t traitsHeader3;
    uintptr_t traitsHeader4;
    uintptr_t traitsHeader5;
    uintptr_t traitsHeader6;
    uintptr_t traitsHeader7;
    uintptr_t traitsHeader8;
    uintptr_t traitsHeader9;
    uintptr_t traitsHeader10;
    uintptr_t traitsHeader11;
    uintptr_t traitsHeader12;
    uintptr_t traitsHeader13;
    uintptr_t traitsHeader14;
    uintptr_t traitsHeader15;
    VM* pVM;

public:
    VM& GetVM() const { return *pVM; }
};

namespace InstanceTraits
{
// src: PC_PDB_2019, instance traits inherit the AS3 traits base
class Traits : public AS3::Traits
{};
}

// src: PC_PDB_2019 for the constructor; reference count and dispatch inferred from initialization
class Instance
{
public:
    explicit Instance(InstanceTraits::Traits& traits) throw();

    void AddRef()
    {
        const uint32_t referenceMask = 0x8FBFFFFF;
        RefCount = (RefCount + 1) & referenceMask;
    }

protected:
    const uintptr_t* pVtable;

private:
    uintptr_t instanceHeader1;
    uintptr_t instanceHeader2;
    uintptr_t instanceHeader3;
    uint32_t RefCount;
    uint32_t instanceHeaderFlags;
    uintptr_t instanceHeader5;
    uintptr_t instanceHeader6;
    uintptr_t instanceHeader7;
};

// src: PC_PDB_2019 for the smart pointer; retention inferred from XML parent initialization
template <class T>
class SPtr
{
public:
    void Initialize(T* object)
    {
        pObject = object;
        if (object)
            object->AddRef();
    }

private:
    T* pObject;
};

namespace Instances
{
namespace fl
{
// src: PC_PDB_2019, XML object inheritance and member layout
class Object : public Instance
{};

class XML : public Object
{
public:
    void InitializeText(const ASString& text)
    {
        pVtable = &DAT_142ec1950;
        Text.Initialize(text);
    }

    void InitializeParent(XML* parent)
    {
        Parent.Initialize(parent);
    }

private:
    ASString Text;
    SPtr<XML> Parent;
};

class XMLText : public XML
{
public:
    void SetCommentDispatch() { pVtable = &DAT_142ec2050; }
};
}
}

namespace InstanceTraits
{
namespace fl
{
class XML : public Traits
{
public:
    Pickable<Instances::fl::XMLText> MakeInstanceText(Traits& t, const ASString& n,
                                                            Instances::fl::XML* p);
};
}
}
}
}
}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142197d90
Pickable<Instances::fl::XMLText> InstanceTraits::fl::XML::MakeInstanceText(
    Traits& t, const ASString& n, Instances::fl::XML* p)
{
    typedef Instances::fl::XMLText Comment;
    Pickable<Comment> result;
    Comment* comment = static_cast<Comment*>(GetVM().GetMemoryHeap()->Alloc(sizeof(Comment)));
    if (comment)
    {
        new (static_cast<Instance*>(comment)) Instance(t);
        comment->InitializeText(n);
        comment->InitializeParent(p);
        result = MakePickable(comment);
        comment->SetCommentDispatch();
    }
    else
    {
        result = Pickable<Comment>(nullptr);
    }
    return result;
}
}   // namespace f4m_142197d90

// @f4 0x142197e40
namespace f4m_142197e40 {
// MakeInstanceText of the XML instance traits: builds the string node for the
// text, allocates the instance from the VM heap and wires text and parent into it.
// src: PC_PDB_2019 0x142197e40

extern "C"
{
void  FUN_1421aca00(void* node);                                                    // ReleaseNode
void  FUN_142060270(void* object, void* traits);                                    // Instance::Instance
extern const unsigned char DAT_142ec1950[];
extern const unsigned char DAT_142ec2050[];
}

struct StringDataPtr
{
    const char*        pStr;    // +0x00
    unsigned __int64   Size;    // +0x08
};

namespace Scaleform
{
namespace GFx
{
struct ASStringNode
{
    char pad00[0x18];
    int  RefCount;              // +0x18
};

struct ASStringManager
{
    char pad00[0x208];
    ASStringManager* pStringManager;    // +0x208

    ASStringNode* CreateStringNode(const char* pStr, unsigned __int64 size);
};
}
}

struct MemoryHeap;

struct MemoryHeapVtbl
{
    char pad00[0x50];
    void* (__fastcall* Alloc)(MemoryHeap* heap, unsigned __int64 size, unsigned __int64 align);  // +0x50
};

struct MemoryHeap
{
    MemoryHeapVtbl* vtable;     // +0x00
};

struct VM
{
    char pad00[0x10];
    Scaleform::GFx::ASStringManager* StringManagerRef;  // +0x10
    char pad18[0x18];
    MemoryHeap*      MHeap;             // +0x30
};

struct AS3Traits
{
    char pad00[0x80];
    VM*  pVM;                   // +0x80
};

struct ASString
{
    Scaleform::GFx::ASStringNode* pNode;    // +0x00
};

struct XMLInstance
{
    char pad00[0x20];
    unsigned int RefCount;      // +0x20
    char pad24[0x1C];
    Scaleform::GFx::ASStringNode* TextNode; // +0x40
    XMLInstance*  Parent;       // +0x48
};

struct XMLText
{
    void*        pVtbl;         // +0x00
    char pad08[0x18];
    unsigned int RefCount;      // +0x20
    char pad24[0x1C];
    Scaleform::GFx::ASStringNode* TextNode; // +0x40
    XMLInstance*  Parent;       // +0x48
};

template <class T>
class Pickable
{
public:
    T* pV;                      // +0x00

    Pickable(T* pv = 0) : pV(pv) {}
    Pickable(const Pickable& other) : pV(other.pV) {}
};

struct XML
{
    Pickable<XMLText> MakeInstanceText(AS3Traits* t, const StringDataPtr* txt, XMLInstance* p);
};

Pickable<XMLText> XML::MakeInstanceText(AS3Traits* t, const StringDataPtr* txt, XMLInstance* p)
{
    VM* pVM = t->pVM;
    Scaleform::GFx::ASStringManager* stringManager = pVM->StringManagerRef;
    Scaleform::GFx::ASStringManager* pool = stringManager->pStringManager;
    Scaleform::GFx::ASStringNode* node = pool->CreateStringNode(txt->pStr, txt->Size);
    ASString text;
    text.pNode = node;
    text.pNode->RefCount++;

    MemoryHeap* heap = pVM->MHeap;
    XMLText* obj = (XMLText*)heap->vtable->Alloc(heap, sizeof(XMLText), 0);
    if (obj)
    {
        FUN_142060270(obj, t);
        obj->pVtbl = (void*)DAT_142ec1950;
        obj->TextNode = text.pNode;
        text.pNode->RefCount++;
        obj->Parent = p;
        if (p)
            p->RefCount = (p->RefCount + 1) & 0x8FBFFFFF;
        obj->pVtbl = (void*)DAT_142ec2050;
    }
    else
        obj = nullptr;

    Pickable<XMLText> result(obj);
    if (--text.pNode->RefCount == 0)
        FUN_1421aca00(text.pNode);
    return result;
}
}   // namespace f4m_142197e40

// @f4 0x142197f10
namespace f4m_142197f10 {
struct Factory_142197f10
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void* unk70(void* source, uint32_t size, uint32_t* capacity) = 0;
};

struct Nested_142197f10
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
    void* unk80;     
};

struct Source_142197f10
{
    uint64_t unk00;            
    uint64_t unk08;            
    uint64_t unk10;            
    uint64_t unk18;            
    uint64_t unk20;            
    Nested_142197f10* nested;  
};

struct Result_142197f10
{
    void* value;  
};

extern "C" Factory_142197f10* DAT_146577eb0;

void* FUN_142165130(void* object, void* context, void* data, void* tag);

Result_142197f10* FUN_142197f10(Source_142197f10* source, Result_142197f10* result,
                                void* context, void* tag)
{
    uint32_t capacity = 0x148;
    void* created = DAT_146577eb0->unk70(source, 0xf0, &capacity);

    if (created)
    {
        Nested_142197f10* nested = source->nested;
        void* data = nested->unk80;
        result->value = FUN_142165130(created, context, data, tag);
    }
    else
        result->value = 0;

    return result;
}
}   // namespace f4m_142197f10

// @f4 0x142197fa0
namespace f4m_142197fa0 {
namespace Scaleform {

template <class T> class Pickable {
public:
    T *pV;
    Pickable() : pV(0) {}
    explicit Pickable(T *p) : pV(p) {}
};

template <class T> class Ptr {
public:
    T *pPtr;
    T *operator->() const { return pPtr; }
    operator T *() const { return pPtr; }
};

namespace GFx {

class ASConstString {
    char m_data[8];
};

class ASString : public ASConstString {
};

namespace AS3 {

namespace Abc {
enum NamespaceKind {
    NAMESPACE_KIND_PUBLIC = 0,
    NAMESPACE_KIND_INTERNAL,
    NAMESPACE_KIND_PROTECTED,
    NAMESPACE_KIND_PRIVATE,
    NAMESPACE_KIND_EXPLICIT
};
}

class Value {
    unsigned long Flags;
    char m_bonus[8];
    char m_value[16];
};

namespace Instances {
namespace fl {
class Namespace;
}
}

class NamespaceInstanceFactory {
public:
    Pickable<Instances::fl::Namespace> MakeNamespace(Abc::NamespaceKind kind,
                                                      ASString const &uri,
                                                      Value const &prefix);
};

namespace InstanceTraits {
namespace fl {

class Namespace {
    char m_pad[0xf0];
    Ptr<NamespaceInstanceFactory> pNamespaceFactory;

public:
    Pickable<Instances::fl::Namespace> MakeInternedInstance(Abc::NamespaceKind kind,
                                                            ASString const &uri,
                                                            Value const &prefix);
};

// src: PC_PDB_2019 0x142197fa0
Pickable<Instances::fl::Namespace> Namespace::MakeInternedInstance(Abc::NamespaceKind kind,
                                                                   ASString const &uri,
                                                                   Value const &prefix)
{
    return pNamespaceFactory->MakeNamespace(kind, uri, prefix);
}

}
}

}
}

}
}   // namespace f4m_142197fa0
