// src/f4staging/f4blk_140fb0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "Setting.h"

// @f4 0x140fb8760
namespace f4m_140fb8760 {
class TESForm {
public:
  virtual ~TESForm();
  char formState[0x12];
  unsigned char cFormType;
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  long refs;
};
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
};
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
  char referenceState[0xb0];

public:
  TESObjectREFR();
};
class Projectile : public TESObjectREFR {
    char projectileState[0x160];
public:
    Projectile();
};

extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern void FUN_141b10d00(BSTArrayBase*);
template<class T> struct BSTArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
    BSTArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&count);
    }
};

class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence);
extern void* FUN_141b0efd0(MemoryManager* self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);

struct DECAL_CREATION_DATA;
struct BGSDecalGroup {
    bool bPermanentGroup;
    bool bManualSaveLoad;
    BSTArray<unsigned int> kDecalGroupA;
    BSTArray<DECAL_CREATION_DATA*> PendingDecalsA;

    BGSDecalGroup() : bPermanentGroup(true), bManualSaveLoad(true) {}
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), size, 0, false);
    }
};

class GrenadeProjectile : public Projectile {
    BGSDecalGroup* pDecalGroup;
    bool bCollisionGroupReset;
public:
    GrenadeProjectile();
    virtual ~GrenadeProjectile();
};

// src: PC_PDB_2019 0x140fb8760
GrenadeProjectile::GrenadeProjectile() : bCollisionGroupReset(false) {
    cFormType = 0x44;
    pDecalGroup = new BGSDecalGroup;
}
}   // namespace f4m_140fb8760

// @f4 0x140fb8d80
#pragma push_macro("VSLOT")
namespace f4m_140fb8d80 {
struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
};

struct hknpMotionId : public hkHandle<hkUint32, 0x7fffffff, hknpMotionIdBaseDiscriminant>
{
    hknpMotionId() {}
};

struct hknpMotionPropertiesId
{
    enum Preset
    {
        STATIC = 0,
        DYNAMIC,
        KEYFRAMED,
        FROZEN,
        DEBRIS,
        NUM_PRESETS
    };
    hknpMotionPropertiesId() {}
    hkUint16 m_value;
};

struct hknpCollisionFlags
{
    hknpCollisionFlags(hkUint32 v) : m_storage(v) {}
    hkUint32 m_storage;
};

struct hknpBodyQualityIdBaseDiscriminant;

struct hknpBodyQualityId : public hkHandle<hkUint8, 0xff, hknpBodyQualityIdBaseDiscriminant>
{
    explicit hknpBodyQualityId(int v) : hkHandle<hkUint8, 0xff, hknpBodyQualityIdBaseDiscriminant>(v) {}
};

enum COL_LAYER
{
    COL_LAYER_UNIDENTIFIED = 0
};

class NiAVObject;
struct bhkIAddToWorld;

class __declspec(align(16)) hknpMotionProperties
{
public:
    hkUint32 m_isExclusive;                  // 00
    hkUint32 m_flags;                        // 04
    float m_gravityFactor;                   // 08
    float m_timeFactor;                      // 0C
    float m_maxLinearSpeed;                  // 10
    float m_maxAngularSpeed;                 // 14
    float m_linearDamping;                   // 18
    float m_angularDamping;                  // 1C
    hkUint8 m_pad20[0x40 - 0x20];
};

class hknpMotionPropertiesLibrary
{
public:
    hknpMotionPropertiesId addEntry(const hknpMotionProperties& motionProperties);

    __forceinline const hknpMotionProperties& getEntry(hknpMotionPropertiesId id) const { return m_entries[id.m_value]; }

    hkUint8 m_pad00[0x28];
    hknpMotionProperties* m_entries;         // 28
};

class hknpBody
{
public:
    hkUint8 m_pad00[0x68];
    hknpMotionId m_motionId;                 // 68
    hkUint8 m_pad6c[0x90 - 0x6c];
};

