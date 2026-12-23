// src/f4staging/f4blk_140330000_b_f4_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "NiPointer.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "MagicTarget.h"
#include <intrin.h>
#include <new>

// @f4 0x14033b860
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14033b860 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// A point in a 16-byte vector; aligned, as the game reads it with aligned moves.
// src: PDB 1.10.155 (NiPoint3A, its constructors and operators)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    explicit NiPoint3A(const __m128& kV) { _mm_store_ps(&x, kV); }
    operator __m128() const { return _mm_load_ps(&x); }   // ours: the aligned load the game does where a point meets a vector operation
    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(*this, pt)); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
};

// A row of a matrix. The shared header lacks the empty constructor, without which the function is 4488 B with 3061 bytes differing.
// src: PDB 1.10.155 (NiPoint4, its members, constructor, Set and operator=)
class __declspec(align(16)) NiPoint4
{
public:
    struct NiPoint4Struct { float x, y, z, w; };

    NiPoint4() {}
    void Set(float afX, float afY, float afZ, float afW) { v.x = afX; v.y = afY; v.z = afZ; v.w = afW; }
    const NiPoint4& operator=(const NiPoint4& arPt) { Set(arPt.v.x, arPt.v.y, arPt.v.z, arPt.v.w); return *this; }

    union
    {
        NiPoint4Struct v;
        float m_pt[4];
    };
};

// The first three lanes of a vector, each spread over a whole vector.
// Q14: a helper of our own, kept for the bytes: 4424 B with it (exact), 4424 B with plain locals for rows 0 and 1 too, 256 bytes differing.
struct Splats
{
    explicit Splats(const __m128& row)
        : x(_mm_shuffle_ps(row, row, 0x00)), y(_mm_shuffle_ps(row, row, 0x55)), z(_mm_shuffle_ps(row, row, 0xaa)) {}

    __m128 x, y, z;
};

// src: PDB 1.10.155 (NiMatrix3, m_pEntry, QXMCol, SetXMCol, Inverse, ToEulerAnglesXYZ and the products)
class NiMatrix3
{
public:
    NiMatrix3() {}
    NiMatrix3(const __m128& col0, const __m128& col1, const __m128& col2)
    {
        SetXMCol(0, col0);
        SetXMCol(1, col1);
        SetXMCol(2, col2);
    }

    __m128 QXMCol(unsigned int auiIndex) const { return _mm_load_ps(m_pEntry[auiIndex].m_pt); }
    void SetXMCol(unsigned int auiIndex, const __m128& arRow) { _mm_store_ps(m_pEntry[auiIndex].m_pt, arRow); }

    NiPoint3A operator*(const NiPoint3A& pt) const
    {
        const __m128 col0 = QXMCol(0);
        const __m128 col1 = QXMCol(1);
        const __m128 col2 = QXMCol(2);
        return NiPoint3A(_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(pt, pt, 0x00), col0),
                                               _mm_mul_ps(_mm_shuffle_ps(pt, pt, 0x55), col1)),
                                    _mm_mul_ps(_mm_shuffle_ps(pt, pt, 0xaa), col2)));
    }

    NiMatrix3 operator*(const NiMatrix3& mat) const
    {
        const __m128 right0 = mat.QXMCol(0);
        const __m128 left0 = QXMCol(0);
        const __m128 left1 = QXMCol(1);
        const __m128 left2 = QXMCol(2);
        const Splats splat0(right0);
        // Q14: right1 and right2 are each read before the sum of the row before, kept for the bytes; 4424 B with it (exact), 4424 B with each
        // read just before its own splats, 281 bytes differing.
        const __m128 right1 = mat.QXMCol(1);
        const __m128 row0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(splat0.y, left1), _mm_mul_ps(splat0.x, left0)), _mm_mul_ps(splat0.z, left2));
        const Splats splat1(right1);
        const __m128 right2 = mat.QXMCol(2);
        const __m128 row1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(splat1.y, left1), _mm_mul_ps(splat1.x, left0)), _mm_mul_ps(splat1.z, left2));
        const __m128 x2 = _mm_shuffle_ps(right2, right2, 0x00);
        const __m128 y2 = _mm_shuffle_ps(right2, right2, 0x55);
        const __m128 z2 = _mm_shuffle_ps(right2, right2, 0xaa);
        const __m128 row2 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(y2, left1), _mm_mul_ps(x2, left0)), _mm_mul_ps(z2, left2));
        return NiMatrix3(row0, row1, row2);
    }

    bool Inverse(NiMatrix3& arInverse) const;
    bool ToEulerAnglesXYZ(float& arfX, float& arfY, float& arfZ) const;

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (NiTransform, its members, constructor and Invert)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;

    NiTransform() : m_fScale(1.0f) {}

    // The inverse transform: the transposed rotation, the inverse scale, and the translation taken back through both.
    void Invert(NiTransform& arDest) const
    {
        __m128 row0 = m_Rotate.QXMCol(0);
        __m128 row1 = m_Rotate.QXMCol(1);
        __m128 row2 = m_Rotate.QXMCol(2);
        __m128 low01 = _mm_shuffle_ps(row0, row1, 0x44);
        __m128 high01 = _mm_shuffle_ps(row0, row1, 0xee);
        __m128 low23 = _mm_shuffle_ps(row2, _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f), 0x44);
        __m128 high23 = _mm_shuffle_ps(row2, _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f), 0xee);
        __m128 translate = _mm_load_ps(&m_Translate.x);
        row0 = _mm_shuffle_ps(low01, low23, 0x88);
        row1 = _mm_shuffle_ps(low01, low23, 0xdd);
        row2 = _mm_shuffle_ps(high01, high23, 0x88);
        __m128 scale = _mm_shuffle_ps(translate, translate, 0xff);
        __m128 inverseScale = _mm_div_ps(_mm_set1_ps(1.0f), scale);
        translate = _mm_sub_ps(_mm_setzero_ps(), translate);
        __m128 moved = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translate, translate, 0x00), row0),
                                             _mm_mul_ps(_mm_shuffle_ps(translate, translate, 0x55), row1)),
                                  _mm_mul_ps(_mm_shuffle_ps(translate, translate, 0xaa), row2));
        moved = _mm_mul_ps(moved, inverseScale);
        // the inverse scale goes into the fourth lane, beside the translation
        moved = _mm_shuffle_ps(moved, moved, 0x27);
        moved = _mm_move_ss(moved, inverseScale);
        moved = _mm_shuffle_ps(moved, moved, 0x27);
        arDest.m_Rotate.SetXMCol(0, row0);
        arDest.m_Rotate.SetXMCol(1, row1);
        arDest.m_Rotate.SetXMCol(2, row2);
        _mm_store_ps(&arDest.m_Translate.x, moved);
    }
};

