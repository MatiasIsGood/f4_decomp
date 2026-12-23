// src/f4staging/f4blk_140fb0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiPoint3.h"

// @f4 0x140fba2f0
#pragma push_macro("VSLOT")
namespace f4m_140fba2f0 {
struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
};

struct hknpMotionId : public hkHandle<hkUint32, 0x7fffffff, hknpMotionIdBaseDiscriminant>
{
    hknpMotionId() {}
};

struct hknpMotionPropertiesId
{
    hknpMotionPropertiesId() {}
    hkUint16 m_value;
};

class __declspec(align(16)) hknpMotionProperties
{
public:
    hkUint32 m_isExclusive;                  // 00
    hkUint32 m_flags;                        // 04
    float m_gravityFactor;                   // 08
    float m_timeFactor;                      // 0C
    float m_maxLinearSpeed;                  // 10
    float m_maxAngularSpeed;                 // 14
    float m_linearDamping;                   // 18
    float m_angularDamping;                  // 1C
    hkUint8 m_pad20[0x40 - 0x20];
};

class hknpMotionPropertiesLibrary
{
public:
    hknpMotionPropertiesId addEntry(const hknpMotionProperties& motionProperties);

    __forceinline const hknpMotionProperties& getEntry(hknpMotionPropertiesId id) const { return m_entries[id.m_value]; }

    hkUint8 m_pad00[0x28];
    hknpMotionProperties* m_entries;         // 28
};

class hknpBody
{
public:
    hkUint8 m_pad00[0x68];
    hknpMotionId m_motionId;                 // 68
    hkUint8 m_pad6c[0x90 - 0x6c];
};

class hknpMotion
{
public:
    hkUint8 m_pad00[0x38];
    hknpMotionPropertiesId m_motionPropertiesId;   // 38
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    struct WriteScope
    {
        WriteScope(hknpThreadSafetyCheck* apCheck) : m_pCheck(apCheck) { m_pCheck->acquireWriteAccess(); }
        ~WriteScope() { m_pCheck->releaseWriteAccess(); }
        hknpThreadSafetyCheck* m_pCheck;
    };

    struct ReadScope
    {
        ReadScope(hknpThreadSafetyCheck* apCheck) : m_pCheck(apCheck) { m_pCheck->acquireReadAccess(); }
        ~ReadScope() { m_pCheck->releaseReadAccess(); }
        hknpThreadSafetyCheck* m_pCheck;
    };

    hkUint8 m_data[0x28];
};

class hknpWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::ReadScope scope(&m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    __forceinline const hknpMotionPropertiesLibrary* getMotionPropertiesLibrary() const
    {
        hknpThreadSafetyCheck::ReadScope scope(&m_threadSafetyCheck);
        return m_motionPropertiesLibrary;
    }

    __forceinline hknpMotionPropertiesLibrary* accessMotionPropertiesLibrary()
    {
        hknpThreadSafetyCheck::WriteScope scope(&m_threadSafetyCheck);
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.releaseReadAccess();
        return m_motionPropertiesLibrary;
    }

    hkUint8 m_pad000[0x20];
    hkArray<hknpBody> m_bodies;                               // 020
    hkUint8 m_pad030[0x5d0 - 0x30];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;   // 5D0
    hkUint8 m_pad5d8[0x690 - 0x5d8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;        // 690
};

// stand-in for the Bethesda hknpWorld subclass
class hknpBSWorld : public hknpWorld
{
public:
    hknpMotion& accessMotion(hknpMotionId motionId);

    void FUN_141d6d890();   // markForWrite
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead
};

class bhkWorld
{
public:
    hkUint8 pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool DAT_146a8d539;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dcb240)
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
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Lock();
            }
            else
                pWorld = 0;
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

class NiAVObject;

class bhkNPCollisionObject
{
public:
    hknpBodyId GetBodyId() const;
};

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

#define VSLOT(n) virtual void VirtualSlot##n();

