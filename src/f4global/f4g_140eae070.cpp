#define NDEBUG
// the shared header's opt-in for the SDK's volatile reference-count word (hkReferencedObject.inl)
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "TESForm.h"
#include "OBJ_REFR.h"
#include "hkPlanarPrelude.h"
#include <math.h>
#include <intrin.h>
#include <new.h>
#include <DirectXMath.h>
#include "NiPointer.h"
#include "Setting.h"

extern "C" float asinf(float);


class TESBoundObject
{
public:
    float GetBoundSize() const;
};

class bhkCharacterController
{
public:
    float GetRadius() const;
};

class CFilter
{
public:
    CFilter(unsigned int aeLayer, unsigned int aiGroup, unsigned int aePart) { uiFilter = aeLayer | (aiGroup << 16) | (aePart << 8); }
    unsigned int GetGroup() const { return (uiFilter >> 16) & 0xffff; }

    unsigned int uiFilter;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    uint64_t unk000, unk008, unk010, unk018, unk020, unk028;
    uint64_t unk030;
};

class hknpShape;
class hknpWorld;
class hknpCollisionQueryCollector;
struct hknpCollisionResult;

class hknpCollisionFilter;

class hknpModifierManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028;
    uint64_t unk030, unk038, unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078, unk080, unk088;
    uint64_t unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8;
    uint64_t unk0f0, unk0f8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148;
    uint64_t unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8;
    uint64_t unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208;
    uint64_t unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268;
    uint64_t unk270, unk278, unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8;
    uint64_t unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328;
    uint64_t unk330, unk338, unk340, unk348, unk350, unk358;
    uint64_t unk360, unk368, unk370, unk378, unk380, unk388;
    uint64_t unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8;
    uint64_t unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8;
    uint64_t unk3f0, unk3f8, unk400, unk408, unk410, unk418;
    uint64_t unk420, unk428, unk430, unk438, unk440, unk448;
    uint64_t unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4a0, unk4a8;
    uint64_t unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8;
    uint64_t unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508;
    uint64_t unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568;
    uint64_t unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5a0, unk5a8, unk5b0, unk5b8, unk5c0, unk5c8;
    uint64_t unk5d0, unk5d8, unk5e0;
    hknpCollisionFilter* m_collisionFilter;
};

class hknpWorld : public hkReferencedObject
{
public:
    void getClosestPoints(const struct hknpClosestPointsQuery& query, const hkTransformf& transform, hknpCollisionQueryCollector* collector) const;

    class ReadAccess
    {
    public:
        explicit ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadAccess() { m_check.releaseReadAccess(); }
    private:
        hknpThreadSafetyCheck& m_check;
    };

    hknpCollisionFilter* getCollisionFilter()
    {
        ReadAccess access(m_threadSafetyCheck);
        return m_modifierManager->m_collisionFilter;
    }

    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068;
    uint64_t unk070, unk078, unk080, unk088, unk090, unk098;
    uint64_t unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8;
    uint64_t unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128;
    uint64_t unk130, unk138, unk140, unk148;
    hknpModifierManager* m_modifierManager;
    uint64_t unk158, unk160, unk168, unk170, unk178, unk180;
    uint64_t unk188, unk190, unk198, unk1a0, unk1a8, unk1b0;
    uint64_t unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0;
    uint64_t unk1e8, unk1f0, unk1f8, unk200, unk208, unk210;
    uint64_t unk218, unk220, unk228, unk230, unk238, unk240;
    uint64_t unk248, unk250, unk258, unk260, unk268, unk270;
    uint64_t unk278, unk280, unk288, unk290, unk298, unk2a0;
    uint64_t unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0;
    uint64_t unk2d8, unk2e0, unk2e8, unk2f0, unk2f8, unk300;
    uint64_t unk308, unk310, unk318, unk320, unk328, unk330;
    uint64_t unk338, unk340, unk348, unk350, unk358, unk360;
    uint64_t unk368, unk370, unk378, unk380, unk388, unk390;
    uint64_t unk398, unk3a0, unk3a8, unk3b0, unk3b8, unk3c0;
    uint64_t unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0;
    uint64_t unk3f8, unk400, unk408, unk410, unk418, unk420;
    uint64_t unk428, unk430, unk438, unk440, unk448, unk450;
    uint64_t unk458, unk460, unk468, unk470, unk478, unk480;
    uint64_t unk488, unk490, unk498, unk4a0, unk4a8, unk4b0;
    uint64_t unk4b8, unk4c0, unk4c8, unk4d0, unk4d8, unk4e0;
    uint64_t unk4e8, unk4f0, unk4f8, unk500, unk508, unk510;
    uint64_t unk518, unk520, unk528, unk530, unk538, unk540;
    uint64_t unk548, unk550, unk558, unk560, unk568, unk570;
    uint64_t unk578, unk580, unk588, unk590, unk598, unk5a0;
    uint64_t unk5a8, unk5b0, unk5b8, unk5c0, unk5c8, unk5d0;
    uint64_t unk5d8, unk5e0, unk5e8, unk5f0, unk5f8, unk600;
    uint64_t unk608, unk610, unk618, unk620, unk628, unk630;
    uint64_t unk638, unk640, unk648, unk650, unk658, unk660;
    uint64_t unk668, unk670, unk678, unk680, unk688;
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpBSWorld : public hknpWorld
{
public:
    void FUN_141d6d890();
    void FUN_141d6d8d0();
    void FUN_141d6d8b0();
    void FUN_141d6d8f0();
};

extern __declspec(thread) bool DAT_146a8d539;

class bhkPickData;

class bhkWorld
{
public:
    bool PickObject(bhkPickData& pickData);

