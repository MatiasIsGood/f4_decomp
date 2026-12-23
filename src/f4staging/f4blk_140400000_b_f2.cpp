// src/f4staging/f4blk_140400000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14040bd70
namespace f4m_14040bd70 {
// src: PC_PDB_2019 0x14040bd70
// TESObjectREFR::SetAngleOnReference (Shared/TESForms/World/TESObjectREFR.cpp): sets the reference's rotation and
// marks the change for the save game.

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    bool operator==(const NiPoint3& pt) const { return x == pt.x && y == pt.y && z == pt.z; }
    bool operator!=(const NiPoint3& pt) const { return !(*this == pt); }

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 (OBJ_REFR: the reference's angle, then its location)
struct OBJ_REFR
{
    NiPoint3 angle;   // 00
};

// src: PC_PDB_2019 (LOADED_REF_DATA)
struct LOADED_REF_DATA
{
    char unk00[0x20];
    uint16_t usFlags;   // 20

    bool GetAngleChanged() const { return (usFlags & 0x10) != 0; }
    void SetAngleChanged() { usFlags |= 0x10; }
};

enum FormType
{
    kACHR = 0x41
};

extern float DAT_1459d7014;   // 2 pi

class Actor;

// src: RTTI / CommonLibF4 (TESForm vtable: slot 13 AddChange)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual bool AddChange(uint32_t auiChangeFlags);

    char unk08[0x1a - 0x08];
    uint8_t formType;   // 1a
};

class TESObjectREFR : public TESForm
{
public:
    enum
    {
        kChange_Move = 2
    };

    void EnsureStartingPosition();
    void SetAngleOnReference(const NiPoint3& arPoint);

    char unk20[0xc0 - 0x20];
    OBJ_REFR data;                   // c0
    char unkcc[0xf0 - 0xcc];
    LOADED_REF_DATA* pLoadedData;    // f0
};

void TESObjectREFR::SetAngleOnReference(const NiPoint3& arPoint)
{
    if (data.angle != arPoint)
    {
        EnsureStartingPosition();
        data.angle = arPoint;
        Actor* pActor = formType == kACHR ? reinterpret_cast<Actor*>(this) : 0;
        if (pActor)
        {
            float fZ = fmodf(data.angle.z, DAT_1459d7014);
            if (fZ < 0.0f)
                fZ += DAT_1459d7014;
            data.angle.z = fZ;
        }
        if (!pLoadedData)
        {
            AddChange(kChange_Move);
        }
        else if (!pLoadedData->GetAngleChanged())
        {
            if (AddChange(kChange_Move))
                pLoadedData->SetAngleChanged();
        }
    }
}
}   // namespace f4m_14040bd70

// @f4 0x14040be70
namespace f4m_14040be70 {
struct LoadedRefDataAngle {
    uint8_t pad00[0x20];
    uint16_t flags;
};

struct TESObjectREFR;

struct TESObjectREFRVtblAngle {
    uint8_t pad00[0x68];
    bool (*SetModelState)(TESObjectREFR* ref, int state);
};

struct TESObjectREFR {
    TESObjectREFRVtblAngle* vtbl;
    uint8_t pad08[0xb8];
    float angleX;
    uint8_t padc4[0x2c];
    LoadedRefDataAngle* pLoadedData;

    void SetAngleOnReferenceX(float afx);
};

void FUN_1403f88e0(TESObjectREFR* ref);

// src: PC_PDB_2019 0x14040be70
void TESObjectREFR::SetAngleOnReferenceX(float afx)
{
    if (afx == angleX) {
        return;
    }

    FUN_1403f88e0(this);

    LoadedRefDataAngle* loadedData = pLoadedData;
    angleX = afx;

    if (!loadedData) {
        vtbl->SetModelState(this, 2);
        return;
    }

    uint8_t flag = (uint8_t)(loadedData->flags >> 4);
    if ((flag & 1) != 0) {
        return;
    }

    if (!vtbl->SetModelState(this, 2)) {
        return;
    }

    pLoadedData->flags |= 0x10;
}
}   // namespace f4m_14040be70

// @f4 0x14040bf00
namespace f4m_14040bf00 {
// Sets a float property (+0xc4) when it changes: runs FUN_1403f88e0 first, then requests update 2 through virtual
// slot 13; with loaded data (+0xf0) the request is made only once, recorded in its flag bit 4. Real names unknown.

struct LoadedData14040bf00
{
    bool IsUpdatePending() const { return updatePending; }

    char unk00[0x20];
    uint16_t unkFlags : 4;        // 20
    uint16_t updatePending : 1;
};

class Object14040bf00
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual bool RequestUpdate(uint32_t kind);   // slot 13

    void FUN_1403f88e0();
    void FUN_14040bf00(float value);

    char unk08[0xc4 - 0x08];
    float value;                 // c4
    char unkc8[0xf0 - 0xc8];
    LoadedData14040bf00* loaded; // f0
};

void Object14040bf00::FUN_14040bf00(float newValue)
{
    if (newValue != value) {
        FUN_1403f88e0();
        value = newValue;
        if (!loaded) {
            RequestUpdate(2);
        } else if (!loaded->IsUpdatePending()) {
            if (RequestUpdate(2))
                loaded->updatePending = 1;
        }
    }
}
}   // namespace f4m_14040bf00

// @f4 0x14040bf90
namespace f4m_14040bf90 {
// addr: 0x14040bf90
// src: public symbol name, PC_PDB_2019 0x14040bf90

extern const float DAT_1459d7014;

struct LoadedRefData_14040bf90
{
    bool IsFlag4() const { return ((flags >> 4) & 1) != 0; }

    uint8_t pad00[0x20];
    uint16_t flags;
};

struct TESObjectREFR_14040bf90;
void FUN_1403f88e0(TESObjectREFR_14040bf90* self);

struct TESObjectREFR_14040bf90
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual bool v13(int axis);

    uint8_t pad08[0x1a - 0x08];
    uint8_t formType;
    uint8_t pad1b[0xc8 - 0x1b];
    float angleZ;
    uint8_t padcc[0xf0 - 0xcc];
    LoadedRefData_14040bf90* pLoadedData;

    void FUN_14040bf90(float afz);
};

void TESObjectREFR_14040bf90::FUN_14040bf90(float afz)
{
    if (afz != angleZ)
    {
        FUN_1403f88e0(this);
        TESObjectREFR_14040bf90* actor = formType == 0x41 ? this : 0;
        angleZ = afz;
        if (actor)
        {
            float value = fmodf(afz, DAT_1459d7014);
            if (!(value >= 0.0f))
                value += DAT_1459d7014;
            angleZ = value;
        }
        if (!pLoadedData)
        {
            v13(2);
            return;
        }
        if (!pLoadedData->IsFlag4() && v13(2))
        {
            pLoadedData->flags |= 0x10;
        }
    }
}
}   // namespace f4m_14040bf90
