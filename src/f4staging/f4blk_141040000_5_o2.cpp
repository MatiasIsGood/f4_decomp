// src/f4staging/f4blk_141040000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "TESForm.h"

// @f4 0x1410450c0
namespace f4m_1410450c0 {
uint64_t FUN_141b10d00(uint64_t);

uint64_t FUN_1410450c0(uint64_t arg1, uint64_t arg2, uint64_t arg3, float arg4, float arg5)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((arg1 + 0x18) - 0x8) = 0;
    FUN_141b10d00((arg1 + 0x18));
    *reinterpret_cast<float*>(arg1 + 0x30) = arg4;
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = arg3;
    *reinterpret_cast<float*>(arg1 + 0x34) = arg5;
    return arg1;
}
}   // namespace f4m_1410450c0

// @f4 0x141045130
namespace f4m_141045130 {
extern "C" void* FUN_141045260(void* self, void* a, void* b);

struct Cls_141045130 {
    uint8_t unk00[0x28];
    void* unk28;
    float unk30;
    float unk34;
};

struct Vtbl_141045130 {
    uint8_t unk00[0x68];
    bool (*unk68)(void* self, void* a, void* b);
};

struct Arg_141045130 {
    void* vtbl;
};

struct Out_141045130 {
    void* ptr;
    float value;
};

struct Res_141045130 {
    uint8_t unk00[0xc];
    float unk0c;
    float unk10;
};

extern "C" bool FUN_141045130(Cls_141045130* self, Arg_141045130* arg)
{
    Vtbl_141045130* vtbl = *reinterpret_cast<Vtbl_141045130**>(arg);
    void* rax = self->unk28;
    Out_141045130 out;
    out.ptr = nullptr;
    out.value = 0.0f;
    void* rdx = *reinterpret_cast<void**>(rax);
    if (vtbl->unk68(arg, rdx, &out)) {
        Res_141045130* res = reinterpret_cast<Res_141045130*>(FUN_141045260(self, arg, out.ptr));
        float xmm2 = out.value;
        float xmm1 = res->unk0c;
        if (xmm2 * self->unk30 >= xmm1) {
            if (xmm2 >= res->unk10 * self->unk34) {
                return false;
            }
        }
        res->unk0c = xmm1 - xmm2;
    }
    return true;
}
}   // namespace f4m_141045130

// @f4 0x141045550
namespace f4m_141045550 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141045550(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_141045550

// @f4 0x141045580
namespace f4m_141045580 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141045580(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_141045580

// @f4 0x141045630
namespace f4m_141045630 {
uint64_t FUN_1402f80c0(uint64_t, uint64_t);
uint64_t FUN_140d0a110(uint64_t, uint32_t);

uint32_t FUN_141045630(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value241 = *reinterpret_cast<const uint64_t*>(value181);
    FUN_1402f80c0(arg2, value241);
    const uint32_t value381 = *reinterpret_cast<const uint32_t*>(arg3);
    const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value401);
    const uint32_t value461 = *reinterpret_cast<const uint32_t*>(value431 + 0x14);
    const uint32_t value521 = *reinterpret_cast<const uint32_t*>(value431 + 0x10);
    if (!((value461 + 4) <= value521)) {
        FUN_140d0a110(value431, (value461 + 4));
    }
    const uint32_t value671 = *reinterpret_cast<const uint32_t*>(value431 + 0x14);
    const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value431 + 0x8);
    *reinterpret_cast<uint32_t*>(static_cast<uint64_t>(value671) + value701) = value381;
    *reinterpret_cast<uint32_t*>(value431 + 0x14) = (value461 + 4);
    return 1;
}
}   // namespace f4m_141045630

// @f4 0x1410456b0
namespace f4m_1410456b0 {
// Runs the operation with the context.  src: reasoned name
extern "C" void FUN_141048620(void* a2, void** aContext);

// Runs the operation with a fresh context.
// src: reasoned name
int FUN_1410456b0(void* a1, void* a2)
{
    unsigned char flag = 0;
    void* context[3];
    context[0] = &flag;
    context[1] = a2;
    context[2] = a1;
    FUN_141048620(a2, context);
    return 1;
}
}   // namespace f4m_1410456b0

// @f4 0x141045700
namespace f4m_141045700 {
struct RefObject_141045700
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

struct Handle_141045700
{
    ~Handle_141045700() throw()
    {
        RefObject_141045700* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }

    void* pad00;
    RefObject_141045700* object;    // 0x08
};

struct Owner_141045700
{
    void* target;
    int FUN_141045700(void* source);
};

void FUN_1402f7b50(Handle_141045700* out, void* source, void* extra) throw();
void FUN_141041760(void* target, const Handle_141045700& handle) throw();

int Owner_141045700::FUN_141045700(void* source)
{
    Handle_141045700 h;
    FUN_1402f7b50(&h, source, 0);
    FUN_141041760(target, h);
    return 1;
}
}   // namespace f4m_141045700

// @f4 0x141045940
namespace f4m_141045940 {
// src: PDB 1.10.155
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long refCount;
};

// src: PC_PDB_2019 0x1402f7bf0
class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& other);

    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            delete data;
    }

    TESForm* object;
    TBO_InstanceData* instanceData;
};

// src: PC_PDB_2019 0x14104c410
class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();
    uint64_t QID() const;

    uint32_t refCount;
    BGSObjectInstance item;
    float score;
    TESForm* equipSlot;
};

// src: reasoned name for an inventory item smart pointer
struct CombatItemHandle
{
    CombatInventoryItem* item;
};