class hknpMotion
{
public:
    hkUint8 m_pad00[0x38];
    hknpMotionPropertiesId m_motionPropertiesId;   // 38
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    struct WriteScope
    {
        WriteScope(hknpThreadSafetyCheck* apCheck) : m_pCheck(apCheck) { m_pCheck->acquireWriteAccess(); }
        ~WriteScope() { m_pCheck->releaseWriteAccess(); }
        hknpThreadSafetyCheck* m_pCheck;
    };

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
    enum RebuildCachesMode
    {
        REBUILD_COLLISION_CACHES = 0,
        KEEP_COLLISION_CACHES
    };

    void enableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags flags, RebuildCachesMode cacheBehavior);
    void setBodyQuality(hknpBodyId bodyId, hknpBodyQualityId qualityId, RebuildCachesMode cacheBehavior);

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::ReadScope scope(&m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    __forceinline const hknpMotionPropertiesLibrary* getMotionPropertiesLibrary() const
    {
        hknpThreadSafetyCheck::ReadScope scope(&m_threadSafetyCheck);
        return m_motionPropertiesLibrary;
    }

    __forceinline hknpMotionPropertiesLibrary* accessMotionPropertiesLibrary()
    {
        hknpThreadSafetyCheck::WriteScope scope(&m_threadSafetyCheck);
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.releaseReadAccess();
        return m_motionPropertiesLibrary;
    }

    hkUint8 m_pad000[0x20];
    hkArray<hknpBody> m_bodies;                               // 020
    hkUint8 m_pad030[0x5d0 - 0x30];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;   // 5D0
    hkUint8 m_pad5d8[0x690 - 0x5d8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;        // 690
};

// stand-in for the Bethesda hknpWorld subclass
class hknpBSWorld : public hknpWorld
{
public:
    hknpMotion& accessMotion(hknpMotionId motionId);

    void FUN_141d6d890();   // markForWrite
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead
};

class bhkWorld
{
public:
    static bool SetMotion(NiAVObject* apObject, hknpMotionPropertiesId::Preset aePreset, bool abRecurse, bool abForce, bool abAllowActivate);
    static bool EnableCollision(NiAVObject* apObject, bool abEnable, bool abRecurse, bool abForce);
    bool AddObjects(NiAVObject* apObject, bool abRecurse, bool abForce, unsigned int auiFilterInfo, bool abAddActive, const bhkIAddToWorld* apAddToWorld);

    hkUint8 pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool DAT_146a8d539;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->FUN_141d6d8d0();
        else
            pWorld->FUN_141d6d890();
    }

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!DAT_146a8d539)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Lock();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class NiAVObject;
class NiPoint3;

class bhkNPCollisionObject
{
public:
    hknpBodyId GetBodyId() const;
};

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
    void MoveFirstCollisionObjectToRoot(NiAVObject& arRoot, NiAVObject* apObject);
    void SetLayerAndGroup(NiAVObject* apObject, COL_LAYER aeLayer, unsigned int auiGroup);
}

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

struct LOADED_REF_DATA
{
    hkUint8 pad00[0x20];
    hkUint16 usFlags;   // 20
};

extern SettingT<GameSettingCollection> fGrenadeInitialLinearDamping;    // src: PC_PDB_2019 0x143727708
extern SettingT<GameSettingCollection> fGrenadeInitialAngularDamping;   // src: PC_PDB_2019 0x143727720
extern SettingT<GameSettingCollection> fMineLinearDamping;              // src: PC_PDB_2019 0x143727780
extern SettingT<GameSettingCollection> fMineAngularDamping;             // src: PC_PDB_2019 0x143727798

#define VSLOT(n) virtual void VirtualSlot##n();

