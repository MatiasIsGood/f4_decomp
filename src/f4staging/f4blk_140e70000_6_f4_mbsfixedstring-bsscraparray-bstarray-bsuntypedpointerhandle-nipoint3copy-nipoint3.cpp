// src/f4staging/f4blk_140e70000_6_f4_mbsfixedstring-bsscraparray-bstarray-bsuntypedpointerhandle-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <DirectXMath.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>
#include "NiPointer.h"

// @f4 0x140e76110
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140e76110 {
// src: PC_PDB_2019 0x140e76110 (function name, parameter and the locals)
// src: PDB 1.10.155 (class, struct, member, method, enumeration, virtual slot and parameter names and layouts of the stand-in types; untouched ranges are gaps named by their offset)
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESPackage;
class TESObjectCELL;
class TESWorldSpace;
class Actor;
class AIProcess;
class TESRace;
class NiAVObject;
class NiNode;
class BGSKeyword;
class bhkCharacterController;
struct PACKAGE_DATA;
class TESPackageData;
template <class T, int I> class BSTSmallArray;

// src: PDB 1.10.155 (enumeration)
enum SEX
{
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2
};

// src: PDB 1.10.155 (the enumerator used here)
enum ENUM_FORM_ID
{
    ACHR_ID = 0x41
};

// src: PDB 1.10.155 (the enumerator used here)
enum PTYPE
{
    PTYPE_FOLLOW = 1
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer, the dereference, getPtr, Acquire and Release)
// src: PDB 1.10.155 (members, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) static_cast<BSIntrusiveRefCounted*>(static_cast<T*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && static_cast<BSIntrusiveRefCounted*>(static_cast<T*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor and the assignment)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        if (arspOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = arspOther.pPtr;
            RefCountPolicy<T>::Acquire(pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

class TBO_InstanceData;

// src: PDB 1.10.155 (base, virtual slots 0 to 18, the size)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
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

    unsigned char unknown00c[0x4];
};

// src: PDB 1.10.155 (class, base, virtual slots 0 to 73, members, GetFormType and its return, the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknown8();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void unknown30();
    virtual void unknown38();
    virtual void unknown40();
    virtual void unknown48();
    virtual void unknown50();
    virtual void unknown58();
    virtual void unknown60();
    virtual void unknown68();
    virtual void unknown70();
    virtual void unknown78();
    virtual void unknown80();
    virtual void unknown88();
    virtual void unknown90();
    virtual void unknown98();
    virtual void unknowna0();
    virtual void unknowna8();
    virtual void unknownb0();
    virtual void unknownb8();
    virtual void unknownc0();
    virtual void unknownc8();
    virtual void unknownd0();
    virtual void unknownd8();
    virtual void unknowne0();
    virtual void unknowne8();
    virtual bool IsHeadingMarker() const;
    virtual void unknownf8();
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
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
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

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

    unsigned char unknown008[0x8];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char unknown01b[0x5];
};

// src: PDB 1.10.155 (base, the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    unsigned char unknown020[0x48];
};

// src: PDB 1.10.155 (the class, the size, 0xe8)
class TESObjectSTAT : public TESBoundObject
{
public:
    unsigned char unknown068[0x80];
};

// src: PC_PDB_2019 (NiPoint3A, 16 bytes). A private stand-in: the shared header's class is not 16-byte aligned, and this
// function's point locals sit on 16-byte boundaries and are read with aligned moves. The member bodies are the shared
// header's (each the body of its kept copy); the addition has no kept copy; it loads both
// operands (with the subtraction's form the compiler folds the left operand into the add, which the game does not).
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }                                    // proven body, kept copy 0x14000a1b0
    NiPoint3A(const __m128& kV) { *reinterpret_cast<__m128*>(this) = kV; }                             // proven body, kept copy 0x14000a190
    operator __m128() const { return *reinterpret_cast<const __m128*>(this); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }        // proven body, kept copy 0x140010ea0
    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&pt.x))); }

    unsigned char pad_000c[0x4];
};

// src: PDB 1.10.155 (members, the size, 0x30)
struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
    unsigned char unknown028[0x8];
};

