// src/f4staging/f4blk_140d70000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x140d701d0
namespace f4m_140d701d0 {
struct Child_140d701d0
{
    virtual void unk00();
};

struct Parent_140d701d0
{
    uint8_t unk00[0x128];
    Child_140d701d0** children;   
    uint8_t unk130[2];
    uint16_t childCount;          
};

struct Source_140d701d0
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual Parent_140d701d0* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* unk40();
};

struct Node_140d701d0
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* unk40();
    virtual void* unk48();
    virtual void* unk50();
    virtual void* unk58();
    virtual void* unk60();
    virtual void* unk68();
    virtual void* unk70();
    virtual void* unk78();
    virtual void* unk80();
    virtual void* unk88();
    virtual void* unk90();
    virtual void* unk98();
};

struct Attach_140d701d0
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* unk40();
    virtual void* unk48();
    virtual void* unk50();
    virtual void* unk58();
    virtual void* unk60();
    virtual void* unk68();
    virtual void* unk70();
    virtual void* unk78();
    virtual void* unk80();
    virtual void* unk88();
    virtual void* unk90();
    virtual void* unk98();
    virtual void* unka0();
    virtual void* unka8();
    virtual void* unkb0();
    virtual void* unkb8();
    virtual void* unkc0();
    virtual void* unkc8();
    virtual void* unkd0();
    virtual void* unkd8();
    virtual void* unke0();
    virtual void* unke8();
    virtual void* unkf0();
    virtual void* unkf8();
    virtual void* unk100();
    virtual void* unk108();
    virtual void* unk110();
    virtual void* unk118();
    virtual void* unk120();
    virtual void* unk128();
    virtual void* unk130();
    virtual void* unk138();
    virtual void* unk140();
    virtual void* unk148();
    virtual void* unk150();
    virtual void* unk158();
    virtual void* unk160();
    virtual void* unk168();
    virtual void* unk170();
    virtual void* unk178();
    virtual void* unk180();
    virtual void* unk188();
    virtual void* unk190(float amount);
};

void FUN_140d701d0(void* target, Source_140d701d0* source, float amount)
{
    Node_140d701d0* node = (Node_140d701d0*)source->unk40();
    if (node != nullptr)
    {
        if (node->unk98() == nullptr)
        {
            Attach_140d701d0* attach = *(Attach_140d701d0**)((uint8_t*)node + 0x138);
            if (attach != nullptr)
                attach->unk190(amount);
        }
    }

    Parent_140d701d0* parent = source->unk20();
    if (parent != nullptr)
    {
        for (uint32_t i = 0; i < parent->childCount; i++)
        {
            Child_140d701d0* child = parent->children[i];
            if (child != nullptr)
                FUN_140d701d0(target, (Source_140d701d0*)child, amount);
        }
    }
}
}   // namespace f4m_140d701d0

// @f4 0x140d702a0
namespace f4m_140d702a0 {
struct Obj {
    char m_pad_0x0[0xe0];
    void* m_value;
};

void* FUN_140d702a0(Obj* self) { return self->m_value; }
}   // namespace f4m_140d702a0

// @f4 0x140d702b0
namespace f4m_140d702b0 {
// addr: 0x140d702b0
// src: PC_PDB_2019 0x140d702b0
// src: public symbol name, PC_PDB_2019 0x140d702b0

class TESFaction_140d702b0;
class Actor_140d702b0;

// A form in the data handler's form tables.  src: PDB 1.10.155
struct TESForm_140d702b0
{
    void* vftable;                   // 0x00
    const void* sourceFiles;         // 0x08
    unsigned int iFormFlags;         // 0x10
    unsigned int iFormID;            // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;         // 0x1a
};

// An actor base's faction list and base flags.  src: PDB 1.10.155
struct TESActorBaseData_140d702b0
{
    void* vftable;       // 0x00
    int iActorBaseFlags; // 0x08
};

// A non-player character form.  src: PDB 1.10.155
struct TESNPC_140d702b0
{
    char pad000[0x68];
    TESActorBaseData_140d702b0 actorData; // 0x68
};

// The engine's dynamic form array: an allocator block and the element count.
template <class T>
struct FormArray_140d702b0
{
    T** begin() { return iSize == 0 ? nullptr : static_cast<T**>(allocator.data); }
    T** end() { return iSize == 0 ? nullptr : static_cast<T**>(allocator.data) + iSize; }

