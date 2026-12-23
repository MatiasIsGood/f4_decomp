// src/f4staging/f4blk_140fc0000_0_f5_mbsintrusiverefcounted-nipoint3a-nipoint3copy-nipoint3math-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiTransform.h"
#include "OBJ_REFR.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x140fc0980
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_140fc0980 {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class TESForm;
class BGSBodyPart;
class BGSBodyPartData;
class NiAVObject;
class NiNode;
class AIProcess;
class VATSCommand;
class HandleManager;
class TBO_InstanceData;
class TESObjectWEAP;
class bhkNPCollisionObject;

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        kLimb_Invalid = -1,
        kLimb_Torso = 0
    };
}

class BGSEquipIndex
{
public:
    unsigned int uiIndex;   // 0x0
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
    virtual void unknownVirtual0a8();
    virtual void unknownVirtual0b0();
    virtual void unknownVirtual0b8();
    virtual void unknownVirtual0c0();
    virtual void unknownVirtual0c8();
    virtual void unknownVirtual0d0();
    virtual void unknownVirtual0d8();
    virtual void unknownVirtual0e0();
    virtual void unknownVirtual0e8();
    virtual void unknownVirtual0f0();
    virtual void unknownVirtual0f8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void unknownVirtual168();
    virtual void unknownVirtual170();
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1a0();
    virtual void unknownVirtual1a8();
    virtual void unknownVirtual1b0();
    virtual void unknownVirtual1b8();
    virtual void unknownVirtual1c0();
    virtual void unknownVirtual1c8();
    virtual void unknownVirtual1d0();
    virtual void unknownVirtual1d8();
    virtual void unknownVirtual1e0();
    virtual void unknownVirtual1e8();
    virtual void unknownVirtual1f0();
    virtual void unknownVirtual1f8();
    virtual void unknownVirtual200();
    virtual void unknownVirtual208();
    virtual void unknownVirtual210();
    virtual void unknownVirtual218();
    virtual void unknownVirtual220();
    virtual void unknownVirtual228();
    virtual void unknownVirtual230();
    virtual void unknownVirtual238();
    virtual void unknownVirtual240();
    virtual void unknownVirtual248();
    uint64_t unk08;   // 0x8
    uint64_t unk10;   // 0x10
    uint16_t unk18;   // 0x18
    unsigned char cFormType;   // 0x1a
    uint8_t unk1b;   // 0x1b
    uint32_t unk1c;   // 0x1c
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unknownVirtual250();
    virtual void unknownVirtual258();
    virtual void unknownVirtual260();
    virtual void unknownVirtual268();
    virtual void unknownVirtual270();
    virtual void unknownVirtual278();
    virtual void unknownVirtual280();
    virtual void unknownVirtual288();
    virtual void unknownVirtual290();
    virtual void unknownVirtual298();
    virtual void unknownVirtual2a0();
    virtual void unknownVirtual2a8();
    virtual void unknownVirtual2b0();
    virtual void unknownVirtual2b8();
    virtual void unknownVirtual2c0();
    virtual void unknownVirtual2c8();
    virtual void unknownVirtual2d0();
    virtual void unknownVirtual2d8();
    virtual void unknownVirtual2e0();
    virtual void unknownVirtual2e8();
    virtual void unknownVirtual2f0();
    virtual void unknownVirtual2f8();
    virtual void unknownVirtual300();
    virtual void unknownVirtual308();
    virtual void unknownVirtual310();
    virtual void unknownVirtual318();
    virtual void unknownVirtual320();
    virtual void unknownVirtual328();
    virtual void unknownVirtual330();
    virtual void unknownVirtual338();
    virtual void unknownVirtual340();
    virtual void unknownVirtual348();
    virtual void unknownVirtual350();
    virtual void unknownVirtual358();
    virtual void unknownVirtual360();
    virtual void unknownVirtual368();
    virtual void unknownVirtual370();
    virtual void unknownVirtual378();
    virtual void unknownVirtual380();
    virtual void unknownVirtual388();
    virtual void unknownVirtual390();
    virtual void unknownVirtual398();
    virtual void unknownVirtual3a0();
    virtual void unknownVirtual3a8();
    virtual void unknownVirtual3b0();
    virtual void unknownVirtual3b8();
    virtual void unknownVirtual3c0();
    virtual void unknownVirtual3c8();
    virtual void unknownVirtual3d0();
    virtual void unknownVirtual3d8();
    virtual void unknownVirtual3e0();
    virtual void unknownVirtual3e8();
    virtual void unknownVirtual3f0();
    virtual void unknownVirtual3f8();
    virtual void unknownVirtual400();
    virtual void unknownVirtual408();
    virtual void unknownVirtual410();
    virtual void unknownVirtual418();
    virtual void unknownVirtual420();
    virtual void unknownVirtual428();
    virtual void unknownVirtual430();
    virtual void unknownVirtual438();
    virtual void unknownVirtual440();
    virtual void unknownVirtual448();
    virtual void unknownVirtual450();
    virtual NiAVObject *Get3D() const;
    virtual NiAVObject *Get3D(bool abFirstPerson) const;