class TESContainer;

// src: PDB 1.10.155 (class template, nested Entry: members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        unsigned char unknown004[0x4];
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class HandleManager;

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155): the handle table, one instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); the body of the game's non-const overload copy 0x14000ab60, which also clears a stale handle
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<class TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<class TESObjectREFR>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<class TESObjectREFR*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) ||
                static_cast<BSHandleRefObject*>(static_cast<class TESObjectREFR*>(spSmartPointerOut.getPtr()))->m_uiRefCount >> 11 != uiEntryIndex)
            {
                spSmartPointerOut = 0;
                aHandle.iBits = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor with the handle)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<class TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<class TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        Manager::GetSmartPointer(arHandle, *this);
    }
};

// src: PDB 1.10.155 (members, the constructors)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};


// src: PDB 1.10.155 (class, virtual slots 0 to 2, the size)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
    virtual void unknown010();
};

// src: PDB 1.10.155 (the event sink bases occupy the range)
class TESObjectREFRBases01
{
public:
    virtual ~TESObjectREFRBases01();

    unsigned char unknown008[0x18];
};

// src: PDB 1.10.155 (class, base, virtual slots 74 to 197, members, the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public TESObjectREFRBases01, public IKeywordFormBase
{
public:
    virtual ~TESObjectREFR();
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
    virtual NiAVObject* Get3D() const;
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual TESRace* GetVisualsRace() const;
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

private:
    static TESObjectREFR* pPlayerRefr;
public:
    static TESObjectREFR* GetPlayerReference() { return pPlayerRefr; }
    bool HasObjectId(unsigned int aId, bool abSkipRefHandleCheck) const;
    float GetScale() const;
    bool WornHasKeyword(BGSKeyword* apKeyword) const;
    // TESObjectREFR::HasContainer (src: PDB 1.10.155): the shared map has no name at this address.
    TESContainer* FUN_1404011f0() const;

    unsigned char unknown058[0x60];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    unsigned char unknown0f0[0x20];
};

// src: PDB 1.10.155 (class, bases, virtual slots 198 to 235, members, the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    virtual ~Actor();
    virtual void unknown630();
    virtual float GetHeading() const;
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
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();

    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DropObject(const BGSObjectInstance& arObject, BSTSmallArray<unsigned int, 4>* apArray, int aiNumber, const NiPoint3* apPoint, const NiPoint3* apRotate);

    TESBoundObject* GetObjectBeingEscorted(unsigned int* apuiRefID);
    // Actor::IsPathingComplete (src: PDB 1.10.155): the shared map has no name at this address.
    bool FUN_140daf7c0() const;
    TESPackage* GetCurrentPackage() const;
    SEX GetAnimationSex() const;
    bhkCharacterController* GetCharController() const;
    void InitiateClearPowerArmorExit();
    void PutItemInReference(TESBoundObject* apObject, TESObjectREFR* apRef, int aiNumber, unsigned int auiID);

    unsigned char unknown110[0x1f0];
    AIProcess* pCurrentProcess;
    unsigned char unknown308[0x110];
    TESRace* pRace;
};

// src: PDB 1.10.155 (class, base, member, the size, 0xf0)
class TESObjectCELL : public TESForm
{
public:
    unsigned char unknown020[0x20];
    unsigned short sCellFlags;
    unsigned char unknown042[0xae];
};

// src: PDB 1.10.155 (members, the size, 0xc)
struct PACKAGE_DATA
{
    unsigned int iPackFlags;
    char cPackType;
    char cInterruptOverrideType;
    unsigned char ucMaxSpeed;
    unsigned short iFOBehaviorFlags;
    unsigned short iPackageSpecificFlags;
};

// src: PDB 1.10.155 (members, GetLocReference and its return)
class PackageLocation
{
public:
    TESObjectREFR* GetLocReference() const;

    unsigned char unknown000[0x20];
};

// src: PDB 1.10.155 (members, GetTargValue and its return, the size, 0x18)
class PackageTarget
{
public:
    int GetTargValue() const;

