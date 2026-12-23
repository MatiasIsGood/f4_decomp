// src/f4staging/f4blk_140fb0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include "TESObjectREFR.h"

// @f4 0x140fb9270
namespace f4m_140fb9270 {
// The grenade is killed: its decal group (when it has one) goes through FUN_140183860, then its 3D is cleared with the
// 3D tasks queued.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

class NiAVObject;

// src: RTTI (BGSDecalGroup)
class BGSDecalGroup
{
public:
    void FUN_140183860();
};

// src: RTTI (TESObjectREFR); slots 01-87 named by their offset, Set3D (88) after CommonLibF4 TESObjectREFRs.h
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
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
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void Set3D(NiAVObject* object, bool queue3DTasks);
};

// src: RTTI (Projectile; TESObjectREFR first)
class Projectile : public TESObjectREFR
{
public:
    unsigned char unknown008[0x268];
};

// src: RTTI (GrenadeProjectile; Projectile first), decalGroup after CommonLibF4 Projectiles.h
class GrenadeProjectile : public Projectile
{
public:
    void OnKill();   // src: CommonLibF4 Projectiles.h (Projectile slot CC; vtable from the f4decomp symbol map)

    BGSDecalGroup* decalGroup;   // 270
};

void GrenadeProjectile::OnKill()
{
    if (decalGroup)
        decalGroup->FUN_140183860();
    Set3D(NULL, true);
}
}   // namespace f4m_140fb9270

// @f4 0x140fb92b0
#pragma push_macro("VSLOT")
namespace f4m_140fb92b0 {
struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
};

typedef hkUint32 hknpShapeKey;

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3A& arPoint) { _mm_store_ps(&x, _mm_load_ps(&arPoint.x)); }
    NiPoint3A& operator=(const NiPoint3A& arPoint) { _mm_store_ps(&x, _mm_load_ps(&arPoint.x)); return *this; }
    NiPoint3A operator-() const
    {
        NiPoint3A kResult;
        _mm_store_ps(&kResult.x, _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(&x)));
        return kResult;
    }
};

struct hknpStreamContactJacobian;

struct hknpStreamContactSolverTypes
{
    struct JacModHdr;
    struct JacModMfoldData
    {
        hknpShapeKey m_shapeKeyA;   // 00
        hknpShapeKey m_shapeKeyB;   // 04
    };
    struct MfoldData
    {
        hkUint8 m_pad00[0x10];
        hknpShapeKey m_shapeKeyA;   // 10
        hknpShapeKey m_shapeKeyB;   // 14
        hkUint8 m_pad18[0x30 - 0x18];
    };
};

struct hknpStreamContactJacobian
{
    hknpStreamContactSolverTypes::MfoldData m_manifolds[1];
};

class hknpStreamContactJacobianUtil
{
public:
    static hknpStreamContactSolverTypes::JacModHdr* getJacModHdr(const hknpStreamContactJacobian* jac);
    static hknpStreamContactSolverTypes::JacModMfoldData* getJacModMfoldData(const hknpStreamContactSolverTypes::JacModHdr* hdr);
};

struct hknpEvent
{
    hkUint16 m_type;
    hkUint16 m_sizeInBytes;
    hkUint32 m_pad04;
};

struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBodyId m_bodyIds[2];   // 08
};

struct hknpContactSolverEvent : public hknpBinaryBodyEvent
{
    __forceinline hknpShapeKey getShapeKeyA() const
    {
        if (m_isSingleManifold == 1)
            return m_contactJacobian->m_manifolds[m_manifoldIndex].m_shapeKeyA;
        return hknpStreamContactJacobianUtil::getJacModMfoldData(hknpStreamContactJacobianUtil::getJacModHdr(m_contactJacobian))->m_shapeKeyA;
    }
    __forceinline hknpShapeKey getShapeKeyB() const
    {
        if (m_isSingleManifold == 1)
            return m_contactJacobian->m_manifolds[m_manifoldIndex].m_shapeKeyB;
        return hknpStreamContactJacobianUtil::getJacModMfoldData(hknpStreamContactJacobianUtil::getJacModHdr(m_contactJacobian))->m_shapeKeyB;
    }