    uint64_t unk30;   // 0x30
    uint64_t unk38;   // 0x38
    uint64_t unk40;   // 0x40
    uint64_t unk48;   // 0x48
    uint64_t unk50;   // 0x50
    uint64_t unk58;   // 0x58
    uint64_t unk60;   // 0x60
    uint64_t unk68;   // 0x68
    uint64_t unk70;   // 0x70
    uint64_t unk78;   // 0x78
    uint64_t unk80;   // 0x80
    uint64_t unk88;   // 0x88
    uint64_t unk90;   // 0x90
    uint64_t unk98;   // 0x98
    uint64_t unka0;   // 0xa0
    uint64_t unka8;   // 0xa8
    uint64_t unkb0;   // 0xb0
    uint64_t unkb8;   // 0xb8
    OBJ_REFR data;   // 0xc0
    uint64_t unkf0;   // 0xf0
    uint64_t unkf8;   // 0xf8
    uint64_t unk100;   // 0x100
    uint64_t unk108;   // 0x108
    bool IsPlayer() const { return this == pPlayerRefr; }
private:
    static TESObjectREFR *pPlayerRefr;
};

class Actor : public TESObjectREFR
{
public:
    virtual void unknownVirtual468();
    virtual void unknownVirtual470();
    virtual void unknownVirtual478();
    virtual void unknownVirtual480();
    virtual void unknownVirtual488();
    virtual void unknownVirtual490();
    virtual void unknownVirtual498();
    virtual void unknownVirtual4a0();
    virtual void unknownVirtual4a8();
    virtual void unknownVirtual4b0();
    virtual void unknownVirtual4b8();
    virtual void unknownVirtual4c0();
    virtual void unknownVirtual4c8();
    virtual void unknownVirtual4d0();
    virtual void unknownVirtual4d8();
    virtual void unknownVirtual4e0();
    virtual void unknownVirtual4e8();
    virtual void unknownVirtual4f0();
    virtual void unknownVirtual4f8();
    virtual void unknownVirtual500();
    virtual void unknownVirtual508();
    virtual void unknownVirtual510();
    virtual void unknownVirtual518();
    virtual void unknownVirtual520();
    virtual void unknownVirtual528();
    virtual void unknownVirtual530();
    virtual void unknownVirtual538();
    virtual void unknownVirtual540();
    virtual void unknownVirtual548();
    virtual void unknownVirtual550();
    virtual void unknownVirtual558();
    virtual void unknownVirtual560();
    virtual void unknownVirtual568();
    virtual void unknownVirtual570();
    virtual void unknownVirtual578();
    virtual void unknownVirtual580();
    virtual void unknownVirtual588();
    virtual void unknownVirtual590();
    virtual void unknownVirtual598();
    virtual void unknownVirtual5a0();
    virtual void unknownVirtual5a8();
    virtual void unknownVirtual5b0();
    virtual void unknownVirtual5b8();
    virtual void unknownVirtual5c0();
    virtual void unknownVirtual5c8();
    virtual void unknownVirtual5d0();
    virtual void unknownVirtual5d8();
    virtual void unknownVirtual5e0();
    virtual void unknownVirtual5e8();
    virtual void unknownVirtual5f0();
    virtual void unknownVirtual5f8();
    virtual void unknownVirtual600();
    virtual void unknownVirtual608();
    virtual void unknownVirtual610();
    virtual void unknownVirtual618();
    virtual void unknownVirtual620();
    virtual void unknownVirtual628();
    virtual void unknownVirtual630();
    virtual void unknownVirtual638();
    virtual void unknownVirtual640();
    virtual void unknownVirtual648();
    virtual void unknownVirtual650();
    virtual void unknownVirtual658();
    virtual void unknownVirtual660();
    virtual void unknownVirtual668();
    virtual void unknownVirtual670();
    virtual void unknownVirtual678();
    virtual void unknownVirtual680();
    virtual void unknownVirtual688();
    virtual void unknownVirtual690();
    virtual void unknownVirtual698();
    virtual void unknownVirtual6a0();
    virtual void unknownVirtual6a8();
    virtual void unknownVirtual6b0();
    virtual void unknownVirtual6b8();
    virtual void unknownVirtual6c0();
    virtual void unknownVirtual6c8();
    virtual void unknownVirtual6d0();
    virtual void unknownVirtual6d8();
    virtual void unknownVirtual6e0();
    virtual void unknownVirtual6e8();
    virtual void unknownVirtual6f0();
    virtual void unknownVirtual6f8();
    virtual void unknownVirtual700();
    virtual void unknownVirtual708();
    virtual void unknownVirtual710();
    virtual void unknownVirtual718();
    virtual void unknownVirtual720();
    virtual void unknownVirtual728();
    virtual void unknownVirtual730();
    virtual void GetEyeVector(NiPoint3 &origin, NiPoint3 &direction, bool abThirdPerson) const;
    BGSBodyPartData *GetBodyPartData() const;
    float GetHeight() const;
    bool GetWeaponMovement(BGSEquipIndex equipIndex, NiPoint3 &movement);
    const NiPoint3 GetWeaponPosition(BGSEquipIndex equipIndex);
    BGSBodyPartDefs::LIMB_ENUM GetDamageLocation(NiNode *pNode);
    float DifficultyLevelAdjustHealthModifier(float fValue);
    uint64_t unk110;   // 0x110
    uint64_t unk118;   // 0x118
    uint64_t unk120;   // 0x120
    uint64_t unk128;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t unk140;   // 0x140
    uint64_t unk148;   // 0x148
    uint64_t unk150;   // 0x150
    uint64_t unk158;   // 0x158
    uint64_t unk160;   // 0x160
    uint64_t unk168;   // 0x168
    uint64_t unk170;   // 0x170
    uint64_t unk178;   // 0x178
    uint64_t unk180;   // 0x180
    uint64_t unk188;   // 0x188
    uint64_t unk190;   // 0x190
    uint64_t unk198;   // 0x198
    uint64_t unk1a0;   // 0x1a0
    uint64_t unk1a8;   // 0x1a8
    uint64_t unk1b0;   // 0x1b0
    uint64_t unk1b8;   // 0x1b8
    uint64_t unk1c0;   // 0x1c0
    uint64_t unk1c8;   // 0x1c8
    uint64_t unk1d0;   // 0x1d0
    uint64_t unk1d8;   // 0x1d8
    uint64_t unk1e0;   // 0x1e0
    uint64_t unk1e8;   // 0x1e8
    uint64_t unk1f0;   // 0x1f0
    uint64_t unk1f8;   // 0x1f8
    uint64_t unk200;   // 0x200
    uint64_t unk208;   // 0x208
    uint64_t unk210;   // 0x210
    uint64_t unk218;   // 0x218
    uint64_t unk220;   // 0x220
    uint64_t unk228;   // 0x228
    uint64_t unk230;   // 0x230
    uint64_t unk238;   // 0x238
    uint64_t unk240;   // 0x240
    uint64_t unk248;   // 0x248
    uint64_t unk250;   // 0x250
    uint64_t unk258;   // 0x258
    uint64_t unk260;   // 0x260
    uint64_t unk268;   // 0x268
    uint64_t unk270;   // 0x270
    uint64_t unk278;   // 0x278
    uint64_t unk280;   // 0x280
    uint64_t unk288;   // 0x288
    uint64_t unk290;   // 0x290
    uint64_t unk298;   // 0x298
    uint64_t unk2a0;   // 0x2a0
    uint64_t unk2a8;   // 0x2a8
    uint64_t unk2b0;   // 0x2b0
    uint64_t unk2b8;   // 0x2b8
    uint64_t unk2c0;   // 0x2c0
    uint64_t unk2c8;   // 0x2c8
    uint64_t unk2d0;   // 0x2d0
    uint64_t unk2d8;   // 0x2d8
    uint64_t unk2e0;   // 0x2e0
    uint64_t unk2e8;   // 0x2e8
    uint64_t unk2f0;   // 0x2f0
    uint64_t unk2f8;   // 0x2f8
    AIProcess *pCurrentProcess;   // 0x300
    uint64_t unk308;   // 0x308
    uint64_t unk310;   // 0x310
    uint64_t unk318;   // 0x318
    uint64_t unk320;   // 0x320
    uint64_t unk328;   // 0x328
    uint64_t unk330;   // 0x330
    uint64_t unk338;   // 0x338
    uint64_t unk340;   // 0x340
    uint64_t unk348;   // 0x348
    uint64_t unk350;   // 0x350
    uint64_t unk358;   // 0x358
    uint64_t unk360;   // 0x360
    uint64_t unk368;   // 0x368
    uint64_t unk370;   // 0x370
    uint64_t unk378;   // 0x378
    uint64_t unk380;   // 0x380
    uint64_t unk388;   // 0x388
    uint64_t unk390;   // 0x390
    uint64_t unk398;   // 0x398
    uint64_t unk3a0;   // 0x3a0
    uint64_t unk3a8;   // 0x3a8
    uint64_t unk3b0;   // 0x3b0
    uint64_t unk3b8;   // 0x3b8
    uint64_t unk3c0;   // 0x3c0
    uint64_t unk3c8;   // 0x3c8
    uint64_t unk3d0;   // 0x3d0
    uint64_t unk3d8;   // 0x3d8
    uint64_t unk3e0;   // 0x3e0
    uint64_t unk3e8;   // 0x3e8
    uint64_t unk3f0;   // 0x3f0
    uint64_t unk3f8;   // 0x3f8
    uint64_t unk400;   // 0x400
    uint64_t unk408;   // 0x408
    uint64_t unk410;   // 0x410
    uint64_t unk418;   // 0x418
    uint64_t unk420;   // 0x420
    uint64_t unk428;   // 0x428
    uint64_t unk430;   // 0x430
    uint64_t unk438;   // 0x438
    uint64_t unk440;   // 0x440
    uint64_t unk448;   // 0x448
    uint64_t unk450;   // 0x450
    uint64_t unk458;   // 0x458
    uint64_t unk460;   // 0x460
    uint64_t unk468;   // 0x468
    uint64_t unk470;   // 0x470
    uint64_t unk478;   // 0x478
    uint64_t unk480;   // 0x480
    uint64_t unk488;   // 0x488
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void unknown010();
    virtual NiNode *IsNode();
    virtual const NiNode *IsNode() const;
    uint64_t unk08;   // 0x8
    uint64_t unk10;   // 0x10
    uint64_t unk18;   // 0x18
    uint64_t unk20;   // 0x20
    NiNode *m_pkParent;   // 0x28
    NiTransform m_kLocal;   // 0x30
    NiTransform m_kWorld;   // 0x70
    struct NiBoundStandin
    {
        NiPoint3 m_center;
        float m_fRadius;
    };
    NiBoundStandin m_kWorldBound;   // 0xb0
    uint64_t unkc0;   // 0xc0
    uint64_t unkc8;   // 0xc8
    uint64_t unkd0;   // 0xd0
    uint64_t unkd8;   // 0xd8
    uint64_t unke0;   // 0xe0
    uint64_t unke8;   // 0xe8
    uint64_t unkf0;   // 0xf0
    uint64_t unkf8;   // 0xf8
    uint64_t unk100;   // 0x100
    uint64_t unk108;   // 0x108
    uint64_t unk110;   // 0x110
    uint64_t unk118;   // 0x118
};

