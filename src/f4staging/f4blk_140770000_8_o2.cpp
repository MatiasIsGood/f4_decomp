// src/f4staging/f4blk_140770000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140778020
namespace f4m_140778020 {
class TESObjectCELL;
class TESWorldSpace;
class NiPoint3;
class TESObjectREFR;
extern unsigned DAT_1438cce04;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
  static BSPointerHandle<T> CreateHandle(T *apObject) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >>
         11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle,
                                                                       *this);
  }
};


class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  TESObjectREFR *AsReference() { return formType == 0x40 ? reinterpret_cast<TESObjectREFR *>(this) : 0; }
};
class TESObjectREFR;
class DoorTeleportData {
public:
  char pad00[8];
  BSPointerHandle<TESObjectREFR> linkedDoor;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
extern DoorTeleportData *FUN_14047fc20(const TESObjectREFR *self) throw();
extern TESWorldSpace *FUN_14040f290(const TESObjectREFR *self) throw();
extern const NiPoint3 &FUN_14047fc40(TESObjectREFR *self) throw();


class BSPathingLocation {
public:
  float Location[3];
  const void *pNavMesh;
  const void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  ~BSPathingLocation() throw();
  BSPathingLocation &operator=(const BSPathingLocation &arLoc) throw();
  bool IsUnused() const { return (uiFlags & 2) > 0; }
};
class Pathing {
public:
  TESForm *GetFormByNumericID(unsigned int aiFormID) const throw();
  BSPathingLocation MakePathingLocation(const NiPoint3 &arLocation, TESObjectCELL *apCell, TESWorldSpace *apWorldSpace) throw();
};
extern Pathing *DAT_1458cd038;
static inline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR *apObject) {
  if (apObject && !(apObject->uiRefCount & 0x3ff))
    return BSPointerHandle<TESObjectREFR>();
  return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apObject);
}

struct BSIntrusiveRefCounted {
  mutable unsigned refCount;
};
class BSPathingDoor : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingDoor();
  virtual bool GetOtherSideDoorLoc(BSPathingLocation &arRetLocation) const = 0;
};
class PathingDoor : public BSPathingDoor {
public:
  unsigned int DoorID;
  BSPointerHandle<TESObjectREFR> hDoor;
  BSPathingLocation ThisSideDoorLoc;
  BSPathingLocation OtherSideDoorLoc;
  virtual bool GetOtherSideDoorLoc(BSPathingLocation &arRetLocation) const;
};

// src: PC_PDB_2019 0x140778020
bool PathingDoor::GetOtherSideDoorLoc(BSPathingLocation &arRetLocation) const {
  bool bvalid = !OtherSideDoorLoc.IsUnused();
  if (!bvalid) {
    PathingDoor *self = const_cast<PathingDoor *>(this);
    if (hDoor.uiHandle == DAT_1438cce04) {
      TESForm *pform = DAT_1458cd038->GetFormByNumericID(DoorID);
      self->hDoor = GetHandle(pform ? pform->AsReference() : 0);
    }
    BSPointerHandleSmartPointer<TESObjectREFR> spdoor(hDoor);
    if (spdoor) {
      DoorTeleportData *pteleport = FUN_14047fc20(spdoor);
      BSPointerHandleSmartPointer<TESObjectREFR> spotherDoor(pteleport ? pteleport->linkedDoor : BSPointerHandle<TESObjectREFR>());
      if (spotherDoor) {
        TESObjectCELL *pcell = spotherDoor->parentCell;
        Pathing *ppathing = DAT_1458cd038;
        self->OtherSideDoorLoc = ppathing->MakePathingLocation(FUN_14047fc40(spotherDoor), pcell, FUN_14040f290(spotherDoor));
        bvalid = true;
      }
    }
  }
  arRetLocation = OtherSideDoorLoc;
  return bvalid;
}
}   // namespace f4m_140778020

// @f4 0x140778220
namespace f4m_140778220 {
// The handle-counted part of a reference.  src: modding community (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    union {
        volatile long refCount;
        uint32_t refBits;
    };
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    uint8_t unk08[0x12];
    uint8_t formType;
    uint8_t unk1b[5];
    BSHandleRefObject handleRef;
};

struct RefHolder {
    RefHolder() : object(0) {}
    ~RefHolder() {
        TESObjectREFR* held = object;
        if (held) {
            held->handleRef.DecRef();
        }
    }

    TESObjectREFR* object;
};

struct FormMap;
extern FormMap* DAT_1458cd038;
extern uint32_t DAT_1438cce04;
TESObjectREFR* FUN_14076c940(FormMap* map, uint32_t formID);
void FUN_14000a8a0(uint32_t* handle, TESObjectREFR* reference);
void FUN_14000ac90(const uint32_t* handle, TESObjectREFR** result);