    unsigned char unknown000[0x18];
};

// src: PDB 1.10.155 (class, base, virtual slots 74 to 78, members, the size, 0xc8)
class TESPackage : public TESForm
{
public:
    virtual ~TESPackage();
    virtual bool IsActorAtLocation(Actor* apActor, bool bignoredistance, float afExtraRadius, bool bInfurniture);
    virtual bool IsActorAtSecondLocation(Actor* apMobileObject, Actor* apPackageowner, bool bignoredistance, float afOtherRadius, bool bInfurniture);
    virtual bool IsActorAtRefTarget(Actor* apMobileObject, int aiExtraRadius);
    virtual bool IsTargetAtLocation(Actor* apActor, int aiExtraRadius);
    virtual bool IsPackageOwner(Actor* apActor);

    bool GetIsCreated() const;
    PTYPE GetPackType() const { return static_cast<PTYPE>(PackData.cPackType); }
    int GetInitialTargetCount();
    bool IsInterruptPackage();
    const NiPoint3 GetLocationCoord(Actor* apActor);
    TESWorldSpace* GetLocationWorld(Actor* apActor);
    // TESPackage::GetLocationCell (src: PDB 1.10.155): the shared map has no name at this address.
    TESObjectCELL* FUN_14071a3c0(Actor* apActor);

    PACKAGE_DATA PackData;
    unsigned char unknown02c[0x4];
    TESPackageData* pPackData;
    PackageLocation* pPackLoc;
    PackageTarget* pPackTarg;
    unsigned char unknown048[0x80];
};

// src: PDB 1.10.155 (member, the size, 0x30)
class ActorPackage
{
public:
    unsigned char unknown000[0x8];
    TESPackage* pPackage;
    unsigned char unknown010[0x20];
};

class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;

// src: PDB 1.10.155 (class, members, the size, 0xe8)
class AIProcess
{
public:
    // AIProcess::GetPackageThatIsRunning (src: PDB 1.10.155): the shared map has no name at this address.
    TESPackage* FUN_140e2a710();
    bool SetTargetForPackage(Actor* apActor);
    void AddToProcedureIndexRunning(Actor* apActor, int ainumb);
    void SetProcedureIndexRunning(int ainumb);
    void ClearCurrentPackage(Actor& arActor);
    bool CheckforNewPackage(Actor* apActor, bool abFlag);
    bool SetupPathFinding(Actor* apActor, const NiPoint3& arCoord, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace);
    void ProcessEscort_MiddleHigh(Actor* apActor);
    bool CalculateMountPosition(Actor& arRider, Actor& arMount, float fXOffset, float fYOffset, float fZOffset);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    unsigned char unknown048[0x74];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericLocation;
    unsigned char unknown0c4[0x24];
};


// src: PDB 1.10.155 (members, the size, 0x100)
struct RACE_DATA
{
    unsigned char unknown000[0x5c];
    NiPoint3 MountOffset;
    unsigned char unknown068[0x98];
};

// src: PDB 1.10.155 (class, base, members, the size, 0x6d8)
class TESRace : public TESForm
{
public:
    unsigned char unknown020[0x160];
    RACE_DATA Data;
    unsigned char unknown280[0x458];
};

// src: PDB 1.10.155 (class, members fPitchAngle and fRollAngle, the size, 0x450)
class bhkCharacterController
{
public:
    unsigned char unknown000[0x334];
    float fPitchAngle;
    float fRollAngle;
    unsigned char unknown33c[0x114];
};

// src: PC_PDB_2019 (NiPoint4 layout and its vector accessors; a private stand-in because the shared header has no accessors)
class __declspec(align(16)) NiPoint4
{
public:
    struct NiPoint4Struct { float x, y, z, w; };
    union
    {
        NiPoint4Struct v;
        float m_pt[4];
    };
    __m128 QXMVector() const { return _mm_load_ps(m_pt); }   // proven body, kept copy 0x14000b0a0
    void SetXMVector(const __m128& arVector) { _mm_store_ps(m_pt, arVector); }   // proven body, kept copy 0x14000b180
};