class Actor;
class AIProcess;
class BGSDialogueBranch;
class BGSKeyword;
class NiAVObject;
class TESImageSpaceModifier;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
struct REFR_LOCK;
class DoorTeleportData;
class ExtraLock;
class BSSoundHandle;

class HandleManager;
extern unsigned int DAT_1438cce04; // BSUntypedPointerHandle<21, 5>::hNull, which the shared header does not declare

// A handle to nothing: the null handle is a static member of the handle class, which the shared header does not declare, so it is read by its address.
inline BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > MakeNullHandle()
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle;
    handle.iBits = DAT_1438cce04;
    return handle;
}

// One slot of the handle table: the age and in-use bits of its handle, and the object.
struct HandleEntry
{
    enum { INDEX_MASK = 0x1FFFFF, AGE_MASK = 0x3E00000, IN_USE = 0x4000000 };
    unsigned int uiBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry DAT_1438cd030[];

// src: PDB 1.10.155 (BSPointerHandleManagerInterface::GetSmartPointer)
template <class T, class TManager> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspObject)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits != 0)
        {
            const unsigned int uiIndex = uiBits & HandleEntry::INDEX_MASK;
            const unsigned int uiAge = uiBits & HandleEntry::AGE_MASK;
            const HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.uiBits & HandleEntry::IN_USE) || (rEntry.uiBits & HandleEntry::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > REFRHandle;

// The object a handle refers to, held by a smart pointer: the handle constructor looks it up.
// src: PDB 1.10.155 (BSPointerHandleSmartPointer and its handle constructor)
template <class TInterface> class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const REFRHandle& arHandle) { TInterface::GetSmartPointer(arHandle, *this); }
};

class ExtraDataList
{
public:
    void GetActivateLoopSound(BSSoundHandle& arHandle) const;
    void SetActivateLoopSound(const BSSoundHandle& arHandle);
    void AddBadPositionExtra();
};

struct OBJ_REFR
{
    NiPoint3A Angle;                    // 0x00
    NiPoint3A Location;                 // 0x10
    TESBoundObject* pObjectReference;   // 0x20
};

class TESBoundObject : public TESForm
{
public:
    unsigned char boundData[0x48];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unknown250(); virtual void unknown258(); virtual void unknown260(); virtual void unknown268(); virtual void unknown270(); virtual void unknown278();
    virtual void unknown280(); virtual void unknown288(); virtual void unknown290(); virtual void unknown298(); virtual void unknown2a0(); virtual void unknown2a8();
    virtual void unknown2b0(); virtual void unknown2b8(); virtual void unknown2c0(); virtual void unknown2c8(); virtual void unknown2d0(); virtual void unknown2d8();
    virtual void unknown2e0(); virtual void unknown2e8(); virtual void unknown2f0(); virtual void unknown2f8(); virtual void unknown300(); virtual void unknown308();
    virtual void unknown310(); virtual void unknown318(); virtual void unknown320(); virtual void unknown328(); virtual void unknown330(); virtual void unknown338();
    virtual void unknown340(); virtual void unknown348(); virtual void unknown350(); virtual void unknown358(); virtual void unknown360(); virtual void unknown368();
    virtual void unknown370(); virtual void unknown378(); virtual void unknown380(); virtual void unknown388(); virtual void unknown390(); virtual void unknown398();
    virtual void unknown3a0(); virtual void unknown3a8(); virtual void unknown3b0(); virtual void unknown3b8(); virtual void unknown3c0(); virtual void unknown3c8();
    virtual void unknown3d0(); virtual void unknown3d8(); virtual void unknown3e0(); virtual void unknown3e8(); virtual void unknown3f0(); virtual void unknown3f8();
    virtual void unknown400(); virtual void unknown408(); virtual void unknown410(); virtual void unknown418(); virtual void unknown420(); virtual void unknown428();
    virtual void unknown430(); virtual void unknown438(); virtual void unknown440(); virtual void unknown448(); virtual void unknown450(); virtual void unknown458();
    virtual NiAVObject* Get3D() const;  // slot 140