class NiNode : public NiAVObject
{
public:
    uint64_t unk120;   // 0x120
    uint64_t unk128;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
};

class bhkNPCollisionObject : public NiRefObject
{
public:
    uint64_t unk10;   // 0x10
    uint64_t unk18;   // 0x18
    uint64_t unk20;   // 0x20
    uint64_t unk28;   // 0x28
};

template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};


class BGSBodyPart
{
public:
    struct PART_DATA
    {
        uint64_t unk00;   // 0x0
        uint64_t unk08;   // 0x8
        uint64_t unk10;   // 0x10
        uint64_t unk18;   // 0x18
        uint64_t unk20;   // 0x20
        uint64_t unk28;   // 0x28
        uint64_t unk30;   // 0x30
        uint64_t unk38;   // 0x38
        uint64_t unk40;   // 0x40
        uint64_t unk48;   // 0x48
        uint64_t unk50;   // 0x50
        uint64_t unk58;   // 0x58
        uint64_t unk60;   // 0x60
        uint64_t unk68;   // 0x68
        uint64_t unk70;   // 0x70
        uint64_t unk78;   // 0x78
        uint64_t unk80;   // 0x80
        uint64_t unk88;   // 0x88
        uint32_t unk90;   // 0x90
        unsigned char cFlags;   // 0x94
        unsigned char cType;   // 0x95
        unsigned char cHealthPercent;   // 0x96
        unsigned char cToHitChance;   // 0x97
        uint64_t unk98;   // 0x98
        uint64_t unka0;   // 0xa0
    };
    uint64_t unk00;   // 0x0
    uint64_t unk08;   // 0x8
    uint64_t unk10;   // 0x10
    uint64_t unk18;   // 0x18
    uint64_t unk20;   // 0x20
    uint64_t unk28;   // 0x28
    uint64_t unk30;   // 0x30
    uint64_t unk38;   // 0x38
    uint64_t unk40;   // 0x40
    uint64_t unk48;   // 0x48
    uint64_t unk50;   // 0x50
    uint64_t unk58;   // 0x58
    uint64_t unk60;   // 0x60
    uint64_t unk68;   // 0x68
    uint64_t unk70;   // 0x70
    uint64_t unk78;   // 0x78
    PART_DATA Data;   // 0x80
    uint64_t unk128;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t unk140;   // 0x140
    uint64_t unk148;   // 0x148
    BGSBodyPartDefs::LIMB_ENUM GetPartType() const { return static_cast<BGSBodyPartDefs::LIMB_ENUM>(Data.cType); }
};

