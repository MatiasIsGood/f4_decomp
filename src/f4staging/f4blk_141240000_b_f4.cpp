// src/f4staging/f4blk_141240000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"

// @f4 0x14124b180
namespace f4m_14124b180 {
class Actor;
class TESObjectREFR;
class TESFurniture;
class HUDModeType;

template <unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
};
class TESForm {
public:
  virtual ~TESForm();
  char formFields[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refFields[0xe0 - 0x30];
  TESForm *objectReference;
  bool FUN_14047c9a0() const throw();
};
class TESFurniture : public TESForm {
public:
  bool FUN_1403151f0(const TESObjectREFR *apRef) const throw();
};
extern bool FUN_1403152e0(const TESObjectREFR &arRefrC) throw();
extern bool FUN_140315310(const TESObjectREFR &arRefrC) throw();

struct ActorState {
  void *vtable;
  unsigned flags1;
  unsigned reanimating : 1;
  unsigned weaponState : 3;
  unsigned wantBlocking : 1;
  unsigned flightBlocked : 1;
  unsigned recoil : 2;
  unsigned allowFlying : 1;
  unsigned staggered : 1;
  unsigned inWrongProcessLevel : 1;
  unsigned stance : 3;
  unsigned gunState : 4;
  unsigned interactingState : 2;
};
class Actor : public TESObjectREFR {
public:
  char actorFields[0x128 - sizeof(TESObjectREFR)];
  ActorState actorState;
};
class PlayerCharacter : public Actor {
public:
  void FUN_140ea0cc0(bool abFirstPerson) throw();
};
extern PlayerCharacter *DAT_145aa4388;

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  void Set(T *value) throw() {
    T *old = ptr;
    if (value != old) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old) {
        BSHandleRefObject *p = old;
        if (!(_InterlockedDecrement(&p->refCount) & 0x3ff))
          p->DeleteThis();
      }
    }
  }
  ~NiPointer() throw() {
    if (ptr) {
      BSHandleRefObject *p = ptr;
      if (!(_InterlockedDecrement(&p->refCount) & 0x3ff))
        p->DeleteThis();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > H;
  static bool GetSmartPointer(const H &h, NiPointer<T> &out);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const H &h, NiPointer<T> &out) {
  if (h.value) {
    unsigned index = h.value & 0x1fffff;
    unsigned age = h.value & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    out.Set(static_cast<T *>(entry.object));
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (static_cast<unsigned>(out.ptr->refCount) >> 11) != index)
      out.Set(0);
  } else
    out.Set(0);
  return out.ptr != 0;
}

class TESCameraState;
template <class T> struct BSTSmartPointer {
  T *ptr;
};
struct CameraStateArray {
  unsigned FUN_14124ee90(TESCameraState *aP0) throw();
  unsigned FUN_14124fd50(const BSTSmartPointer<TESCameraState> &aValue) throw();
  char storage[0x78];
};
class FurnitureCameraState {
public:
  char stateFields[0x154];
  bool bPathTo;
  void FUN_141246e10(const TESObjectREFR *apFurniture) throw();
};

extern const HUDModeType &FUN_140a50020() throw();
extern void FUN_140ae1ff0(const HUDModeType &arHUDMode) throw();

class TESCamera {
public:
  virtual ~TESCamera();
  char cameraFields[0x20];
  BSTSmartPointer<TESCameraState> currentState;
  void FUN_14082e930(TESCameraState *apState) throw();
};

class PlayerCamera : public TESCamera {
public:
  char receivers[0x64 - 0x30];
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;
  CameraStateArray TempReturnStatesA;
  BSTSmartPointer<TESCameraState> CameraStatesA[13];
  char physics[0x1a4 - 0x148];
  bool bAllowAutoVanityMode;
  bool FUN_14124b0f0() const throw();
  TESCameraState *FUN_14124e860(int aeState) throw();
  void StartFurnitureMode(const TESObjectREFR *apFurnitureREFR);
};

