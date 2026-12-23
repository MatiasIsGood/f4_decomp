// src/f4staging/f4blk_1413b0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "Setting.h"

// @f4 0x1413be6b0
namespace f4m_1413be6b0 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;

    void* pData;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

namespace ErrorLogger
{
enum Severity
{
    kInfo,
    kWarning,
    kError,
    kFatal
};
} // namespace ErrorLogger

// src: PC_PDB_2019 (BSScript::IVirtualMachine)
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void Slot8();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);

    unsigned int uiRefCount;
};
} // namespace BSScript

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T> class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pObject;
        if (apObject != pOld)
        {
            if (apObject)
                _InterlockedIncrement((long*)&apObject->uiRefCount);
            pObject = apObject;
            if (pOld && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

// BSPrecisionTimer::fFrequencyMS.  src: PC_PDB_2019 (static member)
extern float DAT_143845850;

// src: PC_PDB_2019 (BSPrecisionTimer)
class BSPrecisionTimer
{
public:
    static __int64 GetTimer();

    // Starts the timer with a target that many milliseconds away.
    void Start(float afMilliseconds)
    {
        iStartTime = GetTimer();
        iTargetTime = (__int64)(DAT_143845850 * afMilliseconds);
    }

    __int64 iStartTime;
    __int64 iTargetTime;
};

// src: PC_PDB_2019 (BGSActorCellEvent)
struct BGSActorCellEvent
{
    unsigned int uiActorID;
    unsigned int uiCellID;
    int eType;
};

enum BSEventNotifyControl
{
    BSEVENT_CONTINUE = 0,
    BSEVENT_STOP = 1
};

template <class Event> class BSTEventSink;

template <class Event> class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<Event>* apSink);
};

template <class Event> class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& arEvt, BSTEventSource<Event>* apSrc) = 0;
};

class TESWorldSpace;
class TESObjectREFR;
class DoorTeleportData;

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPt)
    {
        x = arPt.x;
        y = arPt.y;
        z = arPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 (NiPoint3A)
class NiPoint3A : public NiPoint3
{
public:
    float w;
};

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }

    char pad00[0x40];
    unsigned short cCellFlags;
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    static TESForm* GetFormByEditorID(const BSFixedString& arEditorID);

    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual TESObjectREFR* IsReference();
};