    DoorTeleportData* GetTeleport() const;
    REFR_LOCK* GetLock() const;
    ExtraLock* GetExtraLock();
    TESForm* GetOwner() const;
    TESWorldSpace* GetWorldSpace() const;
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword) const;
    bool GetInterior() const;
    NiMatrix3& GetOrientation(NiMatrix3& arRotation) const;
    void GetTransform(NiTransform& arTransform) const;
    void AddLockChange();
    void RemoveTeleport();
    bool ActivateRef(TESObjectREFR* apActivator, TESBoundObject* apObject, int aiCount, bool ab1, bool ab2, bool ab3);
    void SetAngleOnReferenceX(float afAngle);
    void SetAngleOnReferenceZ(float afAngle);
    static void MoveRefToNewSpace(TESObjectREFR* apRef, TESObjectCELL* apCell, TESWorldSpace* apWorld);
    bool QFormFlag(unsigned int auiBit) const { return (iFormFlags & (1u << auiBit)) != 0; }   // ours: tests one bit of the form flags

    unsigned char eventData[0x88];      // 0x30
    TESObjectCELL* pParentCell;         // 0xB8
    OBJ_REFR data;                      // 0xC0
    void* pLoadedData;                  // 0xF0
    void* pInventoryList;               // 0xF8
    ExtraDataList* pExtraList;          // 0x100
    uint64_t uiModelState;              // 0x108
};
static_assert(sizeof(TESObjectREFR) == 0x110 && offsetof(TESObjectREFR, data) == 0xC0, "TESObjectREFR");

class ActorState
{
public:
    virtual void unknown0(); virtual void unknown8(); virtual void unknown10(); virtual void unknown18(); virtual void unknown20(); virtual void unknown28();
    virtual void unknown30(); virtual void unknown38(); virtual void unknown40(); virtual void unknown48(); virtual void unknown50(); virtual void unknown58();
    virtual void unknown60(); virtual void unknown68(); virtual void unknown70(); virtual void unknown78(); virtual void unknown80(); virtual void unknown88();
    virtual void unknown90(); virtual void unknown98(); virtual void unknowna0(); virtual void unknowna8(); virtual void unknownb0(); virtual void unknownb8();
    virtual void unknownc0(); virtual void unknownc8(); virtual void unknownd0(); virtual void unknownd8(); virtual void unknowne0(); virtual void unknowne8();
    virtual void unknownf0(); virtual void unknownf8(); virtual void unknown100(); virtual void unknown108(); virtual void unknown110(); virtual void unknown118();
    virtual int DoGetSitSleepState() const;   // slot 36
};

enum PACKAGE_OBJECT_TYPE { POTYPE_NONE };
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual void unknown468(); virtual void unknown470(); virtual void unknown478(); virtual void unknown480(); virtual void unknown488(); virtual void unknown490();
    virtual void unknown498(); virtual void unknown4a0(); virtual void unknown4a8(); virtual void unknown4b0(); virtual void unknown4b8(); virtual void unknown4c0();
    virtual void unknown4c8(); virtual void unknown4d0(); virtual void unknown4d8(); virtual void unknown4e0(); virtual void unknown4e8(); virtual void unknown4f0();
    virtual void unknown4f8(); virtual void unknown500(); virtual void unknown508(); virtual void unknown510(); virtual void unknown518(); virtual void unknown520();
    virtual void unknown528(); virtual void unknown530(); virtual void unknown538(); virtual void unknown540(); virtual void unknown548(); virtual void unknown550();
    virtual void unknown558(); virtual void unknown560(); virtual void unknown568(); virtual void unknown570(); virtual void unknown578(); virtual void unknown580();
    virtual void unknown588(); virtual void unknown590(); virtual void unknown598(); virtual void unknown5a0(); virtual void unknown5a8(); virtual void unknown5b0();
    virtual void unknown5b8(); virtual void unknown5c0(); virtual void unknown5c8(); virtual void unknown5d0(); virtual void unknown5d8(); virtual void unknown5e0();
    virtual void unknown5e8(); virtual void unknown5f0(); virtual void unknown5f8(); virtual void unknown600(); virtual void unknown608(); virtual void unknown610();
    virtual void unknown618(); virtual void unknown620(); virtual void unknown628(); virtual void unknown630(); virtual void unknown638(); virtual void unknown640();
    virtual void unknown648();
    virtual void SetPosition(const NiPoint3& arPosition, bool abUpdateCharacter);   // slot 202

    bool IsOnMount() const;
    void TrespassAlarm(TESObjectREFR* apRef, TESForm* apOwner, int aiCrime);
    bool AdjustTeleportLocationForFollowers(TESObjectCELL* apCell, TESWorldSpace* apWorld, float afAngle, NiPoint3& arPosition);
    bool HasObjects(TESBoundObject* apObject, PACKAGE_OBJECT_TYPE aeType, int aiCount, unsigned int auiFlags, PACKAGE_OBJECT_TYPE& areType) const;
    float GetLooking() const;
    bool IsEscortingPlayer();
    void ClearPath();

    unsigned char actorData[0x1A0];     // 0x130
    uint32_t m_uFlags;                  // 0x2D0
    unsigned char actorData2[0x2C];
    AIProcess* pCurrentProcess;         // 0x300
};
static_assert(offsetof(Actor, pCurrentProcess) == 0x300, "Actor");