class Projectile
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
    VSLOT(130) VSLOT(131) VSLOT(132)
    virtual void InitHavok();   // +0x428
    VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    virtual NiAVObject* Get3D() const;   // +0x460
    VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144) VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149) VSLOT(150)
    VSLOT(151) VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157) VSLOT(158) VSLOT(159) VSLOT(160)
    VSLOT(161) VSLOT(162) VSLOT(163) VSLOT(164) VSLOT(165) VSLOT(166) VSLOT(167) VSLOT(168) VSLOT(169) VSLOT(170)
    VSLOT(171) VSLOT(172) VSLOT(173) VSLOT(174) VSLOT(175) VSLOT(176) VSLOT(177) VSLOT(178) VSLOT(179) VSLOT(180)
    VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187) VSLOT(188) VSLOT(189) VSLOT(190)
    VSLOT(191) VSLOT(192) VSLOT(193) VSLOT(194) VSLOT(195) VSLOT(196) VSLOT(197) VSLOT(198) VSLOT(199) VSLOT(200)
    VSLOT(201) VSLOT(202) VSLOT(203) VSLOT(204) VSLOT(205) VSLOT(206) VSLOT(207) VSLOT(208) VSLOT(209)
    virtual bool IsMine() const;   // +0x690
    VSLOT(211) VSLOT(212) VSLOT(213) VSLOT(214) VSLOT(215) VSLOT(216) VSLOT(217) VSLOT(218) VSLOT(219) VSLOT(220)
    VSLOT(221) VSLOT(222) VSLOT(223)
    virtual unsigned int GetCollisionGroup() const;   // +0x700

    void SetPosition(const NiPoint3& arPosition);
    COL_LAYER GetCollisionLayer() const;

    bool IsHavokInitialized() const
    {
        if (pLoadedData)
            return pLoadedData->usFlags & 1;
        return false;
    }

    hkUint8 pad008[0xb8 - 0x8];
    TESObjectCELL* pParentCell;     // B8
    hkUint8 pad0c0[0xd0 - 0xc0];
    hkUint8 kLocation[0xc];         // D0 (NiPoint3)
    hkUint8 pad0dc[0xf0 - 0xdc];
    LOADED_REF_DATA* pLoadedData;   // F0
    hkUint8 pad0f8[0x270 - 0xf8];
};

class GrenadeProjectile : public Projectile
{
public:
    virtual void InitHavok();

    void* pDecalGroup;              // 270
    bool bCollisionGroupReset;      // 278

protected:
    void SetVelocityDamping(float afLinearDamping, float afAngularDamping);
};

// src: PC_PDB_2019 0x140fb8d80
void GrenadeProjectile::InitHavok()
{
    if (IsHavokInitialized() || !pParentCell)
        return;
    bhkWorld* pWorld = pParentCell->GetHavokWorld();
    if (!pWorld)
        return;
    NiAVObject* p3D = Get3D();
    if (!p3D)
        return;
    bhkWorldLock lock(pWorld, bhkWorldLock::kWrite);
    bhkUtilFunctions::MoveFirstCollisionObjectToRoot(*p3D, 0);
    unsigned int uiGroup = bCollisionGroupReset ? GetCollisionGroup() : Projectile::GetCollisionGroup();
    bhkWorld::SetMotion(p3D, hknpMotionPropertiesId::DYNAMIC, true, false, true);
    pWorld->AddObjects(p3D, true, true, uiGroup, true, 0);
    bhkUtilFunctions::SetLayerAndGroup(p3D, GetCollisionLayer(), uiGroup);
    bhkWorld::EnableCollision(p3D, true, true, false);
    bhkNPCollisionObject* pCollisionObject = bhkUtilFunctions::FindFirstCollisionObject(p3D);
    if (pCollisionObject)
    {
        hknpBodyId bodyId = pCollisionObject->GetBodyId();
        pWorld->pWorld->enableBodyFlags(bodyId, hknpCollisionFlags(0x80), hknpWorld::REBUILD_COLLISION_CACHES);
        pWorld->pWorld->setBodyQuality(bodyId, hknpBodyQualityId(0xa), hknpWorld::REBUILD_COLLISION_CACHES);
        SetVelocityDamping(IsMine() ? fMineLinearDamping.uValue.f : fGrenadeInitialLinearDamping.uValue.f,
                           IsMine() ? fMineAngularDamping.uValue.f : fGrenadeInitialAngularDamping.uValue.f);
    }
    SetPosition(*reinterpret_cast<const NiPoint3*>(kLocation));
    if (pLoadedData)
        pLoadedData->usFlags |= 1;
}
}   // namespace f4m_140fb8d80
#pragma pop_macro("VSLOT")
