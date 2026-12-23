// src/f4staging/f4blk_1420b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420b7040
namespace f4m_1420b7040 {
struct Manager_1420b7040 {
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
    virtual void* unk50(uint32_t id, uint32_t* type);
};

struct Owner_1420b7040 {
    uint8_t unk00[0x30];
    Manager_1420b7040* manager;   
};

struct Context_1420b7040 {
    uint8_t unk00[0x68];
    uint32_t id;                  
    uint8_t unk6c[0x14];
    Owner_1420b7040* owner;       
};

void* FUN_1421652a0(void* object, Context_1420b7040* context);

void** FUN_1420b7040(void** slot, Context_1420b7040* context)
{
    uint32_t type = 0x151;
    void* found = context->owner->manager->unk50(context->id, &type);
    if (found)
        *slot = FUN_1421652a0(found, context);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1420b7040

// @f4 0x1420b70b0
namespace f4m_1420b70b0 {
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
class ASString {};

namespace AS3
{
class VM {};
class NamespaceInstanceFactory {};
class Value {};

namespace Abc
{
enum NamespaceKind : int
{
    NamespaceKind_Package = 8,
    NamespaceKind_PackageInternal = 24
};
}

struct AllocInfo
{
    unsigned int StatId;
};

class Heap
{
public:
    virtual void* Slot00();
    virtual void* Slot08();
    virtual void* Slot10();
    virtual void* Slot18();
    virtual void* Slot20();
    virtual void* Slot28();
    virtual void* Slot30();
    virtual void* Slot38();
    virtual void* Slot40();
    virtual void* Slot48();
    virtual void* Slot50();
    virtual void* Slot58();
    virtual void* Slot60();
    virtual void* Slot68();
    __declspec(nothrow) virtual void* Alloc(void* owner, unsigned int statId, const AllocInfo* info);
};

extern "C" Heap* DAT_146577eb0;

namespace Instances
{
namespace fl
{
class Namespace;
}
}

class Traits
{
public:
    void* Alloc() const;
    VM* GetVM() const { return pVM; }
    NamespaceInstanceFactory* GetFactory() const { return pFactory; }

protected:
    char traitsState[0x80];
    VM* pVM;
    char moreState[0x68];
    NamespaceInstanceFactory* pFactory;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Namespace : public Traits
{
public:
    Pickable<Instances::fl::Namespace> MakeInstance(
        Abc::NamespaceKind kind, const ASString& uri, const Value& prefix);
};
}
}

namespace InstanceTraits
{
namespace fl
{
class Namespace;
}
}

namespace Instances
{
namespace fl
{
class Namespace
{
    friend class InstanceTraits::fl::Namespace;

protected:
    __declspec(nothrow) Namespace(VM& vm, NamespaceInstanceFactory* factory, Abc::NamespaceKind kind,
              const ASString& uri, const Value& prefix);
};
}
}

namespace InstanceTraits
{
namespace fl
{
// src: PC_PDB_2019 0x1420b70b0
Pickable<Instances::fl::Namespace> Namespace::MakeInstance(
    Abc::NamespaceKind kind, const ASString& uri, const Value& prefix)
{
    AllocInfo info = { 0x148 };
    void* storage = DAT_146577eb0->Alloc(this, 0x68, &info);
    return Pickable<Instances::fl::Namespace>(
        storage ? new (storage) Instances::fl::Namespace(*GetVM(), GetFactory(), kind, uri, prefix) : 0);
}
}
}
}
}
}
}   // namespace f4m_1420b70b0