// src: PC_PDB_2019 0x14124b180
void PlayerCamera::StartFurnitureMode(const TESObjectREFR *apFurnitureREFR) {
  bool bFurniture = apFurnitureREFR->FUN_14047c9a0();
  if (!apFurnitureREFR || FUN_14124b0f0())
    return;
  if (currentState.ptr && currentState.ptr == CameraStatesA[7].ptr)
    return;
  TESFurniture *pFurniture =
      bFurniture ? static_cast<TESFurniture *>(apFurnitureREFR->objectReference) : 0;
  FurnitureCameraState *pFurnitureState =
      reinterpret_cast<FurnitureCameraState *>(CameraStatesA[9].ptr);
  if (bFurniture && pFurniture->FUN_1403151f0(apFurnitureREFR)) {
    TESCameraState *pWorkbenchState = CameraStatesA[8].ptr;
    if (currentState.ptr && currentState.ptr == CameraStatesA[6].ptr) {
      TempReturnStatesA.FUN_14124ee90(pWorkbenchState);
    } else {
      TempReturnStatesA.FUN_14124fd50(currentState);
      FUN_14082e930(pWorkbenchState);
    }
    pFurnitureState->bPathTo = true;
    bAllowAutoVanityMode = false;
  } else {
    if (FUN_1403152e0(*apFurnitureREFR)) {
      NiPointer<Actor> spactor;
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCameraTarget, spactor);
      if (spactor.ptr && spactor.ptr->actorState.interactingState != 2)
        FUN_14124e860(0);
    } else {
      DAT_145aa4388->FUN_140ea0cc0(false);
      pFurnitureState->bPathTo = FUN_140315310(*apFurnitureREFR);
      FUN_14124e860(9);
    }
    pFurnitureState->FUN_141246e10(apFurnitureREFR);
  }
  FUN_140ae1ff0(FUN_140a50020());
}
}   // namespace f4m_14124b180

// @f4 0x14124b320
namespace f4m_14124b320 {
class Actor;
class TESObjectREFR;
class TESFurniture;
class HUDModeType;

template <unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &o) : value(o.value) {}
};
template <class T, class Base> class BSPointerHandle : public Base {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refFields[0xe0 - 0x30];
  TESForm *objectReference;
};
class TESFurniture : public TESForm {
public:
  bool IsWorkbench(const TESObjectREFR *apRef) const throw();
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class AIProcess {
public:
  RefHandle FUN_140e75370() const throw();
};
class Actor : public TESObjectREFR {
public:
  char actorFields[0x300 - sizeof(TESObjectREFR)];
  AIProcess *pCurrentProcess;
};
class PlayerCharacter : public Actor {};
extern PlayerCharacter *DAT_145aa4388;

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  void Set(T *value) throw() {
    if (ptr != value) {
      T *old = ptr;
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old) {
        BSHandleRefObject *p = old;
        if (!(_InterlockedDecrement(&p->refCount) & 0x3ff))
          p->DeleteThis();
      }
    }
  }
  ~NiPointer() throw() {
    if (ptr) {
      BSHandleRefObject *p = ptr;
      if (!(_InterlockedDecrement(&p->refCount) & 0x3ff))
        p->DeleteThis();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &h, NiPointer<T> &out);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const H &h, NiPointer<T> &out) {
  if (h.value) {
    unsigned index = h.value & 0x1fffff;
    unsigned age = h.value & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    out.Set(static_cast<T *>(entry.object));
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (static_cast<unsigned>(out.ptr->refCount) >> 11) != index)
      out.Set(0);
  } else
    out.Set(0);
  return out.ptr != 0;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                       *this);
  }
};
class TESCameraState;
template <class T> struct BSTSmartPointer {
  T *ptr;
};
struct CameraStateArray {
  unsigned capacity;
  union {
    TESCameraState **data;
    TESCameraState *local[13];
  };
  unsigned size;
  TESCameraState *operator[](unsigned index) const {
    return (capacity & 0x80000000 ? local : data)[index];
  }
  void FUN_1412500c0(unsigned, unsigned) throw();
  void RemoveState(TESCameraState *state) {
    unsigned found = ~0u;
    for (unsigned i = 0; i < size && found == ~0u; ++i)
      if ((*this)[i] == state)
        found = i;
    if (found != ~0u)
      FUN_1412500c0(found, 1);
  }
};
class FurnitureCameraState {
public:
  char stateFields[0x154];
  bool bIgnoreFurnitureEnterStop;
};

