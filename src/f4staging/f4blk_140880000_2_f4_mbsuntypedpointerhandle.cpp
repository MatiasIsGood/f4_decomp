// src/f4staging/f4blk_140880000_2_f4_mbsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140882b10
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_140882b10 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140882b10 (function name, the locals)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and layout names of the stand-in types; untouched ranges are gaps named by their offset)

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatPath;
class CombatPathController;
class HandleManager;

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignments, the conversion, the dereference, getPtr, the comparisons, Acquire and Release)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    NiPointer(T* apObject) : m_pObject(apObject) { m_pObject = Acquire(m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }
    bool operator==(const NiPointer& arPtr) const { return m_pObject == arPtr.m_pObject; }
    bool operator==(T* apObject) const { return m_pObject == apObject; }
    bool operator!=(const NiPointer& arPtr) const { return m_pObject != arPtr.m_pObject; }
    bool operator!=(T* apObject) const { return m_pObject != apObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

// Handle-table entry stand-in, size 0x10 (gaps named by offset)
struct HandleEntry
{
    unsigned int unknown000;
    unsigned int unknown004;
    void* unknown008;
};

// DAT_1438cd030, the handle entry table (a stand-in: its stride and the object pointer at +8 are measured, the rest is unproven)
extern HandleEntry DAT_1438cd030[];

// src: PDB 1.10.155 (the interface: GetSmartPointer with its parameters, both overloads)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            unsigned int uiIndex = aHandle.iBits & 0x1fffff;
            unsigned int uiAgeBits = aHandle.iBits & 0x3e00000;
            HandleEntry* pEntry = &DAT_1438cd030[uiIndex];
            BSHandleRefObject* pHandleObject = static_cast<BSHandleRefObject*>(pEntry->unknown008);
            T* pObject = pHandleObject ? static_cast<T*>(pHandleObject) : (T*)0;
            spSmartPointerOut = pObject;
            if (((pEntry->unknown000 >> 26) & 1) == 0 || (pEntry->unknown000 & 0x3e00000) != uiAgeBits || (spSmartPointerOut->NiRefObject::GetRefCount() >> 11) != uiIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = (T*)0;
            }
        }
        else
            spSmartPointerOut = (T*)0;
        return spSmartPointerOut != (T*)0;
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// BSUntypedPointerHandle<21,5>::hNull (src: PDB 1.10.155), the empty handle: a static member the shared map does not name
extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

// src: PDB 1.10.155 (the proxy class: its constructors with their parameters and its members)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject) : pObject(apObject), hObject(ahObject) {}
    CombatHandlePtrProxy(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject) : pObject(0), hObject(ahObject) {}
    CombatHandlePtrProxy(T* apObject) : pObject(apObject), hObject() {}

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

// src: PDB 1.10.155 (class, the constructors with their parameters, the assignment, the conversions, the dereference, QObject and the members)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy) : spObject(), pObject(arProxy.pObject)
    {
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject = pObject ? DAT_1438cce04 : arProxy.hObject;
        if (hObject.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(hObject, spObject);
            pObject = spObject;
        }
    }

    CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject) : spObject()
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahObject, spObject);
    }

    CombatHandlePtr() : spObject(), pObject(0) {}

    T* operator=(T* apObject) { return pObject = apObject; }
    operator T*() const { return pObject; }
    operator T&() const { return *spObject; }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* QObject() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// src: PDB 1.10.155 (class template, members, the constructor with its parameter, the conversion, Check, CheckAll, GetMasked, GetValue, QFlags, Set with its parameters, SetValue with its parameters)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    operator int() const { return Flags; }
    bool Check(int aFlags) const;
    bool CheckAll(int aFlags) const;
    int GetMasked(int aMask) const;
    int GetValue(unsigned int auiOffset, int aMask) const { return (Flags >> auiOffset) & aMask; }
    int QFlags() const;
    void Set(int aFlags, bool abValue)
    {
        if (abValue)
            Flags |= aFlags;
        else
            Flags &= ~aFlags;
    }
    void SetValue(unsigned int auiOffset, int aMask, int aValue) { Flags = (Flags & ~(aMask << auiOffset)) | ((aValue & aMask) << auiOffset); }

    T Flags;
};

// AITimer::fTimer (src: PDB 1.10.155), the current AI time: a .data float with no name in the shared map
extern float DAT_145ac7a08;

// fCombatFollowTargetRetryTime's value (src: PDB 1.10.155): a .rdata float with no name in the shared map
extern float DAT_143724650;

