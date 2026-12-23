// src/f4staging/f4blk_1410c0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "TESForm.h"
#include <stdlib.h>

// @f4 0x1410cc580
namespace f4m_1410cc580 {
struct BGSObjectInstance
{
    void* pObject;
    void* pInstanceData;
};

struct BSHandleRefObject
{
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long uiRefCount;

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3FF) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t uiFormFlags;
    uint32_t unk14;
    uint64_t unk18;
    BSHandleRefObject refObject;
    uint64_t unk30[22];
    void* pObjectReference;

    bool IsDisabled() const { return (uiFormFlags >> 11) & 1; }
    bool IsDeleted() const { return (uiFormFlags >> 5) & 1; }
};

struct RawRefPtr
{
    TESObjectREFR* object;
};

extern bool FUN_14000ac90(const uint32_t* handle, RawRefPtr& result);
extern bool FUN_1403fe040(const TESObjectREFR* refr, const BGSObjectInstance& item);

struct NiPointerREFR
{
    TESObjectREFR* ptr;
    NiPointerREFR(TESObjectREFR* p) : ptr(p) {}
    ~NiPointerREFR()
    {
        if (ptr)
            ptr->refObject.DecRef();
    }
};

struct RefHandle
{
    uint32_t handle;

    TESObjectREFR* get() const
    {
        RawRefPtr tmp;
        tmp.object = 0;
        FUN_14000ac90(&handle, tmp);
        return tmp.object;
    }
};

class CombatAcquireObject
{
public:
    bool IsValid() const;

    RefHandle hRef;
    uint32_t pad04;
    BGSObjectInstance Object;
    float fRadius;
    float Location[3];
    float fAngle;
};

// src: PC_PDB_2019 0x1410cc580
bool CombatAcquireObject::IsValid() const
{
    NiPointerREFR spref(hRef.get());
    if (spref.ptr &&
        !spref.ptr->IsDisabled() &&
        !spref.ptr->IsDeleted() &&
        (spref.ptr->pObjectReference == Object.pObject || FUN_1403fe040(spref.ptr, Object)))
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1410cc580

// @f4 0x1410cc620
namespace f4m_1410cc620 {
// src: PC_PDB_2019 0x1410cc620 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, the save helpers' layering)

class TESObjectREFR;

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

// src: PDB 1.10.155 (base, the copy constructor it declares, with its parameter), as the game's own copy of it does
// (0x14000a060)
template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : Untyped(ahThat) {}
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

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the reference the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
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

// src: PDB 1.10.155 (members, the copy constructor and copy assignment it declares, with their parameter)
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}
    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveFormID template
// for a handle with its local spForm, the SaveData overloads used here and SaveSimpleData, with their parameters);
// SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows
// the buffer when needed; the handle overload resolves the handle and saves the form it names, as the game's own copies
// of them do (SaveData for float 0x1400088c0, NiPoint3 0x140007c30; SaveSimpleData<float> 0x1400086d0,
// SaveSimpleData<NiPoint3> 0x140007870; SaveFormID<TESObjectREFR, BSUntypedPointerHandle<21,5> > 0x140009fb0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }
    void SaveData(const NiPoint3* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(NiPoint3))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(NiPoint3), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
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

// src: PDB 1.10.155 (the SaveGame overload for a buffer and an owner's handle; the size, 0x10)
class BGSObjectInstance
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer,
                  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner) const;

private:
    uint64_t unknown000[0x2];
};

// src: PDB 1.10.155 (members, SaveGame; the size, 0x30)
class CombatAcquireObject
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};

// Saves the reference the handle names (none when the handle is stale), the object with that reference as its owner,
// then the radius, location and angle to acquire it from. The metadata argument is unused by these writes and the
// game's code shows no value for it: written 0.
void CombatAcquireObject::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveFormID(hRef, 0);
    Object.SaveGame(apSaveGameBuffer, hRef);
    apSaveGameBuffer->SaveData(&fRadius, sizeof(fRadius), 0);
    apSaveGameBuffer->SaveData(&Location, sizeof(Location), 0);
    apSaveGameBuffer->SaveData(&fAngle, sizeof(fAngle), 0);
}
}   // namespace f4m_1410cc620