    const hknpStreamContactJacobian* m_contactJacobian;   // 10
    hkUint8 m_manifoldIndex;                              // 18
    hkUint8 m_isSingleManifold;                           // 19
};

struct hknpContactImpulseEvent : public hknpContactSolverEvent
{
    enum Status
    {
        STATUS_NONE = 0,
        STATUS_STARTED = 1
    };
    hkEnum<Status, hkUint8> m_status;   // 20
    float m_frictionFactor;             // 24
    hkUint8 m_pad28[0x30 - 0x28];
    float m_contactImpulses[4];         // 30
};

class hknpBody
{
public:
    hkUint8 m_pad00[0x44];
    hkUint32 m_44;                           // 44
    hkUint8 m_pad48[0x90 - 0x48];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    struct ReadScope
    {
        ReadScope(hknpThreadSafetyCheck* apCheck) : m_pCheck(apCheck) { m_pCheck->acquireReadAccess(); }
        ~ReadScope() { m_pCheck->releaseReadAccess(); }
        hknpThreadSafetyCheck* m_pCheck;
    };

    hkUint8 m_data[0x28];
};

class hknpWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::ReadScope scope(&m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    hkUint8 m_pad000[0x20];
    hkArray<hknpBody> m_bodies;                               // 020
    hkUint8 m_pad030[0x690 - 0x30];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;        // 690
};

// stand-in for the Bethesda hknpWorld subclass
class hknpBSWorld : public hknpWorld
{
};

class bhkWorld
{
public:
    hkUint8 pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class TESObjectREFR;

namespace TESHavokUtilities
{
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }
};

#define VSLOT(n) virtual void VirtualSlot##n();

class TESObjectREFR
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60) VSLOT(61) VSLOT(62) VSLOT(63) VSLOT(64) VSLOT(65) VSLOT(66) VSLOT(67) VSLOT(68) VSLOT(69)
    VSLOT(70) VSLOT(71) VSLOT(72) VSLOT(73) VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    VSLOT(140) VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144) VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149)
    VSLOT(150) VSLOT(151) VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157) VSLOT(158) VSLOT(159)
    VSLOT(160) VSLOT(161) VSLOT(162) VSLOT(163) VSLOT(164) VSLOT(165) VSLOT(166) VSLOT(167) VSLOT(168) VSLOT(169)
    VSLOT(170) VSLOT(171) VSLOT(172) VSLOT(173) VSLOT(174) VSLOT(175) VSLOT(176) VSLOT(177) VSLOT(178) VSLOT(179)
    VSLOT(180) VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187) VSLOT(188) VSLOT(189)
    VSLOT(190) VSLOT(191) VSLOT(192) VSLOT(193) VSLOT(194) VSLOT(195) VSLOT(196) VSLOT(197) VSLOT(198) VSLOT(199)
    VSLOT(200) VSLOT(201) VSLOT(202) VSLOT(203) VSLOT(204) VSLOT(205) VSLOT(206) VSLOT(207) VSLOT(208) VSLOT(209)
    VSLOT(210) VSLOT(211) VSLOT(212) VSLOT(213) VSLOT(214) VSLOT(215) VSLOT(216) VSLOT(217) VSLOT(218) VSLOT(219)
    VSLOT(220) VSLOT(221) VSLOT(222) VSLOT(223) VSLOT(224) VSLOT(225) VSLOT(226) VSLOT(227)

    hkUint8 pad008[0xb8 - 0x8];
    TESObjectCELL* pParentCell;     // B8
    hkUint8 pad0c0[0x110 - 0xc0];
};

class Projectile : public TESObjectREFR
{
public:
    struct ImpactData;

    struct __declspec(align(16)) ImpactCreation
    {
        NiPoint3A kLocation;            // 00
        NiPoint3A kNormal;              // 10
        TESObjectREFR* pCollidee;       // 20
        hkUint32 uiBodyData;            // 28
        hknpBodyId kBodyId;             // 2C
        hknpShapeKey uiShapeKey;        // 30
        bool bUnk34;                // 34
        bool bUnk35;                // 35
        bool bUnk36;                // 36