class BGSBodyPartData
{
public:
    BGSBodyPart *GetBodyPart(BGSBodyPartDefs::LIMB_ENUM eLimb) const;
};

class AIProcess
{
public:
    NiNode *GetDamageNode(BGSBodyPartDefs::LIMB_ENUM eLimb) const;
};

class ActionPoints
{
public:
    enum Action
    {
        kAction_0 = 0,
        kAction_1 = 1,
        kAction_2 = 2
    };
};

bool FUN_140699530(ActionPoints::Action eAction); // ActionPoints::IsMeleeAttackAction (src: PC_PDB_2019 0x140699530)

class VATSCommand
{
public:
    uint32_t unk00;   // 0x0
    ActionPoints::Action eAction;   // 0x4
    uint32_t unk08;   // 0x8
    BGSBodyPartDefs::LIMB_ENUM eLimb;   // 0xc
};

template<class T, template<class> class U>
class BSTSmartPointer
{
public:
    T *pPtr;   // 0x0
    T *get() const { return pPtr; }
    T *operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
};
template<class T> struct BSTSmartPointerIntrusiveRefCount;

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm *pObject, TBO_InstanceData *pInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData *pData = pInstanceData; // Q14: the smart pointer's release, policy form on a local copy
        if (pData)
            ReleaseInstanceData(pData);
    }
    static void ReleaseInstanceData(TBO_InstanceData *apData)
    {
        if (apData->DecRef() == 0)
            delete apData;
    }
    TESForm *pObject;   // 0x0
    TBO_InstanceData *pInstanceData;   // 0x8
};