class NiMatrix3;
inline __m128 NiMatrix3ApplyToV4(const NiMatrix3& arM, const __m128& aV);

// src: PDB 1.10.155 (members, the constructors, FromEulerAnglesZXY and ToEulerAnglesZXY with their parameters, the size, 0x30)
class NiMatrix3
{
public:
    NiMatrix3() {}

    __m128 QXMCol(unsigned int auiIndex) const { return m_pEntry[auiIndex].QXMVector(); }   // proven body, kept copy 0x14000b080
    void SetXMCol(unsigned int auiIndex, const __m128& arRow) { m_pEntry[auiIndex].SetXMVector(arRow); }   // proven body, kept copy 0x14000b170
    void XMStore(const DirectX::XMMATRIX& arSource)   // proven body, kept copy 0x14018a2e0
    {
        SetXMCol(0, arSource.r[0]);
        SetXMCol(1, arSource.r[1]);
        SetXMCol(2, arSource.r[2]);
    }
    void FromEulerAnglesZXY(float fZAngle, float fXAngle, float fYAngle);
    NiPoint3A operator*(const NiPoint3A& pt) const { return NiPoint3A(NiMatrix3ApplyToV4(*this, pt)); }   // proven body, kept copy 0x1402a06b0
    bool ToEulerAnglesZXY(float& rfZAngle, float& rfXAngle, float& rfYAngle) const;

    NiPoint4 m_pEntry[3];
};

// proven body, kept copy 0x1402a1820
inline __m128 NiMatrix3ApplyToV4(const NiMatrix3& arM, const __m128& aV)
{
    using namespace DirectX;
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatX(aV), arM.QXMCol(0)), _mm_mul_ps(XMVectorSplatY(aV), arM.QXMCol(1))),
                      _mm_mul_ps(XMVectorSplatZ(aV), arM.QXMCol(2)));
}

// src: PDB 1.10.155 (members, the constructors, FromEulerAnglesXYZ and ToRotation with their parameters, the size, 0x10)
class NiQuaternion
{
public:
    NiQuaternion() {}
    NiQuaternion(float fW, float fX, float fY, float fZ) : m_fW(fW), m_fX(fX), m_fY(fY), m_fZ(fZ) {}

