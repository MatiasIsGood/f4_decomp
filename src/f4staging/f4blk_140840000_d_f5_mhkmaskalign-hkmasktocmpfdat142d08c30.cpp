// src/f4staging/f4blk_140840000_d_f5_mhkmaskalign-hkmasktocmpfdat142d08c30.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142d08c30
#include "f4_common.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <math.h>
#include <type_traits>
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "NiPoint3A.h"

// @f4 0x14084d300
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_14084d300 {
// src: PC_PDB_2019 0x14084d300
// CombatBehaviorFlipDynamicObject::Update
// Unit: Game/AI/Combat/CombatBehaviorChargingMovement.cpp (CombatBehaviorChargingMovement.obj)
//
// One behaviour step of the flip action: while the flip timer is still running the dynamic object
// the attacker picked is flipped (an upward impulse at its centre of mass) and then thrown at the
// target (a ballistic impulse applied off centre, on the attacker's side of the object), the
// object takes the hit the throw does; while no flip is under way the path is updated and, as long
// as the object still sits between the attacker's destination and its target, the path's goal is
// pointed at the target, otherwise the action is entered again.  When the path is no longer
// searching the flip animation is started instead.
#define HKMASKALIGN_SPECIAL_MEMBERS  // the SDK declares the mask table 16-byte aligned
#define HK_MASKTOCMP_F DAT_142d08c30  // this unit's copy of the float comparison mask table


// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)

// shared/directxmath, as the unit's BS_USE_DIRECTX_MATH build uses it
namespace DirectX
{
    struct XMVECTORI32
    {
        union
        {
            unsigned int u[4];
            __m128 v;
        };
    };

    // Keeps the first three components and clears the fourth.
    extern const XMVECTORI32 g_XMMask3;
}

// The vector whose components are all infinite, used to drop a normalized vector whose length
// overflowed, and the mask that keeps the magnitude of every component.
extern const __m128 DAT_142c4a520;
extern const __m128 DAT_142d08c70;


// 16-byte aligned point with inline SIMD point arithmetic.
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
public:
    AlignedPoint3A() { }
    AlignedPoint3A(const AlignedPoint3A& arPoint) { _mm_store_ps(&x, _mm_load_ps(&arPoint.x)); }
    AlignedPoint3A(const NiPoint3A& arPoint) { _mm_store_ps(&x, _mm_load_ps(&arPoint.x)); }
    AlignedPoint3A(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
    }
    AlignedPoint3A(const __m128& arVector) { _mm_store_ps(&x, arVector); }

    operator __m128() const { return _mm_load_ps(&x); }

    AlignedPoint3A& operator=(const __m128& arVector)
    {
        _mm_store_ps(&x, arVector);
        return *this;
    }

    AlignedPoint3A& operator=(const AlignedPoint3A& arPoint)
    {
        _mm_store_ps(&x, _mm_load_ps(&arPoint.x));
        return *this;
    }

    AlignedPoint3A operator+(const NiPoint3A& arPoint) const
    {
        return _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&arPoint.x));
    }

    AlignedPoint3A operator*(float afScale) const
    {
        return _mm_mul_ps(_mm_load_ps(&x), _mm_set_ps1(afScale));
    }

    // The dot product of the first three components, in every component.
    static __m128 Dot(const __m128& arVector1, const __m128& arVector2)
    {
        __m128 kDot = _mm_mul_ps(arVector1, arVector2);
        __m128 kTemp = _mm_shuffle_ps(kDot, kDot, _MM_SHUFFLE(2, 1, 2, 1));
        kDot = _mm_add_ss(kDot, kTemp);
        kTemp = _mm_shuffle_ps(kTemp, kTemp, _MM_SHUFFLE(1, 1, 1, 1));
        kDot = _mm_add_ss(kDot, kTemp);
        return _mm_shuffle_ps(kDot, kDot, _MM_SHUFFLE(0, 0, 0, 0));
    }

    // Scales this vector to unit length and returns the length it had; a vector with no usable
    // length becomes the zero vector and has no length.
    struct UnitResult { __m128 v; __m128 len; };
    static UnitResult UnitizePair(__m128 v)
    {
        __m128 vLengthSq = Dot(v, v);
        __m128 vLen = _mm_sqrt_ps(vLengthSq);
        __m128 vZeroMask = _mm_setzero_ps();
        vZeroMask = _mm_cmpneq_ps(vZeroMask, vLen);
        vLengthSq = _mm_cmpneq_ps(vLen, DAT_142c4a520);
        __m128 vRes = _mm_div_ps(v, vLen);
        UnitResult res;
        res.v = _mm_and_ps(_mm_and_ps(vRes, vZeroMask), vLengthSq);
        res.len = _mm_and_ps(vLen, vLengthSq);
        return res;
    }
    float Unitize()
    {
        UnitResult res = UnitizePair(_mm_load_ps(&x));
        _mm_store_ps(&x, res.v);
        return _mm_cvtss_f32(res.len);
    }
};