extern const HUDModeType &FUN_140a50020() throw();
extern void FUN_140ae2030(const HUDModeType &arHUDMode) throw();

class TESCamera {
public:
  virtual ~TESCamera();
  char cameraFields[0x20];
  BSTSmartPointer<TESCameraState> currentState;
  void FUN_14082e930(TESCameraState *apState) throw();
};

extern Setting DAT_143804c00;
class PlayerCamera : public TESCamera {
public:
  char receivers[0x64 - 0x30];
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hCameraTarget;
  CameraStateArray TempReturnStatesA;
  BSTSmartPointer<TESCameraState> CameraStatesA[13];
  char physics[0x1a4 - 0x148];
  bool bAllowAutoVanityMode;
  void AllowAutoVanityMode(bool allow) {
    bAllowAutoVanityMode = allow && !DAT_143804c00.uValue.b;
  }
  bool IsInFurnitureMode() const throw();

private:
  TESCameraState *PopState() throw();

public:
  void StopAnimatedMode() throw();
  void SetCameraTarget(Actor *) throw();
  void FUN_14124d550(bool) throw();
  void StopFurnitureMode(bool);
};

extern bool FUN_140e0f2c0(const Actor *, NiPointer<Actor> &) throw();

// src: PC_PDB_2019 0x14124b320
void PlayerCamera::StopFurnitureMode(bool abOnFurnitureEnter) {
  TESCameraState *state = CameraStatesA[9].ptr;
  if (currentState.ptr && currentState.ptr == CameraStatesA[7].ptr &&
      !abOnFurnitureEnter)
    StopAnimatedMode();
  if (IsInFurnitureMode() &&
      (!abOnFurnitureEnter || !reinterpret_cast<FurnitureCameraState *>(state)
                                   ->bIgnoreFurnitureEnterStop)) {
    if (currentState.ptr && currentState.ptr == CameraStatesA[9].ptr) {
      FUN_14082e930(PopState());
    } else {
      TempReturnStatesA.RemoveState(state);
    }
  } else if (!abOnFurnitureEnter && CameraStatesA[8].ptr) {
    NiPointer<Actor> spcameraTarget;
    if (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
            hCameraTarget, spcameraTarget)) {
      NiPointer<Actor> playerMount;
      if (spcameraTarget.ptr != DAT_145aa4388 &&
          FUN_140e0f2c0(DAT_145aa4388, playerMount) &&
          spcameraTarget.ptr == playerMount.ptr) {
        spcameraTarget.Set(DAT_145aa4388);
        SetCameraTarget(DAT_145aa4388);
        FUN_14124d550(false);
      }
      if (spcameraTarget.ptr->pCurrentProcess) {
        BSPointerHandleSmartPointer<TESObjectREFR> spfurniture(
            spcameraTarget.ptr->pCurrentProcess->FUN_140e75370());
        if (spfurniture.ptr) {
          TESFurniture *object =
              static_cast<TESFurniture *>(spfurniture.ptr->objectReference);
          if (object && object->IsWorkbench(spfurniture.ptr)) {
            FUN_14082e930(PopState());
            AllowAutoVanityMode(true);
          }
        }
      }
    }
  }
  FUN_140ae2030(FUN_140a50020());
}
}   // namespace f4m_14124b320

// @f4 0x14124bc70
namespace f4m_14124bc70 {
// src: PC_PDB_2019 (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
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

class NiAVObject;

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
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
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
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
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual void Unk2B8();
    virtual void Unk2C0();
    virtual void Unk2C8();
    virtual void Unk2D0();
    virtual void Unk2D8();
    virtual void Unk2E0();
    virtual void Unk2E8();
    virtual void Unk2F0();
    virtual void Unk2F8();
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
    virtual void Unk3A0();
    virtual void Unk3A8();
    virtual void Unk3B0();
    virtual void Unk3B8();
    virtual void Unk3C0();
    virtual void Unk3C8();
    virtual void Unk3D0();
    virtual void Unk3D8();
    virtual void Unk3E0();
    virtual void Unk3E8();
    virtual void Unk3F0();
    virtual void Unk3F8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual NiAVObject* Get3D(bool abFirstPerson) const;

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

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
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

class TESObjectREFR;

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


class NiAVObject;
class NiNode;

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();

    void* pData;
};