        ImpactCreation(const NiPoint3A& arLocation, const NiPoint3A& arNormal, TESObjectREFR* apCollidee, hkUint32 auiBodyData, const hknpBodyId& aBodyId, hknpShapeKey auiShapeKey)
            : kLocation(arLocation), kNormal(arNormal), pCollidee(apCollidee), uiBodyData(auiBodyData), kBodyId(aBodyId), uiShapeKey(auiShapeKey), bUnk34(false), bUnk35(false), bUnk36(false)
        {
        }
    };

    virtual void AddImpact(const ImpactCreation& arData);   // +0x720

    BSTArray<ImpactData*> kImpacts;     // 110
    hkUint8 pad128[0x270 - 0x128];
};

class GrenadeProjectile : public Projectile
{
public:
    void ReportCollision(const hknpContactImpulseEvent& arEvent, const NiPoint3A& arContactPoint, const NiPoint3A& arContactNormal);

    void* pDecalGroup;              // 270
    bool bCollisionGroupReset;      // 278
};

// src: PC_PDB_2019 0x140fb92b0
void GrenadeProjectile::ReportCollision(const hknpContactImpulseEvent& arEvent, const NiPoint3A& arContactPoint, const NiPoint3A& arContactNormal)
{
    bhkWorld* pWorld = pParentCell ? pParentCell->GetHavokWorld() : 0;
    if (kImpacts.size == 0 && pWorld && arEvent.m_status == hknpContactImpulseEvent::STATUS_STARTED)
    {
        unsigned int uiIndex = 1;
        TESObjectREFR* pRef = TESHavokUtilities::FindBodyIdRef(*pWorld->pWorld, arEvent.m_bodyIds[1]);
        if (pRef == this)
        {
            uiIndex = 0;
            pRef = TESHavokUtilities::FindBodyIdRef(*pWorld->pWorld, arEvent.m_bodyIds[0]);
        }
        const hknpBody& kBody = pWorld->pWorld->getBody(arEvent.m_bodyIds[uiIndex]);
        hknpShapeKey uiShapeKey = uiIndex == 1 ? arEvent.getShapeKeyB() : arEvent.getShapeKeyA();
        ImpactCreation impactCData(arContactPoint, uiIndex == 1 ? arContactNormal : -arContactNormal, pRef, kBody.m_44, arEvent.m_bodyIds[uiIndex], uiShapeKey);
        AddImpact(impactCData);
    }
}
}   // namespace f4m_140fb92b0
#pragma pop_macro("VSLOT")

// @f4 0x140fb94a0
namespace f4m_140fb94a0 {
// Collision filter info (layer, group and flags in one word).
class CFilter {
public:
    CFilter();

    uint32_t filter;
};

// 16-byte aligned point.
class NiPoint3A {
public:
    NiPoint3A(const NiPoint3A& other) : quad(other.quad) {}

    __m128 quad;
};

class bhkCharacterController {
public:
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
    virtual CFilter GetCollisionFilter() const;   // 0x208
};

class Actor : public TESObjectREFR {
public:
    bhkCharacterController* GetCharController() const;
    CFilter GetCollisionFilter() const;
};

class Projectile {
public:
    // What a projectile hit and where.
    struct ImpactCreation {
        NiPoint3A location;          // 0x00
        NiPoint3A normal;            // 0x10
        TESObjectREFR* collidee;     // 0x20
        CFilter collideeFilter;      // 0x28
        CFilter sourceFilter;        // 0x2C
        uint32_t bodyID;             // 0x30
        uint8_t unk34;
        uint8_t unk35;
        uint8_t unk36;