// The difference of two points, kept in an aligned point.
inline AlignedPoint3A operator-(const NiPoint3A& arPoint1, const NiPoint3A& arPoint2)
{
    return _mm_sub_ps(_mm_load_ps(&arPoint1.x), _mm_load_ps(&arPoint2.x));
}

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;

    static const BSUntypedPointerHandle hNull;  // the null handle every handle class shares

    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1u << FREE_LIST_BITS) - 1); }
    unsigned int QAge() const { return iBits & (((1u << AGE_SHIFT) - 1) << FREE_LIST_BITS); }
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle(const H& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
    // The null handle is the untyped one every handle class shares.
    BSPointerHandle& operator=(const H& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

class Actor;
class TESObjectREFR;
class HandleManager;
class NiAVObject;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// The handle manager resolves a handle into a smart pointer: it touches the handle and the smart
// pointer it is given and nothing else, so a holder an action keeps for one behaviour step stays
// private to that action.
template<class Handle> class BSPointerHandleManager;
template<>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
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
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];  // the handle table

// The game calls both look-ups out of line; their bodies are visible here as in the unit.
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }

    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};

// src: PC_PDB_2019 BSFixedString  (bscore/bsfixedstring.h)
class BSFixedString
{
public:
    static const BSFixedString& QEmptyString();     // 0x140158810

    const char* pData;
};

class BGSKeyword;
class TBO_InstanceData;

// src: PC_PDB_2019 IKeywordFormBase  (shared/formcomponents/ikeywordformbase.h)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword,
                            const TBO_InstanceData* apInstanceData) const;
};

// The event sinks and the animation graph holder the reference carries between its handle base and
// its keyword base.
class BSTEventSinkBase1
{
public:
    virtual void SinkUnk1();
};

class BSTEventSinkBase2
{
public:
    virtual void SinkUnk2();
};

class BSTEventSinkBase3
{
public:
    virtual void SinkUnk3();
};

class IAnimationGraphManagerHolder
{
public:
    virtual void HolderUnk();
};

class TESObjectWEAP;

// src: PC_PDB_2019 TBO_InstanceData  (shared/tesforms/tbo_instancedata.h)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    unsigned int uiRefCount;        // +0x08
};

// src: PC_PDB_2019 BGSObjectInstanceT<T>  (shared/tesforms/bgsobjectinstance.h)
template <class T>
class BGSObjectInstanceT
{
public:
    ~BGSObjectInstanceT()
    {
        TBO_InstanceData* const pData = pInstanceData;
        if (pData &&
            _InterlockedDecrement(reinterpret_cast<long*>(&pData->uiRefCount)) == 0)
        {
            delete pData;
        }
    }

    T* pObject;                     // +0x00
    TBO_InstanceData* pInstanceData;// +0x08

private:
    BGSObjectInstanceT(const BGSObjectInstanceT&);
};
// src: PC_PDB_2019 TESForm  (shared/tesforms/tesform.h)
class TESForm
{
public:
    virtual ~TESForm();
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
    virtual NiAVObject* Get3D() const;
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();
    virtual void Unk198();
    virtual void Unk199();
    virtual void Unk200();
    virtual void Unk201();
    virtual void Unk202();
    virtual void Unk203();
    virtual void Unk204();
    virtual void Unk205();
    virtual void Unk206();
    virtual void Unk207();
    virtual void Unk208();
    virtual void Unk209();
    virtual void Unk210();
    virtual void Unk211();
    virtual void Unk212();
    virtual void Unk213();
    virtual void Unk214();
    virtual void Unk215();
    virtual void Unk216();
    virtual void Unk217();
    virtual void Unk218();
    virtual void Unk219();
    virtual void Unk220();
    virtual void Unk221();
    virtual void Unk222();
    virtual void Unk223();
    virtual void Unk224();
    virtual void Unk225();
    virtual void Unk226();
    virtual void Unk227();
    virtual void Unk228();
    virtual void Unk229();
    virtual void Unk230();
    virtual void Unk231();
    virtual void Unk232();
    virtual void Unk233();
    virtual void Unk234();
    virtual void Unk235();
    virtual void Unk236();
    virtual void Unk237();
    virtual void Unk238();
    virtual void Unk239();
    virtual void Unk240();
    virtual void Unk241();