// src: PC_PDB_2019 (OBJ_REFR)
struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    void* pObjectReference;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm
{
public:
    TESWorldSpace* GetWorldspace();

    char pad008[0xb0];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J> class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle> class BSPointerHandle : public Handle
{
};

// The null reference handle.  src: PC_PDB_2019 (static member)
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

// src: PC_PDB_2019 (PLAYER_TARGET_LOC)
struct PLAYER_TARGET_LOC
{
    PLAYER_TARGET_LOC()
        : pWorld(0), pInterior(0), pTransitionTel(0), pWalkThroughDoor(0), pfnArrivalFunc(0), iArrivalFuncData(0), hFurnitureRef(DAT_1438cce04),
          hFastTravelMarker(DAT_1438cce04), fFastTravelDist(0.0f), bResetWeather(false), bAllowAutoSave(true), bPreventLoadMenu(false),
          bSkyTransition(false), bIsValid(false)
    {
    }

    TESWorldSpace* pWorld;
    TESObjectCELL* pInterior;
    DoorTeleportData* pTransitionTel;
    NiPoint3 Location;
    NiPoint3 Angle;
    TESObjectREFR* pWalkThroughDoor;
    void (*pfnArrivalFunc)(__int64);
    __int64 iArrivalFuncData;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFurnitureRef;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFastTravelMarker;
    float fFastTravelDist;
    bool bResetWeather;
    bool bAllowAutoSave;
    bool bPreventLoadMenu;
    bool bSkyTransition;
    bool bIsValid;
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter
{
public:
    bool CenterOnCell(const char* apCellName, TESObjectCELL* apCell);
    void RequestPositionPlayer(const PLAYER_TARGET_LOC& arLoc);

    char pad000[0x4c8];
    BSTEventSource<BGSActorCellEvent> kActorCellEventSource;
};

// The player.  src: PC_PDB_2019 (PlayerCharacter singleton)
extern PlayerCharacter* DAT_145aa4388;

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);
extern const char DAT_142d9bed0[];

namespace GameScript
{
// Moves the player for a latent debug command.  src: PC_PDB_2019 (LatentPlayerMover, anonymous namespace)
class LatentPlayerMover : public BSTEventSink<BGSActorCellEvent>
{
public:
    enum MOVE_TYPE
    {
        kCell = 0,
        kReference = 1
    };

    virtual BSEventNotifyControl ProcessEvent(const BGSActorCellEvent& arEvt, BSTEventSource<BGSActorCellEvent>* apSrc);
    void FUN_1413be6b0(const BSFixedString& astrDest, MOVE_TYPE aeMoveType, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

    BSPrecisionTimer Timer;
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
    unsigned int uiStackID;
    bool bMoving;
};

// LatentPlayerMover::MovePlayer
// src: PC_PDB_2019 0x1413be6b0
void LatentPlayerMover::FUN_1413be6b0(const BSFixedString& astrDest, MOVE_TYPE aeMoveType, unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
{
    spVM = apVM;
    Timer.Start(0.0f);
    if (spVM)
    {
        bMoving = true;
        uiStackID = auiStackID;
        DAT_145aa4388->kActorCellEventSource.RegisterSink(this);
        switch (aeMoveType)
        {
        case kCell:
            DAT_145aa4388->CenterOnCell(astrDest.QString(), 0);
            break;
        case kReference:
        {
            TESForm* pForm = TESForm::GetFormByEditorID(astrDest);
            TESObjectREFR* pRef = pForm ? pForm->IsReference() : 0;
            if (pRef)
            {
                PLAYER_TARGET_LOC loc;
                loc.Location = pRef->data.Location;
                loc.Angle = pRef->data.Angle;
                loc.bResetWeather = true;
                loc.bIsValid = true;
                TESObjectCELL* pCell = pRef->pParentCell;
                TESWorldSpace* pWorld = pRef->GetWorldspace();
                if (pWorld)
                    loc.pWorld = pWorld;
                else if (pCell && pCell->IsInterior())
                    loc.pInterior = pCell;
                DAT_145aa4388->RequestPositionPlayer(loc);
            }
            else
            {
                char buf[128];
                FormatTextBuffer(buf, sizeof(buf), DAT_142d9bed0, astrDest.QString());
                BSScript::IVirtualMachine* pVM = spVM;
                unsigned int uiID = uiStackID;
                pVM->PostError(BSScript::Internal::CachedErrorMessageImpl<char*>(buf), uiID, BSScript::ErrorLogger::kError);
                bMoving = false;
            }
            break;
        }
        }
    }
}
} // namespace GameScript
}   // namespace f4m_1413be6b0

// @f4 0x1413be920
namespace f4m_1413be920 {
namespace BSScript
{
// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    TypeInfo(RawType aeType)
    {
        uiData = 0;
        eRawType = aeType;
    }
    RawType GetRawType() const;

    union
    {
        unsigned int eRawType;
        unsigned __int64 uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    Variable(const TypeInfo& arType) : varType(arType) { value.u = 0; }
    ~Variable() { Cleanup(); }

    void SetFloat(const float& arValue)
    {
        if (varType.GetRawType() == TypeInfo::kFloat)
            value.u = *reinterpret_cast<const unsigned int*>(&arValue);
    }

    TypeInfo varType;
    union
    {
        float f;
        unsigned __int64 u;
    } value;

private:
    void Cleanup();
};
// src: PC_PDB_2019 (BSScript::IVirtualMachine)
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void ReturnLatentResult(unsigned int auiStackID, Variable& arResult);

    unsigned int uiRefCount;
};
} // namespace BSScript


// src: PC_PDB_2019 (BSTSmartPointer)
template <class T> class BSTSmartPointer
{
public:
    void Reset()
    {
        T* pOld = pObject;
        if (pOld)
        {
            pObject = 0;
            if (_InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
                delete pOld;
        }
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BSPrecisionTimer)
class BSPrecisionTimer
{
public:
    static __int64 GetTimer();
};

extern float DAT_143845854;
extern const float DAT_142c4b194;

// src: PC_PDB_2019 (BGSActorCellEvent)
struct BGSActorCellEvent
{
    enum CELL_EVENT_TYPE
    {
        kEnter = 0,
        kLeave = 1
    };

    unsigned int uiActorID;
    unsigned int uiCellID;
    CELL_EVENT_TYPE eType;
};

enum BSEventNotifyControl
{
    BSEVENT_CONTINUE = 0,
    BSEVENT_STOP = 1
};

template <class Event> class BSTEventSink;

template <class Event> class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* apSink);
};

template <class Event> class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& arEvt, BSTEventSource<Event>* apSrc) = 0;
};

