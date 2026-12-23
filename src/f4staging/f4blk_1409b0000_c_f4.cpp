// src/f4staging/f4blk_1409b0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <float.h>
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x1409bc4a0
namespace f4m_1409bc4a0 {
extern long DAT_145c08e70;
extern float DAT_145ac7a08;
class NiRefObject {
public:
 virtual ~NiRefObject();
 unsigned int m_uiRefCount;
 NiRefObject():m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
};
class CombatObjectSaveLoadManager; class BGSSaveGameBuffer; class BGSLoadGameBuffer;
template<class T,class Manager,class Save,class Load> class CombatObjectT : public NiRefObject {};
class CombatObject : public CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer> {};
template<class T> class CombatFlagsT { public: T bits; CombatFlagsT():bits(0) {} };
class CombatViewController;
class CombatController { public: void AddViewController(CombatViewController*); };
namespace BSRandom { float Float(float,float); }
template<int I,int A> class BSUntypedPointerHandle {
public: unsigned int iBits;
 BSUntypedPointerHandle(const BSUntypedPointerHandle& other):iBits(other.iBits) {}
};
template<class T,class H> class BSPointerHandle : public H {};
class TESObjectREFR;
class AITimer {
public:
 float fStartTime,fTargetTime;
 AITimer():fStartTime(-FLT_MAX),fTargetTime(-FLT_MAX) {}
 void Start(float duration,float delay) { float start=DAT_145ac7a08+delay; fTargetTime=duration; fStartTime=start-duration; }
};
class CombatViewController : public CombatObject {
public:
 enum PRIORITY { PRIORITY_DEFAULT=0 };
 virtual ~CombatViewController();
 NiPoint3 ViewLocation;
 CombatController* pCombatController;
 PRIORITY ePriority;
 CombatFlagsT<int> Flags;
 CombatViewController(CombatController* controller,PRIORITY priority):pCombatController(controller),ePriority(priority) { pCombatController->AddViewController(this); }
};
class CombatViewControllerGlance : public CombatViewController {
public:
 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hRef;
 AITimer Timer;
 CombatViewControllerGlance(CombatController*,PRIORITY,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float,float);
 virtual ~CombatViewControllerGlance();
};
// src: PC_PDB_2019 0x1409bc4a0
CombatViewControllerGlance::CombatViewControllerGlance(CombatController* controller,PRIORITY priority,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > ref,float start,float time)
 :CombatViewController(controller,priority),hRef(ref)
{
 if(!(time>0)) time=BSRandom::Float(0.25f,0.4f);
 Timer.Start(time,start);
}
}   // namespace f4m_1409bc4a0

// @f4 0x1409bc5e0
namespace f4m_1409bc5e0 {
// addr: 0x1409bc5e0
// src: reasoned; PC_PDB_2019 0x1409bc5e0 (CombatViewControllerGlance::SaveGame, param apSaveGameBuffer)

struct BSHandleRefObject_1409bc5e0 {
    virtual void V00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct TESObjectREFR_1409bc5e0 {
    char pad00[0x20];
    BSHandleRefObject_1409bc5e0 handleRef;
};

struct NiPointer_1409bc5e0 {
    TESObjectREFR_1409bc5e0* m_pObject;

    ~NiPointer_1409bc5e0() throw() {
        if (m_pObject) {
            BSHandleRefObject_1409bc5e0* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct BSPointerHandle_1409bc5e0 {
    uint32_t uiHandle;
};

struct AITimer_1409bc5e0 {
    float fStart;
    float fTarget;
};

struct CombatViewControllerGlance_1409bc5e0 {
    char pad00[0x30];
    BSPointerHandle_1409bc5e0 hTarget;
    AITimer_1409bc5e0 Timer;
};

void FUN_1409bbec0(const CombatViewControllerGlance_1409bc5e0* apThis, void* apSaveGameBuffer);
bool FUN_14000ab60(BSPointerHandle_1409bc5e0& ahRef, TESObjectREFR_1409bc5e0*& aspOut);
void FUN_140d09aa0(void* apSaveGameBuffer, const TESObjectREFR_1409bc5e0* apForm, uint32_t auiFlags);
void FUN_140e8f060(const AITimer_1409bc5e0* apTimer, void* apSaveGameBuffer);

void FUN_1409bc5e0(const CombatViewControllerGlance_1409bc5e0* apThis, void* apSaveGameBuffer) {
    FUN_1409bbec0(apThis, apSaveGameBuffer);
    {
        BSPointerHandle_1409bc5e0 hRef = apThis->hTarget;
        TESObjectREFR_1409bc5e0* raw = 0;
        FUN_14000ab60(hRef, raw);
        NiPointer_1409bc5e0 spRef;
        spRef.m_pObject = raw;
        FUN_140d09aa0(apSaveGameBuffer, spRef.m_pObject, 0);
    }
    FUN_140e8f060(&apThis->Timer, apSaveGameBuffer);
}
}   // namespace f4m_1409bc5e0

// @f4 0x1409bc730
namespace f4m_1409bc730 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A point in space.  src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& aPoint)
    {
        x = aPoint.x;
        y = aPoint.y;
        z = aPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();
    // vtable slots 0x008-0x3d0 are not used here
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
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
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
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual NiPoint3 GetLookingAtLocation() const;

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases; TESObjectREFR::GetLookingAtLocation at vtable slot 0x3d8)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

class CombatController;

// Combat flag bits.  src: PC_PDB_2019 CombatFlagsT<int>
template <class T>
class CombatFlagsT {
public:
    T Flags;
};

// A timer.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    float fStartTime;
    float fTargetTime;
};

// Where a combat actor looks.  src: PC_PDB_2019 CombatViewController
class CombatViewController : public CombatObject {
public:
    // src: PC_PDB_2019 CombatViewController::PRIORITY
    enum PRIORITY {
    };