class GrenadeProjectile
{
public:
    VSLOT(00) VSLOT(01) VSLOT(02) VSLOT(03) VSLOT(04) VSLOT(05) VSLOT(06) VSLOT(07) VSLOT(08) VSLOT(09)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60) VSLOT(61) VSLOT(62) VSLOT(63) VSLOT(64) VSLOT(65) VSLOT(66) VSLOT(67) VSLOT(68) VSLOT(69)
    VSLOT(70) VSLOT(71) VSLOT(72) VSLOT(73) VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)

    hkUint8 pad008[0xb8 - 0x8];
    TESObjectCELL* pParentCell;   // B8

protected:
    void SetVelocityDamping(float afLinearDamping, float afAngularDamping);
};

// src: PC_PDB_2019 0x140fba2f0
void GrenadeProjectile::SetVelocityDamping(float afLinearDamping, float afAngularDamping)
{
    bhkWorld* pWorld = pParentCell ? pParentCell->GetHavokWorld() : 0;
    bhkNPCollisionObject* pCollisionObject = bhkUtilFunctions::FindFirstCollisionObject(Get3D());
    if (pWorld && pCollisionObject)
    {
        bhkWorldLock lock(pWorld, bhkWorldLock::kWrite);
        hknpBodyId bodyId = pCollisionObject->GetBodyId();
        if (bodyId.isValid())
        {
            const hknpBody& body = pWorld->pWorld->getBody(bodyId);
            hknpMotion& motion = pWorld->pWorld->accessMotion(body.m_motionId);
            hknpMotionProperties motionProperties = pWorld->pWorld->getMotionPropertiesLibrary()->getEntry(motion.m_motionPropertiesId);
            if (afLinearDamping >= 0.0f)
                motionProperties.m_linearDamping = afLinearDamping;
            if (afAngularDamping >= 0.0f)
                motionProperties.m_angularDamping = afAngularDamping;
            motion.m_motionPropertiesId = pWorld->pWorld->accessMotionPropertiesLibrary()->addEntry(motionProperties);
        }
    }
}
}   // namespace f4m_140fba2f0
#pragma pop_macro("VSLOT")

// @f4 0x140fbad50
namespace f4m_140fbad50 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_140fbad50
{
    uint32_t saved;
    ScopedMemoryContext_140fbad50(uint32_t v) throw() { saved = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~ScopedMemoryContext_140fbad50() throw() { DAT_146a8c9c0 = saved; }
};

namespace Hazard
{
    class Manager
    {
    public:
    public:
        void RemoveAll();

    private:
        void RemoveAtChecked(uint32_t aiIndex);

        char pad00[8];
        BSTArrayHeapAllocator alloc;    // 0x08
        BSTArrayBase listSize;          // 0x18
    };
}

// src: PC_PDB_2019 0x140fbad50
void Hazard::Manager::RemoveAll()
{
    ScopedMemoryContext_140fbad50 scope(0x5b);
    while (listSize.size != 0)
        RemoveAtChecked(0);
}
}   // namespace f4m_140fbad50

// @f4 0x140fbade0
namespace f4m_140fbade0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESForm
{
public:
    virtual ~TESForm();

    bool IsCreated() const;
    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    bool IsDisabled() const { return (formFlags >> 11) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

// TESObjectREFR::GetPersistFlagValue (not bound in the symbol map).
bool FUN_1403f4da0(TESObjectREFR* apRef);

namespace DeferredDeleter
{
    void Add(const BSPointerHandle<TESObjectREFR>& arHandle);
}

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : pObject(apObject)
    {
        if (pObject)
            pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            T* pOld = pObject;
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class HandleManager;

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it. This form clears a stale handle.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    // Fills the entry's place with the last one.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        uint32_t uiAfter = size - auiIndex - auiCount;
        if (uiAfter < uiMoveCount)
            uiMoveCount = uiAfter;
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }
};

class BSTSingletonSDMOpStaticBuffer
{
};

template <class T>
struct BSTSDMTraits
{
};

template <class Traits, class Policy>
class BSTSingletonSDMBase : public Traits, public Policy
{
};

// Layout as in the public modding-community headers: only empty bases. With two empty bases MSVC
// gives the singleton one byte, so listData lands at +0x08 as the pdb says.

template <class T, class Policy>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T>, Policy>
{
};

class Hazard : public TESObjectREFR
{
public:
    void Update(float afSecondsElapsed);

    class Manager : public BSTSingletonSDM<Manager, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        void Update(float afSecondsElapsed);

