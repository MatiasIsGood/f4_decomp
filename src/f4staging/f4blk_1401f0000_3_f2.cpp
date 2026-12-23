// src/f4staging/f4blk_1401f0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1401f3000
namespace f4m_1401f3000 {
class ActorValueInfo;
class TESObjectREFR;

class TESBoundObject
{
public:
    int GetFormType() const { return cFormType; }

    uint8_t formData[0x1a];
    uint8_t cFormType;
};

class TESFurniture : public TESBoundObject
{
public:
    bool CanSleepOn();
};

class ActorValueOwner
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void Slot008();
    virtual void Slot010();
    virtual void Slot018();
    virtual void Slot020();
    virtual void Slot028();
    virtual void Slot030();
    virtual void Slot038();
    virtual void Slot040();
    virtual void Slot048();
    virtual void Slot050();
    virtual void Slot058();
    virtual void Slot060();
    virtual void Slot068();
    virtual void Slot070();
    virtual void Slot078();
    virtual void Slot080();
    virtual void Slot088();
    virtual void Slot090();
    virtual void Slot098();
    virtual void Slot0A0();
    virtual void Slot0A8();
    virtual void Slot0B0();
    virtual void Slot0B8();
    virtual void Slot0C0();
    virtual void Slot0C8();
    virtual void Slot0D0();
    virtual void Slot0D8();
    virtual void Slot0E0();
    virtual void Slot0E8();
    virtual void Slot0F0();
    virtual void Slot0F8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void Slot1E0();
    virtual void Slot1E8();
    virtual void Slot1F0();
    virtual void Slot1F8();
    virtual void Slot200();
    virtual void Slot208();
    virtual void Slot210();
    virtual void Slot218();
    virtual void Slot220();
    virtual void Slot228();
    virtual void Slot230();
    virtual void Slot238();
    virtual void Slot240();
    virtual void Slot248();
    virtual void Slot250();
    virtual void Slot258();
    virtual void Slot260();
    virtual void Slot268();
    virtual void Slot270();
    virtual void Slot278();
    virtual void Slot280();
    virtual void Slot288();
    virtual void Slot290();
    virtual void Slot298();
    virtual void Slot2A0();
    virtual void Slot2A8();
    virtual void Slot2B0();
    virtual void Slot2B8();
    virtual void Slot2C0();
    virtual void Slot2C8();
    virtual void Slot2D0();
    virtual void Slot2D8();
    virtual void Slot2E0();
    virtual void Slot2E8();
    virtual void Slot2F0();
    virtual void Slot2F8();
    virtual void Slot300();
    virtual void Slot308();
    virtual void Slot310();
    virtual void Slot318();
    virtual void Slot320();
    virtual void Slot328();
    virtual void Slot330();
    virtual void Slot338();
    virtual void Slot340();
    virtual void Slot348();
    virtual void Slot350();
    virtual void Slot358();
    virtual void Slot360();
    virtual void Slot368();
    virtual void Slot370();
    virtual void Slot378();
    virtual void Slot380();
    virtual void Slot388();
    virtual void Slot390();
    virtual void Slot398();
    virtual void Slot3A0();
    virtual void Slot3A8();
    virtual void Slot3B0();
    virtual void Slot3B8();
    virtual void Slot3C0();
    virtual void Slot3C8();
    virtual void Slot3D0();
    virtual void Slot3D8();
    virtual void Slot3E0();
    virtual void Slot3E8();
    virtual void Slot3F0();
    virtual void Slot3F8();
    virtual void Slot400();
    virtual void Slot408();
    virtual void Slot410();
    virtual void Slot418();
    virtual void Slot420();
    virtual void Slot428();
    virtual void Slot430();
    virtual void Slot438();
    virtual void Slot440();
    virtual void Slot448();
    virtual void Slot450();
    virtual void Slot458();
    virtual void Slot460();
    virtual void Slot468();
    virtual void Slot470();
    virtual void Slot478();
    virtual void Slot480();
    virtual void Slot488();
    virtual void Slot490();
    virtual void Slot498();
    virtual void Slot4A0();
    virtual void Slot4A8();
    virtual void Slot4B0();
    virtual void Slot4B8();
    virtual void Slot4C0();
    virtual void Slot4C8();
    virtual void Slot4D0();
    virtual void Slot4D8();
    virtual void Slot4E0();
    virtual void Slot4E8();
    virtual void Slot4F0();
    virtual void Slot4F8();
    virtual void Slot500();
    virtual void Slot508();
    virtual void Slot510();
    virtual void Slot518();
    virtual void Slot520();
    virtual void Slot528();
    virtual void Slot530();
    virtual void Slot538();
    virtual void Slot540();
    virtual void Slot548();
    virtual void Slot550();
    virtual void Slot558();
    virtual void Slot560();
    virtual void Slot568();
    virtual void Slot570();
    virtual void Slot578();
    virtual void Slot580();
    virtual void Slot588();
    virtual void Slot590();
    virtual void Slot598();
    virtual void Slot5A0();
    virtual void Slot5A8();
    virtual void Slot5B0();
    virtual void Slot5B8();
    virtual void Slot5C0();
    virtual void Slot5C8();
    virtual void Slot5D0();
    virtual void Slot5D8();
    virtual void Slot5E0();
    virtual void Slot5E8();
    virtual void Slot5F0();
    virtual void Slot5F8();
    virtual bool Slot600(bool abOption);