struct RefData {
    uint64_t unk00;
    uint32_t value;
};
RefData* FUN_14047fc80(TESObjectREFR* reference);

struct LinkedRef {
    bool FUN_140778220(uint32_t* value);

    uint8_t unk00[0x10];
    uint32_t formID;
    uint32_t handle;
};

// Resolves the cached handle once, then reads the referenced object's value.
bool LinkedRef::FUN_140778220(uint32_t* value) {
    if (handle == DAT_1438cce04) {
        TESObjectREFR* form = FUN_14076c940(DAT_1458cd038, formID);
        TESObjectREFR* reference = 0;
        if (form) {
            reference = form->formType == 0x40 ? form : 0;
        }
        uint32_t created;
        if (reference && (reference->handleRef.refBits & 0x3ff) == 0) {
            created = DAT_1438cce04;
        } else {
            FUN_14000a8a0(&created, reference);
        }
        handle = created;
    }
    uint32_t current = handle;
    TESObjectREFR* found = 0;
    FUN_14000ac90(&current, &found);
    TESObjectREFR* reference = found;
    if (reference) {
        *value = FUN_14047fc80(reference)->value;
        reference->handleRef.DecRef();
        return true;
    }
    return false;
}
}   // namespace f4m_140778220

// @f4 0x140778300
namespace f4m_140778300 {
extern unsigned int DAT_1438cce04;
extern void* DAT_1458cd038;

struct TESForm
{
    unsigned char pad00[0x1a];
    unsigned char formType;
    unsigned char pad1b[0x0d];
    unsigned int flags28;
};

struct TESObjectREFR;
struct SmartPtr
{
    TESObjectREFR* object;
};

struct HandleRef
{
    void* vtable;
    long refCount;
};

struct TESObjectREFR
{
    unsigned char pad00[0x20];
    HandleRef handleRef;
};

struct DoorTeleportData
{
    unsigned char pad00[8];
    unsigned int nextDoor;
};

TESForm* FUN_14076c940(void* manager, unsigned int formId);
void FUN_14000a8a0(unsigned int* handle, TESObjectREFR* object);
__declspec(noalias) bool FUN_14000ac90(const unsigned int* handle, SmartPtr& out);
DoorTeleportData* FUN_14047fc20(TESObjectREFR* object);
DoorTeleportData* FUN_14047fc80(TESObjectREFR* object);

class BSPathingDoor
{
public:
    unsigned char pad00[0x10];
};

class PathingDoor : public BSPathingDoor
{
public:
    unsigned int DoorID;
    unsigned int hDoor;
    unsigned char pad18[0x60];
};

// FUN_140778300: PathingDoor::GetOtherSideHeading  // src: PC_PDB_2019 0x140778300
bool FUN_140778300(PathingDoor* self, float& arfOutHeading)
{
    bool found = false;
    unsigned int nullBits;
    const long decrement = -1;
    TESObjectREFR* object = nullptr;

    if (self->hDoor == DAT_1438cce04)
    {
        TESForm* form = FUN_14076c940(DAT_1458cd038, self->DoorID);
        TESObjectREFR* candidate = object;
        if (form != nullptr)
            candidate = form->formType == 0x40 ? reinterpret_cast<TESObjectREFR*>(form) : nullptr;

        unsigned int bits;
        if (candidate != nullptr && (candidate->handleRef.refCount & 0x3ff) == 0)
        {
            bits = DAT_1438cce04;
        }
        else
        {
            FUN_14000a8a0(&bits, candidate);
        }
        self->hDoor = bits;
    }

    unsigned int handleBits = self->hDoor;
    SmartPtr spdoor;
    spdoor.object = nullptr;
    FUN_14000ac90(&handleBits, spdoor);
    TESObjectREFR* door = spdoor.object;
    if (door != nullptr)
    {
        DoorTeleportData* teleport = FUN_14047fc20(door);
        unsigned int* nextBits;
        unsigned int nextHandle;
        if (teleport != nullptr)
        {
            nextHandle = teleport->nextDoor;
            nextBits = &nextHandle;
        }
        else
        {
            nullBits = DAT_1438cce04;
            nextBits = &nullBits;
        }
        unsigned int otherBits = *nextBits;

        SmartPtr spother;
        spother.object = nullptr;
        FUN_14000ac90(&otherBits, spother);
        TESObjectREFR* otherDoor = spother.object;
        if (otherDoor != nullptr)
        {
            arfOutHeading = *reinterpret_cast<float*>(&FUN_14047fc80(otherDoor)->pad00[8]);
            found = true;

            HandleRef* otherRef = &otherDoor->handleRef;
            long oldCount = _InterlockedDecrement(&otherRef->refCount);
            if ((oldCount & 0x3ff) == 0)
            {
                void** vtable = reinterpret_cast<void**>(otherRef->vtable);
                reinterpret_cast<void (*)(HandleRef*)>(vtable[1])(otherRef);
            }
        }

        HandleRef* doorRef = &door->handleRef;
        long oldCount = _InterlockedDecrement(&doorRef->refCount);
        if ((oldCount & 0x3ff) == 0)
        {
            void** vtable = reinterpret_cast<void**>(doorRef->vtable);
            reinterpret_cast<void (*)(HandleRef*)>(vtable[1])(doorRef);
        }
    }

    return found;
}
}   // namespace f4m_140778300