    BSTArrayHeapAllocator allocator; // 0x00
    unsigned int iSize;              // 0x10
};

// The form table owner.  src: PDB 1.10.155
struct TESDataHandler_140d702b0
{
    char pad000[0x68];
    FormArray_140d702b0<TESForm_140d702b0> pFormArrayA[159]; // 0x68
};

extern "C" TESDataHandler_140d702b0* DAT_1458cf080;

// src: PDB 1.10.155
extern "C" bool FUN_14014a1e0(TESActorBaseData_140d702b0* actorData, TESFaction_140d702b0* faction);
// src: PDB 1.10.155
extern "C" Actor_140d702b0* FUN_1405b4000(TESNPC_140d702b0* npc);

class Actor_140d702b0
{
public:
    // FindActorOwner(TESFaction_140d702b0*)
    static Actor_140d702b0* FUN_140d702b0(TESFaction_140d702b0* apFaction);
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
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual void v227();
    virtual void v228();
    virtual void v229();
    virtual void v230();
    virtual void v231();
    virtual void v232();
    virtual void v233();
    virtual void v234();
    virtual void v235();
    virtual void v236();
    virtual void v237();
    virtual void v238();
    virtual void v239();
    virtual void v240();
    virtual void v241();
    virtual void v242();
    virtual void v243();
    virtual void v244();
    virtual void v245();
    virtual void v246();
    virtual void v247();
    virtual void v248();
    virtual void v249();
    virtual void v250();
    virtual void v251();
    virtual void v252();
    virtual void v253();
    virtual void v254();
    virtual void v255();
    virtual void v256();
    virtual void v257();
    virtual void v258();
    virtual void v259();
    virtual void v260();
    virtual void v261();
    virtual void v262();
    virtual void v263();
    virtual void v264();
    virtual void v265();
    virtual bool IsInFaction(TESFaction_140d702b0* apFaction);
};

// Checked downcast of a form to the actor base type.
template <class T>
inline T* FormCast(TESForm_140d702b0* apForm)
{
    return apForm->cFormType == 45 ? reinterpret_cast<T*>(apForm) : nullptr;
}

// A form table iterator compared against a raw end pointer.
struct FormIter_140d702b0
{
    TESForm_140d702b0** p;
    TESForm_140d702b0* operator*() const { return *p; }
    FormIter_140d702b0& operator++() { ++p; return *this; }
    bool operator!=(const FormIter_140d702b0& r) const { return p != r.p; }
    bool operator!=(TESForm_140d702b0** r) const { return p != r; }
};

inline FormIter_140d702b0 IterBegin(FormArray_140d702b0<TESForm_140d702b0>& a) { FormIter_140d702b0 i = { a.begin() }; return i; }
inline FormIter_140d702b0 IterEnd(FormArray_140d702b0<TESForm_140d702b0>& a) { FormIter_140d702b0 i = { a.end() }; return i; }

// Finds the unique actor whose own faction list holds the faction.
Actor_140d702b0* Actor_140d702b0::FUN_140d702b0(TESFaction_140d702b0* apFaction)
{
    TESNPC_140d702b0* pFallback = nullptr;
    Actor_140d702b0* pActor = nullptr;
    FormArray_140d702b0<TESForm_140d702b0>& kArray = DAT_1458cf080->pFormArrayA[45];
    FormIter_140d702b0 kIter = IterBegin(kArray);
    TESForm_140d702b0** pEnd = kArray.end();
    for (; kIter != pEnd; ++kIter)
    {
        TESForm_140d702b0* pForm = *kIter;
        TESNPC_140d702b0* pNPC = pForm ? FormCast<TESNPC_140d702b0>(pForm) : nullptr;
        if (pNPC == nullptr || ((unsigned char)((unsigned int)pNPC->actorData.iActorBaseFlags >> 5) & 1) == 0)
            continue;
        if (pFallback == nullptr && FUN_14014a1e0(&pNPC->actorData, apFaction))
            pFallback = pNPC;
        pActor = FUN_1405b4000(pNPC);
        if (pActor != nullptr && pActor->IsInFaction(apFaction))
            break;
        pActor = nullptr;
    }
    return pActor;
}
}   // namespace f4m_140d702b0