    // The record header flags: bit 5 is the deleted record, bit 11 the initially disabled one.
    bool QDeleted() const { return (uiFormFlags >> 5 & 1) != 0; }
    bool QInitiallyDisabled() const { return (uiFormFlags >> 0xb & 1) != 0; }
    unsigned int GetFormID() const { return iFormID; }

    void* pSourceFiles;                     // +0x08
    unsigned int uiFormFlags;               // +0x10
    unsigned int iFormID;                  // +0x14
    unsigned short usInGameFormFlags;       // +0x18
    unsigned char cFormType;                // +0x1a
};

// src: PC_PDB_2019 TESObjectWEAP  (shared/tesforms/items/tesobjectweap.h)
class TESObjectWEAP : public TESForm
{
};

// src: PC_PDB_2019 TESObjectREFR  (shared/tesforms/world/tesobjectrefr.h)
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSinkBase1,
                      public BSTEventSinkBase2,
                      public BSTEventSinkBase3,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase
{
public:
    void DamageObject(float afDamage, bool abAllowDestruction);     // 0x1403ef280

    std::aligned_storage<0x78, 8>::type RefrData;       // +0x058
    NiPoint3A Location;                                 // +0x0d0
};

// src: PC_PDB_2019 Actor  (game/actors/actor.h)
class Actor : public TESObjectREFR
{
public:
    unsigned char GetMobilityCrippled() const;                      // 0x140df76c0
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;     // 0x140dffd80
};


namespace TESObjectREFR_Events
{
    void SendHit(const NiPointer<TESObjectREFR>& arspTarget,
                 const NiPointer<TESObjectREFR>& arspAttacker,
                 unsigned int auiSourceFormID, unsigned int auiProjectileFormID,
                 const BSFixedString& arEventName);                 // 0x140436070
}

// The size of the model's bounds in the XY plane, used as the largest offset the impulse point may
// have from the object's centre of mass.
float FUN_1404083b0(const TESObjectREFR* apObject);

// src: PC_PDB_2019 hknpBodyId  (havok/source/physics/physics/dynamics/body/hknpbodyid.h)
struct hknpBodyId
{
public:
    hknpBodyId() { }

    bool IsValid() const { return m_value != 0x7fffffff; }

    unsigned int m_value;
};

// src: PC_PDB_2019 hknpBody  (havok/source/physics/physics/dynamics/body/hknpbody.h)
class hknpBody
{
public:
    std::aligned_storage<0x40, 16>::type m_transform;   // +0x00
    unsigned int m_flags;                               // +0x40
    unsigned int m_collisionFilterInfo;                 // +0x44
    std::aligned_storage<0x40, 8>::type m_bodyData;     // +0x48
    unsigned __int64 m_userData;                        // +0x88
};

// src: PC_PDB_2019 hknpThreadSafetyCheck
// (havok/source/physics/physics/dynamics/world/hknpworld.h)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();                           // 0x1414b2500
    void releaseReadAccess();                           // 0x1414b2640
};

// Holds the world's read access for the length of one read of its state.
class hknpReadAccessCheck
{
public:
    hknpReadAccessCheck(hknpThreadSafetyCheck& arCheck) : m_check(arCheck)
    {
        m_check.acquireReadAccess();
    }
    ~hknpReadAccessCheck() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;

private:
    hknpReadAccessCheck(const hknpReadAccessCheck&);
};

class hknpWorld
{
public:
    void CheckReadAccess()
    {
        hknpReadAccessCheck kCheck(m_threadSafetyCheck);
    }

    std::aligned_storage<0x5b0, 16>::type m_worldData;      // +0x000
    hkVector4f m_gravity;                                   // +0x5b0
    std::aligned_storage<0xd0, 16>::type m_worldData5c0;    // +0x5c0
    hknpThreadSafetyCheck m_threadSafetyCheck;              // +0x690
};

// src: PC_PDB_2019 hknpBSWorld  (bshavok/bhkworld.h)
class hknpBSWorld : public hknpWorld
{
public:
    void applyBodyImpulseAt(hknpBodyId aBodyId, const hkVector4f& arImpulse,
                            const hkVector4f& arPoint);             // 0x141d6d1e0
};

class bhkNPCollisionObject;

// The world of the body, marked for write while it is accessed, and the marks taken off it again.
hknpBSWorld* FUN_141d7f860(const bhkNPCollisionObject* apObject);
hknpBSWorld* FUN_141d7f880(bhkNPCollisionObject* apObject);
void FUN_141d6d890(hknpBSWorld* apWorld);
void FUN_141d6d8b0(hknpBSWorld* apWorld);
void FUN_141d6d8f0(hknpBSWorld* apWorld);