// src: PC_PDB_2019 (BSUtilities)
class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTestScenegraph, bool abDepthFirst);
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            _InterlockedIncrement((long*)&pObject->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
            delete pOld;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (TESCameraState)
class TESCameraState
{
public:
    virtual ~TESCameraState();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Begin();

    char pad008[0x8];
    unsigned int uiRefCount;
    void* rCamera;
    unsigned int uiID;
};

// src: PC_PDB_2019 (ThirdPersonState)
class ThirdPersonState : public TESCameraState
{
public:
    void SetAnimatedBone(NiAVObject* apBone, bool abApplyOffsets);
};

// src: PC_PDB_2019 (PlayerCameraTransitionState)
class PlayerCameraTransitionState : public TESCameraState
{
public:
    enum InterpolationType
    {
        kLinear = 0
    };

    void SetTargets(const BSTSmartPointer<TESCameraState>& arspStart, const BSTSmartPointer<TESCameraState>& arspEnd, unsigned int auiDuration,
                    InterpolationType aeType);

    char pad028[0x24];
    bool bUpdateStartState;
    bool bUpdateEndState;
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // AIProcess::GetOccupiedFurniture.
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FUN_140e75370() const;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    char pad030[0x2d0];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter : public Actor
{
};

// src: PC_PDB_2019 (TESCamera)
class TESCamera
{
public:
    virtual ~TESCamera();

    char pad008[0x18];
    void* spCameraRoot;
    BSTSmartPointer<TESCameraState> spCurrentState;
    char pad030[0x8];
};

// src: PC_PDB_2019 (PlayerCamera)
enum CameraStates
{
    kCameraState_Animated = 5
};

class PlayerCamera : public TESCamera
{
public:
    void StartAnimatedMode(const BSFixedString& arAnimatedBone, bool abApplyOffsets);
    static unsigned int SetReferenceCollisionGroupToCamera(TESObjectREFR& arRef);

private:
    TESCameraState* PushState(CameraStates aeState);

public:
    char pad038[0x2c];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;
    char pad068[0x78];
    BSTSmartPointer<TESCameraState> CameraStatesA[13];
    char pad148[0x1c];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCollisionIgnoredReference;
    char pad168[0x38];
    unsigned int uiFurnitureCollisionGroup;
    bool bAllowAutoVanityMode;
};

extern PlayerCharacter* DAT_145aa4388;
// The length of the camera transition into animated mode.
extern unsigned int DAT_143804d40;

inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aHandle, spRef);
    return spRef;
}

// src: PC_PDB_2019 0x14124bc70
void PlayerCamera::StartAnimatedMode(const BSFixedString& arAnimatedBone, bool abApplyOffsets)
{
    if (spCurrentState && spCurrentState == CameraStatesA[5])
        return;
    if (spCurrentState && spCurrentState == CameraStatesA[3])
        return;

    NiAVObject* pRoot = DAT_145aa4388->Get3D(false);
    NiAVObject* pBone = pRoot ? BSUtilities::GetObjectByName(pRoot, BSFixedString(arAnimatedBone), true, true) : 0;
    if (pBone)
    {
        if (!abApplyOffsets)
        {
            ThirdPersonState* pThirdPerson = static_cast<ThirdPersonState*>(static_cast<TESCameraState*>(CameraStatesA[7]));
            PlayerCameraTransitionState* pTransition = static_cast<PlayerCameraTransitionState*>(static_cast<TESCameraState*>(CameraStatesA[5]));
            pThirdPerson->SetAnimatedBone(pBone, false);
            if (spCurrentState != pThirdPerson)
            {
                BSTSmartPointer<TESCameraState> spanimatedState(pThirdPerson);
                pTransition->SetTargets(spCurrentState, spanimatedState, DAT_143804d40, PlayerCameraTransitionState::kLinear);
                pTransition->bUpdateStartState = false;
                pTransition->bUpdateEndState = true;
                pThirdPerson->Begin();
                PushState(kCameraState_Animated);
            }
            bAllowAutoVanityMode = false;
        }
        else if (spCurrentState && spCurrentState->uiID >= 8)
        {
            static_cast<ThirdPersonState*>(static_cast<TESCameraState*>(spCurrentState))->SetAnimatedBone(pBone, true);
        }

        NiPointer<Actor> spcameraTarget;
        if (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCameraTarget, spcameraTarget))
        {
            AIProcess* pProcess = spcameraTarget->pCurrentProcess;
            if (pProcess)
            {
                NiPointer<TESObjectREFR> spfurniture = LookupRefByHandle(pProcess->FUN_140e75370());
                if (spfurniture)
                {
                    uiFurnitureCollisionGroup = SetReferenceCollisionGroupToCamera(*spfurniture);
                    hCollisionIgnoredReference = pProcess->FUN_140e75370();
                }
            }
        }
    }
}
}   // namespace f4m_14124bc70

