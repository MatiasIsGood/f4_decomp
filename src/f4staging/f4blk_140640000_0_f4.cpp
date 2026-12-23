// src/f4staging/f4blk_140640000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1406409a0
namespace f4m_1406409a0 {
// src: PC_PDB_2019 0x1406409a0
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    char pad00[0x20];
    BSHandleRefObject kHandleRefObject; // +0x20
};

template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->kHandleRefObject.DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <int A, int B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : uiHandle(rhs.uiHandle) {}
    unsigned int uiHandle;
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& rhs) : H(rhs) {}
};

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arSmartPointer);


namespace TESTrapHitEvent { enum TrapHitEventType { kHit = 0 }; }
namespace hknpMotionPropertiesId { enum Preset { kInvalid = 0xffff }; }
namespace TESObjectREFR_Events
{
    void SendTrapHit(TESTrapHitEvent::TrapHitEventType aeType, const NiPointer<TESObjectREFR>& arspTrap, const NiPointer<TESObjectREFR>& arspTarget,
                     const hkVector4f& arLocation, const hkVector4f& arVelocity, unsigned int auiMaterial, bool abFlag, hknpMotionPropertiesId::Preset aePreset);
}

static __forceinline NiPointer<TESObjectREFR> GetRef_1406409a0(BSPointerHandle<TESObjectREFR> ahHandle)
{
    NiPointer<TESObjectREFR> sp;
    FUN_14000ac90(ahHandle, sp);
    return sp;
}

class ZoneEntry
{
public:
    char pad00[0x1c];
    BSPointerHandle<TESObjectREFR> hRef; // +0x1c
    void* pTargets;                      // +0x20
};

class TargetEntry
{
public:
    virtual ~TargetEntry();
    bool bFlag : 1;                      // +0x08
    char pad09[0x13];
    BSPointerHandle<TESObjectREFR> hRef; // +0x1c
    char pad20[0x20];
    unsigned int uiMaterial;             // +0x40
};

class TrapTargetEntry : public TargetEntry
{
public:
    virtual void DataSetupFinished(ZoneEntry* apZone, bool abIsNewlyAdded);
};

void TrapTargetEntry::DataSetupFinished(ZoneEntry* apZone, bool abIsNewlyAdded)
{
    if (abIsNewlyAdded)
    {
        NiPointer<TESObjectREFR> spref = GetRef_1406409a0(hRef);
        if (spref)
        {
            hkVector4f trapLoc; trapLoc.setZero();
            hkVector4f trapVel; trapVel.setZero();
            const bool bFlagCopy = bFlag;
            const unsigned int uiMaterialCopy = uiMaterial;
            TESObjectREFR_Events::SendTrapHit(TESTrapHitEvent::kHit, GetRef_1406409a0(apZone->hRef), spref, trapLoc, trapVel, uiMaterialCopy, bFlagCopy, hknpMotionPropertiesId::kInvalid);
        }
    }
}
}   // namespace f4m_1406409a0

// @f4 0x140640ae0
namespace f4m_140640ae0 {
class HandleManager;

// src: PC_PDB_2019 0x140411410 (handle type of TESObjectREFR::GetHandle)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 0x140411410
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; reference count at 08, released through DeleteThis)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR : TESForm, BSHandleRefObject)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();   // src: PC_PDB_2019 0x140411410
};

// src: PC_PDB_2019 0x140641870 (NiPointer<TESObjectREFR> parameter of BodyInTrigger)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: modding-community layout (scoped owner of a reference looked up by handle; releases it at scope end)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const BSPointerHandle<T>& arHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, *this);
    }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 0x14063baf0 (hknpBodyId is a struct; invalid value 0x7fffffff)
struct hknpBodyId
{
    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
    uint32_t value() const { return m_serialAndIndex; }

    uint32_t m_serialAndIndex;                  // 00
};

// src: reasoned layout (Havok hknpBody: transform, then the body flags; 0x90 bytes per body)
class hknpBody
{
public:
    enum FlagsEnum { IS_STATIC = 1, IS_DYNAMIC = 2 };

    // A body slot is in use when the body is static or dynamic.
    unsigned int isValid() const { return m_flags & (IS_STATIC | IS_DYNAMIC); }

    float m_rotation[3][4];                     // 00
    float m_position[4];                        // 30
    uint32_t m_flags;                           // 40
    uint32_t m_collisionFilterInfo;             // 44
    const void* m_shape;                        // 48
    uint64_t unk50;                             // 50
    uint64_t unk58;                             // 58
    hknpBodyId m_id;                            // 60
    uint32_t unk64;                             // 64
    uint64_t unk68;                             // 68
    uint64_t unk70;                             // 70
    uint64_t unk78;                             // 78
    uint64_t unk80;                             // 80
    uint64_t unk88;                             // 88
};

