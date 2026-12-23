// src/f4staging/f4blk_140e00000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "BSTArray.h"

// @f4 0x140e09040
namespace f4m_140e09040 {
uint64_t FUN_1401a6c20(uint64_t, uint32_t);
uint64_t FUN_140e0c550(uint64_t, uint64_t);

uint32_t FUN_140e09040(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_1401a6c20(arg2, 0);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
        if (!(value2 == 0)) {
            const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value2 + 0x1a);
            if (!(value4 != 0x2b)) {
                FUN_140e0c550(arg2, value3);
                const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value3 + 0x14);
                return value6;
            }
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value3 + 0x14);
            return value5;
        }
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x14);
        return value4;
    }
    return 1;
}
}   // namespace f4m_140e09040

// @f4 0x140e091c0
namespace f4m_140e091c0 {
// addr: 0x140e091c0
// src: PC_PDB_2019 0x140e091c0
// src: public symbol name, PC_PDB_2019 0x140e091c0
// Per-weapon visitor from Actor_Combat: records whether any equipped weapon
// is in an attack state and stops the walk once one is mid-attack.

struct EquippedWeaponData_140e091c0 {
    char pad00[0x38];
    uint32_t attackState;       // 0x38
};

struct EquippedWeapon_140e091c0 {
    char pad00[0x20];
    EquippedWeaponData_140e091c0* data;     // 0x20
};

inline bool IsMidAttackState_140e091c0(uint32_t state)
{
    bool result = false;
    if (state >= 1 && state <= 3)
        result = true;
    else if (state == 6)
        result = true;
    else if (state >= 8 && state <= 12)
        result = true;
    else if (state >= 15 && state <= 16)
        result = true;
    return result;
}

struct Closure_140e091c0 {
    bool* isAttacking;          // 0x00

    uint32_t FUN_140e091c0(const EquippedWeapon_140e091c0& arEquippedWeapon) const;
};

uint32_t Closure_140e091c0::FUN_140e091c0(const EquippedWeapon_140e091c0& arEquippedWeapon) const
{
    uint32_t state = arEquippedWeapon.data->attackState;
    *isAttacking = *isAttacking || (state >= 1 && state <= 6);
    return state != 0 ? !IsMidAttackState_140e091c0(state) : 1;
}
}   // namespace f4m_140e091c0

// @f4 0x140e09240
namespace f4m_140e09240 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_140e09240(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140e09240

// @f4 0x140e09260
namespace f4m_140e09260 {
struct ItemSub {
    uint8_t pad00[0x38];
    uint32_t kind;
};

struct Item {
    uint8_t pad00[0x20];
    ItemSub* sub;
};

struct Functor {
    bool* flagPtr;
};

extern "C" uint32_t FUN_140e09260(const Functor* self, const Item* item) {
    uint32_t kind = item->sub->kind;
    bool* flag = self->flagPtr;
    *flag = *flag || (kind >= 1 && kind <= 6);
    if (kind != 0) {
        bool stop = false;
        if (kind >= 1 && kind <= 2) {
            stop = true;
        } else if (kind == 6) {
            stop = true;
        } else if (kind >= 8 && kind <= 11) {
            stop = true;
        } else if (kind == 15) {
            stop = true;
        }
        return stop ? 0 : 1;
    }
    return 1;
}
}   // namespace f4m_140e09260

// @f4 0x140e092d0
namespace f4m_140e092d0 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_140e092d0(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140e092d0

// @f4 0x140e092f0
namespace f4m_140e092f0 {
struct CombatFlagState_140e092f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t weaponKind;
};

struct EquippedWeaponInfo_140e092f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    CombatFlagState_140e092f0* state;
};

struct CombatFlagLambda_140e092f0
{
    bool* flag;

    int32_t operator()(const EquippedWeaponInfo_140e092f0* arEquippedWeapon) const;
};

int32_t CombatFlagLambda_140e092f0::operator()(const EquippedWeaponInfo_140e092f0* arEquippedWeapon) const
{
    unsigned int kind = arEquippedWeapon->state->weaponKind;
    *flag = *flag || (kind - 1 <= 5);
    int32_t result;
    if (kind != 0)
        result = (kind - 8 > 9);
    else
        result = 1;
    return result;
}
}   // namespace f4m_140e092f0