        ImpactCreation(const NiPoint3A& point, const NiPoint3A& direction, TESObjectREFR* ref, CFilter refFilter, CFilter filter)
            : location(point), normal(direction), collidee(ref), collideeFilter(refFilter), sourceFilter(filter), bodyID(0xFFFFFFFF), unk34(0), unk35(0), unk36(0) {}
    };

    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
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
protected:
    virtual unsigned int AddImpact(const ImpactCreation& impact);   // 0x720

public:
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    uint32_t unk120;   // 0x120
};

class GrenadeProjectile : public Projectile {
public:
    void ReportCollision(Actor* apActor, const NiPoint3A& arContactPoint, const NiPoint3A& arContactNormal);
};

// src: PC_PDB_2019 0x140fb94a0
// Reports a collision with an actor as an impact unless impacts are suppressed.
void GrenadeProjectile::ReportCollision(Actor* apActor, const NiPoint3A& arContactPoint, const NiPoint3A& arContactNormal)
{
    bhkCharacterController* controller = apActor ? apActor->GetCharController() : 0;
    if (!unk120 && controller) {
        CFilter filter = controller->GetCollisionFilter();
        ImpactCreation impactCData(arContactPoint, arContactNormal, apActor, apActor->GetCollisionFilter(), filter);
        AddImpact(impactCData);
    }
}
}   // namespace f4m_140fb94a0

// @f4 0x140fb98b0
namespace f4m_140fb98b0 {
// Turns the grenade off as any projectile, then processes its 3D; returns what the turn-off returned.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class Actor;
class NiAVObject;

namespace CELLJobs
{
    struct AnimatedRefJobData;
}

// src: RTTI (Projectile; bases TESObjectREFR, TESForm); slots C6-D8 after CommonLibF4 Projectiles.h, the earlier
// ones by their vtable offset
class Projectile
{
public:
    virtual ~Projectile();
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
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual bool IsMissileProjectile() const;
    virtual bool IsGrenadeProjectile() const;
    virtual bool IsFlameProjectile() const;
    virtual bool IsBeamProjectile() const;
    virtual bool IsFogProjectile() const;
    virtual bool IsBarrierProjectile() const;
    virtual void OnKill();
    virtual void Process3D();
    virtual void PostLoad3D(NiAVObject* obj3D);
    virtual void UpdateImpl(float delta);
    virtual bool ProcessImpacts();
    virtual void Update3D(CELLJobs::AnimatedRefJobData* data);
    virtual bool IsMine() const;
    virtual float GetPowerSpeedMult() const;
    virtual float GetWeaponSpeedMult() const;
    virtual bool GetStopMainSoundAfterImpact() const;
    virtual void ReportHavokDeactivation();
    virtual bool FUN_140fcebc0(Actor* actionActor, bool silent);   // Projectile's TurnOff (slot D7)
    virtual bool FUN_140fcecc0();                                  // Projectile's IsPermanent (slot D8)
};

// src: RTTI (GrenadeProjectile)
class GrenadeProjectile : public Projectile
{
public:
    bool FUN_140fb98b0(Actor* actionActor, bool silent);   // GrenadeProjectile's TurnOff (src: CommonLibF4 Projectiles.h, slot D7)
};

bool GrenadeProjectile::FUN_140fb98b0(Actor* actionActor, bool silent)
{
    bool result = Projectile::FUN_140fcebc0(actionActor, silent);
    Process3D();
    return result;
}
}   // namespace f4m_140fb98b0