// @f4 0x140778460
namespace f4m_140778460 {
extern uint32_t DAT_1438cce04;

struct HandleRefObject_140778460
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct BaseForm_140778460
{
    char pad00[0x130];
    uint32_t flags;
};

class Refr_140778460
{
public:
    virtual void Unknown00();
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual const char* GetName();    // 0x1d0

    char pad08[0x20 - 0x8];
    HandleRefObject_140778460 handleRefObject;   // 0x20
    char pad30[0xe0 - 0x30];
    BaseForm_140778460* baseForm;     // 0xe0
};

struct SmartPtr_14000ac90
{
    Refr_140778460* ptr;
};

class TESForm
{
public:
    char pad00[0x1a];
    uint8_t type;                     // 0x1a
    char pad1b[0x28 - 0x1b];
    uint32_t refCount;                // 0x28
};


class PathingDoor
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
    virtual float GetApproachDistance() const;

    char padBase[8];
    uint32_t DoorID;
    uint32_t hDoor;
};

class Pathing
{
public:
    TESForm* GetFormByNumericID(uint32_t id) const throw();
};
extern Pathing* DAT_1458cd038;
extern float DAT_14372c420;
bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);
void FUN_14000a8a0(uint32_t* out, TESForm* ref) throw();

// src: PC_PDB_2019 0x140778460
float PathingDoor::GetApproachDistance() const
{
    PathingDoor* self = const_cast<PathingDoor*>(this);
    float result = 0.0f;
    if (hDoor == DAT_1438cce04)
    {
        TESForm* form = DAT_1458cd038->GetFormByNumericID(DoorID);
        TESForm* ref = 0;
        if (form)
            ref = form->type == 0x40 ? form : 0;
        uint32_t newHandle;
        if (ref && (ref->refCount & 0x3ff) == 0)
            newHandle = DAT_1438cce04;
        else
            FUN_14000a8a0(&newHandle, ref);
        self->hDoor = newHandle;
    }
    uint32_t h = hDoor;
    SmartPtr_14000ac90 sp;
    sp.ptr = 0;
    ResolveHandle_14000ac90(&h, sp);
    Refr_140778460* refr = sp.ptr;
    if (refr)
    {
        BaseForm_140778460* base = refr->baseForm;
        if (base && (base->flags & 2))
            result = DAT_14372c420;
        HandleRefObject_140778460* o = &refr->handleRefObject;
        if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
            o->DeleteThis();
    }
    return result;
}
}   // namespace f4m_140778460

// @f4 0x140778540
namespace f4m_140778540 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};
typedef int (*Callback)(__int64, __int64, int);

extern float DAT_143744d10;
extern int DAT_1438cce04;
extern __int64 DAT_1458cd038;
extern __int64 DAT_145a06760;
void FUN_14000a8a0(__int64, __int64);
void FUN_14000ac90(__int64, __int64);
__int64 FUN_14076c940(__int64, int);