// src: PDB 1.10.155 (class, members at their offsets, Reset with its parameter, the size 0x8)
class AITimer
{
public:
    void Reset(float afTargetTime)
    {
        fStartTime = DAT_145ac7a08;
        fTargetTime = afTargetTime;
    }

    float fStartTime;
    float fTargetTime;
};

// src: PDB 1.10.155 (classes, the virtual destructor and virtual slot 2, the size 0x10)
class CombatObjectBase : public NiRefObject
{
public:
    virtual ~CombatObjectBase();
    virtual unsigned int GetObjectType() const = 0;
};

class CombatObjectSaveLoadManager;
class CombatObjectSharedSaveLoadManager;

// src: PDB 1.10.155 (the class template over its instance, virtual slots 3 and 4, the size 0x10)
template <class TOMaker, class TMaker, class TSaveBuffer, class TLoadBuffer>
class CombatObjectT : public CombatObjectBase
{
public:
    virtual void SaveGame(TSaveBuffer*) const = 0;
    virtual void LoadGame(TLoadBuffer*) = 0;
};

// src: PDB 1.10.155 (base, the size 0x10)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// src: PDB 1.10.155 (base, the size 0x10)
class CombatSharedObject : public CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// src: PDB 1.10.155 (class, the enumeration STATE with its enumerators, virtual slots 5 to 7, QState, SetState with its parameter, QPriority, SetPriority, QActive, QFinished, QCompleted, QWaiting, QFailed, QShared, the constructor and the member at its offset, the size 0x18)
class CombatMovementRequest : public CombatSharedObject
{
public:
    enum STATE
    {
        NONE = 0,
        ACTIVE = 1,
        COMPLETED = 2,
        FAILED = 3,
        WAITING = 4,
        STATE_COUNT = 5
    };

    enum PRIORITY
    {
        LOW = 0,
        MEDIUM = 1,
        HIGH = 2,
        PRIORITY_COUNT = 3
    };

    CombatMovementRequest(PRIORITY);

    virtual void SaveGame(BGSSaveGameBuffer*) const;
    virtual void LoadGame(BGSLoadGameBuffer*);
    virtual void Start();
    virtual void Update();
    virtual void Clear();

    PRIORITY QPriority() const;
    void SetPriority(PRIORITY aValue);
    STATE QState() const;
    void SetState(STATE aValue) { Flags.SetValue(29, 7, aValue); }
    bool QActive() const;
    bool QFinished() const;
    bool QCompleted() const;
    bool QWaiting() const;
    bool QFailed() const;
    bool QShared() const;

    CombatFlagsT<int> Flags;
    uint8_t unknown014[0x4];
};

// src: PDB 1.10.155 (class, members at their offsets, virtual slots 5 to 7 in the PDB's order, SetFlag with its parameters, the size 0x40)
class CombatPath : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer*) const;
    virtual void LoadGame(BGSLoadGameBuffer*);
    virtual void Update();
    virtual void Queue();
    virtual void Start();

    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }

    uint8_t unknown010[0x10];
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

// src: PDB 1.10.155 (class, CreateFollowPath with its parameters)
class CombatPathUtilities
{
public:
    static CombatPath* CreateFollowPath(Actor* apActor, Actor* apTarget, float afDistance, CombatFlagsT<__int64> aParameters);
};

// src: PDB 1.10.155 (base, members at their offsets, virtual slot 5, the constructor and the size 0x30)
class CombatMovementRequestFollowActor : public CombatMovementRequest
{
public:
    CombatMovementRequestFollowActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float, CombatPath*, PRIORITY);
    CombatMovementRequestFollowActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float, PRIORITY);
    CombatMovementRequestFollowActor();

    virtual void Start();

    NiPointer<CombatPath> spPath;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    float fDistance;
};

// src: PC_PDB_2019 0x140882b10
void CombatMovementRequestFollowActor::Start()
{
    CombatHandlePtr<Actor> spactor(hActor);
    CombatHandlePtr<Actor> sptarget(hTarget);

    if (spactor.spObject && sptarget.spObject)
    {
        CombatPath* pPath = spPath ? spPath.getPtr() : CombatPathUtilities::CreateFollowPath(spactor.spObject.getPtr(), sptarget.spObject.getPtr(), fDistance, 6); // Q14: an existing-or-newly-created path pointer, kept for the bytes (the PDB lists no such local); with a plain conditional assignment instead it is 332 B against 337 B
        spPath = pPath;

        spPath->RetryTimer.Reset(DAT_143724650);
        spPath->Flags.Set(0x10, false);
        spPath->Start();
        SetState(ACTIVE);
    }
    else
        SetState(FAILED);
}
}   // namespace f4m_140882b10
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