// @f4 0x140fb98f0
namespace f4m_140fb98f0 {
struct Point3 {
    float x;
    float y;
    float z;
};

// The zero point.
extern const Point3 DAT_145c08da0;

struct Body;
void FUN_141d8cee0(Body* body, const Point3& value, bool flag);

class Reference {
public:
    virtual void Unknown000();
    virtual void Unknown001();
    virtual void Unknown002();
    virtual void Unknown003();
    virtual void Unknown004();
    virtual void Unknown005();
    virtual void Unknown006();
    virtual void Unknown007();
    virtual void Unknown008();
    virtual void Unknown009();
    virtual void Unknown010();
    virtual void Unknown011();
    virtual void Unknown012();
    virtual void Unknown013();
    virtual void Unknown014();
    virtual void Unknown015();
    virtual void Unknown016();
    virtual void Unknown017();
    virtual void Unknown018();
    virtual void Unknown019();
    virtual void Unknown020();
    virtual void Unknown021();
    virtual void Unknown022();
    virtual void Unknown023();
    virtual void Unknown024();
    virtual void Unknown025();
    virtual void Unknown026();
    virtual void Unknown027();
    virtual void Unknown028();
    virtual void Unknown029();
    virtual void Unknown030();
    virtual void Unknown031();
    virtual void Unknown032();
    virtual void Unknown033();
    virtual void Unknown034();
    virtual void Unknown035();
    virtual void Unknown036();
    virtual void Unknown037();
    virtual void Unknown038();
    virtual void Unknown039();
    virtual void Unknown040();
    virtual void Unknown041();
    virtual void Unknown042();
    virtual void Unknown043();
    virtual void Unknown044();
    virtual void Unknown045();
    virtual void Unknown046();
    virtual void Unknown047();
    virtual void Unknown048();
    virtual void Unknown049();
    virtual void Unknown050();
    virtual void Unknown051();
    virtual void Unknown052();
    virtual void Unknown053();
    virtual void Unknown054();
    virtual void Unknown055();
    virtual void Unknown056();
    virtual void Unknown057();
    virtual void Unknown058();
    virtual void Unknown059();
    virtual void Unknown060();
    virtual void Unknown061();
    virtual void Unknown062();
    virtual void Unknown063();
    virtual void Unknown064();
    virtual void Unknown065();
    virtual void Unknown066();
    virtual void Unknown067();
    virtual void Unknown068();
    virtual void Unknown069();
    virtual void Unknown070();
    virtual void Unknown071();
    virtual void Unknown072();
    virtual void Unknown073();
    virtual void Unknown074();
    virtual void Unknown075();
    virtual void Unknown076();
    virtual void Unknown077();
    virtual void Unknown078();
    virtual void Unknown079();
    virtual void Unknown080();
    virtual void Unknown081();
    virtual void Unknown082();
    virtual void Unknown083();
    virtual void Unknown084();
    virtual void Unknown085();
    virtual void Unknown086();
    virtual void Unknown087();
    virtual void Unknown088();
    virtual void Unknown089();
    virtual void Unknown090();
    virtual void Unknown091();
    virtual void Unknown092();
    virtual void Unknown093();
    virtual void Unknown094();
    virtual void Unknown095();
    virtual void Unknown096();
    virtual void Unknown097();
    virtual void Unknown098();
    virtual void Unknown099();
    virtual void Unknown100();
    virtual void Unknown101();
    virtual void Unknown102();
    virtual void Unknown103();
    virtual void Unknown104();
    virtual void Unknown105();
    virtual void Unknown106();
    virtual void Unknown107();
    virtual void Unknown108();
    virtual void Unknown109();
    virtual void Unknown110();
    virtual void Unknown111();
    virtual void Unknown112();
    virtual void Unknown113();
    virtual void Unknown114();
    virtual void Unknown115();
    virtual void Unknown116();
    virtual void Unknown117();
    virtual void Unknown118();
    virtual void Unknown119();
    virtual void Unknown120();
    virtual void Unknown121();
    virtual void Unknown122();
    virtual void Unknown123();
    virtual void Unknown124();
    virtual void Unknown125();
    virtual void Unknown126();
    virtual void Unknown127();
    virtual void Unknown128();
    virtual void Unknown129();
    virtual void Unknown130();
    virtual void Unknown131();
    virtual void Unknown132();
    virtual void Unknown133();
    virtual void Unknown134();
    virtual void Unknown135();
    virtual void Unknown136();
    virtual void Unknown137();
    virtual void Unknown138();
    virtual void Unknown139();
    virtual Body* GetBody();
    virtual void Unknown141();
    virtual void Unknown142();
    virtual void Unknown143();
    virtual void Unknown144();
    virtual void Unknown145();
    virtual void Unknown146();
    virtual void Unknown147();
    virtual void Unknown148();
    virtual void Unknown149();
    virtual void Unknown150();
    virtual void Unknown151();
    virtual void Unknown152();
    virtual void Unknown153();
    virtual void Unknown154();
    virtual void Unknown155();
    virtual void Unknown156();
    virtual void Unknown157();
    virtual void Unknown158();
    virtual void Unknown159();
    virtual void Unknown160();
    virtual void Unknown161();
    virtual void Unknown162();
    virtual void Unknown163();
    virtual void Unknown164();
    virtual void Unknown165();
    virtual void Unknown166();
    virtual void Unknown167();
    virtual void Unknown168();
    virtual void Unknown169();
    virtual void Unknown170();
    virtual void Unknown171();
    virtual void Unknown172();
    virtual void Unknown173();
    virtual void Unknown174();
    virtual void Unknown175();
    virtual void Unknown176();
    virtual void Unknown177();
    virtual void Unknown178();
    virtual void Unknown179();
    virtual void Unknown180();
    virtual void Unknown181();
    virtual void Unknown182();
    virtual void Unknown183();
    virtual void Unknown184();
    virtual void Unknown185();
    virtual void Unknown186();
    virtual void Unknown187();
    virtual void Unknown188();
    virtual void Unknown189();
    virtual void Unknown190();
    virtual void Unknown191();
    virtual void Unknown192();
    virtual void Unknown193();
    virtual void Unknown194();
    virtual void Unknown195();
    virtual void Unknown196();
    virtual void Unknown197();
    virtual void Unknown198();
    virtual void Unknown199();
    virtual void Unknown200();
    virtual void Unknown201();
    virtual void Unknown202();
    virtual void Unknown203();
    virtual void Unknown204();
    virtual void Unknown205();
    virtual void Unknown206();
    virtual void Unknown207();
    virtual void Unknown208();
    virtual void Unknown209();
    virtual void Unknown210();
    virtual void Unknown211();
    virtual void Unknown212();
    virtual void Unknown213();
    virtual void Unknown214();
    virtual void Unknown215();
    virtual void Unknown216();
    virtual void Unknown217();
    virtual void Unknown218();
    virtual void Unknown219();
    virtual void Unknown220();
    virtual void Unknown221();
    virtual void Unknown222();
    virtual void Unknown223();
    virtual void Unknown224();
    virtual void Unknown225();
    virtual void Unknown226();
    virtual void Unknown227();
    virtual void Unknown228();
    virtual void Unknown229();
    virtual void Unknown230();
    virtual void UpdateBody();