// @f4 0x140e09340
namespace f4m_140e09340 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_140e09340(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140e09340

// @f4 0x140e09360
namespace f4m_140e09360 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct WeaponTypeData {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    int iType;   // 0x38
};

struct EquippedWeapon {
    void* pObject;          // 0x00
    void* spInstanceData;   // 0x08
    const void* pEquipSlot; // 0x10
    unsigned int uiEquipIndex; // 0x18
    WeaponTypeData* pData;  // 0x20
};

inline bool IsGunType(int aiType) { return (unsigned int)(aiType - 1) <= 5; }
inline bool IsMeleeType(int aiType) { return (unsigned int)(aiType - 8) <= 4; }
inline bool IsThrownType(int aiType) { return (unsigned int)(aiType - 15) <= 1; }

inline bool IsMeleeOrThrown(int aiType)
{
    bool bResult = false;
    if (IsMeleeType(aiType)) bResult = true;
    else if (IsThrownType(aiType)) bResult = true;
    return bResult;
}

struct EquippedWeaponCheck {
    bool& rbHasGun;

    BSContainer::ForEachResult FUN_140e09360(const EquippedWeapon& arEquippedWeapon) const;
};

BSContainer::ForEachResult EquippedWeaponCheck::FUN_140e09360(const EquippedWeapon& arEquippedWeapon) const
{
    int type = arEquippedWeapon.pData->iType;
    rbHasGun = rbHasGun || IsGunType(type);
    return type ? (BSContainer::ForEachResult)!IsMeleeOrThrown(type) : BSContainer::kContinue;
}
}   // namespace f4m_140e09360

// @f4 0x140e093d0
namespace f4m_140e093d0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140e093d0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140e093d0

// @f4 0x140e093f0
namespace f4m_140e093f0 {
struct FlagHolder
{
    uint8_t flag;
};

struct Outer
{
    FlagHolder* holder;
    void** target;
};

struct Record
{
    uint8_t unknown000[0x38];
    uint32_t value;
};

struct Source
{
    uint8_t unknown000[0x18];
    uint32_t index;
    uint8_t unknown01c[4];
    Record* record;
};

extern "C" void FUN_140e08900(void* target, uint32_t index);

uint32_t FUN_140e093f0(Outer* outer, Source* source)
{
    FlagHolder* holder = outer->holder;
    Record* record = source->record;
    uint32_t value = record->value;
    int enabled = (holder->flag != 0 || value - 1 <= 5) ? 1 : 0;
    holder->flag = (uint8_t)enabled;
    if (value != 0)
        FUN_140e08900(*outer->target, source->index);
    return 1;
}
}   // namespace f4m_140e093f0

// @f4 0x140e09460
namespace f4m_140e09460 {
struct Form_140e09460
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140e09460
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140e09460** form);

struct Functor_140e09460
{
    const uint8_t* formType;
    Collector_140e09460** collector;