// src: PC_PDB_2019 bhkNPCollisionObject  (bshavok/bhknpcollisionobject.h)
class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& arBody);    // 0x141d7f270

    hknpBodyId GetBodyId() const;                                   // 0x141d7f7c0
    const hknpBody* GetBody() const;                                // 0x141d7f660
    float GetMass() const;                                          // 0x141d803e0
    bool GetCenterOfMassInWorld(hkVector4f& arLocation) const;      // 0x141d807d0
};

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);    // 0x141d8ce70
}

namespace TESHavokUtilities
{
    void SetNonSelfDamagingThrownObject(bhkNPCollisionObject* apObject,
                                        unsigned int auiFormID);    // 0x14063c280
}

// The scale between the game's units and Havok's, in every component (the fourth component of a
// Havok vector is cleared), and the scale of one Havok unit in game units.
extern const __m128 DAT_145a594c0;
extern const __m128 DAT_145a594d0;
extern const float DAT_14374dd30;

// A game vector in Havok space, and a Havok vector in game space.
inline __m128 ToHavok(const __m128& arVector)
{
    return _mm_and_ps(_mm_mul_ps(arVector, DAT_145a594d0), DirectX::g_XMMask3.v);
}

inline __m128 ToGame(const __m128& arVector)
{
    return _mm_mul_ps(arVector, DAT_145a594c0);
}

// The magnitude of an axis-aligned vector: the components are combined, and only one of them is
// ever set.
inline float HorizontalOr(const __m128& arVector)
{
    __m128 kCombined =
        _mm_or_ps(_mm_shuffle_ps(arVector, arVector, _MM_SHUFFLE(1, 0, 3, 2)), arVector);
    kCombined = _mm_or_ps(_mm_shuffle_ps(kCombined, kCombined, _MM_SHUFFLE(2, 3, 0, 1)), kCombined);
    return _mm_cvtss_f32(kCombined);
}

// The physics step the world is in, when this thread is the one stepping it: the world cannot be
// marked for write again while it is.
extern __declspec(thread) bool DAT_146a8d539;

// The world an impulse is applied in: the mark the access took is lifted again when the impulse
// has been applied.
class bhkWorldImpulseAccess
{
public:
    enum MARK
    {
        MARK_READ = 0,
        MARK_WRITE = 1,
        MARK_NONE = 2
    };

    bhkWorldImpulseAccess(bhkNPCollisionObject* apObject)
    {
        pWorld = FUN_141d7f880(apObject);
        eMark = MARK_WRITE;
        if (!DAT_146a8d539)
        {
            if (pWorld)
                FUN_141d6d890(pWorld);
        }
        else
        {
            pWorld = 0;
            eMark = MARK_NONE;
        }
    }

    ~bhkWorldImpulseAccess()
    {
        if (pWorld)
        {
            if (eMark == MARK_READ)
                FUN_141d6d8f0(pWorld);
            else
                FUN_141d6d8b0(pWorld);
        }
    }

    hknpBSWorld* pWorld;
    MARK eMark;

private:
    bhkWorldImpulseAccess(const bhkWorldImpulseAccess&);
};

// src: PC_PDB_2019 BSPathingLocation  (bspathfinding/bspathinglocation.h)
class BSNavmeshInfo;
class BSPathingCell;

class BSPathingLocation
{
public:
    BSPathingLocation();                                // 0x142488da0
    ~BSPathingLocation();                               // 0x1424891c0

    NiPoint3 Location;                                  // +0x00
    const BSNavmeshInfo* pNavMesh;                      // +0x10
    const void* pNavMeshes;                             // +0x18
    BSPathingCell* pCell;                               // +0x20
    unsigned short usTriangle;                          // +0x28
    unsigned char uiFlags;                              // +0x2a
    unsigned char uiClientData;                         // +0x2b

private:
    BSPathingLocation(const BSPathingLocation&);
};

// src: PC_PDB_2019 BSPathingGoal  (bspathfinding/bspathinggoal.h)
class BSPathingGoal
{
public:
    void SetPointToFace(const NiPoint3& arPoint, float afAngle);    // 0x142503940

    std::aligned_storage<0x28, 8>::type GoalData;       // +0x00
};

class BSPathingRequest
{
public:
    std::aligned_storage<0x48, 8>::type RequestData;    // +0x00
    BSPathingGoal kGoal;                                // +0x48
};

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public NiRefObject
{
public:
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    virtual bool GetPathDistance(float& arfDistance) const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void Update();
    virtual void Unk_006();
    virtual void Unk_007();
    virtual void Unk_008();
    virtual void GetGoalDestination(BSPathingLocation& arDestination);
    virtual void Unk_010();
    virtual void Unk_011();
    virtual void Unk_012();
    virtual void Unk_013();
    virtual void Unk_014();
    virtual void Unk_015();
    virtual void Unk_016();
    virtual BSPathingRequest* QPathingRequest();

    unsigned int uiRequestID;                           // +0x010
    int eState;                                // +0x014
    bool IsActive() const { return eState >= 1 && eState <= 4; }
    bool IsFailed() const { return eState == 6; }
    unsigned int eSearchState;                          // +0x018
};