float FUN_140778540(__int64 obj)
{
    unsigned int value;
    float result;
    __int64 ptr;
    __int64 ptr2;
    unsigned int value2;
    int value3;
    unsigned int value4;
    __int64 value5;
    __int64 value6;
    int value7;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    __int64 ptr6;
    value = DAT_1438cce04;
    result = (float)0;
    if (*(int*)((char*)obj + 0x14) == (int)value) {
        ptr = FUN_14076c940(DAT_1458cd038, (unsigned int)*(int*)((char*)obj + 0x10));
        ptr2 = 0;
        if (ptr != 0) {
            ptr2 = *(unsigned char*)((char*)ptr + 0x1a) == 64 ? ptr : ptr2;
            if (ptr2 != 0) {
                if ((*(int*)((char*)ptr2 + 0x28) & 1023) == 0) {
                    value2 = DAT_1438cce04;
                    value3 = value2;
                    goto done;
                }
            }
        }
        FUN_14000a8a0((__int64)&value3, ptr2);
        value2 = value3;
        done:
        *(int*)((char*)obj + 0x14) = value2;
    }
    value4 = *(int*)((char*)obj + 0x14);
    value5 = (__int64)&ptr3;
    value6 = (__int64)&value7;
    value7 = value4;
    ptr3 = 0;
    FUN_14000ac90(value6, value5);
    ptr4 = ptr3;
    if (ptr4 != 0) {
        ptr5 = DAT_145a06760;
        if (ptr5 != 0) {
            if (*(unsigned char*)((char*)ptr5 + 0x1a) == 4) goto done2;
        }
        ptr5 = 0;
        done2:
        if ((unsigned char)((Callback)*(__int64*)((char*)*(__int64*)((char*)ptr4 + 0x50) + 8))(ptr4 + 80, ptr5, 0) != 0) {
            result = DAT_143744d10;
        }
        ptr6 = ptr4 + 32;
        if (((unsigned int)(int)_InterlockedDecrement((long*)((char*)ptr6 + 8)) & 1023) == 0) {
            *(__int64*)ptr6;
            ((VObject*)ptr6)->Unk_01();
        }
    }
    return result;
}
}   // namespace f4m_140778540

// @f4 0x140778810
namespace f4m_140778810 {
// Stand-in declarations for the pathing door hierarchy (shared headers do not carry them yet).

namespace BSCRC32
{
	enum ForceCaseMode
	{
		kForceCaseNone = 0,
		kForceUpperCase = 1,
		kForceLowerCase = 2
	};

	unsigned int GenerateCRC(unsigned int& aeCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Release(T* apObject)
	{
		if (apObject && _InterlockedDecrement(&apObject->refCount) == 0)
			delete apObject;
	}
};

template <class T, class R>
class BSTSmartPointer
{
public:
	~BSTSmartPointer() { R::Release(m_pObject); }
	T* operator->() const { return m_pObject; }
	operator T*() const { return m_pObject; }

	T* m_pObject;
};

class BSPathingDoor
{
public:
	virtual ~BSPathingDoor();
	virtual unsigned int GetType() const;

	// Type CRC of a pathing door class: the CRC of its class name.
	static unsigned int GetTypeCRC()
	{
		unsigned int uiType;
		BSCRC32::GenerateCRC(uiType, "PathingDoor", BSCRC32::kForceCaseNone, 0);
		return uiType;
	}

	volatile long refCount;
	unsigned int  unk0C;
	unsigned int  DoorID;
};

class PathingDoor : public BSPathingDoor
{
public:
	virtual bool IsEqual(const BSTSmartPointer<const BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& aspOtherDoor) const;
};

// src: PC_PDB_2019 0x140778810
bool PathingDoor::IsEqual(const BSTSmartPointer<const BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& aspOtherDoor) const
{
	const BSPathingDoor* pOtherDoor = aspOtherDoor;
	if (!pOtherDoor || pOtherDoor->GetType() != GetTypeCRC())
		return false;

	if (DoorID == aspOtherDoor->DoorID)
		return true;
	return false;
}
}   // namespace f4m_140778810

// @f4 0x1407789b0
namespace f4m_1407789b0 {
// src: PC_PDB_2019 0x1407789b0

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    uint32_t QRefCount() const { return m_uiRefCount & 0x3ff; }
    long m_uiRefCount;
};

class TESForm {
public:
    virtual ~TESForm();
    uint8_t unk08[0x1a - 0x08];
    uint8_t formType;
    uint8_t unk1b[0x20 - 0x1b];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <int A, int B>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

extern BSUntypedPointerHandle<21, 5> DAT_1438cce04;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    BSPointerHandle() {}
    void Reset() { this->iHandle = DAT_1438cce04.iHandle; }
    bool operator==(const BSUntypedPointerHandle<21, 5>& arOther) const { return this->iHandle == arOther.iHandle; }
};

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);

    // A handle to the object, or the null handle when nothing references it yet.
    static BSPointerHandle<T> GetHandle(T* apObject)
    {
        if (apObject && apObject->QRefCount() == 0) {
            BSPointerHandle<T> hNull;
            hNull.Reset();
            return hNull;
        }
        return CreateHandle(apObject);
    }
};

class Pathing {
public:
    TESForm* GetFormByNumericID(unsigned int auiID) const;
};

extern Pathing* DAT_1458cd038;

class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    uint8_t unk08[0x10 - 0x08];
};