    uint64_t unk000, unk008, unk010, unk018, unk020, unk028;
    uint64_t unk030, unk038, unk040, unk048, unk050, unk058;
    hkRefPtr<hknpBSWorld> spWorldNP;
};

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
            pWorld = apWorld ? apWorld->spWorldNP.val() : 0;
            if (pWorld)
                Lock();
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


class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class bhkPickData
{
public:
    bhkPickData(CFilter filter, const NiPoint3& origin, const NiPoint3& direction, float length);
    float GetHitFraction() const;

    hkVector4f unk000, unk010, unk020, unk030, unk040, unk050;
    hkVector4f unk060, unk070, unk080, unk090, unk0a0, unk0b0;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    uint64_t customCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    uint32_t eCollectorType;
    bool incrementPickTime;
    bool allowFailedPicks;
    bool pickFailed;
};

class hknpShape : public hkReferencedObject
{
public:
    hknpShape(uint8_t aDispatchType, float afConvexRadius)
    {
        m_convexRadius = afConvexRadius;
        m_properties = 0;
        m_flags = 1;
        m_numShapeKeyBits = 0;
        m_dispatchType = aDispatchType;
        m_userData = 0;
    }

    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;
    uint32_t unknown028;
};

class hknpConvexShape : public hknpShape
{
public:
    hknpConvexShape(int aiNumVertices, float afRadius) : hknpShape(1, afRadius)
    {
        m_verticesOffset = 0x10;
        m_numVertices = static_cast<uint16_t>(aiNumVertices);
    }

    uint16_t m_numVertices;
    uint16_t m_verticesOffset;
    uint32_t unknown034;
    uint64_t unknown038;
};

extern const hkVector4f DAT_143828470;

class hknpSphereShape : public hknpConvexShape
{
public:
    hknpSphereShape(const hkVector4f& center, float afRadius) : hknpConvexShape(4, afRadius)
    {
        m_flags |= 0x110;
        hkVector4f* verts = reinterpret_cast<hkVector4f*>(reinterpret_cast<char*>(&m_numVertices) + m_verticesOffset);
        verts[0] = center;
        verts[1] = center;
        verts[2] = center;
        verts[3] = center;
        verts[0].setInt24W(0);
        verts[1].setInt24W(0);
        verts[2].setInt24W(0);
        verts[3].setInt24W(0);
    }

    static hknpSphereShape* createInPlace(const hkVector4f& center, float afRadius, unsigned char* apBuffer, int aBufferSize)
    {
        hknpSphereShape* pShape = new (apBuffer) hknpSphereShape(center, afRadius);
        pShape->setMemorySizeAndFlags(0);
        return pShape;
    }

    hkVector4f m_vertices[4];
};

class hknpCollisionQueryCollector
{
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& result) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int hints;
    uint32_t unknown00c;
    hkSimdFloat32 earlyOutThreshold;
};

extern const hkSimdFloat32 DAT_143828670;

class hknpAnyHitCollector : public hknpCollisionQueryCollector
{
public:
    hkVector4f unknown020;
    hkVector4f unknown030;
    uint32_t unknown040;
    uint32_t unknown044;
    uint32_t unknown048;
    uint16_t unknown04c;
    uint16_t unknown04e;
    uint32_t unknown050;
    uint32_t unknown054;
    uint64_t unknown058;
    uint32_t unknown060;
    uint16_t unknown064;
    uint16_t unknown066;
    uint32_t unknown068;
    uint32_t unknown06c;
    uint64_t unknown070;
    uint32_t unknown078;
    uint32_t unknown07c;
    bool m_hasHit;