// @f4 0x140d70540
namespace f4m_140d70540 {
// addr: 0x140d70540
// src: reasoned from PC_PDB_2019 0x140d70540

struct NiPoint3_140d70540
{
    float x;
    float y;
    float z;
};

struct TESObjectCELL_140d70540
{
    char pad00[0x40];
    unsigned short cellFlags;

    bool HasWater() const
    {
        return ((cellFlags >> 1) & 1) != 0;
    }
};

struct Actor_140d70540;

float FUN_140410b80(const Actor_140d70540* self);
float FUN_140d866a0(const Actor_140d70540* self);

struct Actor_140d70540
{
    char pad00[0xb8];
    TESObjectCELL_140d70540* parentCell;
    char padC0[0x10];
    NiPoint3_140d70540 data_location;

    void FUN_140d70540(NiPoint3_140d70540& arLocation) const;
};

// Actor::OffsetLocationByWaterLevel
void Actor_140d70540::FUN_140d70540(NiPoint3_140d70540& arLocation) const
{
    arLocation = data_location;
    if (parentCell && parentCell->HasWater()) {
        const float fWaterHeight = FUN_140410b80(this) - 5.0f;
        const float fZ = FUN_140d866a0(this) * 0.75f + arLocation.z;
        if (!(fZ >= fWaterHeight)) {
            arLocation.z = fZ;
        } else {
            arLocation.z = fWaterHeight;
        }
    }
}
}   // namespace f4m_140d70540

// @f4 0x140d705e0
namespace f4m_140d705e0 {
void FUN_140d70650(char*, void*);
void FUN_141b92840(char*, float, float, float);
float FUN_1403f8540(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float FUN_140d705e0(char* arg0, char* arg1)
{
    struct Local20 {
        float f0;
        float f4;
        float f8;
    };
    Local20 out1;
    FUN_140d70650(arg0, &out1);
    float value2 = out1.f4;
    float value3 = out1.f0;
    float value4 = out1.f8;
    FUN_141b92840(arg1, value4, value3, value2);
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg0 + 0xD0));
    *reinterpret_cast<uint32_t*>((arg1 + 0x30)) = value6;
    uint32_t value7 = *reinterpret_cast<uint32_t*>((arg0 + 0xD4));
    *reinterpret_cast<uint32_t*>((arg1 + 0x34)) = value7;
    uint32_t value8 = *reinterpret_cast<uint32_t*>((arg0 + 0xD8));
    *reinterpret_cast<uint32_t*>((arg1 + 0x38)) = value8;
    float result9 = FUN_1403f8540(arg0);
    *reinterpret_cast<float*>((arg1 + 0x3C)) = result9;
    return result9;
}
}   // namespace f4m_140d705e0

// @f4 0x140d70650
namespace f4m_140d70650 {
// src: PC_PDB_2019 (bhkCharacterController: its pitch at 0x334 and roll at 0x338; member names assumed)
class bhkCharacterController
{
public:
    char cData[0x334];
    float fPitchAngle;   // 0x334
    float fRollAngle;    // 0x338
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    bhkCharacterController* GetCharController();
};

// src: PC_PDB_2019 (TESRace: the race flags at 0x1a0; bit 9 keeps the reference's own pitch and roll, name assumed)
class TESRace
{
public:
    bool AllowPitchRoll() const { return (uiFlags >> 9) & 1; }