// Where the player goes next: the space, the place in it, and how to arrive.
struct PLAYER_TARGET_LOC {
    typedef void ArrivalFunc(int64_t);
    TESWorldSpace* pWorld;
    TESObjectCELL* pInterior;
    DoorTeleportData* pTransitionTel;
    NiPoint3 Location;
    NiPoint3 Angle;
    TESObjectREFR* pWalkThroughDoor;
    ArrivalFunc* pfnArrivalFunc;
    int64_t iArrivalFuncData;
    REFRHandle hFurnitureRef;
    REFRHandle hFastTravelMarker;
    float fFastTravelDist;
    bool bResetWeather;
    bool bAllowAutoSave;
    bool bPreventLoadMenu;
    bool bSkyTransition;
    bool bIsValid;
    PLAYER_TARGET_LOC() : pWorld(0), pInterior(0), pTransitionTel(0),
        Location(NiPoint3::ZERO), Angle(NiPoint3::ZERO), pWalkThroughDoor(0),
        pfnArrivalFunc(0), iArrivalFuncData(0), hFurnitureRef(MakeNullHandle()), hFastTravelMarker(MakeNullHandle()), fFastTravelDist(0.0f),
        bResetWeather(false), bAllowAutoSave(true), bPreventLoadMenu(false),
        bSkyTransition(false), bIsValid(true) {
    }
};
static_assert(sizeof(PLAYER_TARGET_LOC) == 0x60, "Player destination layout");
static_assert(offsetof(PLAYER_TARGET_LOC, bIsValid) == 0x58, "Player destination flags");


class PlayerCharacter : public Actor
{
public:
    bool IsSleepingorResting();
    void RequestPositionPlayer(const PLAYER_TARGET_LOC& arLocation);
    bool TryUnlockObject(TESObjectREFR* apRef, bool abForced);
    void SetEscaping(bool abEscaping, bool abEscaped);
    REFRHandle QCommandTarget() const { return hCommandTarget; }   // ours: reads the member

    unsigned char playerData[0x720];    // 0x310
    int iEscaping;                      // 0xA30
    unsigned char playerData2[0x24];
    REFRHandle hCommandTarget;          // 0xA58
};
static_assert(offsetof(PlayerCharacter, hCommandTarget) == 0xA58, "PlayerCharacter");

enum DIALOGUE_TYPE { DT_MISCELLANEOUS = 7 };
enum DIALOGUE_SUBTYPE { DST_MISC_PLAYER_ACTIVATE_DOOR = 0x77 };
class AIProcess
{
public:
    enum FADE_STATE { FADE_NORMAL, FADE_IN, FADE_OUT, FADE_TELEPORT_IN, FADE_TELEPORT_OUT, FADE_OUT_DISABLE, FADE_OUT_DELETE, FADE_STATE_COUNT };
    bool ProcessGreet(Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool ab1, bool ab2, bool ab3, bool ab4);
    FADE_STATE GetFadeState() const;
    void FadeOut(Actor* apActor, TESObjectREFR* apDoor, bool abThroughDoor);
    REFRHandle FUN_140e75370() const;   // GetCurrentFurniture
};
int FUN_140db8920(const Actor* apActor); // Actor::GetProcessLevel

class DoorTeleportData
{
public:
    const NiPoint3& GetTeleportPosition();
    const NiPoint3& GetTeleportRotation();
    TESObjectCELL* GetTeleportCell();
    TESWorldSpace* GetTeleportWorldSpace();
    REFRHandle QLinkedDoor() const { return hLinkedDoor; }
    bool QFlag(unsigned int auiBit) const { return (cFlags & (1u << auiBit)) != 0; }   // ours: tests one bit of the flags

