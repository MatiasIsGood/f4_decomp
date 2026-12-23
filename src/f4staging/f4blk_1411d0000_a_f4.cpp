// src/f4staging/f4blk_1411d0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "NiRefObject.h"

// @f4 0x1411da100
namespace f4m_1411da100 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();         // 00

    void* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class MovementControllerNPC;
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<MovementControllerNPC,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;                 // 00
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dadbf0
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry DAT_1438cd030[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(entry.m_pObject);
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arHandle.m_handle.m_handle = 0;
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};
template class BSPointerHandleManagerInterface<Actor, HandleManager>;

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }
    operator T*() const { return spObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: reasoned layout (a counted object: deleting destructor in slot 0, the count at 08)
class CombatPathRequest
{
public:
    virtual ~CombatPathRequest();

    long uiRefCount;            // 08
};

// src: reasoned name (a counting pointer to a counted object; deleted when the last reference goes)
template <class T>
class CountedPtr
{
public:
    explicit CountedPtr(T* apObject) : pObject(apObject)
    {
        if (apObject)
            _InterlockedIncrement(&apObject->uiRefCount);
    }
    ~CountedPtr()
    {
        T* p = pObject;
        if (p) {
            if (_InterlockedDecrement(&p->uiRefCount) == 0)
                delete p;
        }
    }

    T* pObject;

private:
    CountedPtr(const CountedPtr&);
    CountedPtr& operator=(const CountedPtr&);
};

// src: reasoned name (the identifier of a movement interface)
struct MovementInterfaceID
{
    uint32_t uiID;
};

// src: reasoned name (the path manager interface id of the movement controller)
extern MovementInterfaceID DAT_146594838;
// src: reasoned name (the path following interface id of the movement controller)
extern MovementInterfaceID DAT_1465948e0;

// src: reasoned layout (the path manager interface; numbered stand-ins in front of the request check)
class IMovementPathManager
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual int GetPathRequestState(const CountedPtr<CombatPathRequest>& aspRequest) const;   // 40
};

// src: reasoned layout (the path following interface; numbered stand-ins in front of the segment count)
class IMovementPathFollowing
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual int GetRemainingSegmentCount() const;   // a8
};

// src: RTTI (MovementControllerNPC; numbered stand-ins in front of the interface query)
class MovementControllerNPC
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void* QueryInterface(const MovementInterfaceID& arID);    // 18
};

// src: PC_PDB_2019 (CombatObject; the object base of the combat AI, 0x10 bytes)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatPath; 0x40 bytes)
// src: reasoned layout (numbered stand-ins for the virtual functions; the members from 14 on are not used here)
class CombatPath : public CombatObject
{
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual bool CheckFinalPathSegment() const;         // 58
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual CombatPathRequest* GetPathRequest() const;  // 90

    BSPointerHandle<Actor> hActor;  // 10
    uint32_t eState;                // 14
    uint32_t eLastState;            // 18
    uint32_t eSpeed;                // 1c
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    uint64_t unk30;                 // 30
    uint64_t unk38;                 // 38
};

// src: PC_PDB_2019 0x1411da100
bool CombatPath::CheckFinalPathSegment() const
{
    bool result = false;
    CombatHandlePtrProxy<Actor> spactor(hActor);
    CountedPtr<CombatPathRequest> sprequest(GetPathRequest());
    Actor* pActor = spactor;
    if (pActor) {
        IMovementPathManager* pManager =
            static_cast<IMovementPathManager*>(pActor->QMovementControllerNPC()->QueryInterface(DAT_146594838));
        if (pManager && pManager->GetPathRequestState(sprequest) == 2) {
            IMovementPathFollowing* pFollowing =
                static_cast<IMovementPathFollowing*>(pActor->QMovementControllerNPC()->QueryInterface(DAT_1465948e0));
            if (pFollowing)
                result = pFollowing->GetRemainingSegmentCount() <= 1;
            else
                result = false;
        }
    }
    return result;
}
}   // namespace f4m_1411da100