namespace GameScript
{
// Moves the player for a latent debug command.  src: PC_PDB_2019 (`anonymous namespace'::LatentPlayerMover)
class LatentPlayerMover : public BSTEventSink<BGSActorCellEvent>
{
public:
    virtual BSEventNotifyControl ProcessEvent(const BGSActorCellEvent& arEvt, BSTEventSource<BGSActorCellEvent>* apSrc);

    __int64 iStartTime;
    void* pUnknown10;
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
    unsigned int uiStackID;
    bool bMoving;
};

// src: PC_PDB_2019 0x1413be920
BSEventNotifyControl LatentPlayerMover::ProcessEvent(const BGSActorCellEvent& arEvt, BSTEventSource<BGSActorCellEvent>* apSrc)
{
    if (arEvt.eType == BGSActorCellEvent::kEnter)
    {
        if (apSrc)
            apSrc->UnregisterSink(this);
        BSScript::IVirtualMachine* pVM = spVM;
        if (pVM)
        {
            float fElapsed = (float)(BSPrecisionTimer::GetTimer() - iStartTime) * DAT_143845854 * DAT_142c4b194;
            BSScript::Variable kResult(BSScript::TypeInfo::kFloat);
            kResult.SetFloat(fElapsed);
            pVM->ReturnLatentResult(uiStackID, kResult);
        }
        spVM.Reset();
        uiStackID = 0;
        bMoving = false;
    }
    return BSEVENT_CONTINUE;
}
} // namespace GameScript
}   // namespace f4m_1413be920

// @f4 0x1413bebb0
namespace f4m_1413bebb0 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    unsigned int QLength() const;
    void* pData;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript

extern const char DAT_142d9be98[];

namespace GameScript
{
// Moves the player for a latent debug command.  src: PC_PDB_2019 (`anonymous namespace'::LatentPlayerMover)
class LatentPlayerMover
{
public:
    enum MOVE_TYPE
    {
        kMove_Cell = 0
    };

    bool TryMovePlayer(const BSFixedString& astrDest, MOVE_TYPE aeMoveType, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);
    void FUN_1413be6b0(const BSFixedString& astrDest, MOVE_TYPE aeMoveType, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

    char pad000[0x24];
    bool bMoving;
};

// src: PC_PDB_2019 0x1413bebb0
bool LatentPlayerMover::TryMovePlayer(const BSFixedString& astrDest, MOVE_TYPE aeMoveType, unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
{
    bool bResult = astrDest.QLength() && !bMoving;
    if (bResult)
    {
        FUN_1413be6b0(astrDest, aeMoveType, auiStackID, apVM);
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142d9be98), auiStackID, BSScript::Severity_Error);
    }
    return bResult;
}
} // namespace GameScript
}   // namespace f4m_1413bebb0