// @f4 0x14124beb0
namespace f4m_14124beb0 {
// "bDisableAutoVanityMode:Camera" (the dynamic initialiser at 0x142ac4640).
extern Setting DAT_143804c00;
// The handle manager's invalid handle.
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

class Actor;
class HandleManager;
class NiAVObject;
class NiNode;
class TESCamera;

// Gamebryo's intrusive pointer (NiTPointer<T>, exported as NiPointer<T>): it holds one reference of its object.
// Not in include/ yet.
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }

    T* m_pObject;
};

// bsmain/bspointerhandle.h: resolves a handle of the manager's type to a smart pointer.
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Q14: noalias (like throw() on out-of-line callees) states what the game's build knew from this function's body
    // (link-time code generation): the resolver writes only through its arguments and keeps no pointer to them, so the
    // caller may keep spignoreRef's pointer in a register across the next call.
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out) throw();
};

// The camera states of PlayerCamera::CameraStatesA (indices in the PDB's CameraStates enum).
enum CameraStates {
    kCameraState_ThirdPerson = 7,
};
// A camera state (BSInputEventUser derived, 12 virtual slots); the input event slots are not modelled here.
// bEnabled is set by the constructor; uiRefCount belongs to the BSTSmartPointer that holds the state.
class TESCameraState {
public:
    virtual ~TESCameraState() {}
    virtual bool ShouldHandleEvent(const void* e);                  // slot 1
    virtual void Begin();                                            // slot 9
    virtual void End();                                              // slot 10
    virtual void Update();                                           // slot 11

    bool bEnabled;              // 0x08
    unsigned int unk0C;         // 0x0C
    unsigned int uiRefCount;    // 0x10
    unsigned int unk14;         // 0x14
    TESCamera* pCamera;         // 0x18
    CameraStates eState;        // 0x20
};

class ThirdPersonState : public TESCameraState {
public:
    void SetAnimatedBone(NiAVObject* bone, bool abFirstPerson);     // 0x141252710
};

class TESCamera {
public:
    virtual ~TESCamera() {}
    virtual void SetCameraRoot(NiNode* apRoot);                    // slot 1
    virtual void SetEnabled(bool abEnabled);                        // slot 2
    virtual void Update();                                           // slot 3

    void SetCameraState(TESCameraState* apState);                   // 0x14082e930

    float unk08;                // 0x08
    float unk0C;                // 0x0C
    float unk10;                // 0x10
    float unk14;                // 0x14
    float unk18;                // 0x18
    unsigned int unk1C;         // 0x1C
    void* unk20;                // 0x20
    TESCameraState* currentState;   // 0x28
    bool bEnabled;              // 0x30
};

// The player's camera. Layout from the PDB (432 bytes); the bases between TESCamera and hCameraTarget
// (BSInputEventReceiver, three BSTEventSink<...>, BSTSingletonSDM) and the two state arrays keep their size as
// unnamed fields until their types are in include/.
class PlayerCamera : public TESCamera {
public:
    void StopAnimatedMode();                                         // 0x14124beb0
    // The INI setting decides whether the auto vanity camera may start again (0x14124a850).
    void SetAllowAutoVanityMode(bool abAllow) { bAllowAutoVanityMode = abAllow && !DAT_143804c00.uValue.b; }