    void reset() { }
    void addHit(const hknpCollisionResult& result) { m_hasHit = true; }
    bool hasHit() const { return m_hasHit; }
    int getNumHits() const { return m_hasHit ? 1 : 0; }
    const hknpCollisionResult* getHits() const { return 0; }

    hknpAnyHitCollector()
    {
        unknown078 = 0;
        unknown07c = 0;
        earlyOutThreshold = DAT_143828670;
        unknown020.setZero();
        unknown030.setZero();
        unknown040 = 0x7f7fffee;
        unknown048 = 0x7fffffff;
        unknown050 = 0xffffffff;
        unknown04c = 0xffff;
        unknown054 = 0;
        unknown058 = 0;
        unknown060 = 0x7fffffff;
        unknown068 = 0xffffffff;
        unknown064 = 0xffff;
        unknown06c = 0;
        unknown070 = 0;
        m_hasHit = false;
        hints = 1;
    }
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    uint16_t m_materialId;
    uint32_t m_filterInfo;
    uint64_t m_userData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    const hknpShape* m_shape;
    float m_maxDistance;
    const void* m_body;

    hknpClosestPointsQuery()
    {
        m_materialId = 0xffff;
        m_filterInfo = 0;
        m_userData = 0;
        m_filter = 0;
        m_levelOfDetail = 0;
        m_maxDistance = 0.0f;
        m_body = 0;
    }
};

class Actor;

class TESObjectREFR : public TESForm
{
public:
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
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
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
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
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
    float GetScale() const;

    uint64_t unk020, unk028, unk030, unk038, unk040, unk048;
    uint64_t unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8;
    uint64_t unk0b0;
    TESObjectCELL* GetParentCell() const { return pParentCell; }
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    uint64_t unk0f0, unk0f8, unk100, unk108;
};

class Actor : public TESObjectREFR
{
public:
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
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
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    bhkCharacterController* GetCharController() const;
    CFilter GetCollisionFilter() const;

    uint64_t unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168;
    uint64_t unk170, unk178, unk180, unk188, unk190, unk198;
    uint64_t unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8;
    uint64_t unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258;
    uint64_t unk260, unk268, unk270, unk278, unk280, unk288;
    uint64_t unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8;
    uint64_t unk2f0, unk2f8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348;
    uint64_t unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3a0, unk3a8;
    uint64_t unk3b0, unk3b8, unk3c0, unk3c8, unk3d0, unk3d8;
    uint64_t unk3e0, unk3e8, unk3f0, unk3f8, unk400, unk408;
    uint64_t unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468;
    uint64_t unk470, unk478, unk480, unk488;
};

class PlayerCharacter : public Actor
{
public:
    virtual void GetEyeVector(NiPoint3& origin, NiPoint3& dir, bool advance) const;

    bool GetDropPoint(TESBoundObject* apObject, NiPoint3& aPoint, bool abAllowBackupPoint, bool abAdvanceExtraRotate);

