// src/f4staging/f4blk_1409b0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x1409b50a0
namespace f4m_1409b50a0 {
// src: PC_PDB_2019 0x1409b50a0 (the function name and its locals)
// src: PDB 1.10.155 (class, members, methods, layouts and parameter names of the stand-in types; untouched ranges are gaps named by their offset)


// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount and DecRefCount): the low ten bits of the count are the references, the bits from eleven up the object's handle entry; a private stand-in because the shared header declares no DecRefCount of this form
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (bases TESForm and BSHandleRefObject; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0xe0];
};

// src: PDB 1.10.155 (class template, member, GetBit with its parameter; the size, 0x4)
template <class T, class TOwner>
class NiTFlags
{
public:
    bool GetBit(unsigned int auiBit) const { return (Flags >> auiBit) & 1; }

    T Flags;    // 0x00
};

// src: PDB 1.10.155 (bases, member m_uFlags at 0x2d0; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x1c0];
    NiTFlags<unsigned int, Actor> m_uFlags;    // 0x2d0
    uint8_t unknown2d4[0x1bc];
};

// src: PDB 1.10.155 (the class template: the member, the constructors, the destructor, the assignment, the conversion, the dereference, Acquire and Release; the bodies as the game's own copies of the reference instance have them)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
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

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }
    bool operator!=(T* pObject) const { return m_pObject != pObject; }
    bool operator==(T* pObject) const { return m_pObject == pObject; }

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

// src: PDB 1.10.155 (class template, member; the size, 0x4)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

// src: PDB 1.10.155 (class template, the comparison)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}

    bool operator!=(const BSPointerHandle& other) const
    {
        return this->iBits != other.iBits;
    }
};

class HandleManager;

// src: PDB 1.10.155 (the handle table entry the carried body reads)
struct HandleEntry
{
    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

// src: PDB 1.10.155 (class template, GetSmartPointer with its parameters; the size, 0x1)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        unsigned int iBits = ahHandle.iBits;
        if (iBits)
        {
            unsigned int uiIndex = iBits & 0x1fffff;
            unsigned int uiAge = iBits & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (static_cast<unsigned int>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject.getPtr() != 0;
    }
};

// src: PDB 1.10.155 (class, StartDialogue with its parameters; the size, 0xc)
class CombatDialogueManager
{
public:
    bool StartDialogue(Actor* apSpeaker, TESObjectREFR* apTarget, int aiType,
                       int aiTopic, bool abForce, float afDelay) const;
};

extern CombatDialogueManager* DAT_145a5c978;
extern float DAT_145ac7a08;
extern const float DAT_143725538;
extern const float DAT_143725550;
extern const float DAT_143725568;
extern const float DAT_142c4b1f0;

namespace BSRandom
{
    float Float0To1();
}

// src: PDB 1.10.155 (class template, members, the constructor from a handle and the conversions)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }

    operator T*() const { return spObject; }
    T* operator->() const { return spObject; }
    T* getPtr() const { return spObject; }

    NiPointer<T> spObject;    // 0x00
    T* pObject;               // 0x08
};

// src: PDB 1.10.155 (class, members; the size, 0x8)
class AITimer
{
public:
    // 578 B with this helper, 576 B storing the two timer fields directly in either order
    void StartFor(float afDuration)
    {
        fStartTime = DAT_145ac7a08;
        fTargetTime = afDuration;
    }

private:
    float fStartTime;    // 0x00
    float fTargetTime;   // 0x04
};

// src: PDB 1.10.155 (base CombatSharedObject; the size, 0x10)
class CombatSharedObject
{
public:
    uint8_t unknown000[0x10];
};

// src: PDB 1.10.155 (class template, member, Check and Set with their parameters; the size, 0x4)
template <class T>
class CombatFlagsT
{
public:
    bool Check(int aiFlag) const { return (static_cast<unsigned int>(Flags) >> aiFlag) & 1; }
    void Set(int aiFlag, bool abSet) { if (abSet) Flags |= (1 << aiFlag); else Flags &= ~(1 << aiFlag); }

    T Flags;    // 0x00
};

// src: PDB 1.10.155 (enumeration: the values the code uses)
enum DIALOGUE_SUBTYPE
{
    DST_COMBAT_ORDER_FALLBACK = 0x25,
    DST_COMBAT_ORDER_ADVANCE = 0x26,
    DST_COMBAT_ORDER_FLANK = 0x27,
    DST_COMBAT_ORDER_TAKE_COVER = 0x28,
    DST_COMBAT_PROVIDE_SUPPORT = 0x2b,
    DST_COUNT = 0x7d
};

// src: PDB 1.10.155 (base CombatSharedObject, members, the nested enumeration TYPE, QFlag, SetFlag and StartedSuppression; the size, 0x38)
class CombatSuppressiveFireBehavior : public CombatSharedObject
{
public:
    void StartedSuppression();
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }

private:
    enum TYPE
    {
        NONE = 0,
        ADVANCE = 1,
        FLANK = 2,
        FALLBACK = 3,
        TAKE_COVER = 4,
        TYPE_COUNT = 5
    };

    NiPoint3 ThreatLocation;                                        // 0x10
    BSPointerHandle<Actor> hSuppressor;                             // 0x1c
    BSPointerHandle<Actor> hRequester;                              // 0x20
    AITimer WaitTimer;                                              // 0x24
    TYPE eType;                                                     // 0x2c
    CombatFlagsT<int> Flags;                                        // 0x30
};