    static void RestoreReferenceCollisionGroup(TESObjectREFR& arRef, unsigned int auiGroup);   // 0x14124e660

private:
    TESCameraState* PopState();                                      // 0x14124e930

public:
    void* unk38;                // 0x38  BSInputEventReceiver
    void* unk40;                // 0x40
    void* unk48;                // 0x48  BSTEventSink<IdleInputEvent>
    void* unk50;                // 0x50  BSTEventSink<UserEventEnabledEvent>
    void* unk58;                // 0x58  BSTEventSink<OtherEventEnabledEvent>
    unsigned int unk60;         // 0x60  BSTSingletonSDM<PlayerCamera, ...>
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;               // 0x64
    unsigned int unk68;         // 0x68  TempReturnStatesA (BSTArray<..., BSTSmallArrayHeapAllocator<13>>)
    void* unk70;                // 0x70
    void* unk78;                // 0x78
    void* unk80;                // 0x80
    void* unk88;                // 0x88
    void* unk90;                // 0x90
    void* unk98;                // 0x98
    void* unkA0;                // 0xA0
    void* unkA8;                // 0xA8
    void* unkB0;                // 0xB0
    void* unkB8;                // 0xB8
    void* unkC0;                // 0xC0
    void* unkC8;                // 0xC8
    void* unkD0;                // 0xD0
    unsigned int unkD8;         // 0xD8
    unsigned int unkDC;         // 0xDC
    TESCameraState* CameraStatesA[13];                                               // 0xE0  BSTSmartPointer<TESCameraState, ...>[13]
    NiPoint3 unk148;            // 0x148
    float unk154;               // 0x154
    float unk158;               // 0x158
    float unk15C;               // 0x15C
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSavedCollidedActor;         // 0x160
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCollisionIgnoredReference;   // 0x164
    float fWorldFOV;            // 0x168
    float f1stPersonFOV;        // 0x16C
    float fFOVAdjustCurrent;    // 0x170
    float fFOVAdjustTarget;     // 0x174
    float fFOVAdjustPerSec;     // 0x178
    float fFOVAnimatorAdjust;   // 0x17C
    float fCollisionDistPercent;   // 0x180
    float fCurPlayerVisible;    // 0x184
    NiPoint3 bufferedCameraPos; // 0x188
    float fHeading;             // 0x194
    float fTimeInPitchZero;     // 0x198
    float fOriginalPitchToZero; // 0x19C
    unsigned int uiFurnitureCollisionGroup;   // 0x1A0
    bool bAllowAutoVanityMode;  // 0x1A4
    bool bBowZoomedIn;          // 0x1A5
    bool bFreeRotationReady;    // 0x1A6
    bool bCameraPosBuffered;    // 0x1A7
    bool bZeroOutPitch;         // 0x1A8
    bool bAdjustFOV;            // 0x1A9
    bool bTrailerCameraMode;    // 0x1AA
    bool bPipboyMode;           // 0x1AB
    bool bSavedFadeOutCloseActors;   // 0x1AC
};


// Leaves the animated camera modes (the states from 8 up, played on top of the third person state): the
// furniture's animation bone is released, the third person state returns when the animated state was stacked on
// it, and the collision group taken from the furniture is given back to the reference the camera ignored.
// src: PC_PDB_2019 0x14124beb0
void PlayerCamera::StopAnimatedMode()
{
    TESCameraState* pState = currentState;
    if (!pState)
        return;
    // Q14: the range test reads the state as its index, the equality as the enumerator; both are needed for the two tests.
    if ((unsigned int)pState->eState >= 8 || pState->eState == kCameraState_ThirdPerson) {
        static_cast<ThirdPersonState*>(pState)->SetAnimatedBone(NULL, pState->eState != kCameraState_ThirdPerson);

        if (currentState->eState == kCameraState_ThirdPerson) {
            SetAllowAutoVanityMode(true);
            SetCameraState(PopState());
        }

        NiPointer<TESObjectREFR> spignoreRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCollisionIgnoredReference, spignoreRef);

        if (uiFurnitureCollisionGroup != -1 && spignoreRef.m_pObject)
            RestoreReferenceCollisionGroup(*spignoreRef.m_pObject, uiFurnitureCollisionGroup);

        // Q14: the handle is cleared through a reference, which keeps the two resets in this order.
        BSUntypedPointerHandle<21, 5>& hIgnored = hCollisionIgnoredReference;
        hIgnored = DAT_1438cce04;
        uiFurnitureCollisionGroup = -1;
    }
}
}   // namespace f4m_14124beb0