    uint64_t unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8;
    uint64_t unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8;
    uint64_t unk4f0, unk4f8, unk500, unk508, unk510, unk518;
    uint64_t unk520, unk528, unk530, unk538, unk540, unk548;
    uint64_t unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5a0, unk5a8;
    uint64_t unk5b0, unk5b8, unk5c0, unk5c8, unk5d0, unk5d8;
    uint64_t unk5e0, unk5e8, unk5f0, unk5f8, unk600, unk608;
    uint64_t unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668;
    uint64_t unk670, unk678, unk680, unk688, unk690, unk698;
    uint64_t unk6a0, unk6a8, unk6b0, unk6b8, unk6c0, unk6c8;
    uint64_t unk6d0, unk6d8, unk6e0, unk6e8, unk6f0, unk6f8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728;
    uint64_t unk730, unk738, unk740, unk748, unk750, unk758;
    uint64_t unk760, unk768, unk770, unk778, unk780, unk788;
    uint64_t unk790, unk798, unk7a0, unk7a8, unk7b0, unk7b8;
    uint64_t unk7c0, unk7c8, unk7d0, unk7d8, unk7e0, unk7e8;
    uint64_t unk7f0, unk7f8, unk800, unk808, unk810, unk818;
    uint64_t unk820, unk828, unk830, unk838, unk840, unk848;
    uint64_t unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8a0, unk8a8;
    uint64_t unk8b0, unk8b8, unk8c0, unk8c8, unk8d0, unk8d8;
    uint64_t unk8e0, unk8e8, unk8f0, unk8f8, unk900, unk908;
    uint64_t unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968;
    uint64_t unk970, unk978, unk980, unk988, unk990, unk998;
    uint64_t unk9a0, unk9a8, unk9b0, unk9b8, unk9c0, unk9c8;
    uint64_t unk9d0, unk9d8, unk9e0, unk9e8, unk9f0, unk9f8;
    uint64_t unka00, unka08, unka10, unka18, unka20, unka28;
    uint64_t unka30, unka38, unka40, unka48, unka50, unka58;
    uint64_t unka60, unka68, unka70, unka78, unka80, unka88;
    uint64_t unka90, unka98, unkaa0, unkaa8, unkab0, unkab8;
    uint64_t unkac0, unkac8, unkad0, unkad8, unkae0, unkae8;
    uint64_t unkaf0, unkaf8, unkb00, unkb08, unkb10, unkb18;
    uint64_t unkb20, unkb28, unkb30, unkb38, unkb40, unkb48;
    uint64_t unkb50, unkb58, unkb60, unkb68, unkb70, unkb78;
    uint64_t unkb80, unkb88, unkb90, unkb98, unkba0, unkba8;
    uint64_t unkbb0, unkbb8, unkbc0, unkbc8, unkbd0, unkbd8;
    uint64_t unkbe0, unkbe8, unkbf0, unkbf8, unkc00, unkc08;
    uint64_t unkc10, unkc18, unkc20, unkc28, unkc30, unkc38;
    uint64_t unkc40;
    float fDropAngleMod;
    float fLastDropAngleMod;
};

// builds it
void NiMatrix3::MakeZRotation(float fAngle)
{
    DirectX::XMMATRIX kRotation = DirectX::XMMatrixRotationZ(-fAngle);
    _mm_store_ps(m_pEntry[0].m_pt, kRotation.r[0]);
    _mm_store_ps(m_pEntry[1].m_pt, kRotation.r[1]);
    _mm_store_ps(m_pEntry[2].m_pt, DirectX::g_XMIdentityR2.v);
}

// the memory context of the current thread, set for the length of a scope
extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext
{
public:
    AutoMemContext(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = uiPrevious; }

    unsigned int uiPrevious;
};

extern NiPointer<PlayerCharacter> pPlayer;
extern SettingT<GameSettingCollection> fPlayerDropDistance;
// the engine's world scale between Havok and game units (fBS2HkScaleSC, initialised at start-up)
extern float DAT_145ac7bec;
// the engine's scale from Havok to game units (fHk2BSScaleSC)
extern const float DAT_143795a40;
// the engine's two pi (TWOPI), a unit-local copy
static float DAT_143795a08 = 6.2831855f;