    TESObjectCELL* pTransitionCell;     // 0x00
    REFRHandle hLinkedDoor;             // 0x08
    NiPoint3 position;                  // 0x0C
    NiPoint3 rotation;                  // 0x18
    unsigned char cFlags;              // 0x24
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void unknown8(); virtual void unknown10(); virtual void unknown18(); virtual void unknown20(); virtual void unknown28(); virtual void unknown30();
    virtual void unknown38();
    virtual const char* GetFullName() const;   // slot 8
    void* pName;
};
class TESKey : public TESBoundObject, public TESFullName {};
struct REFR_LOCK
{
    void SetLocked(bool abLocked);
    bool IsLocked() const { return (cFlags & 1) != 0; }
    unsigned char cBaseLevel;           // 0x00
    TESKey* pKey;                       // 0x08
    char cFlags;                        // 0x10
    unsigned int uiNumTries;            // 0x14
};
class ExtraLock
{
public:
    unsigned char extraData[0x18];
    REFR_LOCK* pLock;                   // 0x18
};

class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;
    virtual ~BSISoundDescriptor();
};
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};
class BSSoundHandle
{
public:
    BSSoundHandle() : iSoundID(0xFFFFFFFF), bAssumeSuccess(false), eState(0) {}
    bool Play();
    bool SetPosition(const NiPoint3& arPosition);
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};
bool FUN_141ac81f0(const BSSoundHandle& arHandle); // BSSoundHandle::IsValid
class BSAudioManager
{
public:
    float GetListenerDistance(const NiPoint3& arPosition) const;
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apData);
};
BSAudioManager* FUN_141ac9a70(); // BSAudioManager::QInstance

class TES { public: bool IsCellLoaded(TESObjectCELL* apCell, bool abCheckDistant); };
class ImageSpaceModifierInstanceForm
{
public:
    static ImageSpaceModifierInstanceForm* Trigger(TESImageSpaceModifier* apModifier, float afStrength, NiAVObject* apTarget);
};
class BGSOpenCloseForm
{
public:
    enum OPEN_STATE { OBJECT_NONE, OBJECT_OPEN, OBJECT_OPENING, OBJECT_CLOSED, OBJECT_CLOSING };
    static void HandleActivate(TESObjectREFR* apRef, TESObjectREFR* apActionRef);
    static bool SetOpenState(TESObjectREFR* apRef, bool abOpen, bool abSnap);
    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);
};
namespace SendHUDMessage { void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning); }
namespace UIUtils { void PlayMenuSound(const BGSSoundDescriptorForm* apSound, bool abMenu); }
int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...);

// An event that carries a value, and a value that may be absent.
// src: PDB 1.10.155 (BSTOptional<bool>, BSTValueEvent<bool> and PickRefStateChangedEvent, their members and constructors)
template <class T> class BSTOptional
{
public:
    BSTOptional(T&& arValue) : hasValue(false) { Create(static_cast<T&&>(arValue)); }
    void Create(T&& arValue)
    {
        new (QBuffer()) T(arValue);
        hasValue = true;
    }
    void* QBuffer() { return &AlignedBuffer; }

    char AlignedBuffer;
    bool hasValue;
};
template <class T> class BSTValueEvent
{
public:
    BSTValueEvent(T&& arValue) : OptionalValue(static_cast<T&&>(arValue)) {}

    BSTOptional<T> OptionalValue;
};
struct PickRefStateChangedEvent : public BSTValueEvent<bool>
{
    PickRefStateChangedEvent() : BSTValueEvent<bool>(true) {}
};
// src: PDB 1.10.155 (BSTEventSource, BSTGlobalEvent, its nested classes, QInitialized, InitSDM, QInstance and Notify)
template <class T> class BSTEventSource
{
public:
    void Notify(const T& arEvent);

    unsigned char sourceData[0x58];
};
class BSTGlobalEvent
{
public:
    class KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};
    class KillSDMEventSink
    {
    public:
        virtual ~KillSDMEventSink();
        unsigned char unknown008[8];
    };
    // The source of one kind of event, created in a static buffer when it is first used.
    template <class T> class EventSource : public KillSDMEventSink, public BSTEventSource<T>
    {
    public:
        EventSource(KillSDMEventSource* apKiller);

        static bool QInitialized();
        template <class TArg> static void InitSDM(TArg aArg);
        static EventSource& QInstance();
    };

    static BSTGlobalEvent& QInstance();   // ours: the owner of the event sources, read from its global pointer
    template <class T> static void Notify(const T& arEvent);

    unsigned char unknown000[0x10];
    KillSDMEventSource EventSourceSDMKiller; // 0x10
};
static_assert(sizeof(BSTGlobalEvent) == 0x68 && sizeof(BSTGlobalEvent::EventSource<PickRefStateChangedEvent>) == 0x68, "BSTGlobalEvent");