class PathingDoor : public BSPathingDoor {
public:
    BSPointerHandle<TESObjectREFR> QDoor() const;

    unsigned int DoorID;
    mutable BSPointerHandle<TESObjectREFR> hDoor;
};

// The door reference, looked up from its form id the first time it is asked for.
BSPointerHandle<TESObjectREFR> PathingDoor::QDoor() const
{
    if (hDoor == DAT_1438cce04) {
        TESForm* pForm = DAT_1458cd038->GetFormByNumericID(DoorID);
        TESObjectREFR* pDoor = 0;
        if (pForm)
            pDoor = pForm->formType == 0x40 ? static_cast<TESObjectREFR*>(pForm) : 0;
        hDoor = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(pDoor);
    }
    return hDoor;
}
}   // namespace f4m_1407789b0

// @f4 0x140778a40
namespace f4m_140778a40 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140778a40(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140778a40

// @f4 0x140778ac0
namespace f4m_140778ac0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140778ac0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140778ac0

// @f4 0x140778b70
namespace f4m_140778b70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140778b70(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140778b70

// @f4 0x140778bc0
namespace f4m_140778bc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140778bc0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140778bc0

// @f4 0x140778c40
namespace f4m_140778c40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140778c40(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140778c40

// @f4 0x140778c60
namespace f4m_140778c60 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140778c60(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140778c60

// @f4 0x140778c90
namespace f4m_140778c90 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** FUN_140778c90(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace f4m_140778c90

// @f4 0x140778cd0
namespace f4m_140778cd0 {
typedef void (*VisitFn)(void* key, void* val);

void FUN_140778cd0(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0x618);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0x618) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace f4m_140778cd0

// @f4 0x140778d60
namespace f4m_140778d60 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1407796b0(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_140778d60(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_1407796b0(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140778d60

// @f4 0x140778ed0
namespace f4m_140778ed0 {
// BSTScatterTableBase for pathing-door creators  // src: PDB 1.10.155
struct PathingDoorCreatorTable
{
    char reserved[0x618];
    void* pTable; // src: PDB 1.10.155
};

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void FUN_141b107a0(unsigned int* apCrc, unsigned int aKey, unsigned int aSeed);

// BSTScatterTableKernel::SetAt  // src: PDB 1.10.155
bool FUN_140778d60(void* apTableOwner, void* apTable, unsigned int aHash,
                   unsigned int* apKey, const void* apValue, void* apPreviousValue);

// BSTScatterTableBase::Rehash  // src: PDB 1.10.155
void FUN_1407798d0(void* apTableOwner);

// BSTScatterTableBase::SetAtImpl<...>  // src: PDB 1.10.155
bool FUN_140778ed0(PathingDoorCreatorTable* this_, unsigned int* aKey,
                   const void* aValue, void* arPreviousValue)
{
    unsigned int crc;
    FUN_141b107a0(&crc, *aKey, 0);
    unsigned int hash = crc;
    bool inserted;
    for (inserted = FUN_140778d60(this_, this_->pTable, hash, aKey, aValue, arPreviousValue);
         !inserted;
         inserted = FUN_140778d60(this_, this_->pTable, hash, aKey, aValue, arPreviousValue))
    {
        FUN_1407798d0(this_);
    }
    return inserted;
}
}   // namespace f4m_140778ed0

// @f4 0x140778f70
namespace f4m_140778f70 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142cffb08[];
extern const void* const DAT_142cffb28[];

struct FixedString140778f70 {
    const char* data;
};

struct FactoryManager140778f70 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager140778f70* FUN_140779780();
// Register a creator under a name.
void FUN_140779ae0(void* factories, const FixedString140778f70& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator140778f70 {
    const void* const* vftable;

    AutoRegisterCreator140778f70* FUN_140778f70(const FixedString140778f70& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator140778f70* AutoRegisterCreator140778f70::FUN_140778f70(const FixedString140778f70& name)
{
    vftable = DAT_142cffb08;
    void* self = this;
    FUN_140779ae0(FUN_140779780()->factories, name, self);
    vftable = DAT_142cffb28;
    return this;
}
}   // namespace f4m_140778f70

// @f4 0x140778fc0
namespace f4m_140778fc0 {
class BSPathingDoor;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingDoor;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140779ae0(uint32_t& key, IBSTCreator<BSPathingDoor>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140779780();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingDoor, BSPathingDoor >, BSTSmartPointerPathingFactoryManager<BSPathingDoor, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingDoor>* creator = this;
    FUN_140779780()->creators.FUN_140779ae0(key, creator);
}
}   // namespace f4m_140778fc0