    void FUN_140fb98f0();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint32_t unk1A8;
};

// When the count at 0x1A8 is non-zero and the reference has a body, sets the body's value to the zero point and
// refreshes the reference.
void Reference::FUN_140fb98f0()
{
    if (unk1A8 != 0 && GetBody()) {
        FUN_141d8cee0(GetBody(), DAT_145c08da0, true);
        UpdateBody();
    }
}
}   // namespace f4m_140fb98f0

// @f4 0x140fb9990
namespace f4m_140fb9990 {
// Whether the grenade is permanent: when it is a mine, or as any projectile.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class Actor;
class NiAVObject;

namespace CELLJobs
{
    struct AnimatedRefJobData;
}

// src: RTTI (Projectile; bases TESObjectREFR, TESForm); slots C6-D8 after CommonLibF4 Projectiles.h, the earlier
// ones by their vtable offset
class Projectile
{
public:
    virtual ~Projectile();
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
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual bool IsMissileProjectile() const;
    virtual bool IsGrenadeProjectile() const;
    virtual bool IsFlameProjectile() const;
    virtual bool IsBeamProjectile() const;
    virtual bool IsFogProjectile() const;
    virtual bool IsBarrierProjectile() const;
    virtual void OnKill();
    virtual void Process3D();
    virtual void PostLoad3D(NiAVObject* obj3D);
    virtual void UpdateImpl(float delta);
    virtual bool ProcessImpacts();
    virtual void Update3D(CELLJobs::AnimatedRefJobData* data);
    virtual bool IsMine() const;
    virtual float GetPowerSpeedMult() const;
    virtual float GetWeaponSpeedMult() const;
    virtual bool GetStopMainSoundAfterImpact() const;
    virtual void ReportHavokDeactivation();
    virtual bool FUN_140fcebc0(Actor* actionActor, bool silent);   // Projectile's TurnOff (slot D7)
    virtual bool FUN_140fcecc0();                                  // Projectile's IsPermanent (slot D8)
};

// src: RTTI (GrenadeProjectile)
class GrenadeProjectile : public Projectile
{
public:
    bool FUN_140fb9990();   // GrenadeProjectile's IsPermanent (src: CommonLibF4 Projectiles.h, slot D8)
};

bool GrenadeProjectile::FUN_140fb9990()
{
    return IsMine() || Projectile::FUN_140fcecc0();
}
}   // namespace f4m_140fb9990

