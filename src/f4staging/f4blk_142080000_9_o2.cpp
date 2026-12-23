// src/f4staging/f4blk_142080000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420892f0
namespace f4m_1420892f0 {
struct Dispatcher_1420892f0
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
    virtual void* dispatch(int32_t mode, uint32_t* request);
};

struct Provider_1420892f0
{
    uint8_t pad00[0x30];
    Dispatcher_1420892f0* dispatcher;
};

struct Traits_1420892f0
{
    uint8_t pad00[0x68];
    int32_t memSize;
    uint8_t pad6c[0x14];
    Provider_1420892f0* provider;
};

struct TraitsArray_1420892f0
{
    uint8_t pad00[0xc8];
    Traits_1420892f0* traits;
};

struct ASVM_1420892f0
{
    uint8_t pad00[0x218];
    TraitsArray_1420892f0* traitsArray;
};

struct MovieRoot_1420892f0
{
    uint8_t pad00[0x48];
    ASVM_1420892f0* pAVM;
};

struct WeakProxy_1420892f0
{
    int32_t refCount;

    bool ReleaseRef()
    {
        return --refCount == 0;
    }
};

union Extra_1420892f0
{
    WeakProxy_1420892f0* pWeakProxy;
};

union V1U_1420892f0
{
    void* vObj;
    unsigned __int64 raw;
};

union V2U_1420892f0
{
    const Traits_1420892f0* pTraits;
    WeakProxy_1420892f0* pWeakProxy;
    WeakProxy_1420892f0* volatile readPtr;
    int32_t* pCount;
    unsigned __int64 raw;
};

struct VStruct_1420892f0
{
    V1U_1420892f0 first;
    V2U_1420892f0 second;
};

union VU_1420892f0
{
    long double number;
    VStruct_1420892f0 parts;
};

struct Value_1420892f0
{
    uint32_t flags;
    uint8_t pad04[4];
    V2U_1420892f0 bonus;
    VU_1420892f0 value;
};

struct Heap_1420892f0
{
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();
    virtual void slot18();
    virtual void slot20();
    virtual void slot28();
    virtual void slot30();
    virtual void slot38();
    virtual void slot40();
    virtual void slot48();
    virtual void slot50();
    virtual void slot58();
    virtual void freeObject(WeakProxy_1420892f0* proxy);
};

extern Heap_1420892f0* DAT_146577eb0;

void* FUN_142164f00(void* result, Traits_1420892f0* traits);
void FUN_142078190(MovieRoot_1420892f0* self, Value_1420892f0* value, void* pvalue);
void FUN_1420c6890(Value_1420892f0* value);

void FUN_1420892f0(MovieRoot_1420892f0* self, void* pvalue)
{
    ASVM_1420892f0* pAVM = self->pAVM;
    uint32_t request = 0x151;
    TraitsArray_1420892f0* traitsArray = pAVM->traitsArray;
    Traits_1420892f0* traits = traitsArray->traits;
    Provider_1420892f0* provider = traits->provider;
    int32_t memSize = traits->memSize;
    void* result = provider->dispatcher->dispatch(memSize, &request);
    if (result)
        result = FUN_142164f00(result, traits);

    Value_1420892f0 value;
    value.bonus.pWeakProxy = nullptr;
    value.value.parts.first.vObj = result;
    value.value.parts.second.raw = (unsigned __int64)value.bonus.readPtr;
    value.flags = 0xc;
    FUN_142078190(self, &value, pvalue);

    int32_t flags = (int32_t)value.flags;
    if ((flags & 0x1f) > 9)
    {
        if ((uint8_t)((uint32_t)flags >> 9) & 1)
        {
            WeakProxy_1420892f0* proxy = value.bonus.pWeakProxy;
            if (--proxy->refCount == 0)
                DAT_146577eb0->freeObject(proxy);
        }
        else
        {
            FUN_1420c6890(&value);
        }
    }
}
}   // namespace f4m_1420892f0

// @f4 0x142089f90
namespace f4m_142089f90 {
namespace Scaleform { namespace GFx {

class AvmTarget
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void SetFlag(int arg);              // 0xd8
};

class AvmHolder
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual AvmTarget* GetTarget();             // 0x10
};

class InteractiveObject
{
public:
    bool IsInPlayList() const;
    void ModifyOptimizedPlayList();

    char pad00[0x38];
    InteractiveObject* pParent;                 // 0x38
    char pad40[0x2d];
    uint8_t AvmObjOffset;                       // 0x6d
    char pad6e[0x138 - 0x6e];
    uint32_t Flags138;                          // 0x138
};

class Sprite : public InteractiveObject
{
public:
    void DefaultOnEventLoad();
};

namespace AS3 {

class AvmInteractiveObj
{
public:
    void InsertChildToPlayList(InteractiveObject* child);
};

void FUN_1422040a0(InteractiveObject* object);

class AvmDisplayObj
{
public:
    virtual void Dummy0();
    AvmInteractiveObj* GetAvmParent() const;
};

// src: PC_PDB_2019 0x142089f90
class AvmSprite : public AvmDisplayObj
{
public:
    void CreateChildren();

    char pad08[0x10];
    InteractiveObject* pDispObj;                // 0x18
    char pad20[0x48];
    uint8_t Flags;                              // 0x68
};

void AvmSprite::CreateChildren()
{
    if (!(Flags & 4))
    {
        InteractiveObject* object = pDispObj;
        if (!object->IsInPlayList() && object->pParent && object->pParent->IsInPlayList())
        {
            if (object->pParent)
                GetAvmParent()->InsertChildToPlayList(object);
            else
                FUN_1422040a0(object);
            object->ModifyOptimizedPlayList();
        }
        if (!(object->Flags138 & 8))
            static_cast<Sprite*>(object)->DefaultOnEventLoad();
        if (object->AvmObjOffset)
        {
            AvmHolder* holder = (AvmHolder*)((uint32_t*)object + object->AvmObjOffset);
            holder->GetTarget()->SetFlag(0);
        }
        Flags |= 4;
    }
}

}}}
}   // namespace f4m_142089f90