    void FromEulerAnglesXYZ(float fXAngle, float fYAngle, float fZAngle);
    void ToRotation(NiMatrix3& arRotation) const;

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PDB 1.10.155 (class, members, Invert, the multiplication and the size, 0x40)
class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}

    __m128 QTranslateScale() const { return _mm_load_ps(&m_Translate.x); }   // proven body, kept copy 0x14000b060
    void SetTranslateScale(const __m128& aXM) { _mm_store_ps(&m_Translate.x, aXM); }   // proven body, kept copy 0x14000b160
    // Q14: writes the three rows, then scale 1.0f as the default constructor does, then
    // one 16-byte translate-and-scale move. With the constant store anywhere else the last move takes another register.
    NiTransform(const NiTransform& arOther) : m_Rotate(arOther.m_Rotate), m_fScale(1.0f) { SetTranslateScale(arOther.QTranslateScale()); }
    NiTransform operator*(const NiTransform& arOther) const;
    // Q14: matches kept copy 0x14000ae10; translate-and-scale load placed inside transpose
    void Invert(NiTransform& arDest) const
    {
    using namespace DirectX;
    XMMATRIX kM;
    kM.r[0] = m_Rotate.QXMCol(0);
    kM.r[1] = m_Rotate.QXMCol(1);
    kM.r[2] = m_Rotate.QXMCol(2);
    kM.r[3] = g_XMIdentityR3;
    __m128 kT0 = _mm_shuffle_ps(kM.r[0], kM.r[1], 0x44);
    __m128 kT2 = _mm_shuffle_ps(kM.r[0], kM.r[1], 0xEE);
    __m128 kT1 = _mm_shuffle_ps(kM.r[2], kM.r[3], 0x44);
    __m128 kTS = QTranslateScale();
    __m128 kT3 = _mm_shuffle_ps(kM.r[2], kM.r[3], 0xEE);
    kM.r[0] = _mm_shuffle_ps(kT0, kT1, 0x88);
    kM.r[1] = _mm_shuffle_ps(kT0, kT1, 0xDD);
    kM.r[2] = _mm_shuffle_ps(kT2, kT3, 0x88);
    __m128 kInvScale = XMVectorReciprocal(XMVectorSplatW(kTS));
    __m128 kNeg = XMVectorNegate(kTS);
    __m128 kT = _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatX(kNeg), kM.r[0]), _mm_mul_ps(XMVectorSplatY(kNeg), kM.r[1])), _mm_mul_ps(XMVectorSplatZ(kNeg), kM.r[2]));
    kT = _mm_mul_ps(kT, kInvScale);
    kT = _mm_shuffle_ps(kT, kT, 0x27); kT = _mm_move_ss(kT, kInvScale); kT = _mm_shuffle_ps(kT, kT, 0x27);
    arDest.m_Rotate.XMStore(kM);
    arDest.SetTranslateScale(kT);
    }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PC_PDB_2019 (NiTransform::operator*, out of line at 0x1401a0d00; the PDB files that copy under BGSInteractionUtils.obj,
// a COMDAT, so it is an inline function of the engine's NiTransform header and its body is visible in this unit too).
// Q14: the body is here only because the engine header has it: with the body in the unit the compiler knows the call reads and
// writes only through its arguments, so the loads of idleXForm in the inlined Invert get no dependence on the call, and the
// rows are loaded in the original's order (the third row before the first). The call stays out of line. The body computes the
// product as 0x1401a0d00 does (rows, then translate-and-scale with the mask and the scale lane) but is not byte-proven against
// that copy (327 bytes against 328); only what it reads and writes matters to this function.
inline NiTransform NiTransform::operator*(const NiTransform& xform) const
{
    using namespace DirectX;
    NiTransform kRes;
    __m128 o0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatY(xform.m_Rotate.QXMCol(0)), m_Rotate.QXMCol(1)), _mm_mul_ps(XMVectorSplatX(xform.m_Rotate.QXMCol(0)), m_Rotate.QXMCol(0))), _mm_mul_ps(XMVectorSplatZ(xform.m_Rotate.QXMCol(0)), m_Rotate.QXMCol(2)));
    __m128 o1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatY(xform.m_Rotate.QXMCol(1)), m_Rotate.QXMCol(1)), _mm_mul_ps(XMVectorSplatX(xform.m_Rotate.QXMCol(1)), m_Rotate.QXMCol(0))), _mm_mul_ps(XMVectorSplatZ(xform.m_Rotate.QXMCol(1)), m_Rotate.QXMCol(2)));
    __m128 o2 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatY(xform.m_Rotate.QXMCol(2)), m_Rotate.QXMCol(1)), _mm_mul_ps(XMVectorSplatX(xform.m_Rotate.QXMCol(2)), m_Rotate.QXMCol(0))), _mm_mul_ps(XMVectorSplatZ(xform.m_Rotate.QXMCol(2)), m_Rotate.QXMCol(2)));
    const __m128 xt = xform.QTranslateScale();
    __m128 ot = _mm_or_ps(_mm_and_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatY(xt), m_Rotate.QXMCol(1)), _mm_mul_ps(XMVectorSplatX(xt), m_Rotate.QXMCol(0))), _mm_mul_ps(XMVectorSplatZ(xt), m_Rotate.QXMCol(2))), g_XMMask3), _mm_and_ps(xt, g_XMMaskW));
    ot = _mm_add_ps(_mm_mul_ps(ot, XMVectorSplatW(QTranslateScale())), _mm_and_ps(QTranslateScale(), g_XMMask3));
    kRes.m_Rotate.SetXMCol(0, o0);
    kRes.m_Rotate.SetXMCol(1, o1);
    kRes.m_Rotate.SetXMCol(2, o2);
    kRes.SetTranslateScale(ot);
    return kRes;
}

// src: PDB 1.10.155 (class, base, member m_kLocal, the size, 0x120)
class NiAVObject
{
public:
    virtual ~NiAVObject();