// src: PC_PDB_2019 0x1414b2500
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();   // src: PC_PDB_2019 0x1414b2500
    void releaseReadAccess();   // src: PC_PDB_2019 0x1414b2640
};

// src: reasoned name (scoped read-access check on a world, released when it goes out of scope)
class hknpReadAccessScope
{
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& arCheck) : m_check(arCheck) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& m_check;
};

// src: reasoned layout (Havok hknpBodyManager: owning world, then the body array)
struct hknpBodyManager
{
    // Number of body slots: the array capacity without its flag bits.
    int getCapacity() const { return m_bodiesCapacityAndFlags & 0x3fffffff; }

    class hknpWorld* m_world;                   // 00
    uint64_t unk08;                             // 08
    hknpBody* m_bodies;                         // 10
    int m_bodiesSize;                           // 18
    int m_bodiesCapacityAndFlags;               // 1c
};

// src: reasoned layout (Havok hknpWorld: body manager at 10, thread-safety check at 690)
class hknpWorld
{
public:
    // Whether a body id names a body slot that is in use, read under the world's read check.
    __forceinline unsigned int isBodyInUse(hknpBodyId aBodyId)
    {
        hknpReadAccessScope access(m_threadSafetyCheck);
        return aBodyId.value() < (uint32_t)m_bodyManager.getCapacity() &&
            m_bodyManager.m_bodies[(int)aBodyId.value()].isValid();
    }

    // The body for a body id, read under the world's read check.
    __forceinline const hknpBody& readBody(hknpBodyId aBodyId)
    {
        hknpReadAccessScope access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[(int)aBodyId.value()];
    }

    virtual ~hknpWorld();                       // 00

    uint32_t m_memSizeAndRefCount;              // 08
    hknpBodyManager m_bodyManager;              // 10
    uint64_t unk030, unk038, unk040, unk048, unk050, unk058;   // 30
    uint64_t unk060, unk068, unk070, unk078, unk080, unk088;   // 60
    uint64_t unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;   // 90
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8;   // c0
    uint64_t unk0f0, unk0f8, unk100, unk108, unk110, unk118;   // f0
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148;   // 120
    uint64_t unk150, unk158, unk160, unk168, unk170, unk178;   // 150
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8;   // 180
    uint64_t unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8;   // 1b0
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208;   // 1e0
    uint64_t unk210, unk218, unk220, unk228, unk230, unk238;   // 210
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268;   // 240
    uint64_t unk270, unk278, unk280, unk288, unk290, unk298;   // 270
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8;   // 2a0
    uint64_t unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;   // 2d0
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328;   // 300
    uint64_t unk330, unk338, unk340, unk348, unk350, unk358;   // 330
    uint64_t unk360, unk368, unk370, unk378, unk380, unk388;   // 360
    uint64_t unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8;   // 390
    uint64_t unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8;   // 3c0
    uint64_t unk3f0, unk3f8, unk400, unk408, unk410, unk418;   // 3f0
    uint64_t unk420, unk428, unk430, unk438, unk440, unk448;   // 420
    uint64_t unk450, unk458, unk460, unk468, unk470, unk478;   // 450
    uint64_t unk480, unk488, unk490, unk498, unk4a0, unk4a8;   // 480
    uint64_t unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8;   // 4b0
    uint64_t unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508;   // 4e0
    uint64_t unk510, unk518, unk520, unk528, unk530, unk538;   // 510
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568;   // 540
    uint64_t unk570, unk578, unk580, unk588, unk590, unk598;   // 570
    uint64_t unk5a0, unk5a8, unk5b0, unk5b8, unk5c0, unk5c8;   // 5a0
    uint64_t unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8;   // 5d0
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628;   // 600
    uint64_t unk630, unk638, unk640, unk648, unk650, unk658;   // 630
    uint64_t unk660, unk668, unk670, unk678, unk680, unk688;   // 660
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 690
};

// src: PC_PDB_2019 0x14063baf0
class hknpBSWorld : public hknpWorld
{
};

// src: PC_PDB_2019 0x140640ae0 (pdb layout)
struct hknpEventHandlerInput
{
    hknpWorld* m_world;                         // 00
    void* m_solverData;                         // 08
    void* m_commandWriter;                      // 10
    void* m_simulationThreadContext;            // 18
    unsigned int m_bodiesAreReversed;           // 20
};