// @f4 0x1411da9d0
namespace f4m_1411da9d0 {
// src: PC_PDB_2019 0x1411da9d0
// CombatPath::SetAccelerationDecelerationMult

class CombatPathController;
class IPathController;
class CombatObject;
class CombatPath;
class HandleManager;

// The smart pointer the handle manager fills
template <class T>
class NiPointer
{
public:
    NiPointer() : _ptr(nullptr) {}
    NiPointer(T* apObject) : _ptr(apObject)
    {
        if (_ptr)
            _ptr->IncRefCount();
    }
    NiPointer(const NiPointer& a_other) : _ptr(a_other._ptr)
    {
        if (_ptr)
            _ptr->IncRefCount();
    }
    // Takes ownership of an object and keeps it alive
    void Attach(T* apObject)
    {
        _ptr = apObject;
        if (apObject)
            apObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (_ptr)
            _ptr->DecRefCount();
    }

    T* _ptr;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& a_handle, NiPointer<T>& a_ptr);
};

// Base of the path controllers: reference count at 0x8 and a delete that takes a flag
class PathController
{
public:
    virtual void Delete(unsigned int aiDelete);   // slot 0
    virtual float GetMaxSpeed();   // slot 1
    virtual float GetMaxAcceleration();   // slot 2
    virtual float GetMaxDeceleration();   // slot 3
    virtual float GetMaxRotationSpeedMult();   // slot 4
    virtual void GetVelocity(NiPoint3& arVelocity);   // slot 5
    virtual unsigned int GetParametersCRC();   // slot 6

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0)
            Delete(1);
    }

    unsigned int m_uiRefCount;   // 0x8
    unsigned int unused00c;   // 0xc
    NiPoint3 Velocity;   // 0x10
    float fMaxSpeed;   // 0x1c
    float fAcceleration;   // 0x20
    float fDeceleration;   // 0x24
    float fMaxRotationSpeedMult;   // 0x28
};

class IPathController : public PathController {};

class CombatPathController : public PathController
{
public:
    unsigned char unused030[0xd0];
    NiPointer<IPathController> spPathController;   // 0x100
};

struct CombatPathVTable
{
    void* unused000[17];
    CombatPathController* (*GetPathController)(CombatPath* apThis);   // slot 17
};

struct AITimer { unsigned char unused000[8]; };

class CombatPath
{
public:
    virtual void SetAccelerationDecelerationMult(float afAccelerationMult, float afDecelerationMult);

    unsigned char unused008[8];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;   // 0x10
    int eState;   // 0x14
    int eLastState;   // 0x18
    int eSpeed;   // 0x1c
    AITimer RetryTimer;   // 0x20
    AITimer WaitTimer;   // 0x28
    NiPointer<CombatPathController> spPathController;   // 0x30
    int Flags;   // 0x38
};

namespace BSCRC32
{
    enum ForceCaseMode { kForceNoCase, kForceUpper, kForceLower };

    unsigned int GenerateCRC(unsigned int& auiCrc, const char* __restrict apchData, ForceCaseMode aeForceCaseMode, unsigned int auiLength);
}

extern unsigned int DAT_1458ceaf0;   // CRC of the movement parameters

float FUN_140d87570(const Actor* apThis);   // Actor::GetNormalizedAcceleration
float FUN_140d875a0(const Actor* apThis);   // Actor::GetNormalizedDeceleration

// The actor the path belongs to, resolved from the handle
struct ActorSlot
{
    NiPointer<Actor> sp;
    unsigned int unused008[2];
};

