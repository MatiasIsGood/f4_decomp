// src/f4staging/f4blk_140db0000_0_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x140db0da0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140db0da0 {
#define NIPOINT3_SPECIAL_MEMBERS

extern const NiPoint3 DAT_145c08da0;   // NiPoint3::ZERO

// src: PC_PDB_2019 (NiAVObject: its world translation at 0xa0)
class NiAVObject
{
public:
    char cData00[0xa0];
    NiPoint3 kWorldTranslate;   // 0xa0
};

// src: PC_PDB_2019 (MiddleHighProcessData: flags at 0x2c, the cached eye level at 0x14; names assumed)
class MiddleHighProcessData
{
public:
    char cData00[0x14];
    float fCachedEyeLevel;   // 0x14
    char cData18[0x14];
    unsigned int uiFlags;    // 0x2c
};

// src: PC_PDB_2019 (AIProcess: the middle-high data at 0x58)
class AIProcess
{
public:
    char cData00[0x58];
    MiddleHighProcessData* pMiddleHigh;   // 0x58

    MiddleHighProcessData* GetMiddleHigh() const { return pMiddleHigh; }
};

// src: PC_PDB_2019 (PlayerCharacter: the default eye height at 0xb90; name assumed)
class PlayerCharacter
{
public:
    char cData000[0xb90];
    float fDefaultEyeHeight;   // 0xb90
};

extern PlayerCharacter* DAT_145aa4388;   // the player

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual NiPoint3 GetLookingAtLocation() const;   // slot 123 (+0x3d8) (name assumed)
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // slot 139 (+0x458)
    float GetScale() const;
};

// src: PC_PDB_2019 (Actor: its process at 0x300)
class Actor : public TESObjectREFR
{
public:
    float CalculateCachedEyeLevel() const;

    char cData008[0x300 - 0x08];
    AIProcess* pCurrentProcess;   // 0x300

    MiddleHighProcessData* GetMiddleHighProcess() const
    {
        return pCurrentProcess ? pCurrentProcess->GetMiddleHigh() : 0;
    }
};

// The actor's eye height above its feet: from its head when it has 3D, else the player's default scaled; it is cached
// in the actor's process.
// src: PC_PDB_2019 0x140db0da0
float Actor::CalculateCachedEyeLevel() const
{
    NiAVObject* p3D = Get3D(false);
    float fEyeLevel = (p3D ? GetLookingAtLocation() : NiPoint3(DAT_145c08da0.x, DAT_145c08da0.y, DAT_145c08da0.z)).z;
    if (!p3D || fEyeLevel == 0.0f)
    {
        const float fDefaultHeight = DAT_145aa4388->fDefaultEyeHeight;
        fEyeLevel = fDefaultHeight * GetScale();
    }
    else
        fEyeLevel -= p3D->kWorldTranslate.z;
    MiddleHighProcessData* pMiddleHigh = GetMiddleHighProcess();
    if (pMiddleHigh)
    {
        pMiddleHigh->uiFlags |= 0x200;
        pMiddleHigh->fCachedEyeLevel = fEyeLevel;
    }
    return fEyeLevel;
}
}   // namespace f4m_140db0da0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
