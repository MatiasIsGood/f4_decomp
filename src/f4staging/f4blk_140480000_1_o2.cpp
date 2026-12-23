// src/f4staging/f4blk_140480000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSimpleList.h"

// @f4 0x140481000
namespace f4m_140481000 {
class BGSKeyword;
class ExtraDataList;

class TESObjectREFR;

TESObjectREFR* FUN_14008dc80(ExtraDataList* list, BGSKeyword* keyword, bool unk);

// A placed object: its extra data list at 0x100.  src: modding community (F4SE TESObjectREFR)
class TESObjectREFR {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);

    char unk00[0x100];
    ExtraDataList* extraDataList;
};

// The reference linked to this one under the keyword.  src: modding community (F4SE 0.6.23, GetLinkedRef_Native)
TESObjectREFR* TESObjectREFR::GetLinkedRef(BGSKeyword* keyword)
{
    return FUN_14008dc80(extraDataList, keyword, true);
}
}   // namespace f4m_140481000

// @f4 0x140481020
namespace f4m_140481020 {
class BGSDynamicPersistenceManager;
class BGSKeyword;
class ExtraDataList;
class ExtraLinkedRef;
class TESForm;
class TESObjectREFR;
class BGSDynamicPersistenceManager {
public:
    bool PromoteReference(TESObjectREFR *, TESForm *);
    bool DemoteReference(TESObjectREFR *, TESForm *, bool);
};
class ExtraDataList {
public:
    bool HasExtra(unsigned char) const;
    TESObjectREFR * GetLinkedRef(BGSKeyword *, bool) const;
    void SetLinkedRefData(TESObjectREFR *, BGSKeyword *, bool);
};
class ExtraLinkedRef {
public:
    static bool IsTransientLinkedRefKeyword(BGSKeyword const *);
};
class TESObjectREFR {
public:
    bool GetPermanentlyPersistent() const;
    void SetLinkedRef(TESObjectREFR * apRef, BGSKeyword * apKeyword);
};

extern uint8_t * DAT_1458d0888;
extern int64_t DAT_1459d6fb0;

void FUN_14008dda0(uint8_t *, uint8_t, uint8_t *);
void FUN_14008df50(uint8_t *, uint8_t, uint8_t *);

uint8_t * FUN_140411410(uint8_t *, uint8_t *);
inline bool bit_3(uint32_t f) { return (f >> 3) & 1; }
inline bool bit_14(uint32_t f) { return (f >> 14) & 1; }

// src: PC_PDB_2019 0x140481020
void TESObjectREFR::SetLinkedRef(TESObjectREFR * apRef, BGSKeyword * apKeyword)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apRef;
    uint8_t * a2 = (uint8_t *)apKeyword;
    bool v1;
    uint8_t *this_00;