    uint32_t operator()(Form_140e09460** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140e09460(Functor_140e09460* self, Form_140e09460** form)
{
    return (*self)(form);
}
}   // namespace f4m_140e09460

// @f4 0x140e094c0
namespace f4m_140e094c0 {
// Callee: refcounted pointer assignment (object/counter pair).  src: call target 0x1402f7c20
struct RefPtr {
    void* object;
    void* counter;
};

void FUN_1402f7c20(RefPtr* dst, RefPtr* src);

// A form-like record: the discriminator at offset 0 and the one compared at offset 0x1a.
struct FormInfo {
    uint8_t kind;
    uint8_t reserved[0x19];
    uint8_t matchKind;
};

// Holder of the refcounted slot managed by this routine.
struct RefCell {
    RefPtr* slot;
};

struct Arg1 {
    FormInfo* info;
    RefCell** cell;
};

struct RangeInfo {
    uint8_t reserved[0x38];
    uint32_t selector;
};

struct Arg2 {
    RefPtr ref;
    uint8_t reserved[0x10];
    RangeInfo* range;
};

// FUN_140e094c0: compared discriminators decide whether the refcounted slot is rebound.
int FUN_140e094c0(Arg1* a, Arg2* b)
{
    FormInfo* left = a->info;
    FormInfo* right = (FormInfo*)b->ref.object;
    if (right->matchKind == left->kind)
    {
        RefCell* cell = *a->cell;
        uint32_t selector = b->range->selector - 1;
        if (selector <= 5)
            FUN_1402f7c20(cell->slot, &b->ref);

        return cell->slot->object == nullptr;
    }
    return 1;
}
}   // namespace f4m_140e094c0

// @f4 0x140e09800
namespace f4m_140e09800 {
// addr: 0x140e09800
// src: public symbol name, PC_PDB_2019 0x140e09800
struct WeaponForm_140e09800 { char pad[0x38]; unsigned int type; };
struct EquippedItem_140e09800 { char pad[0x20]; WeaponForm_140e09800* form; };
struct Outer_140e09800 { bool* flag; };
struct Closure_140e09800 { Outer_140e09800* outer; };

int FUN_140e09800(Closure_140e09800* self, EquippedItem_140e09800* arEquippedItem)
{
    Outer_140e09800* outer = self->outer;
    unsigned int type = arEquippedItem->form->type;
    *outer->flag = *outer->flag || (type - 1 <= 5);
    if (type != 0) {
        bool r = false;
        if (type - 1 <= 1) r = true;
        else if (type == 6) r = true;
        else if (type - 8 <= 3) r = true;
        else if (type == 15) r = true;
        return !r;
    }
    return 1;
}
}   // namespace f4m_140e09800

// @f4 0x140e09870
namespace f4m_140e09870 {
void* FUN_140e09870(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140e09870

// @f4 0x140e09880
namespace f4m_140e09880 {
namespace BSContainer {enum ForEachResult {kStop,kContinue};}
class TESBoundObject;class TBO_InstanceData;class BGSEquipSlot;class TESAmmo;class AimModel;class MuzzleFlash;class NiAVObject;
template<class T>class NiPointer {public:T* pObject;};
class EquippedItemData:public NiRefObject {};
enum ATTACK_STATE_ENUM {AttackStateNone=0};
class EquippedWeaponData:public EquippedItemData {
public:TESAmmo* pAmmo;unsigned int uiAmmoCount;AimModel* pAimModel;MuzzleFlash* pMuzzleFlash;NiAVObject* pFireNode;ATTACK_STATE_ENUM eAttackState;
    static bool StopsTraversal(unsigned int state){return state>=8 && state<=17;}
};
class BGSObjectInstance {public:TESBoundObject* object;TBO_InstanceData* data;};
class BGSEquipIndex {public:unsigned int value;};
class EquippedItem {
public:BGSObjectInstance Item;const BGSEquipSlot* pEquipSlot;BGSEquipIndex EquipIndex;NiPointer<EquippedItemData> spData;
};
struct AttackStateAccumulator {
    bool& hasPrimaryAttackState;
    BSContainer::ForEachResult operator()(const EquippedItemData* data)const {
        unsigned int state=static_cast<unsigned int>(static_cast<const EquippedWeaponData*>(data)->eAttackState);
        hasPrimaryAttackState=hasPrimaryAttackState || (state>=1 && state<=6);
        if(state!=0)return static_cast<BSContainer::ForEachResult>(!EquippedWeaponData::StopsTraversal(state));
        return BSContainer::kContinue;
    }
};
struct EquippedAttackStateVisitor {
    AttackStateAccumulator& accumulator;
    BSContainer::ForEachResult operator()(const EquippedItem& arEquippedItem)const;
};
// src: PC_PDB_2019 0x140e09880
// src: reasoned lambda and capture names, attack-state field from measured EquippedWeaponData layout
BSContainer::ForEachResult EquippedAttackStateVisitor::operator()(const EquippedItem& arEquippedItem)const {
    return accumulator(arEquippedItem.spData.pObject);
}
}   // namespace f4m_140e09880

// @f4 0x140e098d0
namespace f4m_140e098d0 {
void* FUN_140e098d0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140e098d0

// @f4 0x140e098e0
namespace f4m_140e098e0 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class EquippedItemData;
class EquippedWeaponData {
public:unsigned int AttackState()const{return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this)+56);}
 static bool StopsTraversal(unsigned int state){bool stop=false;if(state>=8&&state<=12)stop=true;else if(state>=15&&state<=16)stop=true;return stop;}
};
class EquippedItem {public:const EquippedItemData* Data()const{return *reinterpret_cast<const EquippedItemData* const*>(reinterpret_cast<const char*>(this)+32);}};
struct AttackStateResult {
 bool& found;
 BSContainer::ForEachResult operator()(const EquippedItemData* data)const {
  unsigned int state=reinterpret_cast<const EquippedWeaponData*>(data)->AttackState();
  found=found||(state>=1&&state<=6);
  if(state!=0)return static_cast<BSContainer::ForEachResult>(!EquippedWeaponData::StopsTraversal(state));return BSContainer::Continue;
 }
};
struct EquippedAttackBlockVisitor {
 AttackStateResult& result;
 BSContainer::ForEachResult operator()(const EquippedItem&)const;
};
// src: PC_PDB_2019 0x140e098e0
// src: reasoned name for the equipped-item callback and its capture
BSContainer::ForEachResult EquippedAttackBlockVisitor::operator()(const EquippedItem& arEquippedItem)const {
 return result(arEquippedItem.Data());
}
}   // namespace f4m_140e098e0

// @f4 0x140e09950
namespace f4m_140e09950 {
void* FUN_140e09950(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140e09950

// @f4 0x140e09960
namespace f4m_140e09960 {
struct Entry_140e09960
{
    char pad00[0x38];
    uint32_t type;                  // 0x38
};

struct Item_140e09960
{
    char pad00[0x18];
    uint32_t id;                    // 0x18
    uint32_t pad1c;
    Entry_140e09960* entry;         // 0x20
};

struct Target_140e09960;
void FUN_140e08900(Target_140e09960* target, uint32_t id);

struct Captures_140e09960
{
    bool* found;                    // 0x00
    Target_140e09960** target;      // 0x08
};

struct Visitor_140e09960
{
    Captures_140e09960* captures;

    int FUN_140e09960(Item_140e09960* item);
};

int Visitor_140e09960::FUN_140e09960(Item_140e09960* item)
{
    uint32_t type = item->entry->type;
    Captures_140e09960* c = captures;
    bool* found = c->found;
    *found = *found || (type - 1) <= 5;
    if (type)
        FUN_140e08900(*c->target, item->id);
    return true;
}
}   // namespace f4m_140e09960

// @f4 0x140e09c90
namespace f4m_140e09c90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    Object3* m0;
    Object5* m8;
};

struct Object2
{
    Object4* m0;
    uint8_t pad8[0x10];
    int m18;
    uint8_t pad1c[0x4];
    Object7* m20;
};

struct Object3
{
    unsigned char m0;
};

struct Object4
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
};

struct Object5
{
    Object6* m0;
};

struct Object6
{
    Object8* m0;
    Object9* m8;
};

struct Object7
{
    uint8_t pad0[0x38];
    int m38;
};

struct Object8
{
    unsigned char m0;
};

struct Object9
{
    void* m0;
};

extern "C" void FUN_140e08900(void*, int, int, void*);

int FUN_140e09c90(Object* apArg1, Object2* apArg2)
{
    if (apArg2->m0->m1a == apArg1->m0->m0)
    {
        Object6* value3 = apArg1->m8->m0;
        Object8* value4 = value3->m0;
        int value2 = apArg2->m20->m38;
        int value;
        if (value4->m0 == 0 && ((unsigned int)(value2 - 1)) > 5)
        {
            value = 0;
        }
        else
        {
            value = 1;
        }
        (&value4->m0)[0] = value;
        if (value2 != 0)
        {
            FUN_140e08900(value3->m8->m0, apArg2->m18, value2, value3);
        }
    }
    return 1;
}
}   // namespace f4m_140e09c90