// @f4 0x1413bece0
namespace f4m_1413bece0 {
extern const char DAT_142c4bb83[];

class BSFixedString
{
public:
    BSFixedString(const char* str);
    ~BSFixedString();

    const char* data;
};

namespace BSScript
{
    struct TypeInfo
    {
        union
        {
            uint64_t raw;
            uint32_t type;
        };

        TypeInfo(uint32_t t)
        {
            raw = 0;
            type = t;
        }
    };

    class Variable
    {
    public:
        TypeInfo type;
        uint64_t value;

        Variable(TypeInfo t) : type(t), value(0) {}
        ~Variable() { Cleanup(); }

        void FromString(const BSFixedString& str);

    private:
        void Cleanup();
    };

    class IVirtualMachine
    {
    public:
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
        virtual void ReturnFromLatent(unsigned int stackID, const Variable& value); // +0x188
    };
}

class ActorValueInfo
{
public:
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
    virtual const char* GetFormEditorID() const; // +0x1d0
};

class EffectSetting
{
public:
    uint8_t unk00[0x80];
    ActorValueInfo* associatedSkill; // 0x80
};

bool FUN_1413bece0(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, EffectSetting* apSelf)
{
    const char* skillName = apSelf->associatedSkill ? apSelf->associatedSkill->GetFormEditorID() : DAT_142c4bb83;
    BSFixedString name(skillName);
    BSScript::Variable result(BSScript::TypeInfo(2));
    result.FromString(name);
    apVM->ReturnFromLatent(auiStackID, result);
    return true;
}
}   // namespace f4m_1413bece0

// @f4 0x1413bedb0
namespace f4m_1413bedb0 {
extern char DAT_1438cc980[];            // the memory manager's storage
extern unsigned int DAT_1438cce00;      // its init fence

// src: PC_PDB_2019 (MemoryManager::Allocate, MemoryManager::UpdateInitState)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned) throw();

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = ctx;
    }
    ~BSAutoMemContext()
    {
        DAT_146a8c9c0 = prev;
    }
};

class EffectSetting;

namespace BSScript {

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();

    static void* operator new(size_t auiSize) throw() { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot0A();
    virtual void VSlot0B();
    virtual void VSlot0C();
    virtual void VSlot0D();
    virtual void VSlot0E();
    virtual void VSlot0F();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot1A();
    virtual void BindNativeMethod(IFunction* apFunction) = 0;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

template <class T>
struct GetRawType;

template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT>
class NativeFunction0 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType);

    NativeFunction0(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 0)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
    }

    virtual ~NativeFunction0();

protected:
    StubType pStub;
};

// src: RTTI (NativeLatentFunction0<Base, Result>: a NativeFunction0 whose stub returns bool; the result comes later)
template <class BaseT, class ResultT>
class NativeLatentFunction0 : public NativeFunction0<BaseT, bool> {
public:
    NativeLatentFunction0(
        const char* asName,
        const char* asObjName,
        typename NativeFunction0<BaseT, bool>::StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NativeFunction0<BaseT, bool>(asName, asObjName, apStub, apVM)
    {
        TypeInfo* pRetType = &this->kRetType;
        *pRetType = GetRawType<ResultT>::Get(apVM);
        this->bLatent = true;
    }

    virtual ~NativeLatentFunction0();
};

} // namespace BSScript

bool FUN_1413bece0(BSScript::IVirtualMachine* apVM, uint32_t auiStackID, EffectSetting* apEffect);   // MagicEffect.GetAssociatedSkill

namespace GameScript {

// src: PC_PDB_2019 0x1413bedb0
void BindEffectSettingToScript(const BSTSmartPointer<BSScript::IVirtualMachine>& apVM)
{
    BSAutoMemContext kMemCtx(0x17);
    apVM->BindNativeMethod(new BSScript::NativeLatentFunction0<EffectSetting, const BSFixedString&>(
        "GetAssociatedSkill", "MagicEffect", FUN_1413bece0, apVM));
}

} // namespace GameScript
}   // namespace f4m_1413bedb0