// src: PC_PDB_2019 0x141045940
int CompareInventoryItems(const CombatItemHandle& arspItem1, const CombatItemHandle& arspItem2)
{
    const float score1 = arspItem1.item->score;
    const float score2 = arspItem2.item->score;
    if (!(score1 >= score2))
        return 1;
    if (score1 > score2)
        return -1;

    uint64_t objectID1;
    {
        const BGSObjectInstance instance(arspItem1.item->item);
        objectID1 = (static_cast<uint64_t>(instance.object->iFormID) << 32) ^
                    reinterpret_cast<uint64_t>(instance.instanceData);
    }

    uint64_t objectID2;
    {
        const BGSObjectInstance instance(arspItem2.item->item);
        objectID2 = (static_cast<uint64_t>(instance.object->iFormID) << 32) ^
                    reinterpret_cast<uint64_t>(instance.instanceData);
    }

    if (objectID1 == objectID2)
        return arspItem1.item->equipSlot->iFormID < arspItem2.item->equipSlot->iFormID ? 1 : -1;

    const CombatInventoryItem* item1 = arspItem1.item;
    const uint64_t itemID2 = arspItem2.item->QID();
    return item1->QID() < itemID2 ? 1 : -1;
}
}   // namespace f4m_141045940

// @f4 0x141045a90
namespace f4m_141045a90 {
class BGSEquipSlot;
struct CombatInventoryItemSlot
{
    struct Slots {
        uint16_t possible;
        uint16_t required;
        Slots() : possible(0), required(0) {}

    };
    const BGSEquipSlot* equipSlot;
    Slots slots;
    CombatInventoryItemSlot() : equipSlot(0) {}
    CombatInventoryItemSlot(const BGSEquipSlot* equip, Slots masks) : equipSlot(equip), slots(masks) {}
    unsigned GetSlotCount() const;
    bool Available(uint16_t occupied) const {
        return slots.required ? (slots.required & occupied) == slots.required : (slots.possible & occupied) != 0 || GetSlotCount() == 1;
    }
};

class CombatInventory
{
public:
    CombatInventoryItemSlot::Slots GetSlots(const BGSEquipSlot*) const;
    uint8_t inventoryState[0x1e4];
    uint16_t occupiedSlots;
};

struct lambda_ea74cc97997f5b249ae0998f9579b5cc
{
    bool& found;
    const CombatInventory* inventory;
    unsigned operator()(const BGSEquipSlot* equip) const;
};

unsigned lambda_ea74cc97997f5b249ae0998f9579b5cc::operator()(const BGSEquipSlot* equip) const
{
    const CombatInventory* owner = inventory;
    CombatInventoryItemSlot slot;
    CombatInventoryItemSlot::Slots masks = owner->GetSlots(equip);
    slot = CombatInventoryItemSlot(equip, masks);
    found = slot.slots.possible && slot.Available(owner->occupiedSlots);
    return !found;
}
}   // namespace f4m_141045a90

// @f4 0x141045b90
namespace f4m_141045b90 {
struct Pair_141045b90
{
    void* first;    // 0x00
    char second[8]; // 0x08
};

struct Closure_141045b90
{
    bool* flag;
    void* target;
    void* first;
    void* second;
};

void FUN_1410488a0(void* target, Closure_141045b90* closure);

int FUN_141045b90(Pair_141045b90* self, void* target)
{
    bool flag = false;
    Closure_141045b90 closure;
    closure.flag = &flag;
    closure.target = target;
    closure.first = self->first;
    closure.second = self->second;
    FUN_1410488a0(target, &closure);
    return 1;
}
}   // namespace f4m_141045b90

// @f4 0x141045c00
namespace f4m_141045c00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0;
    void* m8;
};

struct Object5
{
    uint8_t pad0[0x20];
    void* m20;
};

struct Object2
{
    uint8_t pad0[0x8];
    Object5 m8;
};

struct Object3
{
    virtual void* vf0(int);
};

struct Object4
{
    virtual void* vf0(int);
    int m8;
};

struct StackObj40
{
    uint8_t pad0[0x8];
    Object4* m8;
};

struct StackObj30
{
    uint8_t pad0[0x8];
    Object3* m8;
};

void* FUN_1402f7b50(void*, void*, int);
void* FUN_141041760(void*, void*);
unsigned char FUN_141047090(void*, void*, int, void*, void*);
void* FUN_141b10740(void*, void*, int, int);

int FUN_141045c00(Object* apArg1, void* apArg2)
{
    StackObj30 tmp;
    int tmp2;
    char tmp3;
    StackObj40 tmp4;
    FUN_1402f7b50(&tmp, apArg2, 0);
    Object2* value2 = apArg1->m0;
    Object5* sub = &value2->m8;
    FUN_141b10740(&tmp2, &tmp, 0 + 0x10, 0);
    unsigned char result3 = FUN_141047090(sub, (&sub->m20)[0], tmp2, &tmp, &tmp3);
    Object4* value4 = (Object4*)(tmp.m8);
    bool removed = (result3 == 0);
    if (value4 != 0)
    {
        if (_InterlockedDecrement((long*)&value4->m8) == 0)
        {
            value4->vf0(1);
        }
    }
    if (removed)
    {
        FUN_1402f7b50(&tmp4, apArg2, 0);
        FUN_141041760(apArg1->m8, &tmp4);
        Object4* value5 = tmp4.m8;
        if (value5 != 0)
        {
            if (_InterlockedDecrement((long*)&value5->m8) == 0)
            {
                value5->vf0(1);
            }
        }
    }
    return 1;
}
}   // namespace f4m_141045c00