// @f4 0x140fb99d0
namespace f4m_140fb99d0 {
// Saves a grenade projectile for a save game: the projectile's own state, then its decal group.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class BGSSaveFormBuffer;

// src: RTTI (BGSDecalGroup)
class BGSDecalGroup
{
public:
    void FUN_1401838d0(BGSSaveFormBuffer* buffer);
};

// src: RTTI (Projectile)
class Projectile
{
public:
    void FUN_140fcd580(BGSSaveFormBuffer* buffer);   // Projectile::SaveGame, the base class's own

    unsigned char unknown000[0x270];
};

// src: RTTI (GrenadeProjectile); decalGroup after CommonLibF4 Projectiles.h.
class GrenadeProjectile : public Projectile
{
public:
    void FUN_140fb99d0(BGSSaveFormBuffer* buffer);

    BGSDecalGroup* decalGroup;
};

void GrenadeProjectile::FUN_140fb99d0(BGSSaveFormBuffer* buffer)
{
    Projectile::FUN_140fcd580(buffer);
    decalGroup->FUN_1401838d0(buffer);
}
}   // namespace f4m_140fb99d0

// @f4 0x140fb9a10
namespace f4m_140fb9a10 {
extern "C" {
    void FUN_140fcdaa0(void* param);
    void FUN_1401838e0(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_000[0x270];
    void* field_270;
};

void FUN_140fb9a10(void* param_rcx, void* param_rdx) {
    void* param_rbx = param_rdx;
    TargetObject* obj = static_cast<TargetObject*>(param_rcx);

    FUN_140fcdaa0(obj);

    void* arg_rcx = obj->field_270;
    void* arg_rdx = param_rbx;

    FUN_1401838e0(arg_rcx, arg_rdx);
}
}   // namespace f4m_140fb9a10

// @f4 0x140fb9a50
namespace f4m_140fb9a50 {
void FUN_140fcdf10();

void FUN_140fb9a50(void)
{
    FUN_140fcdf10();
    return;
}
}   // namespace f4m_140fb9a50

// @f4 0x140fb9a60
namespace f4m_140fb9a60 {
// Finishes loading the projectile as any projectile, then runs the step at 0x140fb9db0 when bit 8 of its flags is set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSLoadGameBuffer)
class BGSLoadGameBuffer;

// src: RTTI (Projectile); flags after CommonLibF4 Projectiles.h, with a bit test of our own
class Projectile
{
public:
    virtual ~Projectile();
    void FUN_140fcdf70(BGSLoadGameBuffer* buffer);   // the projectile's own finish

    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    unsigned char unknown008[0x258];
    uint64_t flags;   // 260
};

// src: RTTI (GrenadeProjectile)
class GrenadeProjectile : public Projectile
{
public:
    void FUN_140fb9a60(BGSLoadGameBuffer* buffer);
    void FUN_140fb9db0();
};

void GrenadeProjectile::FUN_140fb9a60(BGSLoadGameBuffer* buffer)
{
    Projectile::FUN_140fcdf70(buffer);
    if (IsFlagSet(8))
        FUN_140fb9db0();
}
}   // namespace f4m_140fb9a60

// @f4 0x140fb9aa0
namespace f4m_140fb9aa0 {
// Reverts a grenade projectile: the projectile's own revert, then its collision group is no longer marked reset.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

class BGSLoadFormBuffer;
class BGSDecalGroup;

// Private stand-ins until include/ has the types.
// src: RTTI (Projectile)
class Projectile
{
public:
    void FUN_140fce030(BGSLoadFormBuffer* buffer);   // Projectile::Revert, the base class's own