    char cData[0x1a0];
    unsigned int uiFlags;   // 0x1a0
};

// src: PC_PDB_2019 (TESObjectREFR: the heading in vtable slot 199, the rotation at 0xc0)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual void unresolved_vfunc_17();   // slot 17 (+0x88)
    virtual void unresolved_vfunc_18();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_19();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_20();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_21();   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_22();   // slot 22 (+0xb0)
    virtual void unresolved_vfunc_23();   // slot 23 (+0xb8)
    virtual void unresolved_vfunc_24();   // slot 24 (+0xc0)
    virtual void unresolved_vfunc_25();   // slot 25 (+0xc8)
    virtual void unresolved_vfunc_26();   // slot 26 (+0xd0)
    virtual void unresolved_vfunc_27();   // slot 27 (+0xd8)
    virtual void unresolved_vfunc_28();   // slot 28 (+0xe0)
    virtual void unresolved_vfunc_29();   // slot 29 (+0xe8)
    virtual void unresolved_vfunc_30();   // slot 30 (+0xf0)
    virtual void unresolved_vfunc_31();   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32();   // slot 32 (+0x100)
    virtual void unresolved_vfunc_33();   // slot 33 (+0x108)
    virtual void unresolved_vfunc_34();   // slot 34 (+0x110)
    virtual void unresolved_vfunc_35();   // slot 35 (+0x118)
    virtual void unresolved_vfunc_36();   // slot 36 (+0x120)
    virtual void unresolved_vfunc_37();   // slot 37 (+0x128)
    virtual void unresolved_vfunc_38();   // slot 38 (+0x130)
    virtual void unresolved_vfunc_39();   // slot 39 (+0x138)
    virtual void unresolved_vfunc_40();   // slot 40 (+0x140)
    virtual void unresolved_vfunc_41();   // slot 41 (+0x148)
    virtual void unresolved_vfunc_42();   // slot 42 (+0x150)
    virtual void unresolved_vfunc_43();   // slot 43 (+0x158)
    virtual void unresolved_vfunc_44();   // slot 44 (+0x160)
    virtual void unresolved_vfunc_45();   // slot 45 (+0x168)
    virtual void unresolved_vfunc_46();   // slot 46 (+0x170)
    virtual void unresolved_vfunc_47();   // slot 47 (+0x178)
    virtual void unresolved_vfunc_48();   // slot 48 (+0x180)
    virtual void unresolved_vfunc_49();   // slot 49 (+0x188)
    virtual void unresolved_vfunc_50();   // slot 50 (+0x190)
    virtual void unresolved_vfunc_51();   // slot 51 (+0x198)
    virtual void unresolved_vfunc_52();   // slot 52 (+0x1a0)
    virtual void unresolved_vfunc_53();   // slot 53 (+0x1a8)
    virtual void unresolved_vfunc_54();   // slot 54 (+0x1b0)
    virtual void unresolved_vfunc_55();   // slot 55 (+0x1b8)
    virtual void unresolved_vfunc_56();   // slot 56 (+0x1c0)
    virtual void unresolved_vfunc_57();   // slot 57 (+0x1c8)
    virtual void unresolved_vfunc_58();   // slot 58 (+0x1d0)
    virtual void unresolved_vfunc_59();   // slot 59 (+0x1d8)
    virtual void unresolved_vfunc_60();   // slot 60 (+0x1e0)
    virtual void unresolved_vfunc_61();   // slot 61 (+0x1e8)
    virtual void unresolved_vfunc_62();   // slot 62 (+0x1f0)
    virtual void unresolved_vfunc_63();   // slot 63 (+0x1f8)
    virtual void unresolved_vfunc_64();   // slot 64 (+0x200)
    virtual void unresolved_vfunc_65();   // slot 65 (+0x208)
    virtual void unresolved_vfunc_66();   // slot 66 (+0x210)
    virtual void unresolved_vfunc_67();   // slot 67 (+0x218)
    virtual void unresolved_vfunc_68();   // slot 68 (+0x220)
    virtual void unresolved_vfunc_69();   // slot 69 (+0x228)
    virtual void unresolved_vfunc_70();   // slot 70 (+0x230)
    virtual void unresolved_vfunc_71();   // slot 71 (+0x238)
    virtual void unresolved_vfunc_72();   // slot 72 (+0x240)
    virtual void unresolved_vfunc_73();   // slot 73 (+0x248)
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390)
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398)
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0)
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8)
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0)
    virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8)
    virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0)
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8)
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0)
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8)
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0)
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8)
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0)
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8)
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400)
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408)
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410)
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418)
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420)
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428)
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430)
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438)
    virtual void unresolved_vfunc_136();   // slot 136 (+0x440)
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448)
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450)
    virtual void unresolved_vfunc_139();   // slot 139 (+0x458)
    virtual void unresolved_vfunc_140();   // slot 140 (+0x460)
    virtual void unresolved_vfunc_141();   // slot 141 (+0x468)
    virtual void unresolved_vfunc_142();   // slot 142 (+0x470)
    virtual void unresolved_vfunc_143();   // slot 143 (+0x478)
    virtual void unresolved_vfunc_144();   // slot 144 (+0x480)
    virtual void unresolved_vfunc_145();   // slot 145 (+0x488)
    virtual void unresolved_vfunc_146();   // slot 146 (+0x490)
    virtual void unresolved_vfunc_147();   // slot 147 (+0x498)
    virtual void unresolved_vfunc_148();   // slot 148 (+0x4a0)
    virtual void unresolved_vfunc_149();   // slot 149 (+0x4a8)
    virtual void unresolved_vfunc_150();   // slot 150 (+0x4b0)
    virtual void unresolved_vfunc_151();   // slot 151 (+0x4b8)
    virtual void unresolved_vfunc_152();   // slot 152 (+0x4c0)
    virtual void unresolved_vfunc_153();   // slot 153 (+0x4c8)
    virtual void unresolved_vfunc_154();   // slot 154 (+0x4d0)
    virtual void unresolved_vfunc_155();   // slot 155 (+0x4d8)
    virtual void unresolved_vfunc_156();   // slot 156 (+0x4e0)
    virtual void unresolved_vfunc_157();   // slot 157 (+0x4e8)
    virtual void unresolved_vfunc_158();   // slot 158 (+0x4f0)
    virtual void unresolved_vfunc_159();   // slot 159 (+0x4f8)
    virtual void unresolved_vfunc_160();   // slot 160 (+0x500)
    virtual void unresolved_vfunc_161();   // slot 161 (+0x508)
    virtual void unresolved_vfunc_162();   // slot 162 (+0x510)
    virtual void unresolved_vfunc_163();   // slot 163 (+0x518)
    virtual void unresolved_vfunc_164();   // slot 164 (+0x520)
    virtual void unresolved_vfunc_165();   // slot 165 (+0x528)
    virtual void unresolved_vfunc_166();   // slot 166 (+0x530)
    virtual void unresolved_vfunc_167();   // slot 167 (+0x538)
    virtual void unresolved_vfunc_168();   // slot 168 (+0x540)
    virtual void unresolved_vfunc_169();   // slot 169 (+0x548)
    virtual void unresolved_vfunc_170();   // slot 170 (+0x550)
    virtual void unresolved_vfunc_171();   // slot 171 (+0x558)
    virtual void unresolved_vfunc_172();   // slot 172 (+0x560)
    virtual void unresolved_vfunc_173();   // slot 173 (+0x568)
    virtual void unresolved_vfunc_174();   // slot 174 (+0x570)
    virtual void unresolved_vfunc_175();   // slot 175 (+0x578)
    virtual void unresolved_vfunc_176();   // slot 176 (+0x580)
    virtual void unresolved_vfunc_177();   // slot 177 (+0x588)
    virtual void unresolved_vfunc_178();   // slot 178 (+0x590)
    virtual void unresolved_vfunc_179();   // slot 179 (+0x598)
    virtual void unresolved_vfunc_180();   // slot 180 (+0x5a0)
    virtual void unresolved_vfunc_181();   // slot 181 (+0x5a8)
    virtual void unresolved_vfunc_182();   // slot 182 (+0x5b0)
    virtual void unresolved_vfunc_183();   // slot 183 (+0x5b8)
    virtual void unresolved_vfunc_184();   // slot 184 (+0x5c0)
    virtual void unresolved_vfunc_185();   // slot 185 (+0x5c8)
    virtual void unresolved_vfunc_186();   // slot 186 (+0x5d0)
    virtual void unresolved_vfunc_187();   // slot 187 (+0x5d8)
    virtual void unresolved_vfunc_188();   // slot 188 (+0x5e0)
    virtual void unresolved_vfunc_189();   // slot 189 (+0x5e8)
    virtual void unresolved_vfunc_190();   // slot 190 (+0x5f0)
    virtual void unresolved_vfunc_191();   // slot 191 (+0x5f8)
    virtual void unresolved_vfunc_192();   // slot 192 (+0x600)
    virtual void unresolved_vfunc_193();   // slot 193 (+0x608)
    virtual void unresolved_vfunc_194();   // slot 194 (+0x610)
    virtual void unresolved_vfunc_195();   // slot 195 (+0x618)
    virtual void unresolved_vfunc_196();   // slot 196 (+0x620)
    virtual void unresolved_vfunc_197();   // slot 197 (+0x628)
    virtual void unresolved_vfunc_198();   // slot 198 (+0x630)
    virtual float GetHeadingAngle() const;   // slot 199 (+0x638) (name assumed)

    bool GetEditorDead() const;

    char cData[0xc0 - 8];
    NiPoint3 kAngle;   // 0xc0
};