// @f4 0x1420b7150
namespace f4m_1420b7150 {
struct Manager_1420b7150 {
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
    virtual void* unk50(uint32_t id, uint32_t* type);
};

struct Owner_1420b7150 {
    uint8_t unk00[0x30];
    Manager_1420b7150* manager;   
};

struct Context_1420b7150 {
    uint8_t unk00[0x68];
    uint32_t id;                  
    uint8_t unk6c[0x14];
    Owner_1420b7150* owner;       
};

void* FUN_142166f40(void* object, Context_1420b7150* context);

void** FUN_1420b7150(void** slot, Context_1420b7150* context)
{
    uint32_t type = 0x151;
    void* found = context->owner->manager->unk50(context->id, &type);
    if (found)
        *slot = FUN_142166f40(found, context);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1420b7150

// @f4 0x1420b71c0
namespace f4m_1420b71c0 {
struct Manager_1420b71c0 {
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
    virtual void* unk50(uint32_t id, uint32_t* type);
};

struct Owner_1420b71c0 {
    uint8_t unk00[0x30];
    Manager_1420b71c0* manager;   
};

struct Context_1420b71c0 {
    uint8_t unk00[0x68];
    uint32_t id;                  
    uint8_t unk6c[0x14];
    Owner_1420b71c0* owner;       
};

void* FUN_142168070(void* object, Context_1420b71c0* context);

void** FUN_1420b71c0(void** slot, Context_1420b71c0* context)
{
    uint32_t type = 0x151;
    void* found = context->owner->manager->unk50(context->id, &type);
    if (found)
        *slot = FUN_142168070(found, context);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1420b71c0

// @f4 0x1420b7230
namespace f4m_1420b7230 {
struct Manager_1420b7230 {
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
    virtual void* unk50(uint32_t id, uint32_t* type);
};

struct Owner_1420b7230 {
    uint8_t unk00[0x30];
    Manager_1420b7230* manager;   
};

struct Context_1420b7230 {
    uint8_t unk00[0x68];
    uint32_t id;                  
    uint8_t unk6c[0x14];
    Owner_1420b7230* owner;       
};

void* FUN_142168410(void* object, Context_1420b7230* context);

void** FUN_1420b7230(void** slot, Context_1420b7230* context)
{
    uint32_t type = 0x151;
    void* found = context->owner->manager->unk50(context->id, &type);
    if (found)
        *slot = FUN_142168410(found, context);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1420b7230

// @f4 0x1420b72a0
namespace f4m_1420b72a0 {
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
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x1a8];
    Object5* m1a8; // +0x1a8
    uint8_t pad1b0[0x30];
    Object6* m1e0; // +0x1e0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object6
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};

extern int DAT_146577d08;
extern int DAT_146577d28;
extern void* DAT_146577d10;
void* FUN_142197fa0(void*, void*, int, Object*, void*);
void* FUN_142936bcc(void (*)(), Object4*, int, Object*);
void FUN_142c01110();

void* FUN_1420b72a0(Object3* apArg1, Object4* apArg2, int apArg3, Object* apArg4)
{
    if (apArg4->m0->m20 == 0 && apArg3 == 0)
    {
        Object5* hoist0 = apArg1->m1a8;
        apArg2->m0 = hoist0;
        if (hoist0 != 0)
        {
            hoist0->m20 = (hoist0->m20 + 1) & 0x8fbfffff;
        }
        return apArg2;
    }
    void* value5 = apArg1->m1e0->mc8;
    if ((DAT_146577d28 & 1) == 0)
    {
        void* value3 = apArg1->m1e0->mc8;
        DAT_146577d28 = DAT_146577d28 | 1;
        DAT_146577d08 = 0;
        DAT_146577d10 = 0;
        FUN_142936bcc(FUN_142c01110, apArg2, apArg3, apArg4);
        value5 = value3;
    }
    FUN_142197fa0(value5, apArg2, apArg3, apArg4, &DAT_146577d08);
    return apArg2;
}
}   // namespace f4m_1420b72a0

// @f4 0x1420b7370
namespace f4m_1420b7370 {
struct RefCounted_1420b7370
{
    uint8_t unk00[0x18];
    long refCount;                
};

struct Holder_1420b7370
{
    uint8_t unk00[0x10];
    void* unk10;                  
};

struct Object_1420b7370
{
    void* first;                  
    void* second;                 
};

RefCounted_1420b7370* FUN_1421ac390(void* manager, void* first, void* second);
void FUN_1420b72a0(void* self, void* arg, uint32_t flags, RefCounted_1420b7370** ref);
void FUN_1421aca00(RefCounted_1420b7370* object);

void* FUN_1420b7370(Holder_1420b7370* self, void* arg, uint32_t flags, Object_1420b7370* pair)
{
    void* manager = *(void**)((uint8_t*)self->unk10 + 0x208);
    RefCounted_1420b7370* ref = FUN_1421ac390(manager, pair->first, pair->second);
    ++ref->refCount;
    FUN_1420b72a0(self, arg, flags, &ref);
    RefCounted_1420b7370* local = ref;
    if (--local->refCount == 0)
        FUN_1421aca00(local);
    return arg;
}
}   // namespace f4m_1420b7370

// @f4 0x1420b73e0
namespace f4m_1420b73e0 {
struct RefCounted_1420b7370;

struct RefCounted_1420b73e0
{
    uint8_t unk00[0x18];
    int refCount;                 
};

struct Owner_1420b73e0
{
    uint8_t unk00[0x10];
    void* unk10;                  
};

extern char DAT_142c4bb83;

RefCounted_1420b73e0* FUN_1421abf60(void* manager, const char* name);
void FUN_1420b72a0(void*,void*,uint32_t,RefCounted_1420b7370**);
void FUN_1421aca00(RefCounted_1420b7370*);

void* FUN_1420b73e0(Owner_1420b73e0* owner, void* arg, uint32_t flags, const char* name)
{
    void* manager = *(void**)((uint8_t*)owner->unk10 + 0x208);
    const char* resolvedName = name != 0 ? name : &DAT_142c4bb83;

    RefCounted_1420b73e0* object = FUN_1421abf60(manager, resolvedName);
    RefCounted_1420b73e0* handle = object;
    ++object->refCount;

    FUN_1420b72a0((void*)owner, arg, flags, (RefCounted_1420b7370**)&handle);

    RefCounted_1420b73e0* current = handle;
    if (--current->refCount == 0)
        FUN_1421aca00((RefCounted_1420b7370*)current);

    return arg;
}
}   // namespace f4m_1420b73e0

// @f4 0x1420b7770
namespace f4m_1420b7770 {
// src: PC_PDB_2019 0x1420b7770 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_1421ac390(uint8_t*, uint8_t*, uint64_t);
void FUN_1421b0770(uint64_t, uint8_t*, uint64_t, uint32_t);

uint8_t* FUN_1420b7770(uint8_t* self, uint8_t* a1, uint32_t a2)
{
    uint64_t l18[2];
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint8_t* r5;
    FUN_1421b0770((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x98) + 0x68) + ((uint64_t)a2 * (uint64_t)8)), ((uint8_t*)l18), *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x98) + 0x68), (uint32_t)a2);
    t0 = *(uint64_t*)(self + 0x28);
    t1 = *(uint64_t*)((uint8_t*)l18 + 0x8);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10);
    t3 = *(uint64_t*)((uint8_t*)l18);
    t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x208);
    r5 = FUN_1421ac390((uint8_t*)t4, (uint8_t*)t3, t1);
    *(uint32_t*)(r5 + 0x18) = (*(uint32_t*)(r5 + 0x18) + 1);
    *(uint64_t*)(a1) = (uint64_t)r5;
    return a1;
}
}   // namespace f4m_1420b7770