        BSTArray<BSPointerHandle<Hazard>, BSTArrayHeapAllocator> listData;
    };
};

// src: PC_PDB_2019 0x140fbade0
void Hazard::Manager::Update(float afSecondsElapsed)
{
    for (uint32_t i = 0; i < listData.size; ++i)
    {
        NiPointer<Hazard> spref;
        BSPointerHandleManagerInterface<Hazard, HandleManager>::GetSmartPointer(listData[i], spref);
        if (spref)
        {
            if (!spref->IsDisabled() && !spref->IsDeleted())
                spref->Update(afSecondsElapsed);

            if (spref->IsDeleted() && !FUN_1403f4da0(spref))
            {
                if (spref->IsCreated())
                    DeferredDeleter::Add(spref->GetHandle());
                listData.RemoveFast(i, 1);
                --i;
            }
        }
        else
        {
            listData.RemoveFast(i, 1);
            --i;
        }
    }
}
}   // namespace f4m_140fbade0

// @f4 0x140fbaf50
namespace f4m_140fbaf50 {
template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  void IncRefCount() throw() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x110 - 0x30];
};
class Actor : public TESObjectREFR {};

template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class Interface> class BSPointerHandleSmartPointer;
template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > aHandle) throw() {
    BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(aHandle, *this);
  }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class BGSHazard {
public:
  char formState[0xc0];
  unsigned int uiLimit;
  float fRadius;
};
class ActorCause {
public:
  ActorHandle hActor;
};
class TESObjectCELL;
struct SpawnData {
  BGSHazard *pHazard;
  TESObjectCELL *pCell;
  NiPoint3 Location, ImpactNormal, ForwardVector;
  ActorCause *pActorCause;
};

struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() throw() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit BSTArrayIterator(T *p) throw() : current(p) {}
  T &operator*() const throw() { return *current; }
  BSTArrayIterator &operator++() throw() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const throw() { return current != other.current; }
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  typedef BSTArrayIterator<T> iterator;
  iterator begin() throw() {
    T *first;
    if (!size)
      first = 0;
    else
      first = static_cast<T *>(data);
    return iterator(first);
  }
  iterator end() throw() {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(data) + size;
    return iterator(last);
  }
};

extern Actor *DAT_1459d6fd0;

class Hazard : public TESObjectREFR {
public:
  char hazardState[8];
  unsigned int uiSourceActor;
  float fAge;
  char hazardData[0x130 - 0x120];
  BGSHazard *pHazardForm;
  char hazardTail[0x148 - 0x138];
  unsigned int uiFlags;
  void Kill() throw();
  bool GetFlag(unsigned bit) const throw() { return ((uiFlags >> bit) & 1) != 0; }
  typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > Handle;
  class Manager {
  public:
    void *singleton;
    BSTArray<Handle> listData;
    void CheckHazardLimit(const SpawnData &arSpawnData);
  };
};
typedef BSPointerHandleManagerInterface<Hazard, HandleManager> HazardHandleInterface;

// src: PC_PDB_2019 0x140fbaf50
void Hazard::Manager::CheckHazardLimit(const SpawnData &arSpawnData) {
  if (arSpawnData.pHazard->uiLimit && arSpawnData.pActorCause) {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spsourceActor(
        arSpawnData.pActorCause->hActor);
    if (spsourceActor.m_pObject && spsourceActor.m_pObject == DAT_1459d6fd0) {
      unsigned int uiCount = 0;
      Hazard *pOldest = 0;
      for (Handle &hHazard : listData) {
        Handle hCopy = hHazard;
        NiPointer<Hazard> spHazard;
        HazardHandleInterface::GetSmartPointer(hCopy, spHazard);
        if (spHazard.m_pObject) {
          if (arSpawnData.pActorCause && arSpawnData.pActorCause->hActor.iBits == spHazard->uiSourceActor &&
              spHazard->pHazardForm == arSpawnData.pHazard && !spHazard->GetFlag(3)) {
            ++uiCount;
            if (!pOldest || spHazard->fAge > pOldest->fAge)
              pOldest = spHazard.m_pObject;
          }
        }
      }
      if (uiCount >= arSpawnData.pHazard->uiLimit && pOldest)
        pOldest->Kill();
    }
  }
}
}   // namespace f4m_140fbaf50