    this_00 = ((uint8_t *)(((ExtraDataList *)(*(uint8_t **)(self + 0x100)))->GetLinkedRef((BGSKeyword *)(a2), true)));
    if (this_00 != a1) {
        (*(void (**)(uint8_t *, uint64_t))(*(int64_t *)self + 0x68))(self,0x100);
        ((ExtraDataList *)(*(uint8_t **)(self + 0x100)))->SetLinkedRefData((TESObjectREFR *)(a1), (BGSKeyword *)(a2), false);
        if ((bit_3(*(uint32_t *)(self + 0x10))) && ((!bit_14(*(uint32_t *)(self + 0x10)) || (*(int64_t *)(self + 0xe0) == DAT_1459d6fb0)))) {
            uint32_t home_8;
            uint32_t home_10;
            FUN_140411410(self,(uint8_t *)&home_8);
            if ((this_00 != (uint8_t *)0x0) && ((!bit_14(*(uint32_t *)(this_00 + 0x10)) || (*(int64_t *)(this_00 + 0xe0) == DAT_1459d6fb0)))) {
                home_10 = home_8;
                FUN_14008df50(*(uint8_t **)(this_00 + 0x100),(uint8_t)(&home_10),0);
                v1 = ((TESObjectREFR *)(this_00))->GetPermanentlyPersistent();
                if (!v1) {
                    ((BGSDynamicPersistenceManager *)(DAT_1458d0888))->DemoteReference((TESObjectREFR *)(this_00), (TESForm *)((uint8_t *)self), false);
                }
            }
            if ((a1 != (uint8_t *)0x0) && ((!bit_14(*(uint32_t *)(a1 + 0x10)) || (*(int64_t *)(a1 + 0xe0) == DAT_1459d6fb0)))) {
                home_10 = home_8;
                FUN_14008dda0(*(uint8_t **)(a1 + 0x100),(uint8_t)(&home_10),a2);
                v1 = ((TESObjectREFR *)(a1))->GetPermanentlyPersistent();
                if (!v1) {
                    v1 = ExtraLinkedRef::IsTransientLinkedRefKeyword((BGSKeyword const *)(a2));
                    if (!v1) {
                        ((BGSDynamicPersistenceManager *)(DAT_1458d0888))->PromoteReference((TESObjectREFR *)(a1), (TESForm *)((uint8_t *)self));
                        v1 = ((TESObjectREFR *)(self))->GetPermanentlyPersistent();
                        if (!v1) {
                            ((BGSDynamicPersistenceManager *)(DAT_1458d0888))->PromoteReference((TESObjectREFR *)(self), (TESForm *)((uint8_t *)self));
                        }
                    }
                }
            }
            v1 = ((TESObjectREFR *)(self))->GetPermanentlyPersistent();
            if (!v1) {
                v1 = ((ExtraDataList *)(*(uint8_t **)(self + 0x100)))->HasExtra('P');
                if (!v1) {
                    ((BGSDynamicPersistenceManager *)(DAT_1458d0888))->DemoteReference((TESObjectREFR *)(self), (TESForm *)((uint8_t *)self), false);
                }
            }
        }
    }
    return;
}
}   // namespace f4m_140481020

// @f4 0x1404811e0
namespace f4m_1404811e0 {
extern "C" {
    void FUN_140090080(void* param1, void* param2);
}

struct TargetObject {
    uint64_t unk00[32];
};

void* FUN_1404811e0(TargetObject* self, void* param2) {
    TargetObject* obj = self;
    TargetObject* arg1 = (TargetObject*)obj->unk00[32];
    void* arg2 = param2;

    FUN_140090080(arg1, arg2);
    return arg2;
}
}   // namespace f4m_1404811e0

// @f4 0x140481210
namespace f4m_140481210 {
struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
};

struct Object3
{
    uint8_t pad0[0xe0];
    Object2* me0;
};

struct Object5
{
    int m0;
    Object5() {}
    Object5(const Object5& o) : m0(o.m0) {}
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object7
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

struct TESObjectREFR
{
    uint8_t pad0[0xe0];
    Object2* me0;
    uint8_t pade8[0x18];
    void* m100;

    void FUN_140481210(Object5 aParentSpace);
};

extern int DAT_1438cce04;
void FUN_14000ab60(void*, void*);
void FUN_1400900d0(void*, Object5);

void TESObjectREFR::FUN_140481210(Object5 aParentSpace)
{
    if (me0 != 0 && me0->m1a == 0x12)
    {
        Object3* tmp = 0;
        FUN_14000ab60(&aParentSpace, &tmp);
        Object3* spref = tmp;
        Object6* value5 = (Object6*)spref;
        if (spref != 0 && spref->me0 != 0 && spref->me0->m1a == 0x13)
        {
            FUN_1400900d0(m100, aParentSpace);
        }
        else
        {
            Object5 empty;
            empty.m0 = DAT_1438cce04;
            FUN_1400900d0(m100, empty);
        }
        if (value5 != 0)
        {
            Object7* sub = (Object7*)&value5->m20;
            long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result3 - 1) & 0x3ff) == 0)
            {
                sub->vf1();
            }
        }
    }
}
}   // namespace f4m_140481210