    NiPoint3 ViewLocation;
    CombatController* pCombatController;
    PRIORITY ePriority;
    CombatFlagsT<int> Flags;
};

// Glances at a reference.  src: PC_PDB_2019 CombatViewControllerGlance
class CombatViewControllerGlance : public CombatViewController {
protected:
    void UpdateViewLocation();

public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    AITimer Timer;
};

// Looks where the glanced-at reference is looking, and marks the view location as set.
// src: PC_PDB_2019 0x1409bc730
void CombatViewControllerGlance::UpdateViewLocation()
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
    if (spRef) {
        ViewLocation = spRef->GetLookingAtLocation();
        Flags.Flags |= 1;
    }
}
}   // namespace f4m_1409bc730

// @f4 0x1409bc8d0
namespace f4m_1409bc8d0 {
// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t uiRefCount;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

// src: PC_PDB_2019 (NiPoint3A)
__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
    }
};

// NiPoint3::ZERO
extern const NiPoint3 DAT_145c08da0;

class TESFile;

// src: RTTI (Actor; its BSHandleRefObject base sits at +0x20)
class Actor : public TESForm, public BSHandleRefObject {
public:
    // src: PC_PDB_2019 0x140db05a0
    bool ComputePathLookAtPoint(float afMinDistance, float afMaxDistance, float afLookAhead, NiPoint3A& arPoint) const;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    // Handles are copied by value.
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}

    bool IsValid() const { return iBits != 0; }

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& aHandle) : Handle(aHandle) {}
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// The handle that names no object.
extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;

// src: PC_PDB_2019 HandleManager
class HandleManager;

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// A cached object pointer, or the handle to look it up through when nothing is cached.
// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>)
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apObject, const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}

    T* pObject;                                                   // 00
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;   // 08
};

// Resolves a CombatHandlePtrProxy: the looked-up object (kept alive) or the cached one.
// src: PC_PDB_2019 (CombatHandlePtr<Actor>)
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.IsValid()) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject.m_pObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    T* const& GetPtr() const { return pObject; }
    operator T*() const { return GetPtr(); }
    T* operator->() const { return GetPtr(); }

    NiPointer<T> spObject;   // 00
    T* pObject;              // 08
};

// src: PC_PDB_2019 (CombatController, reduced)
class CombatController {
public:
    ActorHandle GetAttackerHandle() const { return hAttacker; }
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, GetAttackerHandle()); }

    uint64_t unk0;
    uint64_t unk8;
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
    ActorHandle hAttacker;                    // 068
    uint32_t unk6c;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    Actor* spCachedAttacker;                  // 178
};

// src: PC_PDB_2019 BSRandom
namespace BSRandom {
    // src: PC_PDB_2019 0x141b12e50
    float Float(float afMin, float afMax);
}

// The current game time.
extern float DAT_145ac7a08;

extern float DAT_1437226a0;
extern float DAT_1437226b8;
extern float DAT_1437226d0;
extern float DAT_1437226e8;
extern float DAT_143722700;
extern float DAT_143722718;
extern float DAT_143722730;
extern float DAT_143722748;

// src: PC_PDB_2019 (AITimer)
class AITimer {
public:
    void Start(float afDuration)
    {
        fStartTime = DAT_145ac7a08;
        fTargetTime = afDuration;
    }
    bool Expired() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }

    float fStartTime;    // 00
    float fTargetTime;   // 04
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject {
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;   // 08
};

// A word of flag bits with inline set/clear/test.
class CombatFlags {
public:
    bool IsSet(uint32_t aiFlag) const { return (iFlags & aiFlag) != 0; }
    void Set(uint32_t aiFlag) { iFlags |= aiFlag; }
    void Clear(uint32_t aiFlag) { iFlags &= ~aiFlag; }

    uint32_t iFlags;
};

// src: PC_PDB_2019 (CombatViewController)
class CombatViewController : public CombatObject {
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Update();

    NiPoint3 ViewLocation;                 // 10
    CombatController* pCombatController;   // 20
    int32_t ePriority;                     // 28
    CombatFlags Flags;                     // 2c
};

// src: PC_PDB_2019 (CombatViewController::CombatViewControllerPath)
class CombatViewControllerPath : public CombatViewController {
public:
    virtual void Update();

    AITimer Timer;   // 30
};

// Looks along the attacker's path; a found point is held for a while, a miss retries sooner.
// src: PC_PDB_2019 0x1409bc8d0
void CombatViewControllerPath::Update()
{
    if (Timer.Expired()) {
        if (Flags.IsSet(1)) {
            Flags.Clear(1);
            Timer.Start(BSRandom::Float(DAT_1437226d0, DAT_1437226e8));
        } else {
            CombatHandlePtr<Actor> spattacker(pCombatController->GetAttacker());
            NiPoint3A viewLocation(DAT_145c08da0);
            if (spattacker->ComputePathLookAtPoint(DAT_143722700, DAT_143722718, DAT_143722730, viewLocation)) {
                ViewLocation = viewLocation;
                Flags.Set(1);
            }
            Timer.Start(Flags.IsSet(1) ? BSRandom::Float(DAT_1437226a0, DAT_1437226b8) : DAT_143722748);
        }
    }
}
}   // namespace f4m_1409bc8d0
