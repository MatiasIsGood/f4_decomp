// src/f4staging/f4blk_140e40000_3_f4_mbsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x140e437b0
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_140e437b0 {
// src: PC_PDB_2019 0x140e437b0 (function name, parameter names)
// src: PDB 1.10.155 (class, base, member, method, parameter and enumerator names, layouts, virtual slots)
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

class Actor;
class TESObjectREFR;
class HandleManager;

// src: PDB 1.10.155 (enumerator ACHR_ID)
enum ENUM_FORM_ID
{
    ACHR_ID = 0x41
};

// src: PDB 1.10.155 (enumerators SIT_SLEEP_NORMAL to SIT_SLEEP_COUNT)
enum SIT_SLEEP_STATE
{
    SIT_SLEEP_NORMAL = 0,
    SIT_SLEEP_WANT_TO_SIT = 1,
    SIT_SLEEP_WAITING_FOR_SIT_ANIM = 2,
    SIT_SLEEP_IS_SITTING = 3,
    SIT_SLEEP_WANT_TO_STAND = 4,
    SIT_SLEEP_WANT_TO_SLEEP = 5,
    SIT_SLEEP_WAITING_FOR_SLEEP_ANIM = 6,
    SIT_SLEEP_IS_SLEEPING = 7,
    SIT_SLEEP_WANT_TO_WAKE = 8,
    SIT_SLEEP_COUNT = 9,
    SIT_SLEEP_RIDING_MOUNT = 3
};

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex; the low
// ten bits of the count are the references, the bits from eleven up the object's handle entry); a private
// stand-in because the shared header declares no QHandleEntryIndex and its DecRefCount counts plain references
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference, Acquire and Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (the class template, the typedefs ObjectType and H, GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > H;

    static bool GetSmartPointer(H& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (the class template, base, the typedefs ObjectType and H, the constructor from a handle)
template <class HandleManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename HandleManagerInterface::ObjectType>
{
public:
    typedef typename HandleManagerInterface::ObjectType ObjectType;
    typedef typename HandleManagerInterface::H H;

    BSPointerHandleSmartPointer(const H& ahHandle) { HandleManagerInterface::GetSmartPointer(ahHandle, *this); }
};

// src: PDB 1.10.155 (the member BSUntypedPointerHandle<21,5>::operator==(const BSUntypedPointerHandle<21,5>& ahHandle) const, which
// the shared header lacks: this free function stands in for it; its game copy is 0x14000a410): the bits are the handle's identity.
inline bool operator==(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arLeft,
                       const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
{
    return arLeft.iBits == ahHandle.iBits;
}

// src: PDB 1.10.155 (the virtual destructor, member cFormType; the size, 0x20); its other slots by their offset
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008();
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

    Actor* IsActor();

private:
    uint8_t unknown008[0x12];
    unsigned char cFormType;
    uint8_t unknown01B[0x5];
};

// src: PDB 1.10.155 (bases, IsFurniture, IsPerch, GetHandle, SetMarkerUsed and SetMarkerReserved with their
// parameters, IsDead in slot 192; the size, 0x110); its other slots by their offset
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool IsFurniture() const;
    bool IsPerch() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    bool SetMarkerUsed(unsigned int aiMarkerIndex, Actor& arActor, bool abVal, bool abIgnoreReservations);
    bool SetMarkerReserved(unsigned int aiMarkerIndex, Actor* apActor, bool abVal, bool abAllowOverwriting);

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
    virtual bool IsDead(bool) const;
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();

private:
    uint8_t unknown030[0xE0];
};

// src: PDB 1.10.155 (base, members pCurrentProcess and uiFlags, IsMount; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    bool IsMount() const { return ((uiFlags >> 1) & 1) ? true : false; }

private:
    uint8_t unknown110[0x300 - 0x110];
    class AIProcess* pCurrentProcess;
    uint8_t unknown308[0x43c - 0x308];
    unsigned int uiFlags;
    uint8_t unknown440[0x490 - 0x440];
};

// src: PDB 1.10.155 (IsActor, at its game copies 0x1400439a0 and 0x140024320)
inline Actor* TESForm::IsActor()
{
    return cFormType == ACHR_ID ? static_cast<Actor*>(this) : 0;
}

struct MiddleHighProcessData;
class BSFaceGenAnimationData;

// src: PDB 1.10.155 (members hCurrentFurniture, hOccupiedFurniture and pFaceAnimationData; the size, 0x4c0)
struct MiddleHighProcessData
{
    uint8_t unknown000[0x3a4];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCurrentFurniture;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOccupiedFurniture;
    uint8_t unknown3ac[0x3c8 - 0x3ac];
    BSFaceGenAnimationData* pFaceAnimationData;
    uint8_t unknown3d0[0x4c0 - 0x3d0];
};

struct MiddleLowProcessData;
struct HighProcessData;

// src: PDB 1.10.155 (members pMiddleLow, pMiddleHigh and pHigh, InitLoadGameFurniture and ClearFurniture with their
// parameters; the size, 0xe8)
class AIProcess
{
public:
    void InitLoadGameFurniture(Actor* pactor, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spFurniture, unsigned int iMarkerID);
    void ClearFurniture(Actor& arActor, SIT_SLEEP_STATE aNewState);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    uint8_t unknown018[0xe8 - 0x18];
};

// src: PDB 1.10.155 (ExistInSameSpace and its parameters)
namespace TESObjectREFR_Util
{
    bool ExistInSameSpace(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2, bool abSameIfSameLandData);
}

// Initialises the furniture saved with a loaded game for the actor: while the actor is alive and either in the
// furniture's space or on a perch, the furniture's marker is used when it is the occupied furniture and reserved
// otherwise; in every other case the actor's furniture is cleared.
void AIProcess::InitLoadGameFurniture(Actor* pactor, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spFurniture, unsigned int iMarkerID)
{
    if (spFurniture && pactor && pMiddleHigh)
    {
        if (spFurniture->IsFurniture() || (spFurniture->IsActor() && spFurniture->IsActor()->IsMount()))
        {
            if (!pactor->IsDead(false) && (TESObjectREFR_Util::ExistInSameSpace(pactor, spFurniture, true) || spFurniture->IsPerch()))
            {
                if (spFurniture && iMarkerID != static_cast<unsigned int>(-1))
                {
                    if (pMiddleHigh->hOccupiedFurniture == spFurniture->GetHandle())
                        spFurniture->SetMarkerUsed(iMarkerID, *pactor, true, true);
                    else
                        spFurniture->SetMarkerReserved(iMarkerID, pactor, true, false);
                }
            }
            else
                ClearFurniture(*pactor, SIT_SLEEP_COUNT);
        }
        else
            ClearFurniture(*pactor, SIT_SLEEP_COUNT);
    }
}
}   // namespace f4m_140e437b0
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