void CombatSuppressiveFireBehavior::StartedSuppression()
{
    WaitTimer.StartFor(DAT_143725538);

    CombatHandlePtr<Actor> spsuppressor(hSuppressor);
    if (spsuppressor.getPtr())
    {
        if (hSuppressor != hRequester && !spsuppressor.getPtr()->m_uFlags.GetBit(14)
            && eType != NONE && !QFlag(4))
        {
            if (QFlag(3))
            {
                CombatHandlePtr<Actor> spRequester(hRequester);   // Q14: the resolved requester, kept for the bytes (the PDB lists no such local); 578 B with the named handles, 528 B with a temporary handle
                DAT_145a5c978->StartDialogue(spsuppressor.getPtr(), spRequester.getPtr(), 3, DST_COMBAT_PROVIDE_SUPPORT,
                                             false, DAT_142c4b1f0);
            }
            else
            {
                if (!(BSRandom::Float0To1() > (eType == FALLBACK ? DAT_143725568 : DAT_143725550)))
                {
                    const TYPE eSuppressionType = eType;   // Q14: the suppression type copy used to index the topic array, kept for the bytes (the PDB lists no such local); 578 B with it, 570 B without
                    const DIALOGUE_SUBTYPE edialogueTopicArray[5] = { DST_COUNT, DST_COMBAT_ORDER_ADVANCE, DST_COMBAT_ORDER_FLANK, DST_COMBAT_ORDER_FALLBACK, DST_COMBAT_ORDER_TAKE_COVER };
                    bool bStarted;   // Q14: the dialogue result kept across the requester release, kept for the bytes (the PDB lists no such local); 578 B with the named requester handles and this result local, 528 B with a temporary handle and the result passed straight to the flag setter
                    {
                        CombatHandlePtr<Actor> spRequester(hRequester);   // Q14: the resolved requester, kept for the bytes (the PDB lists no such local); 578 B with the named handles, 528 B with a temporary handle
                        bStarted = DAT_145a5c978->StartDialogue(spsuppressor.getPtr(), spRequester.getPtr(),
                                                                3, edialogueTopicArray[eSuppressionType],
                                                                false, DAT_142c4b1f0);
                    }
                    SetFlag(1, bStarted);
                }
            }
            SetFlag(4, true);
        }
    }
}
}   // namespace f4m_1409b50a0

// @f4 0x1409b52f0
namespace f4m_1409b52f0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveFormID(const TESForm *apForm, unsigned aiUnusuedMetaDataArg);
  void SaveDataEndian(const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);
  template <class T> void SaveData(const T *apData, unsigned auiSize) {
    if (auiSize == sizeof(T))
      Write(*apData);
    else
      SaveDataEndian(apData, auiSize, sizeof(T), 0);
  }
  template <class T> void Write(T aValue) {
    unsigned uiEnd = uiBufferPosition + sizeof(T);
    if (uiEnd > uiBufferSize)
      ExpandBuffer(uiEnd);
    *reinterpret_cast<T *>(pBuffer + uiBufferPosition) = aValue;
    uiBufferPosition = uiEnd;
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiBufferPosition;
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};
class BGSLoadGameBuffer;

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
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
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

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
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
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

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &aPoint) : x(aPoint.x), y(aPoint.y), z(aPoint.z) {}
  NiPoint3 &operator=(const NiPoint3 &aPoint) {
    x = aPoint.x;
    y = aPoint.y;
    z = aPoint.z;
    return *this;
  }
};

class AITimer {
public:
  void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
  float fStartTime;
  float fTargetTime;
};

template <class T> class CombatFlagsT {
public:
  void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
  T iFlags;
};

class CombatSharedObject {
public:
  virtual ~CombatSharedObject();
  virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
  unsigned int uiRefCount;
};

extern void FUN_14108be60(const void *self, BGSSaveGameBuffer *apSaveGameBuffer);

class CombatSuppressiveFireBehavior : public CombatSharedObject {
public:
  enum TYPE { TYPE_NONE };
  virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
  NiPoint3 ThreatLocation;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSuppressor;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hRequester;
  AITimer WaitTimer;
  TYPE eType;
  CombatFlagsT<int> Flags;
};

// src: PC_PDB_2019 0x1409b52f0
void CombatSuppressiveFireBehavior::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
  FUN_14108be60(this, apSaveGameBuffer);
  apSaveGameBuffer->SaveData(&ThreatLocation, sizeof(ThreatLocation));
  {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor = hSuppressor;
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spActor);
    apSaveGameBuffer->SaveFormID(spActor, 0);
  }
  {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor = hRequester;
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spActor);
    apSaveGameBuffer->SaveFormID(spActor, 0);
  }
  apSaveGameBuffer->SaveDataEndian(&eType, sizeof(eType), sizeof(eType), 0);
  Flags.SaveGame(apSaveGameBuffer);
  WaitTimer.SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_1409b52f0