// src: reasoned layout (Havok hkCommand header, 6 bytes)
struct hkCommand
{
    uint16_t m_sizePaddedTo16;                  // 00
    uint16_t m_filterBits;                      // 02
    uint16_t m_primaryType;                     // 04
};

// src: PC_PDB_2019 0x140640ae0 (pdb layout: hkCommand base, 6 bytes)
struct hknpEvent : public hkCommand
{
};

// src: reasoned layout (Havok hknpBinaryBodyEvent: the two bodies of the event)
struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBodyId m_bodyIds[2];                    // 08
};

// src: reasoned layout (Havok hknpTriggerEvent: entered or left)
struct hknpTriggerEvent : public hknpBinaryBodyEvent
{
    enum Type { ENTERED = 0, EXITED = 1 };

    uint8_t unk10;                              // 10
    uint8_t m_type;                             // 11
};

namespace TESHavokUtilities {
    // src: PC_PDB_2019 0x14063baf0
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

namespace ActiveTriggers {
    // src: PC_PDB_2019 0x140641870
    void BodyInTrigger(const hknpBody& arBody, NiPointer<TESObjectREFR>& arTrapRef);
    // src: PC_PDB_2019 0x140641c50
    void BodyLeftTrigger(const hknpBody& arBody, NiPointer<TESObjectREFR>& arTrapRef);
    void ContactEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent);
}

// src: PC_PDB_2019 0x140640ae0
void ActiveTriggers::ContactEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent)
{
    const hknpTriggerEvent& triggerEvent = static_cast<const hknpTriggerEvent&>(arEvent);
    // Q14: both body ids are read through one pointer to the id pair; indexing triggerEvent.m_bodyIds directly
    // gives the event and the constant 1 (also the valid flag) each other's saved registers.
    const hknpBodyId* pBodyIds = triggerEvent.m_bodyIds;

    // The trap is the reference that owns the trigger body.
    TESObjectREFR* pTrap = TESHavokUtilities::FindBodyIdRef(*static_cast<const hknpBSWorld*>(arInput.m_world),
        pBodyIds[arInput.m_bodiesAreReversed]);
    if (pTrap) {
        // Q14: the holder looks the trap up in its constructor; a default holder handed to GetSmartPointer
        // clears the pointer before the handle is fetched instead of after.
        BSScopedHandleRef<TESObjectREFR> sptriggeredTrap(pTrap->GetHandle());

        // The other body entered or left the trigger; tell the trap about it if that body still exists.
        hknpBodyId otherBodyId = pBodyIds[1 - arInput.m_bodiesAreReversed];
        if (otherBodyId.isValid() && arInput.m_world->isBodyInUse(otherBodyId)) {
            if (triggerEvent.m_type == hknpTriggerEvent::ENTERED)
                BodyInTrigger(arInput.m_world->readBody(otherBodyId), sptriggeredTrap);
            else if (triggerEvent.m_type == hknpTriggerEvent::EXITED)
                BodyLeftTrigger(arInput.m_world->readBody(otherBodyId), sptriggeredTrap);
        }
    }
}
}   // namespace f4m_140640ae0

// @f4 0x140640f80
namespace f4m_140640f80 {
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

class TESObjectCELL;
class TESBoundObject;
class ExtraDataList;
class BGSInventoryList;
struct LOADED_REF_DATA;

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
template <class T>
struct Unknown140640f80Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>
template <class T>
class Unknown140640f80SmartPointer {
public:
    T* operator->() const { return pObj; }
    operator T*() const { return pObj; }

    T* pObj;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // event sinks and interfaces
    const void* const* activeGraphSinkVtable;
    const void* const* animationGraphSinkVtable;
    const void* const* inventoryListSinkVtable;
    const void* const* animationGraphHolderVtable;
    const void* const* keywordFormBaseVtable;
    const void* const* actorValueOwnerVtable;
    // BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
    BSSpinLock actorValueSourceLock;
    Unknown140640f80Array<void*> actorValueSinks;
    Unknown140640f80Array<void*> actorValuePendingRegisters;
    Unknown140640f80Array<void*> actorValuePendingUnregisters;
    int8_t actorValueNotifying;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    Unknown140640f80SmartPointer<ExtraDataList> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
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
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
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

// Points the smart pointer at the handle's object; a null or stale handle gives nothing and a stale one is cleared.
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

class hkTaskQueue;
class hkbnpPhysicsInterface;
class hknpBSWorld;
class hclBSWorld;
class bhkIWorldStepListener;
class bhkCharProxyController;
class bhkCharRigidBodyController;
class bhkWorld;
struct ZoneEntry;

// A Havok reference-counted pointer.  src: PC_PDB_2019 hkRefPtr<T>
template <class T>
class Unknown140640f80RefPtr {
public:
    T* m_pntr;
};

// The engine's reader/writer lock.  src: PC_PDB_2019 BSReadWriteLock
struct BSReadWriteLock {
    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// A BSTHashMap.  src: PC_PDB_2019 (BSTHashMap<K,V,BSTDefaultScatterTable> layout, 0x30 bytes)
struct Unknown140640f80HashMap {
    uint64_t uiPad00;
    uint32_t uiPad08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    uint64_t uiAllocatorPad;
    void* pEntries;
};

// Gets told before and after each physics step.  src: PC_PDB_2019 bhkIWorldStepListener (16 bytes)
class Unknown140640f80WorldStepListener {
public:
    virtual ~Unknown140640f80WorldStepListener();