// src: PC_PDB_2019 ActionInput  (shared/misc/bgsactiondata.h)
class BGSAction;

class ActionInput
{
public:
    struct Data
    {
        Data(float afData) { memset(this, 0, sizeof(*this)); fData = afData; }

        union
        {
            float fData;
            int iData;
            unsigned int uiData;
        };
    };
};

// src: PC_PDB_2019 CombatAnimation  (game/ai/combat/combatanimation.h)
class CombatAnimation
{
public:
    enum ANIM
    {
        kFlipDynamicObject = 27
    };

    CombatAnimation(Actor* apActor, ANIM aeAnim, ActionInput::Data aData);  // 0x140ff9600
    ~CombatAnimation();                                                     // 0x140863280

    bool Check();                                                           // 0x140ff98b0
    bool Execute();                                                         // 0x140ff98d0
    bool GetEventData(const BSFixedString& arEventName, float& arfValue);    // 0x140ff9b40

    std::aligned_storage<0x88, 8>::type AnimData;       // +0x00

private:
    CombatAnimation(const CombatAnimation&);
};

// The angle between two headings, and a random value in a range.
float GetAngleDelta(float afAngle1, float afAngle2);                        // 0x1406c7d90

namespace BSRandom
{
    float Float(float afMin, float afMax);                                  // 0x141b12e50
}

class CombatActorContext
{
public:
    std::aligned_storage<0x68, 8>::type ContextData;        // +0x000
    ActorHandle hAttacker;                                  // +0x068
    ActorHandle hTarget;                                    // +0x06c
    std::aligned_storage<0x108, 8>::type ContextData070;    // +0x070
    Actor* pCachedAttacker;                                 // +0x178
    Actor* pCachedTarget;                                   // +0x180
};

class CombatBehaviorContextData
{
public:
    std::aligned_storage<0x68, 8>::type BehaviorData;       // +0x000
    CombatActorContext* pActorContext;                      // +0x068
};

// src: PC_PDB_2019 0x1410c7be0
class CombatBehaviorThread
{
public:
    void SetFailed(bool abFailed);                          // 0x1410c7fd0
    void Ascend();                                          // 0x1410c7be0

    std::aligned_storage<0x158, 8>::type ThreadData;        // +0x000
    CombatBehaviorContextData* pContextData;                // +0x158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// The null actor handle, the current AI time, the lowest value a timer that is not running has,
// the degrees to radians scale and one degree in radians.
extern const ActorHandle DAT_1438cce04;
extern const float DAT_145ac7a08;
extern const float DAT_142c4b1f4;
extern const float DAT_14374dcfc;
extern const float DAT_145a593f8;

// The impulse the flip gives the object, the speed the throw starts with, the lowest upward speed
// the throw may have, half the fall of the throw, the damage the thrown object takes, the time the
// flip and the throw are given, the time the path is rechecked after, the angle the object may be
// off the path by, the angle the goal is pointed at the target with, the time before another flip,
// and the time a flip animation without one of its own is given.
extern SettingT<GameSettingCollection> DAT_14371ffb0;  // a game setting
extern SettingT<GameSettingCollection> DAT_14371ff68;  // a game setting
extern SettingT<GameSettingCollection> DAT_14371fed8;  // a game setting
extern SettingT<GameSettingCollection> DAT_14371ff80;  // a game setting
extern SettingT<GameSettingCollection> DAT_14371ff98;  // a game setting
extern SettingT<GameSettingCollection> DAT_14371ff50;  // a game setting
extern SettingT<GameSettingCollection> DAT_14371fec0;  // a game setting
extern SettingT<GameSettingCollection> DAT_14371c2e8;  // a game setting
extern SettingT<GameSettingCollection> DAT_14371ff20;  // a game setting
extern SettingT<GameSettingCollection> DAT_14371ff38;  // a game setting
extern const float DAT_142d0c4d8;

// The animation event the flip's duration is read from.
extern const BSFixedString DAT_1458d50a8;

class CombatAimController;
class CombatTargetLocation;
class CombatTrackTargetAimController;
class CombatActorHitEvent;
class CombatMeleeAttackEvent;
class CombatNonSupportContactEvent;
class CombatBehaviorAction;

template <class TContext>
class CombatBehaviorContext
{
};

template <class TSink, class TEvent>
class CombatBehaviorEventSink
{
};

class AITimeStamp
{
public:
    float fTimeStamp;
};

// A timer that is started once and finishes when its interval has run out; a timer that was never
// started has no interval at all.
class AITimer
{
public:
    bool IsRunning() const { return DAT_142c4b1f4 < fTargetTime; }
    bool IsFinished() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }

    void Start(float afTargetTime)
    {
        fStartTime = DAT_145ac7a08;
        fTargetTime = afTargetTime;
    }

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 CombatBehaviorContextCloseMovement
// (game/ai/combat/combatbehaviorclosemovement.h)
class CombatBehaviorContextCloseMovement :
    public CombatBehaviorContext<CombatBehaviorContextCloseMovement>
{
public:
    NiPointer<CombatTrackTargetAimController> spAimController;      // +0x000
    NiPointer<CombatTargetLocation> spTargetLocation;               // +0x008
};

class CombatProblematicTargets
{
public:
    unsigned long long Targets000;
    unsigned long long Targets008;
    unsigned long long Targets010;
};

// src: PC_PDB_2019 CombatBehaviorContextChargingMovement
// (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorContextChargingMovement :
    public CombatBehaviorContextCloseMovement,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatMeleeAttackEvent>
{
public:
    bool CheckMoveTarget() const;                                   // 0x140848320
    void AddProblematicFlipThrowTarget(ObjectRefHandle ahTarget);    // 0x1408486c0

    NiPointer<CombatTargetLocation> spChargeTargetLocation;         // +0x018
    ActorHandle hMoveTarget;                                        // +0x020
    NiPointer<Actor> spPriorityTarget;                              // +0x028
    AITimeStamp AllowFlipDynamicObject;                             // +0x030
    AITimeStamp AllowRecheckNearDynamicObject;                      // +0x034
    AITimeStamp AllowAOEAttack;                                     // +0x038
    AITimeStamp AllowSideswipe;                                     // +0x03c
    AITimeStamp AllowChargeRoar;                                    // +0x040
    AITimeStamp AllowDisengage;                                     // +0x044
    ObjectRefHandle hDynamicObjectThatTargetIsNear;                 // +0x048
    float fTimeInCloseProximityToTarget;                            // +0x04c
    float fTimeNearTargetWithoutHitting;                            // +0x050
    bool bKeepTryingToFlipThrow;                                    // +0x054
    CombatProblematicTargets ProblematicFlipThrowTargets;           // +0x058
};

// An actor named by the context: its cached pointer, and the handle to resolve when there is none.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle<21, 5>::hNull : ahObject)
    {
    }

    T* pObject;                                                  // +00
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;  // +08
};

// An actor held for the length of a behaviour step: the smart pointer that keeps a resolved actor
// alive, and the pointer to use (the resolved one, or the context's cached one).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    operator T*() const { return pObject; }

    NiPointer<T> spObject;  // +00
    T* pObject;             // +08
};

class CombatBehaviorAccessors
{
public:
    static void Fail();                                             // 0x140870280

    static ActorHandle GetAttackerHandle()
    {
        return DAT_146a8c8f0->pContextData->pActorContext->hAttacker;
    }
    static Actor* GetCachedAttacker()
    {
        return DAT_146a8c8f0->pContextData->pActorContext->pCachedAttacker;
    }
    static ActorHandle GetTargetHandle()
    {
        return DAT_146a8c8f0->pContextData->pActorContext->hTarget;
    }
    static Actor* GetCachedTarget()
    {
        return DAT_146a8c8f0->pContextData->pActorContext->pCachedTarget;
    }
    static CombatHandlePtrProxy<Actor> GetAttacker()
    {
        CombatActorContext* const pContext = DAT_146a8c8f0->pContextData->pActorContext;
        return CombatHandlePtrProxy<Actor>(pContext->pCachedAttacker, pContext->hAttacker);
    }
    static CombatHandlePtrProxy<Actor> GetTarget()
    {
        CombatActorContext* const pContext = DAT_146a8c8f0->pContextData->pActorContext;
        return CombatHandlePtrProxy<Actor>(pContext->pCachedTarget, pContext->hTarget);
    }

};

template <class TContext, class TAction>
class CombatBehaviorContextChild
{
public:
    TContext* GetContext() const;                                   // 0x140872590
};

template <class TContext>
class CombatBehaviorContextAction :
    public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