// @f4 0x140481820
namespace f4m_140481820 {
extern "C" float FUN_14008f430(void* param_rcx);

extern "C" bool FUN_140481820(void* param_rcx)
{
    struct Object_140481820 {
        uint8_t unk00[0x100];
        void* member;
    };

    Object_140481820* self = (Object_140481820*)param_rcx;
    float val = FUN_14008f430(self->member);

    return (val > 0.0f);
}
}   // namespace f4m_140481820

// @f4 0x1404819b0
namespace f4m_1404819b0 {
extern float DAT_145b5b6d0;

struct Object_1404819b0
{
    uint32_t unk00;                                  
    float timer;                                     
};

struct Object2_1404819b0
{
    BSSimpleList<Object_1404819b0*>* FUN_14008f050();
    float FUN_14008f430();
    void FUN_14008f400(float timer);
};

struct CountedObject_1404819b0
{
    virtual void unk00() {}
    virtual void unk08() {}

    long refCount;                                   

    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            unk08();
    }
};

struct Object3_1404819b0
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
    virtual void unk70(uint32_t flags) = 0;

    uint8_t pad08[0x18];                             
    CountedObject_1404819b0 counted;                 
    uint8_t pad30[0xd0];                             
    Object2_1404819b0* extraData;              

    bool FUN_14040c750(Object3_1404819b0* target, void* bound, int count,
                       bool flag1, bool flag2, bool flag3);
};

bool FUN_14000ab60(Object_1404819b0* handle, Object3_1404819b0*& child);

bool FUN_1404819b0(Object3_1404819b0* self)
{
    bool changed = false;
    float delta = DAT_145b5b6d0;
    BSSimpleList<Object_1404819b0*>* children = self->extraData->FUN_14008f050();
    float timer = self->extraData->FUN_14008f430();
    float upper = timer + delta;

    BSSimpleList<Object_1404819b0*>* node = children;
    while (node != nullptr && (node->m_pkNext != nullptr || node->m_item != nullptr))
    {
        Object_1404819b0* data = node->m_item;
        float childTime = data->timer;
        if (childTime > timer)
        {
            if (!(childTime > upper))
            {
                Object3_1404819b0* fetched = nullptr;
                FUN_14000ab60(data, fetched);
                Object3_1404819b0* child = fetched;
                if (child != nullptr)
                {
                    child->FUN_14040c750(self, nullptr, 1, false, false, false);
                    child->counted.DecRef();
                }
            }
            else
            {
                changed = true;
            }
        }
        node = node->m_pkNext;
    }

    if (!changed)
    {
        self->unk70(0x4000000);
        upper = 0.0f;
    }
    self->extraData->FUN_14008f400(upper);
    return changed;
}
}   // namespace f4m_1404819b0

// @f4 0x140481b10
namespace f4m_140481b10 {
extern "C" {
    void FUN_14008bef0(void* param1, void* param2);
}

struct TargetObject {
    uint64_t unk00[32];
};

void* FUN_140481b10(TargetObject* self, void* param2) {
    TargetObject* obj = self;
    TargetObject* arg1 = (TargetObject*)obj->unk00[32];
    void* arg2 = param2;

    FUN_14008bef0(arg1, arg2);
    return arg2;
}
}   // namespace f4m_140481b10

// @f4 0x140481c40
namespace f4m_140481c40 {
// FUN_140481c40: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_140481c40 {
    uint64_t unk00;  // 00

    void FUN_14008c080();
};

struct Object_140481c40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_140481c40* inner;  // 100

    void FUN_140481c40();
};

void Object_140481c40::FUN_140481c40()
{
    inner->FUN_14008c080();
}
}   // namespace f4m_140481c40

// @f4 0x140481c60
namespace f4m_140481c60 {
// FUN_140481c60: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_140481c60 {
    uint64_t unk00;  // 00

    void FUN_14008c0b0();
};

struct Object_140481c60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_140481c60* inner;  // 100

    void FUN_140481c60();
};

void Object_140481c60::FUN_140481c60()
{
    inner->FUN_14008c0b0();
}
}   // namespace f4m_140481c60