    unsigned char unknown000[0x270];
};

// src: RTTI (GrenadeProjectile); fields after CommonLibF4 Projectiles.h.
class GrenadeProjectile : public Projectile
{
public:
    void FUN_140fb9aa0(BGSLoadFormBuffer* buffer);

    BGSDecalGroup* decalGroup;
    bool collisionGroupReset;
};

void GrenadeProjectile::FUN_140fb9aa0(BGSLoadFormBuffer* buffer)
{
    Projectile::FUN_140fce030(buffer);
    collisionGroupReset = false;
}
}   // namespace f4m_140fb9aa0

// @f4 0x140fb9ad0
namespace f4m_140fb9ad0 {
class bhkCollisionFilter {
public:
    enum { kFirstDynamicGroup = 10 };

    char unknown00[0x1C];
    unsigned int collisionGroup;

    unsigned int AllocateCollisionGroup() {
        collisionGroup = (collisionGroup + 1) & 0xFFFF;
        if (collisionGroup == 0) {
            collisionGroup = kFirstDynamicGroup;
        }
        return collisionGroup;
    }
};

extern "C" bhkCollisionFilter* DAT_1458e0ad8;

class Projectile {
public:
    virtual unsigned int GetCollisionGroup() const;
};

class GrenadeProjectile : public Projectile {
public:
    unsigned int GetCollisionGroup() const override;
};

// src: PC_PDB_2019 0x140fb9ad0
unsigned int GrenadeProjectile::GetCollisionGroup() const {
    return DAT_1458e0ad8->AllocateCollisionGroup();
}
}   // namespace f4m_140fb9ad0

// @f4 0x140fb9b00
namespace f4m_140fb9b00 {
void FUN_14040c4f0();

void FUN_140fb9b00(void)
{
    FUN_14040c4f0();
    return;
}
}   // namespace f4m_140fb9b00

// @f4 0x140fb9d50
namespace f4m_140fb9d50 {
class GrenadeProjectile;

bool FUN_140fb9d50(const GrenadeProjectile*)
{
    return true;
}
}   // namespace f4m_140fb9d50

// @f4 0x140fb9d60
namespace f4m_140fb9d60 {
// FUN_140fb9d60: qword field getter at far offset 0x270.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_140fb9d60(void* self) { return *(long long*)((char*)self + 0x270); }
}   // namespace f4m_140fb9d60

// @f4 0x140fb9d70
namespace f4m_140fb9d70 {
struct Object_140fb9d70 {
    char pad00[0x270];
    void* pTarget;
};

void FUN_140183860(Object_140fb9d70* object);

void FUN_140fb9d70(Object_140fb9d70* object)
{
    Object_140fb9d70* target = (Object_140fb9d70*)object->pTarget;
    if (target != 0)
        FUN_140183860(target);
}
}   // namespace f4m_140fb9d70

// @f4 0x140fb9d90
namespace f4m_140fb9d90 {
// Marks the grenade as having entered a trigger: sets bit 0x40000000 of the projectile's flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (Projectile), flags after CommonLibF4 Projectiles.h
class Projectile
{
public:
    virtual ~Projectile();

    unsigned char unknown008[0x258];
    uint64_t flags;   // 260
};

// src: RTTI (GrenadeProjectile; Projectile first)
class GrenadeProjectile : public Projectile
{
public:
    void OnEnterTrigger();   // src: CommonLibF4 Projectiles.h (Projectile slot E6; vtable from the f4decomp symbol map)
};

void GrenadeProjectile::OnEnterTrigger()
{
    flags |= 0x40000000;
}
}   // namespace f4m_140fb9d90