template<class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class DamageImpactData
{
public:
    NiPoint3 kLocation;   // 0x0
    uint32_t unk0c;   // 0xc
    NiPoint3 kNormal;   // 0x10
    uint32_t unk1c;   // 0x1c
    NiPoint3 kVelocity;   // 0x20
    uint32_t unk2c;   // 0x2c
    NiPointer<bhkNPCollisionObject> spColObj;   // 0x30
    // Q14: the collision object set through a small inline member
    void SetCollisionObject(bhkNPCollisionObject *apCollisionObject) { spColObj = apCollisionObject; }
    uint64_t unk38;   // 0x38
};

class Projectile : public TESObjectREFR
{
public:
    class ImpactData
    {
    public:
        NiPoint3 kLocation;   // 0x0
        uint32_t unk0c;   // 0xc
        uint64_t unk10;   // 0x10
        uint64_t unk18;   // 0x18
        uint64_t unk20;   // 0x20
        NiPointer<bhkNPCollisionObject> spColObj;   // 0x28
        uint64_t unk30;   // 0x30
        BGSBodyPartDefs::LIMB_ENUM eLimb;   // 0x38
        uint32_t unk3c;   // 0x3c
    };
    ImpactData *GetImpactData(TESObjectREFR *pTarget);
    static NiAVObject *PickSceneGraph(NiAVObject *pObject, const NiPoint3 &origin, const NiPoint3 &direction, float &fPickLength, bool abThirdPerson);
    uint64_t unk110;   // 0x110
    uint64_t unk118;   // 0x118
    uint64_t unk120;   // 0x120
    uint64_t unk128;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t unk140;   // 0x140
    uint64_t unk148;   // 0x148
    uint64_t unk150;   // 0x150
    uint64_t unk158;   // 0x158
    uint64_t unk160;   // 0x160
    uint64_t unk168;   // 0x168
    uint64_t unk170;   // 0x170
    uint64_t unk178;   // 0x178
    NiPoint3 MovementDirection;   // 0x180
    uint32_t unk18c;   // 0x18c
    uint64_t unk190;   // 0x190
    uint64_t unk198;   // 0x198
    uint64_t unk1a0;   // 0x1a0
    uint64_t unk1a8;   // 0x1a8
    uint64_t unk1b0;   // 0x1b0
    uint64_t unk1b8;   // 0x1b8
    uint64_t unk1c0;   // 0x1c0
    uint64_t unk1c8;   // 0x1c8
    uint64_t unk1d0;   // 0x1d0
    uint64_t unk1d8;   // 0x1d8
    uint64_t unk1e0;   // 0x1e0
    uint64_t unk1e8;   // 0x1e8
    uint64_t unk1f0;   // 0x1f0
    uint64_t unk1f8;   // 0x1f8
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;   // 0x200
    uint32_t unk204;   // 0x204
    uint64_t unk208;   // 0x208
    uint64_t unk210;   // 0x210
    uint64_t unk218;   // 0x218
    uint64_t unk220;   // 0x220
    uint64_t unk228;   // 0x228
    uint64_t unk230;   // 0x230
    uint64_t unk238;   // 0x238
    uint64_t unk240;   // 0x240
    uint64_t unk248;   // 0x248
    uint64_t unk250;   // 0x250
    uint64_t unk258;   // 0x258
    uint64_t unk260;   // 0x260
    uint64_t unk268;   // 0x268
};