extern BSTGlobalEvent* DAT_1458cec18;                                                 // the owner of the event sources
extern BSTGlobalEvent::EventSource<PickRefStateChangedEvent>* DAT_1458d42c0;          // this event's source, once created
extern char DAT_1458d42d0[];                                                          // and its static buffer

inline BSTGlobalEvent& BSTGlobalEvent::QInstance() { return *DAT_1458cec18; }
template <class T> inline bool BSTGlobalEvent::EventSource<T>::QInitialized() { return DAT_1458d42c0 != 0; }
template <class T> inline BSTGlobalEvent::EventSource<T>& BSTGlobalEvent::EventSource<T>::QInstance() { return *DAT_1458d42c0; }
template <class T> template <class TArg> inline void BSTGlobalEvent::EventSource<T>::InitSDM(TArg aArg)
{
    if (!DAT_1458d42c0)
        DAT_1458d42c0 = new (DAT_1458d42d0) EventSource(aArg);
}
template <class T> inline void BSTGlobalEvent::Notify(const T& arEvent)
{
    if (!EventSource<T>::QInitialized())
        EventSource<T>::InitSDM(&QInstance().EventSourceSDMKiller);
    EventSource<T>::QInstance().Notify(arEvent);
}

extern const char* DAT_1436e4a70;
extern const char* DAT_14372e810;
extern Actor* DAT_1459d6fd0;
extern TESBoundObject* DAT_1459d6f60;
extern PlayerCharacter* DAT_145aa4388;
extern TESImageSpaceModifier* DAT_1458e3b80;
extern TESImageSpaceModifier* DAT_1458e3b48;
extern float DAT_142c48d60;
extern TES* DAT_145aa4288;

class TESObjectDOOR : public TESBoundObject
{
public:
    virtual bool Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject*, int);
    static bool CanActorIgnoreLock(TESObjectREFR* apDoor, Actor* apActor, bool ab1, bool ab2);
    static bool IsRefInTransitionCell(const TESObjectREFR& arRef, const TESObjectREFR& arDoor);
    static void AttachTransitionCell(TESObjectREFR& arDoor);
    static void ReleaseTransitionCell(TESObjectCELL& arCell);
    static void LinkRandomTeleportDoors(TESObjectREFR* apDoor, TESObjectREFR* apDestination);
    TESObjectREFR* FindRandomTeleportTarget(TESObjectREFR* apDoor, TESObjectREFR* apActionRef);

    unsigned char doorData[0xB0];       // 0x68
    BGSSoundDescriptorForm* pOpenSound; // 0x118
    BGSSoundDescriptorForm* pCloseSound;
    BGSSoundDescriptorForm* pLoopSound;
    unsigned char cFlags;               // 0x130
    unsigned char arrayData[0x17];
    uint32_t uiRandomTeleports;         // 0x148
};
static_assert(offsetof(TESObjectDOOR, uiRandomTeleports) == 0x148, "TESObjectDOOR");

TESObjectREFR* FUN_14033fa30(NiTransform& arDelta, const TESObjectREFR& arDoor); // FindTransitionCellDeltaTransform