// @f4 0x1420b77d0
namespace f4m_1420b77d0 {
// src: PC_PDB_2019 0x1420b77d0
namespace Scaleform {

template<class T>
class Pickable
{
public:
    T* pV;

    Pickable(T* p = 0) : pV(p) {}
    ~Pickable() {}
};

namespace GFx {

class ASString;

namespace AS3 {

class Value;

namespace Abc { enum NamespaceKind { Kind_Public = 0 }; }

namespace Instances { namespace fl { class Namespace; } }

namespace InstanceTraits { namespace fl
{
class Namespace
{
public:
    Pickable<Instances::fl::Namespace> MakeInstance(Abc::NamespaceKind kind,
                                                    const ASString& uri,
                                                    const Value& prefix);
};
}}

namespace ClassTraits { namespace fl
{
// Stand-in for the class traits of Namespace: only the instance traits
// pointer this function reads is needed.
class Namespace
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    InstanceTraits::fl::Namespace* pInstanceTraits;     // 0xC8
};
}}

class VM
{
public:
    void* unk000;               // 0x000
    bool  unk008;               // 0x008
    bool  unk009;
    bool  unk00A;
    void* unk010;               // 0x010
    void* unk018;               // 0x018
    void* unk020;               // 0x020
    int   unk028;               // 0x028
    void* unk030;               // 0x030
    void* unk038;               // 0x038
    void* unk040;               // 0x040
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;               // 0x060
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;               // 0x088
    void* unk090;
    void* unk098;
    void* unk0A0;
    bool  unk0A8;               // 0x0A8
    void* unk0B0;               // 0x0B0
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;               // 0x0D0
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;               // 0x0E8
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;               // 0x198
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    ClassTraits::fl::Namespace* TraitsNamespace;        // 0x1E0