inline void CopyPoint(NiPoint3& a_dst, const NiPoint3& a_src) { a_dst.x = a_src.x; a_dst.y = a_src.y; a_dst.z = a_src.z; }
void CombatPath::SetAccelerationDecelerationMult(float afAccelerationMult, float afDecelerationMult)
{
    CombatPathController* pController = (*reinterpret_cast<const CombatPathVTable* const*>(this))->GetPathController(this);
    NiPointer<CombatPathController> spPathController;
    spPathController.Attach(pController);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > handle = hActor;
    ActorSlot spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor.sp);

    if (spPathController._ptr)
    {
        if (spactor.sp._ptr)
        {
            NiPointer<IPathController> spController(spPathController._ptr->spPathController);
            Actor* pActor = spactor.sp._ptr;

            if (spController._ptr)
            {
                unsigned int uiParametersCRC = DAT_1458ceaf0;
                if (uiParametersCRC == 0)
                {
                    BSCRC32::GenerateCRC(DAT_1458ceaf0, "MovementParameters", BSCRC32::kForceNoCase, 0);
                    uiParametersCRC = DAT_1458ceaf0;
                }

                if (spController._ptr->GetParametersCRC() == uiParametersCRC)
                {
                    float fAcceleration;
                    if (afAccelerationMult >= 0.0f)
                        fAcceleration = FUN_140d87570(pActor) * afAccelerationMult;
                    else
                        fAcceleration = spController._ptr->GetMaxAcceleration();

                    float fDeceleration;
                    if (afDecelerationMult >= 0.0f)
                        fDeceleration = FUN_140d875a0(pActor) * afDecelerationMult;
                    else
                        fDeceleration = spController._ptr->GetMaxDeceleration();

                    NiPoint3 Velocity;
                    spController._ptr->GetVelocity(Velocity);
                    float maxRotationSpeedMult = spController._ptr->GetMaxRotationSpeedMult();
                    float maxSpeed = spController._ptr->GetMaxSpeed();
                    spController._ptr->fAcceleration = fAcceleration;
                    spController._ptr->fMaxSpeed = maxSpeed;
                    spController._ptr->fDeceleration = fDeceleration;
                    CopyPoint(spController._ptr->Velocity, Velocity);
                    spController._ptr->fMaxRotationSpeedMult = maxRotationSpeedMult;
                }
            }
        }
    }
}
}   // namespace f4m_1411da9d0

// @f4 0x1411dad90
namespace f4m_1411dad90 {
// src: PC_PDB_2019 0x1411dad90 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method, parameter and enumeration names, slots, bases, layouts, the save
// helpers' layering)

class TESObjectREFR;
class Actor;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

class HandleManager;

// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the object the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (base)
class Actor : public TESObjectREFR
{
};

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID and the SaveFormID
// template for a handle with its local spForm, with their parameters); the handle overload resolves the handle and
// saves the form it names, as the game's own copies of them do (SaveFormID<Actor, BSUntypedPointerHandle<21,5> >
// 0x14001e1d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class BGSLoadGameBuffer;
class CombatObject;
class CombatObjectSaveLoadManager;

// src: PDB 1.10.155 (the virtual destructor, DeleteThis, GetObjectType, SaveGame and LoadGame in slots 0 to 4; the
// size, 0x10)
class CombatObjectBase
{
public:
    virtual ~CombatObjectBase();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const = 0;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) = 0;

private:
    uint8_t unknown008[0x8];
};

template <class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

// src: PDB 1.10.155 (base, SaveGame, Save and its parameters)
template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
    : public CombatObjectBase
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    static void Save(BGSSaveGameBuffer* apSaveGameBuffer, CombatObject* apCombatObject);
};

// src: PDB 1.10.155 (base)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// src: PDB 1.10.155 (base)
class CombatPathController : public CombatObject
{
};

// src: PDB 1.10.155 (SaveGame; the size, 0x8)
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x8];
};

// src: PDB 1.10.155 (member, SaveGame)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T Flags;
};

// src: PDB 1.10.155 (base, members, the enumerations' names, SaveGame; the size, 0x40)
class CombatPath : public CombatObject
{
public:
    enum STATE
    {
    };
    enum SPEED
    {
    };

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

// Saves the combat object, then the actor the handle names (none when the handle is stale), the path's state, last
// state and speed, its wait and retry timers, its flags and its path controller. The enumerations go through
// SaveDataEndian with their own size, as the game's code calls it. The metadata argument is unused by these writes and
// the game's code shows no value for it: written 0.
void CombatPath::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObject::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(hActor, 0);
    apSaveGameBuffer->SaveDataEndian(&eState, sizeof(eState), sizeof(eState), 0);
    apSaveGameBuffer->SaveDataEndian(&eLastState, sizeof(eLastState), sizeof(eLastState), 0);
    apSaveGameBuffer->SaveDataEndian(&eSpeed, sizeof(eSpeed), sizeof(eSpeed), 0);
    WaitTimer.SaveGame(apSaveGameBuffer);
    RetryTimer.SaveGame(apSaveGameBuffer);
    Flags.SaveGame(apSaveGameBuffer);
    CombatObject::Save(apSaveGameBuffer, spPathController);
}
}   // namespace f4m_1411dad90