namespace bhkUtilFunctions
{
    bhkNPCollisionObject *FindFirstCollisionObject(NiAVObject *pObject);
}

class hkSphere;

namespace TESHavokUtilities
{
    NiAVObject *GetClosestBipedAVObject(NiAVObject *pObject, const hkSphere &sphere, bool abUseRoot);
}


class hkSphere
{
public:
    hkVector4f m_pos;   // 0x0: centre in xyz, radius in w
};

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int uiMax);
}

template<class TTupleKey, class TTupleValue> struct BSTTuple;
template<class TArrayElement, class TArrayAllocator> class BSTArray;
class BSTArrayHeapAllocator;
class BGSTypedFormValuePair
{
public:
    union SharedVal
    {
        unsigned int uiValue;
    };
};

class CombatFormulas
{
public:
    static float CalcTargetedLimbDamage(Actor &target, const BGSBodyPart &part, float fDamage, BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *pDamageTypes);
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        kEntryPoint_130 = 0x82
    };
    static bool HandleEntryPoint(ENTRY_POINT eEntryPoint, Actor *pAggressor, ...);
};

// src: PC_PDB_2019 BSWeightedRandom<BGSBodyPart*,26> (bscore/bsweightedrandom.h): fields and PickResult; the other methods are inlined in the game
template<class T, unsigned int N>
class BSWeightedRandom
{
public:
    BSWeightedRandom() : iTotalWeight(0), iNextElement(0) {}
    void AddResult(T aResult, unsigned int auiWeight) { if (iNextElement < N) { iTotalWeight += auiWeight; Weights[iNextElement] = auiWeight; Results[iNextElement] = aResult; ++iNextElement; } }
    T PickResult() const
    {
        unsigned int uiRandom = BSRandom::UnsignedInt(iTotalWeight);
        for (unsigned int i = 0; i < iNextElement; ++i)
        {
            if (uiRandom < Weights[i])
                return Results[i];
            uiRandom -= Weights[i];
        }
        return 0;
    }
private:
    T Results[N];   // 0x0
    unsigned int Weights[N];
    unsigned int iTotalWeight;
    unsigned int iNextElement;
};

extern float DAT_145ad6e08;

typedef BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> DamageTypesArray;