    Pickable<Instances::fl::Namespace> MakeNamespace(Abc::NamespaceKind kind,
                                                     const ASString& uri,
                                                     const Value& prefix) const;
};

Pickable<Instances::fl::Namespace> VM::MakeNamespace(Abc::NamespaceKind kind,
                                                     const ASString& uri,
                                                     const Value& prefix) const
{
    return TraitsNamespace->pInstanceTraits->MakeInstance(kind, uri, prefix);
}

}}}
}   // namespace f4m_1420b77d0

// @f4 0x1420b7800
namespace f4m_1420b7800 {
// Empty stub: returns immediately without touching any state.
void FUN_1420b7800() {
}
}   // namespace f4m_1420b7800

// @f4 0x1420b7810
namespace f4m_1420b7810 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct Value;

namespace InstanceTraits {

struct Traits;
struct RTraits;

struct Intermediate1
{
    uint8_t unknown000[0xc8];
    RTraits* unknown0c8;
};

struct Intermediate2
{
    uint8_t unknown000[0x1d8];
    Intermediate1* unknown1d8;
};

struct VirtualBase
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
};

struct RTraits : VirtualBase
{
    virtual void MakeObject(Value& result, Traits& t);

    uint8_t unknown008[0x78];
    Intermediate2* unknown080;
    uint8_t unknown088[0x8];
    RTraits* unknown090;

    void FUN_1420b7810(Value& result, Traits& t);
};

}
}
}
}

void Scaleform::GFx::AS3::InstanceTraits::RTraits::FUN_1420b7810(
    Scaleform::GFx::AS3::Value& result,
    Scaleform::GFx::AS3::InstanceTraits::Traits& t)
{
    RTraits* object = unknown090;
    if (object == 0)
    {
        object = unknown080->unknown1d8->unknown0c8;
    }
    object->MakeObject(result, t);
}
}   // namespace f4m_1420b7810

// @f4 0x1420b7840
namespace f4m_1420b7840 {
namespace Scaleform
{
struct AllocInfo
{
    unsigned int statId;
};

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
class VM
{
public:
    MemoryHeap* GetHeap() const { return pHeap; }

private:
    char vmState[0x30];
    MemoryHeap* pHeap;
};

class Object
{
public:
    virtual ~Object();
};

class Value
{
public:
    void Pick(Object* object);
};

class Traits
{
public:
    virtual ~Traits();

protected:
    void* AllocObjectStorage()
    {
        const AllocInfo info = { 0x151 };
        return pVM->GetHeap()->Alloc(MemSize, &info);
    }

    char traitsState[0x60];
    unsigned int MemSize;
    char objectState[0x14];
    VM* pVM;
    char vmTraitsState[0x40];
};

namespace InstanceTraits
{
class Traits : public AS3::Traits
{
public:
    virtual void MakeObject(Value& result, Traits& t);

private:
    void* Ns;
};
}

namespace Instances
{
namespace fl
{
class Object : public AS3::Object
{
    friend class InstanceTraits::Traits;

protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);
};
}
}

// src: PC_PDB_2019 0x1420b7840
void InstanceTraits::Traits::MakeObject(Value& result, Traits& t)
{
    void* storage = t.AllocObjectStorage();
    return result.Pick(storage ? new (storage) Instances::fl::Object(t) : 0);
}
}
}
}
}   // namespace f4m_1420b7840

// @f4 0x1420b78a0
namespace f4m_1420b78a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x1d8];
    Object2* m1d8; // +0x1d8
};

struct Object2
{
    uint8_t pad0[0xc8];
    Object3* mc8; // +0xc8
};

struct Object3
{
    uint8_t pad0[0x68];
    int m68; // +0x68
    uint8_t pad6c[0x14];
    Object4* m80; // +0x80
};

struct Object4
{
    uint8_t pad0[0x30];
    Object5* m30; // +0x30
};

struct Object5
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
    virtual void* vf10(int, void*);
};

struct Object6
{
    void* m0; // +0x0
};

void* FUN_142166f40(void*, void*);