// src: PC_PDB_2019 (Actor: the actor state's flags at 0x130 (bits 14-16: the life state), the process at 0x300, the
// race at 0x418)
class Actor : public TESObjectREFR
{
public:
    NiPoint3& GetActorRotation(NiPoint3& arRotation) const;
    bool GetRaceAllowsPitchRoll() const { return pRace ? pRace->AllowPitchRoll() : false; }

    char cActorData[0x130 - 0xd0];
    unsigned int uiStateLow : 14;     // 0x130
    unsigned int uiLifeState : 3;     // 0x130 bits 14-16
    unsigned int uiStateHigh : 15;
    char cActorData2[0x300 - 0x134];
    AIProcess* pCurrentProcess;       // 0x300
    char cActorData3[0x418 - 0x308];
    TESRace* pRace;                   // 0x418
};

extern Actor* DAT_1459d6fd0;   // the player

// The actor's rotation: the heading, plus the character controller's pitch and roll where they apply.
// src: PC_PDB_2019 0x140d70650
NiPoint3& Actor::GetActorRotation(NiPoint3& arRotation) const
{
    bhkCharacterController* pController = pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
    if (!GetEditorDead())
    {
        arRotation.z = GetHeadingAngle();
        float fPitch;
        if (pController && this == DAT_1459d6fd0)
            fPitch = pController->fPitchAngle;
        else
        {
            bhkCharacterController* pCurrentController = pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
            fPitch = ((pCurrentController && (uiLifeState == 0 || uiLifeState == 5) && !GetRaceAllowsPitchRoll())
                ? pCurrentController->fPitchAngle : 0.0f) + kAngle.x;
        }
        arRotation.x = fPitch;
        float fRoll = 0.0f;
        if (GetRaceAllowsPitchRoll())
            fRoll = kAngle.y;
        else if (pController)
            fRoll = pController->fRollAngle;
        arRotation.y = fRoll;
    }
    else
        arRotation = kAngle;
    return arRotation;
}
}   // namespace f4m_140d70650