    unsigned char unknown008[0x68];
    NiTransform m_kLocal;
    unsigned char unknown0b0[0x70];
};

// src: PDB 1.10.155 (class, base, the size, 0x140)
class NiNode : public NiAVObject
{
public:
    unsigned char unknown120[0x20];
};

// src: PDB 1.10.155 (class, members ActorMountPosition at 0xd0 and fFurnitureAngle at 0x418, the size, 0x4c0)
class MiddleHighProcessData
{
public:
    unsigned char unknown000[0xd0];
    NiPoint3 ActorMountPosition;
    unsigned char unknown0dc[0x33c];
    float fFurnitureAngle;
    unsigned char unknown41c[0xa4];
};

// src: PDB 1.10.155 (namespace, member ClipData, the size, 0x20)
namespace AnimationSystemUtils
{
    struct UtilsClipData
    {
        UtilsClipData(const UtilsClipData& arOther);
        ~UtilsClipData();

        unsigned char unknown000[0x20];
    };
}

// src: PDB 1.10.155 (member)
struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};
class PlayerCharacter : public Actor
{
};

class TESRace;
class NiAVObject;
class NiNode;
class BGSKeyword;
class bhkCharacterController;

// The player reference (src: PDB 1.10.155): a .data global the shared map does not name.
extern NiPointer<PlayerCharacter> DAT_145aa4388;
// The escort wait distances (src: PDB 1.10.155): the interior and exterior settings' values, .data globals the shared map does not name.
extern float DAT_14371b000;
extern float DAT_14371afe8;
// The x-marker form (src: PDB 1.10.155): a .data global the shared map does not name.
extern TESObjectSTAT* DAT_1459d6f18;


// src: PDB 1.10.155 (class templates over the kit bases: the constructors, the destructor and Clear; the array with a reserve size, the size, 0x20)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray(unsigned int aiReserveSize) { InitialReserve(aiReserveSize); }
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    unsigned int QSize() const { return size; }

private:
    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BlockAllocator>(this), aiReserveSize, sizeof(T));
    }
};

// src: PDB 1.10.155 (base, the constructor with a reserve size)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(unsigned int auiReserveSize = 0) : BSTArray<T, BSScrapArrayAllocator>(auiReserveSize) {}
};

class TESIdleForm;

namespace InteractionUtils
{
    // src: PDB 1.10.155 (struct, members, the size, 0x38)
    struct InteractionData
    {
        BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
        SubgraphIdentifier Identifier;
        const BSFixedString DynamicAnimationFilename;
        const TESIdleForm& rIdleToPlay;
    };
}

// src: PDB 1.10.155 (struct, members, the constructors, the size)
struct EVENT_COLLECT_FILTER
{
    EVENT_COLLECT_FILTER();
    EVENT_COLLECT_FILTER(unsigned int aiFilter);

    unsigned int AnimationFilter;
    bool bDefaultCheckConditions;
    unsigned char unknown005[0x3];
};

namespace BGSAnimationSubGraphDataSingleton
{
    // src: PDB 1.10.155 (enumeration, the enumerator used here)
    enum Role
    {
        SGR_FURNITURE = 2
    };
}

namespace PowerArmor
{
    // src: PC_PDB_2019 0x1401e2c10
    TESRace* GetPowerArmorRace();
    // PowerArmor::GetPreventCoreStealingKeyword (src: PDB 1.10.155): the shared map has no name at this address.
    BGSKeyword* FUN_1401e2a50();
    // src: PC_PDB_2019 0x1409ccb90
    bool IsExitLocationClear(const Actor& arActor, TESObjectREFR** apppExitRef);
    // src: PC_PDB_2019 0x1409cee60
    void SwitchFromPowerArmorStart(Actor& arActor);
}