void* FUN_1420b78a0(Object* apArg1, Object6* apArg2)
{
    int tmp;
    Object2* value = apArg1->m1d8;
    tmp = 0x151;
    void* value2 = value->mc8;
    void* result = value->mc8->m80->m30->vf10(value->mc8->m68, &tmp);
    if (result != 0)
    {
        void* result2 = FUN_142166f40(result, value2);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_1420b78a0

// @f4 0x1420b7920
namespace f4m_1420b7920 {
struct Context_1420b7150;

struct Object_1420b7920;
struct Object2_1420b7920;
struct Object3_1420b7920;
struct Object4_1420b7920;
struct Object5_1420b7920;
struct Object6_1420b7920;
struct Object7_1420b7920;
struct Object8_1420b7920;

struct Object_1420b7920
{
    uint8_t pad0[0x28];
    Object2_1420b7920* m28; 
};

struct Object2_1420b7920
{
    uint8_t pad0[0x80];
    Object3_1420b7920* m80; 
};

struct Object3_1420b7920
{
    uint8_t pad0[0x1d8];
    Object4_1420b7920* m1d8; 
};

struct Object4_1420b7920
{
    uint8_t pad0[0xc8];
    Object5_1420b7920* mc8; 
};

struct Object5_1420b7920
{
    uint8_t pad0[0x68];
    int m68; 
    uint8_t pad6c[0x14];
    Object6_1420b7920* m80; 
};

struct Object6_1420b7920
{
    uint8_t pad0[0x30];
    Object7_1420b7920* m30; 
};

struct Object7_1420b7920
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(int, void*);
};

struct Object8_1420b7920
{
    void* m0; 
};
void* FUN_142166f40(void*,Context_1420b7150*);

void* FUN_1420b7920(Object_1420b7920* apArg1, Object8_1420b7920* apArg2)
{
    int tmp;
    Object2_1420b7920* value = apArg1->m28;
    tmp = 0x151;
    Object3_1420b7920* step1 = value->m80;
    Object4_1420b7920* step2 = step1->m1d8;
    Object5_1420b7920* value2 = step2->mc8;
    void* result = value2->m80->m30->unk50(value2->m68, &tmp);
    if (result != 0)
    {
        void* result2 = FUN_142166f40(result, (Context_1420b7150*)value2);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_1420b7920

// @f4 0x1420b79d0
namespace f4m_1420b79d0 {
// src: PC_PDB_2019 0x1420b79d0 (declaration types; members are read and written at byte offsets)
// Scaleform::GFx::AS3::Value::MakeStrongRef (symbols file)

// Scaleform::MemoryHeap; slot 12 is Free(void*).
struct MemoryHeap1420b79d0
{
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
    virtual void Free(void* p);
};

// Scaleform::Memory::pGlobalHeap
extern MemoryHeap1420b79d0* DAT_146577eb0;

struct WeakProxy1420b79d0
{
    int32_t RefCount;
    void* pObject;

    bool IsAlive() const { return pObject != 0; }
    void Release()
    {
        if (--RefCount == 0)
            DAT_146577eb0->Free(this);
    }
};

struct ASStringNode1420b79d0
{
    uint8_t pad00[0x18];
    uint32_t RefCount;
    void AddRef() { ++RefCount; }
};

struct GASRefCountBase1420b79d0
{
    uint8_t pad00[0x20];
    uint32_t RefCount;
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffffu; }
};

class Value1420b79d0
{
public:
    enum KindType
    {
        kUndefined = 0,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    uint32_t Flags;
    WeakProxy1420b79d0* pWeakProxy;
    void* VS1;
    void* VS2;

    KindType GetKind() const { return (KindType)(Flags & kKindMask); }
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void ClearWeakRef() { Flags &= ~kWeakRef; }

    void AddRefInternal() const
    {
        switch (GetKind())
        {
        case kString:
            ((ASStringNode1420b79d0*)VS1)->AddRef();
            break;
        case kNamespace:
        case kObject:
        case kClass:
        case kFunction:
        case kThunkFunction:
            if (VS1)
                ((GASRefCountBase1420b79d0*)VS1)->AddRef();
            break;
        case kThunkClosure:
        case kVTableIndClosure:
            if (VS2)
                ((GASRefCountBase1420b79d0*)VS2)->AddRef();
            break;
        default:
            break;
        }
    }

    bool FUN_1420b79d0();
};

// MakeStrongRef: turn a weak reference back into a strong one. If the
// referenced object is still alive it gets a strong reference and the weak
// proxy is released; otherwise the value becomes undefined.
bool Value1420b79d0::FUN_1420b79d0()
{
    if (IsWeakRef())
    {
        if (pWeakProxy->IsAlive())
        {
            AddRefInternal();
            pWeakProxy->Release();
            pWeakProxy = 0;
        }
        else
        {
            VS1 = 0;
            VS2 = 0;
            SetKind(kUndefined);
            pWeakProxy = 0;
        }

        ClearWeakRef();
        return true;
    }
    return false;
}
}   // namespace f4m_1420b79d0

// @f4 0x1420b7aa0
namespace f4m_1420b7aa0 {
namespace Scaleform {
template<class T> class Pickable {
    T* pointer;
public:
    T* GetPtr() const { return pointer; }
};
namespace GFx { namespace AS3 {
class WeakProxy;
class GASRefCountBase {
public:
    Pickable<WeakProxy> CreateWeakProxy();
};
class Object : public GASRefCountBase {};
namespace Instances { namespace fl { class Namespace : public GASRefCountBase {}; } }
class Traits;
struct ThunkInfo;

class Value {
    enum KindType {
        kString = 10, kNamespace, kObject, kClass, kFunction, kThunkFunction,
        kThunkClosure, kVTableClosure
    };
    enum { KindMask = 31, WeakRef = 1 << 9 };
    unsigned flags;
    WeakProxy* weakProxy;
    struct VU {
        union { Object* object; Instances::fl::Namespace* ns; const ThunkInfo* thunk; unsigned index; } first;
        union { Object* receiver; const Traits* traits; } second;
    } value;

    KindType GetKind() const { return static_cast<KindType>(flags & KindMask); }
    bool IsWeakRef() const { return (flags >> 9) & 1; }
    GASRefCountBase* GetWeakBase() const {
        switch (GetKind()) {
        case kNamespace:
            return value.first.ns;
        case kObject: case kClass: case kFunction: case kThunkFunction:
            return value.first.object;
        case kThunkClosure: case kVTableClosure:
            return value.second.receiver;
        default:
            return 0;
        }
    }
public:
    bool MakeWeakRef();
};

// Drops the payload's strong reference according to its kind, without releasing the proxy.
extern "C" void FUN_1420c6890(Value*);

// src: PC_PDB_2019 0x1420b7aa0
bool Value::MakeWeakRef()
{
    if (IsWeakRef() || GetKind() <= kString)
        return false;
    GASRefCountBase* base = GetWeakBase();
    if (!base)
        return false;
    weakProxy = base->CreateWeakProxy().GetPtr();
    flags |= WeakRef;
    FUN_1420c6890(this);
    return true;
}
}}}
}   // namespace f4m_1420b7aa0

// @f4 0x1420b7b10
namespace f4m_1420b7b10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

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
    virtual Object2* vf11(void*);
};

struct Object2
{
    uint8_t pad0[0x68];
    int m68; // +0x68
    uint8_t pad6c[0x14];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x30];
    Object4* m30; // +0x30
};

struct Object4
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
    virtual void* vf10(int, void*);
};

struct Object5
{
    void* m0; // +0x0
};

void* FUN_142168070(void*, Object2*);

void* FUN_1420b7b10(Object* apArg1, Object5* apArg2)
{
    int tmp;
    Object2* result = (Object2*)apArg1->vf11(apArg2);
    tmp = 0x151;
    void* result2 = result->m80->m30->vf10(result->m68, &tmp);
    if (result2 != 0)
    {
        void* result3 = FUN_142168070(result2, result);
        apArg2->m0 = result3;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_1420b7b10

// @f4 0x1420b7b80
namespace f4m_1420b7b80 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
template <class T>
class Pickable
{
public:
    Pickable(T* p) : pV(p) {}
    T* pV;
};

struct AllocInfo
{
    AllocInfo(unsigned int statId) : StatId(statId) {}
    unsigned int StatId;
};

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
    virtual void* vf10(int size, const AllocInfo* info);
};

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class XMLList;
}
}