// @f4 0x1410ccd00
namespace f4m_1410ccd00 {
class Actor;
class TESObjectREFR;

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  void reset() {
    if (m_pObject) {
      NiPointer<T> previous;
      previous.m_pObject = m_pObject;
      m_pObject = 0;
    }
  }
  NiPointer &operator=(T *apObject) {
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
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static HandleType CreateHandle(T *apPtr);
  static HandleType GetHandle(T *apPtr);
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) {
    const typename Interface::HandleType &rHandle = aHandle;
    Interface::GetSmartPointer(rHandle, *this);
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;

typedef BSPointerHandleSmartPointer<RefManager> RefSmartPointer;

class ExtraDataList;
extern short FUN_14008b350(const ExtraDataList *);
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  bool TestFlag(unsigned bit) const {
    return (static_cast<unsigned char>(iFormFlags >> bit) & 1) != 0;
  }
  char referenceState[0xe0 - 0x30];
  TESBoundObject *pObjectReference;
  char cellData[0x18];
  ExtraDataList *spExtraList;
  bool ActivateRef(TESObjectREFR *, TESBoundObject *, int, bool, bool, bool);
  unsigned GetInventoryObjectCount(const TESBoundObject *) const;
};
class Actor : public TESObjectREFR {
public:
  float GetRadius() const;
};

extern const ActorHandle DAT_1438cce04;
// @f4-second-body 0x140023870
template <>
inline bool
BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}

// @f4-second-body 0x14000ac90
template <>
inline bool
BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}

struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor)
      : pDirect(apActor), hActor(apActor ? DAT_1438cce04 : ahActor) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &arSource) {
    if (arSource.hActor.iBits) {
      ActorManager::GetSmartPointer(arSource.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = arSource.pDirect;
  }
  operator Actor *() const { return pActor; }
  Actor *operator->() const { return pActor; }
};

class CombatController {
public:
  char behaviorState[0x68];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
static inline CombatController *GetCombatController() {
  return DAT_146a8c8f0->pController->pCombatController;
}

class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *,
                                        const TESObjectREFR *);
};
extern float FUN_140d86660(const Actor *);
extern SettingT<GameSettingCollection> fCombatAcquireItemSecondaryReachMult;
class BGSObjectInstance {
public:
  TESBoundObject *pObject;
  TBO_InstanceData *pInstanceData;
  bool operator==(const BGSObjectInstance &rhs) const {
    return pObject == rhs.pObject && pInstanceData == rhs.pInstanceData;
  }
};
class CombatAcquireObject {
public:
  ObjectRefHandle hRef;
  BGSObjectInstance Object;
  float fRadius;
  NiPoint3 Location;
  float fAngle;
  void Clear();
};
class CombatPath;
class CombatBehaviorContextAcquireObject {
public:
  CombatAcquireObject Object, SecondaryObject;
  NiPointer<CombatPath> spPath;
  bool AcquireObject(const CombatAcquireObject &arObject);
};

// src: PC_PDB_2019 0x1410ccd00
bool CombatBehaviorContextAcquireObject::AcquireObject(
    const CombatAcquireObject &arObject) {
  bool acquired = false;
  RefSmartPointer spref(arObject.hRef);
  if (spref && !spref->TestFlag(11) && !spref->TestFlag(5)) {
    CombatController *controller = GetCombatController();
    ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                    ActorHandle(controller->hAttacker)));
    int count;
    if (spref->pObjectReference != arObject.Object.pObject)
      count = abs((int)spref->GetInventoryObjectCount(arObject.Object.pObject));
    else
      count = FUN_14008b350(spref->spExtraList);
    acquired = spref->ActivateRef(spattacker, arObject.Object.pObject, count,
                                  false, false, false);
    if (acquired && Object.Object == arObject.Object &&
        !(SecondaryObject.fRadius < 0.0f)) {
      RefSmartPointer spsecondaryRef(SecondaryObject.hRef);
      if (spsecondaryRef) {
        const float extraRadius = SecondaryObject.fRadius;
        const float scale = fCombatAcquireItemSecondaryReachMult.uValue.f;
        float distance = CombatUtilities::CalculateDistanceSquared(
            spattacker, spsecondaryRef);
        float reach = FUN_140d86660(spattacker) * scale;
        float radius = spattacker->GetRadius() + extraRadius + reach;
        if (!(distance > radius * radius))
          acquired = AcquireObject(SecondaryObject);
      }
    }
  }
  if (arObject.Object == Object.Object)
    Object.Clear();
  else if (arObject.Object == SecondaryObject.Object)
    SecondaryObject.Clear();
  return acquired;
}
}   // namespace f4m_1410ccd00