// @f4 0x140d707c0
namespace f4m_140d707c0 {
struct Localm18;
struct Result0;

struct Localm18
{
	char pad00[0x10];
};

struct Result0
{
	float f0;
	float f4;
	float f8;
};

Result0* FUN_140d70650(unsigned __int64, void*);
void FUN_141b92840(unsigned __int64, float, float, float);

unsigned __int64 FUN_140d707c0(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Localm18 kLocalm18;
	Result0* r0 = FUN_140d70650(auiArg0, &kLocalm18);
	FUN_141b92840(auiArg1, r0->f8, r0->f0, r0->f4);
	return auiArg1;
}
}   // namespace f4m_140d707c0

// @f4 0x140d70800
namespace f4m_140d70800 {
void FUN_141b92840(char*, float, float, float);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140d70800(char* arg0, char* arg1)
{
    float value1 = *reinterpret_cast<float*>((arg0 + 0x4));
    float value2 = *reinterpret_cast<float*>(arg0);
    float value3 = *reinterpret_cast<float*>((arg0 + 0x8));
    FUN_141b92840(arg1, value3, value2, value1);
    return arg1;
}
}   // namespace f4m_140d70800

// @f4 0x140d709c0
namespace f4m_140d709c0 {
struct NiAVObject;

struct BSISoundDescriptor
{
    void* vtable;
};

struct BGSSoundDescriptorForm
{
    uint8_t unk00[0x20];
    BSISoundDescriptor descriptor;
};

struct TESForm
{
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t formType;
    uint8_t unk1B[0x1a5];
    BGSSoundDescriptorForm* useSound;
};

BGSSoundDescriptorForm* FUN_140146f40(TESForm* form, bool fallback);
BGSSoundDescriptorForm* FUN_140147050(TESForm* form, bool fallback);

struct BSSoundHandle
{
    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;

    BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}
    bool FUN_141ac8720(NiAVObject* object);
    bool FUN_141ac8040();
};

struct BSAudioManager
{
    float FUN_141accf10(const NiPoint3& position);
    bool FUN_141aca5d0(BSSoundHandle& handle, BSISoundDescriptor* descriptor, float value, uint32_t flags, void* extra);
};

BSAudioManager* FUN_141ac9a70();

class Actor
{
public:
    virtual ~Actor();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual NiAVObject* Unk140();