namespace InteractionUtils
{
    // src: PC_PDB_2019 0x14019bee0 (the shared map's name for the passenger seat keyword)
    const BGSKeyword* GetPassengerSeatKeyword();
    // src: PC_PDB_2019 0x140199140
    bool CollectInteractionData(const TESRace& arRaceC, const SEX aeSexC, const bool abFirstC,
                                const BGSAnimationSubGraphDataSingleton::Role aeRoleC, const unsigned int auiActionC,
                                const TESObjectREFR* apActionRefrC, const TESObjectREFR& arInteractionRefrC,
                                const EVENT_COLLECT_FILTER* apFilterC, BSScrapArray<InteractionData>& arEntryDataA);
}

namespace AnimationSystemUtils
{
    // src: PC_PDB_2019 0x140801a40
    bool GetAnimationEndpoint(float afScale, const BSScrapArray<UtilsClipData>& arClipData, NiPoint3& arEndPoint,
                              NiPoint3& arEndRotation, float& arfEndTime, NiPoint3& arStartVelocity,
                              NiPoint3& arEndVelocity, NiPoint3& arStartRotationSpeed, NiPoint3& arEndRotationSpeed);
}

// src: PDB 1.10.155 (class, static members with their parameters)
class PassengerInteraction
{
public:
    // src: PC_PDB_2019 0x1409c58e0
    static BGSKeyword* DetermineSeatKeyword(const TESObjectREFR& arRider, const TESObjectREFR& arMount);
    // src: PC_PDB_2019 0x1409c5870
    static BGSKeyword* GetFirstUnoccupiedSeatKeyword(const TESObjectREFR& arMount);
    // src: PC_PDB_2019 0x1409c57b0
    static NiNode* GetAttachNode(NiAVObject* apObject, const BGSKeyword* apKeyword);
};

// src: PDB 1.10.155 (class, static member with its parameter)
class TESFurniture
{
public:
    // src: PC_PDB_2019 0x1403152e0 (the shared map also gives this address another name)
    static bool IsFirstOnly(const TESObjectREFR& arRef);
};


// The mount interaction's spin lock (src: PDB 1.10.155): a .data global the shared map does not name.
extern BSSpinLock DAT_145ac79c8;
// The zero point (src: PDB 1.10.155): the game's NiPoint3 zero constant, a .data global the shared map does not name.
extern NiPoint3 DAT_145c08da0;