struct Object3
{
    uint8_t pad0[0x30];
    MemoryHeap* m30;
};

struct Object2
{
    uint8_t pad0[0x68];
    int m68;
    uint8_t pad6c[0x14];
    Object3* m80;
};

class XMLSupportImpl
{
public:
    virtual void vf0() const;
    virtual void vf1() const;
    virtual void vf2() const;
    virtual void vf3() const;
    virtual void vf4() const;
    virtual void vf5() const;
    virtual void vf6() const;
    virtual void vf7() const;
    virtual void vf8() const;
    virtual void vf9() const;
    virtual void vf10() const;
    virtual void vf11() const;
    virtual void vf12() const;
    virtual Object2* vf13() const;
    Pickable<Instances::fl::XMLList> MakeXMLList() const;
};
}
}
}

Scaleform::GFx::AS3::Instances::fl::XMLList* FUN_142168410(void*, Scaleform::GFx::AS3::Object2*);

namespace Scaleform {
namespace GFx {
namespace AS3 {
// src: PC_PDB_2019 0x1420b7b80
Pickable<Instances::fl::XMLList> XMLSupportImpl::MakeXMLList() const
{
    Object2* traits = vf13();
    AllocInfo info(0x151);
    void* mem = traits->m80->m30->vf10(traits->m68, &info);
    if (mem != 0)
    {
        return Pickable<Instances::fl::XMLList>(FUN_142168410(mem, traits));
    }
    return Pickable<Instances::fl::XMLList>(0);
}
}
}
}
}   // namespace f4m_1420b7b80