    void* pWorld;
};

// src: PC_PDB_2019 bhkCharProxyManager
class bhkCharProxyManager : public Unknown140640f80WorldStepListener {
public:
    Unknown140640f80Array<bhkCharProxyController*> ProxyControllersA;
    Unknown140640f80HashMap mProxyControllerIndex;
    // BSTArray<ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator>
    Unknown140640f80Array<void*> DeferredCommandsA;
};

// src: PC_PDB_2019 bhkCharRigidBodyManager
class bhkCharRigidBodyManager : public Unknown140640f80WorldStepListener {
public:
    Unknown140640f80Array<bhkCharRigidBodyController*> RigidBodyControllersA;
    Unknown140640f80HashMap mRigidBodyControllerIndex;
    // BSTArray<ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator>
    Unknown140640f80Array<void*> DeferredCommandsA;
};

// The base of every reference-counted scene object.  src: PC_PDB_2019 NiObject (NiRefObject)
class NiObject {
public:
    virtual ~NiObject();

    uint32_t m_uiRefCount;
};

// src: PC_PDB_2019 bhkTrapListener
class bhkTrapListener {
public:
    virtual ~bhkTrapListener();

    const bhkWorld* pWorld;
};

// A physics world.  src: PC_PDB_2019 bhkWorld
class bhkWorld : public NiObject {
public:
    Unknown140640f80RefPtr<hkTaskQueue> spTaskQueue;
    Unknown140640f80Array<bhkIWorldStepListener*> StepListenerA;
    Unknown140640f80RefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
    __m128 Origin;
    Unknown140640f80RefPtr<hknpBSWorld> spWorldNP;
    bhkCharProxyManager CharProxyManager;
    bhkCharRigidBodyManager CharRigidBodyManager;
    Unknown140640f80RefPtr<hclBSWorld> spClothWorld;
    char* pClothStepBuffer;
    int32_t iClothStepBufferSize;
    int32_t eAdditionMode;
    bhkTrapListener* pTrapListener;
    float fOriginalTau;
    float fOriginalDamping;
    bool bGlobalWindActivated;
    bool bAdded;
    bool bEnabled;
};

// A cell.  src: PC_PDB_2019 TESObjectCELL
class TESObjectCELL : public TESForm {
public:
    // src: f4decomp_symbols.json (TESObjectCELL::GetHavokWorld)
    bhkWorld* GetHavokWorld();
};

// Tells zone targets when references enter.  src: PC_PDB_2019 BGSZoneTargetListener
class BGSZoneTargetListener {
public:
    virtual ~BGSZoneTargetListener();

    ZoneEntry* pZones;
};

// Watches trap collisions in a physics world.  src: PC_PDB_2019 TESTrapListener
class TESTrapListener : public BGSZoneTargetListener, public bhkTrapListener {
public:
    static TESTrapListener* GetListener(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTrap);
    static TESTrapListener* GetListener(TESObjectREFR* apTrap);

    bool bForceUpdateAll;
};

// Returns the trap listener of the physics world the handle's reference is in.
// src: PC_PDB_2019 0x140640f80
TESTrapListener* TESTrapListener::GetListener(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTrap)
{
    NiPointer<TESObjectREFR> sptrap;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahTrap, sptrap);
    TESTrapListener* pListener = nullptr;
    if (sptrap && sptrap->pParentCell) {
        bhkWorld* pWorld = sptrap->pParentCell->GetHavokWorld();
        if (pWorld && pWorld->pTrapListener) {
            pListener = static_cast<TESTrapListener*>(pWorld->pTrapListener);
        }
    }
    return pListener;
}
}   // namespace f4m_140640f80