// @f4 0x140e09d50
namespace f4m_140e09d50 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140e09d50(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140e09d50

// @f4 0x140e09da0
namespace f4m_140e09da0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140e09da0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140e09da0

// @f4 0x140e09df0
namespace f4m_140e09df0 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140e09df0(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140e09df0

// @f4 0x140e09e40
namespace f4m_140e09e40 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140e09e40(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140e09e40

// @f4 0x140e09e90
#pragma push_macro("BGSObjectInstance_140e09e90")
#pragma push_macro("CombatUtilities_140e09e90")
namespace f4m_140e09e90 {
// BSTArray<EquippedItem_140e09e90,BSTArrayHeapAllocator>::ForEach<<lambda_5eaa2077d2e58be8607e5e5b2560b811> >
// addr: 0x140e09e90
// src: public symbol name, PC_PDB_2019 0x140e09e90
#define CombatUtilities_140e09e90 CombatUtilities
#define BGSObjectInstance_140e09e90 BGSObjectInstance

class Actor;
class TESForm;
class BGSObjectInstance_140e09e90 { public: TESForm* pObject; void* pInstanceData; };

class CombatUtilities_140e09e90
{
public:
    static float CalculateItemDPS(Actor* apActor, const BGSObjectInstance_140e09e90& arInstance, TESForm* apAmmo, Actor* apTarget);
};

struct EquippedItem_140e09e90
{
    BGSObjectInstance_140e09e90 kItem;
    char pad[0x18];
};

namespace BSContainer { enum ForEachResult_140e09e90 { kStop = 0, kContinue = 1 }; }

// lambda captures: [&fTotalDPS, pActor, &pTarget]
struct Lambda_140e09e90
{
    float* pTotalDPS;
    Actor* pActor;
    Actor** ppTarget;
    BSContainer::ForEachResult_140e09e90 operator()(const EquippedItem_140e09e90& arItem) const
    {
        *pTotalDPS += CombatUtilities_140e09e90::CalculateItemDPS(pActor, arItem.kItem, 0, *ppTarget);
        return BSContainer::kContinue;
    }
};

struct EquippedItemArray_140e09e90
{
    EquippedItem_140e09e90* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;

    class iterator_140e09e90
    {
    public:
        explicit iterator_140e09e90(const EquippedItem_140e09e90* apCurrent = 0) : pCurrent(apCurrent) {}
        const EquippedItem_140e09e90& operator*() const { return *pCurrent; }
        iterator_140e09e90& operator++() { ++pCurrent; return *this; }
        bool operator!=(const iterator_140e09e90& arOther) const { return pCurrent != arOther.pCurrent; }
    private:
        const EquippedItem_140e09e90* pCurrent;
    };

    iterator_140e09e90 begin() const
    {
        if (!uiSize)
            return iterator_140e09e90();
        return iterator_140e09e90(pData);
    }

    iterator_140e09e90 end() const
    {
        return iterator_140e09e90(uiSize ? pData + uiSize : 0);
    }

    BSContainer::ForEachResult_140e09e90 FUN_140e09e90(Lambda_140e09e90& arFunctor) const;
};

BSContainer::ForEachResult_140e09e90 EquippedItemArray_140e09e90::FUN_140e09e90(Lambda_140e09e90& arFunctor) const
{
    for (iterator_140e09e90 iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
    {
        if (arFunctor(*iter) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140e09e90
#pragma pop_macro("BGSObjectInstance_140e09e90")
#pragma pop_macro("CombatUtilities_140e09e90")

// @f4 0x140e09f20
namespace f4m_140e09f20 {
// Index of an equip slot (0xFFFFFFFF = none).
struct BGSEquipIndex
{
    uint32_t index;
    BGSEquipIndex(const BGSEquipIndex& other) : index(other.index) {}
    BGSEquipIndex(uint32_t value) : index(value) {}
};

extern const BGSEquipIndex DAT_1436e000c;

class TESForm
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;

    uint8_t GetEquipKind() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x2cf); }
};

struct EquippedItem
{
    TESForm* object;
    void* unk08;
    void* unk10;
    BGSEquipIndex equipIndex;
    uint32_t unk1c;
    void* unk20;
};

struct EquippedItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        EquippedItem* ptr;
        iterator(EquippedItem* p) : ptr(p) {}
        EquippedItem& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& o) const { return ptr != o.ptr; }
    };
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<EquippedItem*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<EquippedItem*>(data) + size); }
};

struct IndexCapture
{
    BGSEquipIndex* index;
};

// Stores the equip index of the first equipped item of the wanted form type.
struct FindEquipIndex
{
    const uint8_t* formType;
    IndexCapture* const* capture;

    int operator()(EquippedItem& item) const
    {
        if (item.object->formType == *formType)
        {
            IndexCapture* target = *capture;
            *target->index = static_cast<uint8_t>(item.object->GetEquipKind() - 7) <= 2 ? BGSEquipIndex(item.equipIndex) : BGSEquipIndex(DAT_1436e000c);
            return target->index->index == 0xFFFFFFFF ? 1 : 0;
        }
        return 1;
    }
};

// Visits each equipped item until the visitor stops; returns the last visit result (1 = continue).
int FUN_140e09f20(EquippedItemArray& items, const FindEquipIndex& visitor)
{
    int result = 1;
    for (EquippedItem& item : items)
    {
        result = visitor(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e09f20

// @f4 0x140e09fd0
namespace f4m_140e09fd0 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// Read-only iterator over a BSTArray.
template <class T>
class BSTArrayConstIterator {
public:
    BSTArrayConstIterator(const T* apItem) : pItem(apItem) {}
    const T& operator*() const { return *pItem; }
    BSTArrayConstIterator& operator++() {
        ++pItem;
        return *this;
    }
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pItem != arOther.pItem; }

    const T* pItem;
};

// The engine's dynamic array (only what this unit uses).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(this->data)); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(this->data) + size); }
};

class TESForm {
public:
    uint8_t GetFormType() const { return cFormType; }

    uint8_t aUnknown[0x1a];
    uint8_t cFormType;
};

// The slot index an item is equipped in.
struct BGSEquipIndex {
    BGSEquipIndex(uint32_t auiIndex) : uiIndex(auiIndex) {}
    BGSEquipIndex(const BGSEquipIndex& arIndex) : uiIndex(arIndex.uiIndex) {}

    uint32_t uiIndex;
};

extern uint32_t DAT_1436e000c;

struct BGSObjectInstance {
    bool operator==(const BGSObjectInstance& arInstance) const {
        return pObject == arInstance.pObject && pInstanceData == arInstance.pInstanceData;
    }

    TESForm* pObject;
    void* pInstanceData;
};

struct EquippedItem {
    BGSObjectInstance kItem;
    const void* pEquipSlot;
    BGSEquipIndex kEquipIndex;
    void* pData;
};

// The search of Actor::GetWeaponEquipIndex: stores the equip index of the item that holds the instance.
struct EquipIndexSearch {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const {
        *pResult = (!pInstance->pObject || *pInstance == arItem.kItem) ? arItem.kEquipIndex : BGSEquipIndex(DAT_1436e000c);
        return pResult->uiIndex == 0xffffffff ? BSContainer::kContinue : BSContainer::kStop;
    }

    BGSEquipIndex* pResult;
    const BGSObjectInstance* pInstance;
};

// Runs the search on the equipped items of one form type.
struct EquipIndexFinder {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const {
        if (arItem.kItem.pObject->GetFormType() == *pFormType) {
            return (**ppSearch)(arItem);
        }
        return BSContainer::kContinue;
    }

    const uint8_t* pFormType;
    EquipIndexSearch* const* ppSearch;
};

// Calls the functor on every equipped item until it stops the walk.
// src: PC_PDB_2019 0x140e09fd0
BSContainer::ForEachResult FUN_140e09fd0(const BSTArray<EquippedItem>* apItems, const EquipIndexFinder& arFunctor) {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const EquippedItem& rItem : *apItems) {
        eResult = arFunctor(rItem);
        if (eResult != BSContainer::kContinue) {
            break;
        }
    }
    return eResult;
}
}   // namespace f4m_140e09fd0