    uint8_t unk08[0xc8];
    NiPoint3 position;

    void FUN_140d709c0(TESForm* form, bool pickUp, bool use);
};

void Actor::FUN_140d709c0(TESForm* form, bool pickUp, bool use)
{
    if (!form)
        return;
    BGSSoundDescriptorForm* sound;
    if (use && form->formType == 0x30)
        sound = form->useSound;
    else
        sound = pickUp ? FUN_140146f40(form, true) : FUN_140147050(form, true);
    if (sound)
    {
        BSSoundHandle handle;
        float value = FUN_141ac9a70()->FUN_141accf10(position);
        FUN_141ac9a70()->FUN_141aca5d0(handle, &sound->descriptor, value, 0x10, 0);
        handle.FUN_141ac8720(Unk140());
        handle.FUN_141ac8040();
    }
}
}   // namespace f4m_140d709c0

// @f4 0x140d70ab0
namespace f4m_140d70ab0 {
struct Actor_140d70ab0
{
    uint8_t unk00[0x1a];
    uint8_t unk1a;                    
    uint8_t unk1b[0x1c0 - 0x1b];
    void* unk1c0;                     
};

void* FUN_140147050(void* actor, uint8_t flag);
void* FUN_140146f40(void* actor, uint8_t flag);

void* FUN_140d70ab0(void* unused, Actor_140d70ab0* actor, uint8_t arg3, uint8_t arg4)
{
    if (actor != 0)
    {
        if (arg4 && actor->unk1a == 0x30)
            return actor->unk1c0;

        if (arg3)
            return FUN_140146f40(actor, 1);

        return FUN_140147050(actor, 1);
    }

    return 0;
}
}   // namespace f4m_140d70ab0

// @f4 0x140d70af0
namespace f4m_140d70af0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

class BGSRefAlias;
class TESLevItem;
class Actor;

namespace TESObjectREFRDef
{
    // src: PC_PDB_2019 (TESObjectREFRDef::IAliasFunctor)
    class IAliasFunctor
    {
    public:
        virtual BSContainer::ForEachResult operator()(const BGSRefAlias& arAlias) = 0;
    };
}

// src: PC_PDB_2019 (ExtraDataList::ForEachAliasInExtraInstanceArray)
class ExtraDataList
{
public:
    void ForEachAliasInExtraInstanceArray(TESObjectREFRDef::IAliasFunctor& arFunctor) const throw();
};

// src: reasoned (the base object's death item at 0x88)
class TESActorBase
{
public:
    char cData[0x88];
    TESLevItem* pDeathItem;   // 0x88

    TESLevItem* GetDeathItem() const { return pDeathItem; }
};

// src: PC_PDB_2019 (TESObjectREFR: its base object at 0xe0, its extra data at 0x100)
class TESObjectREFR
{
public:
    void InitScripts() throw();

    char cData[0xe0];
    TESActorBase* pObjectReference;   // 0xe0
    char cDataE8[0x100 - 0xe8];
    ExtraDataList* pExtraList;        // 0x100
};

class Actor : public TESObjectREFR
{
public:
    void AddDeathItems();
};

namespace
{
    // src: PC_PDB_2019 ((anonymous)::AddLevItemToActor)
    bool AddLevItemToActor(TESLevItem* apLevItem, Actor& arActor) throw();

    // Adds the death items of each alias the actor is in.
    // src: PC_PDB_2019 ((anonymous)::DeathItemAdder)
    class DeathItemAdder : public TESObjectREFRDef::IAliasFunctor
    {
    public:
        explicit DeathItemAdder(Actor& arActor) : rActor(arActor), bAdded(false) {}
        virtual BSContainer::ForEachResult operator()(const BGSRefAlias& arAlias);

        Actor& rActor;   // 0x08
        bool bAdded;     // 0x10
    };
}

// Adds the actor's death items (its own, then those of its aliases) and starts its scripts when any were added.
// src: PC_PDB_2019 0x140d70af0
void Actor::AddDeathItems()
{
    ScopedMemoryContext kContext(0x65);
    const bool bAdded = AddLevItemToActor(pObjectReference->GetDeathItem(), *this);
    DeathItemAdder kAdder(*this);
    pExtraList->ForEachAliasInExtraInstanceArray(kAdder);
    if (bAdded | kAdder.bAdded)
        InitScripts();
}
}   // namespace f4m_140d70af0