// src: PC_PDB_2019 CombatBehaviorFlipDynamicObject
// (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorFlipDynamicObject :
    public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>,
    public CombatBehaviorEventSink<CombatBehaviorFlipDynamicObject, const CombatNonSupportContactEvent>
{
public:
    enum FLIP_STATE
    {
        FLIP_STATE_FLIP = 0,
        FLIP_STATE_THROW = 1
    };

    void Update();
    void Enter();                                                   // 0x14084c5e0
    void FailAndWaitBeforeRetry(bool abKeepTrying);                 // 0x14084df20
    bool CheckInProximityForFlip() const;                           // 0x14084e000

    NiPointer<CombatPath> spPath;                                   // +0x008
    NiPointer<CombatAimController> spAimController;                 // +0x010
    AITimer fFlipTimer;                                             // +0x018
    AITimeStamp AllowRecheckPath;                                   // +0x020
    ObjectRefHandle hRefToFlip;                                     // +0x024
    FLIP_STATE ePhase;                                              // +0x028
    NiPoint3A FlipPoint;                                            // +0x030
};

// src: PC_PDB_2019 0x14084d300
void CombatBehaviorFlipDynamicObject::Update()
{

    CombatHandlePtr<Actor> spattacker(CombatBehaviorAccessors::GetAttacker());
    CombatHandlePtr<Actor> sptarget(CombatBehaviorAccessors::GetTarget());

    if (!spattacker.pObject || spattacker.pObject->GetMobilityCrippled())
    {
        CombatBehaviorThread* const pThread = DAT_146a8c8f0;
        pThread->SetFailed(true);
        pThread->Ascend();
        return;
    }

    if (fFlipTimer.IsRunning())
    {
        if (!fFlipTimer.IsFinished())
            return;

        NiPointer<TESObjectREFR> sprefToFlip;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRefToFlip,
                                                                                       sprefToFlip);
        if (sptarget.pObject)
        {
            if (!sprefToFlip)
                return;
            NiAVObject* const p3D = sprefToFlip->Get3D();
            bhkNPCollisionObject* const pObstacle = p3D ? bhkUtilFunctions::FindFirstCollisionObject(p3D) : 0;
            const hknpBody* const pBody = (pObstacle && pObstacle->GetBodyId().IsValid()) ? pObstacle->GetBody() : 0;
            if (pBody && (pBody->m_flags & 5) == 0)
            {
        const float fMass = pObstacle->GetMass();
        hkVector4f rbLoc;
        pObstacle->GetCenterOfMassInWorld(rbLoc);
        const AlignedPoint3A kCenterOfMass = ToGame(rbLoc.m_quad);

        switch (ePhase)
        {
        case FLIP_STATE_THROW:
            {
                AlignedPoint3A delta = sptarget.pObject->Location - kCenterOfMass;
                AlignedPoint3A impulse = delta;
                const float fThrowSpeed = DAT_14371ff68.Float();
                const float fThrowImpulse =  fThrowSpeed * fMass ;
                float fGravity = 0.0f;
                if ( pBody->m_userData != 0 )
                {
                    hknpBSWorld* const pWorld =
                        FUN_141d7f860(bhkNPCollisionObject::Getbhk(*pBody));
                    pWorld->CheckReadAccess();
                    fGravity = pWorld->m_gravity.getComponent(2).getReal() *
                               DAT_14374dd30;
                }

                fGravity = -0.5f * fGravity;
                const float fFall = -delta.z;  // taken before the horizontal part is zeroed
                delta.z = 0.0f;
                const float fFlight = delta.Unitize() / fThrowSpeed;
                impulse = delta * fThrowImpulse;
                fGravity = fGravity * fFlight - fFall / fFlight;
                if (!( fGravity > DAT_14371fed8.Float() ))
                    fGravity = DAT_14371fed8.Float();
                impulse.z =  fGravity * fMass ;

                AlignedPoint3A centerMassToAttacker = spattacker.pObject->Location - kCenterOfMass;
                centerMassToAttacker.z = 0.0f;
                float fOffset = centerMassToAttacker.Unitize();
                const float fBoundSize = FUN_1404083b0(sprefToFlip);
                if (!( fOffset < fBoundSize ))
                    fOffset = fBoundSize;

                const AlignedPoint3A impulsePoint =
                    centerMassToAttacker * ( fOffset * 0.5f ) + kCenterOfMass;
                hkVector4f impulseHk;
                impulseHk.m_quad = ToHavok(impulse);
                hkVector4f impulsePointHk;
                impulsePointHk.m_quad = ToHavok(impulsePoint);

                const bhkWorldImpulseAccess kAccess(pObstacle);  // lifts the write mark again on scope exit
                FUN_141d7f880(pObstacle)->applyBodyImpulseAt(pObstacle->GetBodyId(), impulseHk,
                                                             impulsePointHk);
                TESHavokUtilities::SetNonSelfDamagingThrownObject(pObstacle,
                                                                  spattacker.pObject->iFormID);
                sprefToFlip->DamageObject(DAT_14371ff80.Float(), false);

                NiPointer<TESObjectREFR> spattackerPtr(spattacker.pObject);
                TESObjectREFR_Events::SendHit(sprefToFlip, spattackerPtr,
                                              spattacker.pObject->GetUnarmedWeapon().pObject->GetFormID(),
                                              0, BSFixedString::QEmptyString());
                GetContext()->hDynamicObjectThatTargetIsNear = BSUntypedPointerHandle<21, 5>::hNull;
                GetContext()->bKeepTryingToFlipThrow = false;
                DAT_146a8c8f0->Ascend();
            }
            break;

        case FLIP_STATE_FLIP:
            if (CheckInProximityForFlip())
            {
                AlignedPoint3A impulse;
                impulse.x = 0.0f;
                impulse.y = 0.0f;
                impulse.z =  DAT_14371ffb0.Float() * fMass ;
                hkVector4f impulseHk;
                impulseHk.m_quad = ToHavok(impulse);
                hkVector4f impulsePointHk;
                impulsePointHk.m_quad = ToHavok(kCenterOfMass);
                const bhkWorldImpulseAccess kAccess(pObstacle);  // lifts the write mark again on scope exit
                FUN_141d7f880(pObstacle)->applyBodyImpulseAt(pObstacle->GetBodyId(), impulseHk,
                                                             impulsePointHk);
                TESHavokUtilities::SetNonSelfDamagingThrownObject(pObstacle,
                                                                  spattacker.pObject->iFormID);
                ePhase = FLIP_STATE_THROW;
                fFlipTimer.Start(DAT_14371ff98.Float());
            }
            else
            {
                FailAndWaitBeforeRetry(false);
            }
            break;
        }
            }
            else
            {
                CombatBehaviorAccessors::Fail();
            }
        }
    }
    else
    {
        spPath->Update();

        if (!GetContext()->CheckMoveTarget())
        {
            CombatBehaviorAccessors::Fail();
            return;
        }

        if (spPath->IsFailed())
        {
            GetContext()->AddProblematicFlipThrowTarget(hRefToFlip);
            CombatBehaviorAccessors::Fail();
            return;
        }

        if (spPath->IsActive())
        {
            if ( AllowRecheckPath.fTimeStamp - DAT_145ac7a08 > 0.0f )
                return;
            AllowRecheckPath.fTimeStamp =  DAT_14371ff50.Float() + DAT_145ac7a08 ;

            NiPointer<TESObjectREFR> sprefToFlip;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRefToFlip,
                                                                                           sprefToFlip);
            TESObjectREFR* const pObstacle = sprefToFlip;
            if (pObstacle)
            {
                BSPathingLocation rbLoc;
                spPath->GetGoalDestination(rbLoc);
                const AlignedPoint3A obstacle = pObstacle->Location;
                const AlignedPoint3A destination = rbLoc.Location;
                AlignedPoint3A destinationToObstacle = obstacle - destination;
                AlignedPoint3A obstacleToTarget = sptarget.pObject->Location - obstacle;
                destinationToObstacle.z = 0.0f;
                obstacleToTarget.z = 0.0f;

                if (!((destinationToObstacle.x == 0.0f && destinationToObstacle.y == 0.0f) ||
                    (obstacleToTarget.x == 0.0f && obstacleToTarget.y == 0.0f) ||
                    fabsf(GetAngleDelta(destinationToObstacle.GetZAngleFromVector(),
                                        obstacleToTarget.GetZAngleFromVector())) >
                        DAT_14371fec0.Float() * DAT_14374dcfc))
                {
                    spPath->QPathingRequest()->kGoal.SetPointToFace(sptarget.pObject->Location,
                                                                    DAT_14371c2e8.Float() * DAT_145a593f8);
                }
                else
                {
                    Enter();
                }
            }
            else
            {
                CombatBehaviorAccessors::Fail();
                return;
            }
        }

        else if (!spPath->IsActive() && sptarget.pObject)
        {
            CombatAnimation flipAnim(spattacker.pObject, CombatAnimation::kFlipDynamicObject,
                                     ActionInput::Data(0.0f));
            float ftime = 0.0f;
            if (flipAnim.Check() && flipAnim.GetEventData(DAT_1458d50a8, ftime) &&
                CheckInProximityForFlip())
            {
                if (ftime <= 0.0f)
                    ftime = DAT_142d0c4d8;
                flipAnim.Execute();
                fFlipTimer.Start(ftime);
                GetContext()->AllowFlipDynamicObject.fTimeStamp =
                    BSRandom::Float(DAT_14371ff20.Float(), DAT_14371ff38.Float()) + DAT_145ac7a08;
            }
            else
            {
                GetContext()->AddProblematicFlipThrowTarget(hRefToFlip);
                CombatBehaviorAccessors::Fail();
            }
        }
    }
}
}   // namespace f4m_14084d300
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