// @f4 0x1420b7bf0
namespace f4m_1420b7bf0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420b7bf0()
{
    return false;
}
}   // namespace f4m_1420b7bf0

// @f4 0x1420b7c00
namespace f4m_1420b7c00 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
};


void FUN_1420b7c00(Object* apArg1)
{
    apArg1->m28->vf17();
}
}   // namespace f4m_1420b7c00

// @f4 0x1420b7c10
namespace f4m_1420b7c10 {
extern int FUN_1421a88e0(const unsigned char *, unsigned __int64 &);
extern int FUN_1421a8790(const unsigned char *, unsigned __int64 &);
namespace Scaleform {
namespace GFx {
namespace AS3 {
struct OpcodeInfo {
  signed char operandCount : 4;
  unsigned char stackFlags : 4;
  unsigned char otherFlags : 2;
  unsigned char readsSecond : 1;
  unsigned char readsFirst : 1;
  unsigned char remainingFlags : 4;
};
extern const OpcodeInfo DAT_142ec3b20[256];
class Tracer {
  char traceState[72];
  const unsigned char *pCode;
  unsigned __int64 CodeEnd;
  void AddBlock(unsigned __int64);
  void MarkAllBlocks();
};
// src: PC_PDB_2019 0x1420b7c10
void Tracer::MarkAllBlocks() {
  unsigned __int64 bcp = 0;
  while (bcp < CodeEnd) {
    int opcode = pCode[bcp++];
    const OpcodeInfo &info = DAT_142ec3b20[opcode];
    if (info.readsFirst)
      FUN_1421a88e0(pCode, bcp);
    if (info.readsSecond)
      FUN_1421a88e0(pCode, bcp);
    if ((info.readsFirst | info.readsSecond))
      continue;
    switch (opcode) {
    case 9:
      AddBlock(bcp - 1);
      break;
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26: {
      int delta = FUN_1421a8790(pCode, bcp);
      AddBlock(bcp);
      AddBlock(bcp + delta);
      break;
    }
    case 27: {
      unsigned __int64 start = bcp - 1;
      AddBlock(start + FUN_1421a8790(pCode, bcp));
      int last = FUN_1421a88e0(pCode, bcp);
      for (int i = 0; i <= last; ++i)
        AddBlock(start + FUN_1421a8790(pCode, bcp));
      break;
    }
    case 36:
      ++bcp;
      break;
    case 239:
      ++bcp;
      FUN_1421a88e0(pCode, bcp);
      ++bcp;
      FUN_1421a88e0(pCode, bcp);
      break;
    default:
      switch (info.operandCount) {
      case 2:
        FUN_1421a88e0(pCode, bcp);
      case 1:
        FUN_1421a88e0(pCode, bcp);
      }
    }
  }
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420b7c10

// @f4 0x1420b7f20
namespace f4m_1420b7f20 {
namespace Scaleform { namespace GFx { namespace AS3 {
template<int N> class RefCountBaseGC { public: unsigned char unknown[0x20]; unsigned refs; };
template<int N> class RefCountCollector { public: void AddToList(const RefCountBaseGC<N>*); };
}}}

void FUN_1420b7f20(Scaleform::GFx::AS3::RefCountCollector<328>* collector, Scaleform::GFx::AS3::RefCountBaseGC<328>** object)
{
    --(*object)->refs;
    collector->AddToList(*object);
}
}   // namespace f4m_1420b7f20