// src: PC_PDB_2019 0x140eae070
bool PlayerCharacter::GetDropPoint(TESBoundObject* apObject, NiPoint3& aPoint, bool abAllowBackupPoint, bool abAdvanceExtraRotate)
{
    float fBoundSize = apObject->GetBoundSize() * 2.0f;
    if (!(fBoundSize > 10.0f))
        fBoundSize = 10.0f;

    float fPlayerRadius = pPlayer->GetCharController()->GetRadius() * DAT_143795a40;
    float fDistance = fPlayerDropDistance.Float() * GetScale();

    NiPoint3 dir;
    NiPoint3 origin;
    GetEyeVector(origin, dir, true);

    NiMatrix3 extraRot;
    if (abAdvanceExtraRotate)
    {
        if (fDropAngleMod != 0.0f)
        {
            float fRatio = fBoundSize * 0.5f / fDistance;
            if (fRatio > 1.0f)
                fRatio = 1.0f;
            fDropAngleMod += asinf(fRatio);
        }
        float fAngle = fDropAngleMod;
        extraRot.MakeZRotation(fAngle);
        fLastDropAngleMod = fAngle;
        float fRatio = fBoundSize * 0.5f / fDistance;
        if (fRatio > 1.0f)
            fRatio = 1.0f;
        fDropAngleMod = asinf(fRatio) + fAngle;
        if (fDropAngleMod > DAT_143795a08)
            fDropAngleMod -= DAT_143795a08;
    }
    else
    {
        extraRot.MakeZRotation(fLastDropAngleMod);
    }

    bool bFound = false;
    int iCount = abAllowBackupPoint ? 10 : 0;
    for (int i = 0; !bFound && i <= iCount; ++i)
    {
        NiPoint3 testDirection;
        testDirection = extraRot * dir;
        if (i != 0)
        {
            // the backup directions turn around the player in the horizontal plane
            NiPoint3 kFlat;
            kFlat.y = testDirection.y;
            kFlat.x = testDirection.x;
            kFlat.z = 0.0f;
            kFlat.Unitize();
            NiMatrix3 backupTestRot;
            backupTestRot.MakeZRotation(DAT_143795a08 / (float)iCount * (float)(i - 1));
            testDirection = backupTestRot * kFlat;
        }

        bhkPickData pd(CFilter(0x2e, pPlayer->GetCollisionFilter().GetGroup(), 0), origin, testDirection, fDistance + fBoundSize);
        bool bHit = pPlayer->GetParentCell()->GetHavokWorld()->PickObject(pd);
        if (bHit)
        {
            testDirection *= (pd.GetHitFraction() * (fDistance + fBoundSize) - fBoundSize * 0.5f);
            aPoint = origin + testDirection;
        }
        else
        {
            testDirection *= (fBoundSize * 0.5f + fDistance);
            aPoint = origin + testDirection;
        }

        if (!bHit || testDirection.XYLength() - fBoundSize * 0.5f - fPlayerRadius > 0.0f)
        {
            AutoMemContext memContext(0x37);

            unsigned char shapeBuffer[256];
            hknpSphereShape* pShape = hknpSphereShape::createInPlace(DAT_143828470, fBoundSize * 0.5f * DAT_145ac7bec, shapeBuffer, sizeof(shapeBuffer));

            hknpAnyHitCollector hitCollector;
            hknpClosestPointsQuery query;
            query.m_shape = pShape;
            query.m_filterInfo = CFilter(0x2e, pPlayer->GetCollisionFilter().GetGroup(), 0).uiFilter;

            hkVector4f location;
            location(0) = aPoint.x * DAT_145ac7bec;
            location(1) = aPoint.y * DAT_145ac7bec;
            location(2) = aPoint.z * DAT_145ac7bec;
            location(3) = 0.0f;

            hkTransformf queryTransf;
            queryTransf.setIdentity();
            queryTransf.setTranslation(location);

            bhkWorld* pWorld = pParentCell->GetHavokWorld();
            hknpBSWorld* pWorldNP;
            if (pWorld && (pWorldNP = pWorld->spWorldNP.val()) != 0)
            {
                bhkWorldLock lock(pWorld, bhkWorldLock::kRead);
                query.m_filter = pWorldNP->getCollisionFilter();
                pWorldNP->getClosestPoints(query, queryTransf, &hitCollector);
            }

            bFound = !hitCollector.hasHit();
        }
    }

    if (!bFound && abAllowBackupPoint)
    {
        float fHalf = fBoundSize * 0.5f;
        float fOffset = (64.0f < fHalf) ? 64.0f : fHalf;
        aPoint.x = data.Location.x;
        aPoint.y = data.Location.y;
        aPoint.z = data.Location.z + fOffset;
        return true;
    }

    return bFound;
}


extern float DAT_1459d6ff8;

// @f4-second-body
bhkPickData::bhkPickData(CFilter filter, const NiPoint3& origin, const NiPoint3& direction, float length)
{
    const float scale = DAT_1459d6ff8;
    unk000.setZero();
    unk010.setZero();
    unk050.setZero();
    unk060.setZero();
    unk070.setZero();
    unk080.setZero();
    unk090.setZero();
    unk0a0.setZero();
    unk0b0.setZero();
    spCastWorld = 0;
    customCollideLayers = 0;
    pnpCollector = 0;
    eCollectorType = 3;
    incrementPickTime = true;
    allowFailedPicks = true;
    pickFailed = false;

    hkVector4f o;
    o.set(origin.x * scale, origin.y * scale, origin.z * scale, 0.0f);
    hkVector4f d;
    d.set(direction.x, direction.y, direction.z, length * scale);
    hkVector4fComparison eqz = d.equalZero();
    d.zeroIfTrue(eqz);
    unk030 = d;
    hkVector4f inv;
    inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(d);
    hkVector4fComparison neg = d.lessZero();
    inv.setInt24W(neg.getMask<hkVector4ComparisonMask::MASK_XYZ>());
    unk040 = inv;
    unk020 = o;
    hkVector4f f;
    f.setZero();
    f.setInt24W(filter.uiFilter);
    unk000 = f;
    unk080.setInt24W(0x7f7fffee);
    unk090.setInt24W(0x7fffffff);
    unk0a0.setInt24W(0x7fffffff);
    unk0b0.setInt24W(0);
}