// A door reference is activated: random destinations, locks and keys, the open sound, and the move through the door.
// src: PC_PDB_2019 0x14033b860
bool TESObjectDOOR::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject*, int)
{
    if (!apItemActivated || apItemActivated->QFormFlag(23))
        return false;
    PACKAGE_OBJECT_TYPE eunused = POTYPE_NONE;
    DoorTeleportData* pteleport = apItemActivated->GetTeleport();
    REFR_LOCK* plock = apItemActivated->GetLock();
    Actor* pactor = 0;
    if (apActionRef)
        pactor = apActionRef->cFormType == 0x41 ? static_cast<Actor*>(apActionRef) : 0;
    if (!pteleport && uiRandomTeleports > 0)
    {
        TESObjectREFR* ptarget = FindRandomTeleportTarget(apItemActivated, apActionRef);
        if (!ptarget)
        {
            SendHUDMessage::ShowHUDMessage(DAT_1436e4a70, 0, true, true);
            return false;
        }
        LinkRandomTeleportDoors(apItemActivated, ptarget);
        pteleport = apItemActivated->GetTeleport();
        if (!pteleport)
            return false;
    }
    ExtraLock* pextraLock = apItemActivated->GetExtraLock();
    AIProcess* pprocess = 0;
    if (pactor)
    {
        pprocess = pactor->pCurrentProcess;
        if (!pprocess)
            return false;
        if ((pprocess->FUN_140e75370().iBits != 0 && pactor->DoGetSitSleepState() != 0)
            || (pactor->IsOnMount() && pteleport && (pactor != DAT_1459d6fd0 || !BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >(DAT_145aa4388->QCommandTarget()))))
            return false;
        if (pactor == DAT_1459d6fd0)
            pactor->pCurrentProcess->ProcessGreet(pactor, DT_MISCELLANEOUS, DST_MISC_PLAYER_ACTIVATE_DOOR, apItemActivated, 0, false, false, false, false);
        if (plock && plock->IsLocked() && !CanActorIgnoreLock(apItemActivated, pactor, true, true))
        {
            if (plock->pKey && pactor->HasObjects(plock->pKey, POTYPE_NONE, 1, 0, eunused))
            {
                if (pactor == DAT_1459d6fd0)
                {
                    if (pextraLock)
                    {
                        pextraLock->pLock->SetLocked(false);
                        apItemActivated->AddLockChange();
                    }
                    const char* pformat = DAT_14372e810;
                    char pkeymessage[255];
                    BSsprintf(pkeymessage, 255, pformat, plock->pKey->GetFullName());
                    SendHUDMessage::ShowHUDMessage(pkeymessage, "UILockpickingUnlock", true, true);
                    apItemActivated->ActivateRef(DAT_145aa4388, 0, 1, false, false, false);
                    return true;
                }
            }
            else
            {
                bool bunlocked = pactor->HasObjects(DAT_1459d6f60, POTYPE_NONE, 1, 0, eunused);
                if (pactor == DAT_1459d6fd0)
                    bunlocked = DAT_145aa4388->TryUnlockObject(apItemActivated, false);
                if (!bunlocked)
                    return false;
                if (pextraLock)
                {
                    if (apItemActivated->GetOwner())
                        pactor->TrespassAlarm(apItemActivated, apItemActivated->GetOwner(), -1);
                    pextraLock->pLock->SetLocked(false);
                    apItemActivated->AddLockChange();
                }
            }
        }
    }
    if (!pteleport && pextraLock)
    {
        pextraLock->pLock->SetLocked(false);
        apItemActivated->AddLockChange();
    }
    if (!pactor || pactor == DAT_1459d6fd0 || !pteleport || !pteleport->pTransitionCell)
        BGSOpenCloseForm::HandleActivate(apItemActivated, apActionRef);
    if (!pteleport || !pactor)
    {
        if (pactor == DAT_145aa4388)
        {
            BSTGlobalEvent::Notify(PickRefStateChangedEvent());
            if (DAT_145aa4388->iEscaping)
                DAT_145aa4388->SetEscaping(true, false);
        }
        return true;
    }
    if (DAT_145aa4388->IsSleepingorResting() || FUN_140db8920(pactor) || pprocess->GetFadeState() == AIProcess::FADE_TELEPORT_OUT
        || (pprocess->GetFadeState() == AIProcess::FADE_OUT && (cFlags & 2)))
    {
        TESObjectCELL* pcell = pteleport->GetTeleportCell();
        TESWorldSpace* pworld = pteleport->GetTeleportWorldSpace();
        if (pactor == DAT_1459d6fd0)
            return true;
        NiPoint3 teleportLocation = pteleport->GetTeleportPosition();
        pactor->AdjustTeleportLocationForFollowers(pcell, pworld, pteleport->GetTeleportRotation().z, teleportLocation);
        pactor->SetPosition(teleportLocation, true);
        pactor->pExtraList->AddBadPositionExtra();
        pactor->m_uFlags &= ~0x2000;
        if (pactor->IsEscortingPlayer())
            pactor->ClearPath();
        if (pcell && DAT_145aa4288->IsCellLoaded(pcell, false))
        {
            apActionRef->SetAngleOnReferenceZ(pteleport->GetTeleportRotation().z);
            apActionRef->SetAngleOnReferenceX(0.0f);
        }
        TESObjectREFR::MoveRefToNewSpace(apActionRef, pcell, pworld);
        return true;
    }
    if (pOpenSound)
    {
        if (pactor == DAT_145aa4388)
            UIUtils::PlayMenuSound(pOpenSound, true);
        else if (apItemActivated->Get3D())
        {
            BSSoundHandle hnpcDoorSound;
            apItemActivated->pExtraList->GetActivateLoopSound(hnpcDoorSound);
            if (!FUN_141ac81f0(hnpcDoorSound))
            {
                float fdistance = FUN_141ac9a70()->GetListenerDistance(apItemActivated->data.Location);
                const BSISoundDescriptor* pdescriptor = pOpenSound;
                FUN_141ac9a70()->GetSoundHandle(hnpcDoorSound, *pdescriptor, fdistance, 0x10, 0);
                hnpcDoorSound.SetPosition(apItemActivated->data.Location);
                hnpcDoorSound.Play();
                apItemActivated->pExtraList->SetActivateLoopSound(hnpcDoorSound);
            }
        }
    }
    if (pactor == DAT_145aa4388 && pteleport->pTransitionCell)
    {
        if (DAT_145aa4388->pParentCell == pteleport->pTransitionCell)
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spotherdoor(pteleport->QLinkedDoor());
            if (spotherdoor)
            {
                AttachTransitionCell(*spotherdoor);
                BGSOpenCloseForm::SetOpenState(spotherdoor, true, false);
                NiTransform deltatrans;
                TESObjectREFR* pdoor = FUN_14033fa30(deltatrans, *spotherdoor);
                if (!pdoor)
                    pdoor = apItemActivated;
                NiTransform playertrans;
                DAT_145aa4388->GetTransform(playertrans);
                PLAYER_TARGET_LOC loc;
                NiPoint3A offset; // Q14: from the door to the player, kept for the bytes (the PDB lists no such local): 4424 B with it in both blocks (exact), 4424 B with the subtraction written inside the expression in both, 524 bytes differing
                offset.x = playertrans.m_Translate.x - pdoor->data.Location.x;
                offset.y = playertrans.m_Translate.y - pdoor->data.Location.y;
                offset.z = playertrans.m_Translate.z - pdoor->data.Location.z;
                loc.Location = spotherdoor->data.Location + deltatrans.m_Rotate * offset;
                playertrans.m_Rotate = playertrans.m_Rotate * deltatrans.m_Rotate;
                playertrans.m_Rotate.ToEulerAnglesXYZ(loc.Angle.x, loc.Angle.y, loc.Angle.z);
                loc.Angle.x = DAT_145aa4388->GetLooking();
                loc.pWorld = spotherdoor->GetWorldSpace();
                if (!loc.pWorld)
                    loc.pInterior = spotherdoor->pParentCell;
                loc.bAllowAutoSave = !pteleport->QFlag(1);
                loc.bPreventLoadMenu = true;
                DAT_145aa4388->RequestPositionPlayer(loc);
                ReleaseTransitionCell(*pteleport->pTransitionCell);
                pdoor->RemoveTeleport();
                if (DAT_1458e3b80)
                    ImageSpaceModifierInstanceForm::Trigger(DAT_1458e3b80, DAT_142c48d60, 0);
            }
        }
        else if (BGSOpenCloseForm::GetOpenState(apItemActivated) == BGSOpenCloseForm::OBJECT_OPEN || BGSOpenCloseForm::GetOpenState(apItemActivated) == BGSOpenCloseForm::OBJECT_CLOSING)
        {
            if (IsRefInTransitionCell(*DAT_145aa4388, *apItemActivated) && DAT_1458e3b48)
                ImageSpaceModifierInstanceForm::Trigger(DAT_1458e3b48, DAT_142c48d60, 0);
        }
        else
            AttachTransitionCell(*apItemActivated);
    }
    else if (pactor == DAT_145aa4388 && (pteleport->cFlags & 4))
    {
        NiPointer<TESObjectREFR> spotherdoor;
        if (cFlags & 2)
            spotherdoor = apItemActivated->GetLinkedRef(0);
        if (!spotherdoor)
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pteleport->QLinkedDoor(), spotherdoor);
        if (spotherdoor)
        {
            NiTransform trans;
            NiTransform inv;
            trans.m_Translate = apItemActivated->data.Location - spotherdoor->data.Location;
            NiMatrix3 rotparent;
            spotherdoor->GetOrientation(rotparent);
            NiMatrix3 rotinv;
            rotparent.Inverse(rotinv);
            NiMatrix3 rot;
            apItemActivated->GetOrientation(rot);
            trans.m_Rotate = rotinv * rot;
            trans.Invert(inv);
            NiTransform playertrans;
            DAT_145aa4388->GetTransform(playertrans);
            PLAYER_TARGET_LOC loc;
            NiPoint3A offset; // Q14: as in the block above
            offset.x = playertrans.m_Translate.x - apItemActivated->data.Location.x;
            offset.y = playertrans.m_Translate.y - apItemActivated->data.Location.y;
            offset.z = playertrans.m_Translate.z - apItemActivated->data.Location.z;
            loc.Location = spotherdoor->data.Location + inv.m_Rotate * offset;
            playertrans.m_Rotate = playertrans.m_Rotate * inv.m_Rotate;
            playertrans.m_Rotate.ToEulerAnglesXYZ(loc.Angle.x, loc.Angle.y, loc.Angle.z);
            loc.Angle.x = DAT_145aa4388->GetLooking();
            if (spotherdoor->GetInterior())
                loc.pInterior = spotherdoor->pParentCell;
            else
                loc.pWorld = spotherdoor->GetWorldSpace();
            if (!(cFlags & 2))
                loc.pWalkThroughDoor = spotherdoor;
            loc.bAllowAutoSave = !pteleport->QFlag(1);
            loc.bPreventLoadMenu = true;
            loc.bSkyTransition = true;
            DAT_145aa4388->RequestPositionPlayer(loc);
            BGSOpenCloseForm::SetOpenState(apItemActivated, false, true);
        }
    }
    else if (pactor != DAT_145aa4388 && !FUN_140db8920(pactor) && !pprocess->GetFadeState())
        pprocess->FadeOut(pactor, apItemActivated, true);
    if (pactor == DAT_145aa4388)
    {
        if (DAT_145aa4388->iEscaping)
            DAT_145aa4388->SetEscaping(false, true);
        return true;
    }
    return false;
}
}   // namespace f4m_14033b860
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