// src: PC_PDB_2019 0x140e76110
static_assert(sizeof(NiPoint3A)==16, "aligned point");
static_assert(offsetof(AIProcess,pMiddleHigh)==8, "middle high");
static_assert(offsetof(MiddleHighProcessData,ActorMountPosition)==0xd0, "mount position");
static_assert(offsetof(MiddleHighProcessData,fFurnitureAngle)==0x418, "angle");
static_assert(offsetof(Actor,pRace)==0x418, "race");
static_assert(offsetof(TESRace,Data)+offsetof(RACE_DATA,MountOffset)==0x1dc, "mount offset");
static_assert(offsetof(bhkCharacterController,fPitchAngle)==0x334, "pitch");
static_assert(offsetof(bhkCharacterController,fRollAngle)==0x338, "roll");
static_assert(sizeof(NiTransform)==64, "transform");
bool AIProcess::CalculateMountPosition(Actor& arRider, Actor& arMount, float fXOffset, float fYOffset, float fZOffset)
{
    bool bResult = false;
    if (pMiddleHigh)
    {
        const BGSKeyword* passengerKeyword = InteractionUtils::GetPassengerSeatKeyword();
        if (arMount.HasKeyword(passengerKeyword, 0))
        {
            BGSKeyword* pSeatKeyword = PassengerInteraction::DetermineSeatKeyword(arRider, arMount);
            if (!pSeatKeyword)
                pSeatKeyword = PassengerInteraction::GetFirstUnoccupiedSeatKeyword(arMount);

            NiNode* pAttachNode = 0;
            DAT_145ac79c8.Lock();
            pAttachNode = PassengerInteraction::GetAttachNode(arMount.Get3D(), pSeatKeyword);
            DAT_145ac79c8.Unlock();
            if (pAttachNode)
            {
                BSScrapArray<InteractionUtils::InteractionData> entryData(9);
                EVENT_COLLECT_FILTER filter;
                TESRace* pRace = arRider.GetVisualsRace();
                if (pRace)
                {
                    InteractionUtils::CollectInteractionData(*pRace, arRider.GetAnimationSex(),
                                                             &arRider == TESObjectREFR::GetPlayerReference() && TESFurniture::IsFirstOnly(arMount),
                                                             BGSAnimationSubGraphDataSingleton::SGR_FURNITURE, 0x8a,
                                                             &arRider, arMount, &filter, entryData);
                }

                if (entryData.QSize() > 0)
                {
                    NiPoint3A endPoint(NiPoint3::ZERO);
                    NiPoint3A endRotation(NiPoint3::ZERO);
                    NiPoint3A startVelocity(NiPoint3::ZERO);
                    NiPoint3A endVelocity(NiPoint3::ZERO);
                    NiPoint3A startRotationSpeed(NiPoint3::ZERO);
                    NiPoint3A endRotationSpeed(NiPoint3::ZERO);
                    float fendTime = 0.0f;
                    if (AnimationSystemUtils::GetAnimationEndpoint(arRider.GetScale(), entryData[0].ClipData, endPoint, endRotation,
                                                                   fendTime, startVelocity, endVelocity, startRotationSpeed, endRotationSpeed))
                    {
                        NiTransform idleXForm;
                        idleXForm.m_Translate = endPoint;
                        NiQuaternion quat;
                        quat.FromEulerAnglesXYZ(endRotation.x, endRotation.y, endRotation.z);
                        quat.ToRotation(idleXForm.m_Rotate);
                        idleXForm.m_fScale = 1.0f;
                        NiTransform invIdleXForm;
                        idleXForm.Invert(invIdleXForm);
                        NiTransform attachpoint(pAttachNode->m_kLocal);
                        NiTransform startPointXForm = attachpoint * invIdleXForm;
                        float fangleZ;
                        float fangleX;
                        float fangleY;
                        startPointXForm.m_Rotate.ToEulerAnglesZXY(fangleZ, fangleX, fangleY);
                        pMiddleHigh->ActorMountPosition = startPointXForm.m_Translate;
                        pMiddleHigh->fFurnitureAngle = fangleZ;
                        bResult = true;
                    }
                }
                else if (&arRider != TESObjectREFR::GetPlayerReference())
                {
                    TESRace* pRiderRace = arRider.GetVisualsRace();
                    if (pRiderRace == PowerArmor::GetPowerArmorRace())
                        pRiderRace = arRider.pRace;
                    else
                        pRiderRace = PowerArmor::GetPowerArmorRace();
                    entryData.Clear(true);
                    if (pRiderRace)
                    {
                        InteractionUtils::CollectInteractionData(*pRiderRace, arRider.GetAnimationSex(), false,
                                                                 BGSAnimationSubGraphDataSingleton::SGR_FURNITURE, 0x8a,
                                                                 &arRider, arMount, &filter, entryData);
                    }
                    if (entryData.QSize() > 0 && pRiderRace != PowerArmor::GetPowerArmorRace() &&
                        !arRider.WornHasKeyword(PowerArmor::FUN_1401e2a50()))
                    {
                        if (PowerArmor::IsExitLocationClear(arRider, 0))
                            PowerArmor::SwitchFromPowerArmorStart(arRider);
                        else
                            arRider.InitiateClearPowerArmorExit();
                    }
                }
            }
        }
        else
        {
            NiPoint3A endpoint;
            endpoint.x = fXOffset + arMount.pRace->Data.MountOffset.x;
            endpoint.y = fYOffset + arMount.pRace->Data.MountOffset.y;
            endpoint.z = fZOffset + arMount.pRace->Data.MountOffset.z;
            bhkCharacterController* pController = arMount.GetCharController();
            NiMatrix3 rot;
            rot.FromEulerAnglesZXY(arMount.GetHeading(), pController ? pController->fPitchAngle : 0.0f, pController ? pController->fRollAngle : 0.0f);
            pMiddleHigh->ActorMountPosition = arMount.data.Location + rot * endpoint;
            bResult = true;
        }
    }

    return bResult;
}
}   // namespace f4m_140e76110
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