    bool IsSpline() const;
    bool IsFurniture() const;
    int GetFormType() const { return cFormType; }
    TESBoundObject* GetObjectReference() const { return pObjectReference; }

    uint8_t formData[0x12];
    uint8_t cFormType;
    uint8_t handleAndSinks[0x3d];
    ActorValueOwner kActorValues;
    uint8_t eventSourceAndCell[0x80];
    TESBoundObject* pObjectReference;
};

class Actor : public TESObjectREFR
{
public:
    bool IsImmobile() const;
};

extern ActorValueInfo* DAT_1458e0058;

namespace Workshop
{

bool IsMannequin(const TESObjectREFR* apRefr);
bool IsResourceObject(TESObjectREFR& arRefr);

inline Actor* AsActor(TESObjectREFR& arRefr)
{
    return arRefr.GetFormType() == 0x41 ? static_cast<Actor*>(&arRefr) : 0;
}

// src: PC_PDB_2019 0x1401f3000
bool IsResourceObject(TESObjectREFR& arRefr)
{
    const int eBaseType = arRefr.GetObjectReference()->GetFormType();
    if (!arRefr.IsSpline())
    {
        switch (eBaseType)
        {
        case 0x20:
        case 0x22:
        case 0x24:
            break;
        default:
        {
            TESFurniture* pFurniture = arRefr.IsFurniture() ? static_cast<TESFurniture*>(arRefr.GetObjectReference()) : 0;
            if ((pFurniture && pFurniture->CanSleepOn()) ||
                (AsActor(arRefr) && AsActor(arRefr)->IsImmobile() && !IsMannequin(&arRefr)) ||
                (AsActor(arRefr) && !arRefr.Slot600(true)))
            {
                return true;
            }
            ActorValueInfo* pResourceValue = DAT_1458e0058;
            if (!pResourceValue || arRefr.kActorValues.GetActorValue(*pResourceValue) != 0.0f)
                return true;
            break;
        }
        }
    }
    return false;
}

}
}   // namespace f4m_1401f3000

// @f4 0x1401f3100
namespace f4m_1401f3100 {
// addr: 0x1401f3100
// src: reasoned name

extern "C" void* DAT_1458df800;
extern "C" void* DAT_1458df838;

struct CheckVtbl_1401f3100 {
    void* pad000;
    bool (*check)(void* self, void* key, int mode);
};
struct ValueVtbl_1401f3100 {
    void* pad000;
    float (*value)(void* self, void* key);
};
struct SubCheck_1401f3100 { CheckVtbl_1401f3100* vtable; };
struct SubValue_1401f3100 { ValueVtbl_1401f3100* vtable; };
struct TestObject_1401f3100 {
    char pad000[0x50];
    SubCheck_1401f3100 sub50;
    SubValue_1401f3100 sub58;
};

bool FUN_1401f2f60(void* self);
int32_t FUN_1401439b0(void* self);

struct Ret_1401f3100 { bool value; };

Ret_1401f3100 FUN_1401f3100(TestObject_1401f3100* self)
{
    Ret_1401f3100 r = { false };
    if (self) {
        SubCheck_1401f3100* sub = &self->sub50;
        bool ok = sub->vtable->check(sub, DAT_1458df800, 0);
        if (!ok && DAT_1458df838 != 0) {
            SubValue_1401f3100* value = &self->sub58;
            ok = !(value->vtable->value(value, DAT_1458df838) == 0.0f);
        }
        if (ok) {
            if (FUN_1401f2f60(self)) {
                r.value = true;
                return r;
            }
            return r;
        }
        int32_t v = FUN_1401439b0(self);
        if (v == 0) return r;
        switch (v) {
        case 1:
            r.value = true;
            return r;
        default:
            return r;
        }
    }
    return r;
}
}   // namespace f4m_1401f3100