class HitData
{
private:
    enum Flag
    {
        kFlag_12 = 12,
        kFlag_13 = 13,
        kFlag_14 = 14,
        kFlag_15 = 15
    };
    bool IsFlagSet(Flag eFlag) const { return ((uiFlags >> eFlag) & 1) != 0; }
    void SetTargetedLimb(Projectile *apProjectile); // src: PC_PDB_2019 0x140fc0980
public:
    DamageImpactData ImpactData;   // 0x0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAggressor;   // 0x40
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;   // 0x44
    uint32_t hSourceRef;   // 0x48
    uint32_t unk4c;   // 0x4c
    void *spAttackData;   // 0x50
    BGSObjectInstanceT<TESObjectWEAP> Weapon;   // 0x58
    void *pCriticalEffect;   // 0x68
    void *pHitEffect;   // 0x70
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spVATSCommand;   // 0x78
    const void *pAmmo;   // 0x80
    DamageTypesArray *pDamageTypesA;   // 0x88
    float fHealthDamage;   // 0x90
    float fTotalDamage;   // 0x94
    float fPhysicalDamage;   // 0x98
    float fTargetedLimbDamage;   // 0x9c
    float fPercentBlocked;   // 0xa0
    float fResistedPhysicalDamage;   // 0xa4
    float fResistedTypedDamage;   // 0xa8
    int eStagger;   // 0xac
    float fSneakAttackBonus;   // 0xb0
    float fBonusHealthDamageMult;   // 0xb4
    float fPushBack;   // 0xb8
    float fReflectedDamage;   // 0xbc
    float fCriticalDamageMult;   // 0xc0
    unsigned int uiFlags;   // 0xc4
    BGSEquipIndex EquipIndex;   // 0xc8
    unsigned int uiMaterial;   // 0xcc
    BGSBodyPartDefs::LIMB_ENUM eDamageLimb;   // 0xd0
    uint32_t unkd4;   // 0xd4
    uint64_t unkd8;   // 0xd8
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;

// Q14: the form-type cast as a small helper with no null test of its own (keeps the conditional move and test)
inline Actor *AsActor(TESForm *apForm)
{
    return apForm->cFormType == 0x41 ? static_cast<Actor *>(apForm) : 0;
}

void HitData::SetTargetedLimb(Projectile *apProjectile) // src: PC_PDB_2019 0x140fc0980
{
    NiPointer<Actor> sptarget;
    ActorHandleManager::GetSmartPointer(ActorHandle(hTarget), sptarget);
    NiPointer<Actor> spaggressor;
    ActorHandleManager::GetSmartPointer(ActorHandle(hAggressor), spaggressor);
    if (sptarget && AsActor(sptarget) && !IsFlagSet(kFlag_14))
    {
        NiPoint3 khitDirection;
        BGSBodyPartData *pBodyPartData = sptarget->GetBodyPartData();
        BGSBodyPart *pPart = 0;
        Projectile::ImpactData *pImpactData = apProjectile ? apProjectile->GetImpactData(sptarget) : 0;
        bool bPick = !spVATSCommand && !apProjectile;
        bool bMelee = false;
        bool bPlayerAggressor = spaggressor && spaggressor->IsPlayer();
        if (spVATSCommand)
        {
            BGSBodyPartDefs::LIMB_ENUM eLimb = spVATSCommand->eLimb;
            if (eLimb != BGSBodyPartDefs::kLimb_Invalid && pBodyPartData)
            {
                if (IsFlagSet(kFlag_13) && FUN_140699530(spVATSCommand->eAction))
                    eLimb = BGSBodyPartDefs::kLimb_Torso;
                pPart = pBodyPartData->GetBodyPart(eLimb);
                eDamageLimb = pPart ? pPart->GetPartType() : BGSBodyPartDefs::kLimb_Torso;
            }
            else if (FUN_140699530(spVATSCommand->eAction) && !IsFlagSet(kFlag_12))
            {
                bPick = true;
            }
            else
            {
                eDamageLimb = BGSBodyPartDefs::kLimb_Torso;
            }
        }
        else if (apProjectile && pImpactData)
        {
            BGSBodyPartDefs::LIMB_ENUM eLimb = apProjectile->eTargetLimb;
            if (eLimb == BGSBodyPartDefs::kLimb_Invalid)
                eLimb = pImpactData->eLimb;
            eDamageLimb = eLimb;
            if (pBodyPartData)
                pPart = pBodyPartData->GetBodyPart(eLimb);
        }
        if (!bPick)
        {
            bMelee = spVATSCommand && FUN_140699530(spVATSCommand->eAction);
            if (pImpactData)
            {
                ImpactData.kLocation = pImpactData->kLocation;
                ImpactData.SetCollisionObject(pImpactData->spColObj);
            }
            else if (AIProcess *pProcess = sptarget->pCurrentProcess)
            {
                NiNode *pNode = pProcess->GetDamageNode(eDamageLimb);
                if (pNode)
                {
                    ImpactData.kLocation = pNode->m_kWorld.m_Translate;
                    ImpactData.SetCollisionObject(bhkUtilFunctions::FindFirstCollisionObject(pNode));
                }
                else if (bMelee)
                {
                    NiPoint3 kLocation = sptarget->data.Location;
                    kLocation.z += sptarget->GetHeight() * 0.5f;
                    ImpactData.kLocation = kLocation;
                }
            }
            if (apProjectile)
            {
                khitDirection = apProjectile->MovementDirection;
                ImpactData.kVelocity = khitDirection;
            }
            else if (bMelee && spaggressor)
            {
                // Q14: NiPoint3A is 16-byte aligned in the engine, though the shared NiPoint3A.h omits align(16)
                __declspec(align(16)) NiPoint3A kDelta;
                kDelta = sptarget->data.Location - spaggressor->data.Location;
                khitDirection = kDelta;
            }
            khitDirection.Unitize();
            ImpactData.kNormal = khitDirection;
        }
        else if (!IsFlagSet(kFlag_13))
        {
            BSWeightedRandom<BGSBodyPart *, 26> bodyPartChooser;
            NiAVObject *pTarget3D = sptarget->Get3D(false);
            NiAVObject *pAggressor3D = spaggressor ? spaggressor->Get3D(false) : 0;
            if (pTarget3D && pAggressor3D)
            {
                NiPoint3 aggressorPos;
                aggressorPos.x = pAggressor3D->m_kWorldBound.m_center.x;
                aggressorPos.y = pAggressor3D->m_kWorldBound.m_center.y;
                aggressorPos.z = pAggressor3D->m_kWorldBound.m_center.z;
                bool bLocationSet = false;
                NiPoint3 targetPos;
                targetPos.x = pTarget3D->m_kWorldBound.m_center.x;
                targetPos.y = pTarget3D->m_kWorldBound.m_center.y;
                targetPos.z = pTarget3D->m_kWorldBound.m_center.z;
                NiAVObject *pPicked = 0;
                if (bPlayerAggressor)
                {
                    NiPoint3 origin;
                    NiPoint3 direction;
                    spaggressor->GetEyeVector(origin, direction, false);
                    float fpickLength = 512.0f;
                    pPicked = Projectile::PickSceneGraph(pTarget3D, origin, direction, fpickLength, false);
                    if (pPicked)
                    {
                        bLocationSet = true;
                        ImpactData.kLocation = origin + direction * fpickLength;
                    }
                }
                NiPoint3 tmp;
                if (!spaggressor->GetWeaponMovement(EquipIndex, tmp))
                    tmp = targetPos - aggressorPos;
                ImpactData.kNormal = tmp;
                if (!bLocationSet)
                {
                    NiPoint3 direction = aggressorPos - targetPos;
                    direction.Unitize();
                    ImpactData.kLocation = direction * 32.0f + targetPos;
                }
                if (!pPicked)
                {
                    NiPoint3 pos = spaggressor->GetWeaponPosition(EquipIndex);
                    hkVector4f hkPos; // Q14: the scaled position written component by component
                    hkPos(0) = pos.x * DAT_145ad6e08;
                    hkPos(1) = pos.y * DAT_145ad6e08;
                    hkPos(2) = pos.z * DAT_145ad6e08;
                    hkPos(3) = 0.0f;
                    hkSphere hitSphere;
                    hitSphere.m_pos.setXYZ(hkPos);
                    hitSphere.m_pos(3) = 200.0f;
                    pPicked = TESHavokUtilities::GetClosestBipedAVObject(pTarget3D, hitSphere, false);
                }
                if (pPicked)
                {
                    NiNode *pNode = pPicked->IsNode();
                    BGSBodyPartDefs::LIMB_ENUM eHitLimb; // Q14: one call per branch for the node or its parent
                    if (pNode)
                        eHitLimb = sptarget->GetDamageLocation(pNode);
                    else
                        eHitLimb = sptarget->GetDamageLocation(pPicked->m_pkParent);
                    if (eHitLimb != BGSBodyPartDefs::kLimb_Invalid && pBodyPartData)
                    {
                        BGSBodyPart *pHitPart = pBodyPartData->GetBodyPart(eHitLimb);
                        // Q14: bMelee is always false in this branch; the original still tests it
                        if (pHitPart && !(spVATSCommand ? bMelee : false))
                            bodyPartChooser.AddResult(pHitPart, pHitPart->Data.cToHitChance);
                    }
                    pPart = bodyPartChooser.PickResult();
                    eDamageLimb = pPart ? pPart->GetPartType() : BGSBodyPartDefs::kLimb_Invalid;
                }
            }
        }
        if (pPart)
        {
            if (eDamageLimb == BGSBodyPartDefs::kLimb_Invalid)
                eDamageLimb = pPart->GetPartType();
            fTargetedLimbDamage = CombatFormulas::CalcTargetedLimbDamage(*sptarget, *pPart, fPhysicalDamage, pDamageTypesA);
            if (sptarget->IsPlayer() || bPlayerAggressor)
                fTargetedLimbDamage = sptarget->DifficultyLevelAdjustHealthModifier(fTargetedLimbDamage);
            if (IsFlagSet(kFlag_15))
            {
                BGSObjectInstance targetInstance(sptarget, 0);
                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kEntryPoint_130, spaggressor, &Weapon, &targetInstance, &fTargetedLimbDamage);
            }
        }
    }
}
}   // namespace f4m_140fc0980
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
