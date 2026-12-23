// src/f4staging/f4blk_1403b0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1403bac30
namespace f4m_1403bac30 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }
  uint32_t saved;
};

class BSReadWriteLock {
public:
  char lockData[8];
};
extern void FUN_141b10930(BSReadWriteLock *self) throw();
extern void FUN_141b10bf0(BSReadWriteLock *self) throw();

struct BSAutoReadLock {
  BSReadWriteLock *pLock;
  explicit BSAutoReadLock(BSReadWriteLock *apLock) throw() : pLock(apLock) { FUN_141b10930(pLock); }
  ~BSAutoReadLock() throw() {
    if (pLock)
      FUN_141b10bf0(pLock);
  }
};

class BaseExtraList {
public:
  char extraData[0x18];
};
extern bool FUN_140080710(const BaseExtraList *self, unsigned char acType) throw();

class ExtraDataList {
public:
  virtual ~ExtraDataList() throw();
  BaseExtraList BaseExtras;
  BSReadWriteLock ExtraRWLock;
  __forceinline bool HasType(unsigned char acType) throw() {
    BSAutoReadLock locker(&ExtraRWLock);
    return FUN_140080710(&BaseExtras, acType);
  }
};

class TESForm {
public:
  virtual ~TESForm() throw();
  char formData[0x8];
  uint32_t formFlags;
  char formID[6];
  uint8_t formType;
  char pad1b[5];
  bool IsDeleted() const { return (formFlags >> 11) & 1; }
  bool IsDisabled() const { return (formFlags >> 5) & 1; }
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0xe0 - 0x30];
  TESForm *pObjectReference;
  char referenceData2[0x100 - 0xe8];
  ExtraDataList *pExtraList;
};
extern float FUN_14040f5b0(const TESObjectREFR *self, const NiPoint3 &aPt) throw();

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *p) throw() {
    if (p)
      p->IncRefCount();
    ptr = p;
  }
  NiPointer(const NiPointer &rhs) throw() {
    T *p = rhs.ptr;
    if (p)
      p->IncRefCount();
    ptr = p;
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
};

class BSTObjectArena {
public:
  char arenaData[0x38];
  uint32_t uiSize;
};
extern unsigned int FUN_1403cd540(BSTObjectArena *self, NiPointer<TESObjectREFR> aValue) throw();

extern TESForm *DAT_1459d6f48;

class TESObjectCELL {
public:
  char cellData[0x70];
  TESObjectREFR **ReferencesData;
  uint32_t ReferencesCapacity;
  uint32_t ReferencesPad;
  uint32_t ReferencesSize;
  char cellData2[0xc0 - 0x84];
  BSSpinLock kSpinLock;
  unsigned int FindTeleportDoorsForLocation(const NiPoint3 &arLocation, float afRadius, BSTObjectArena &arRetDoors);
};
extern void FUN_1403c4720(TESObjectCELL *self) throw();

// src: PC_PDB_2019 0x1403bac30
unsigned int TESObjectCELL::FindTeleportDoorsForLocation(const NiPoint3 &arLocation, float afRadius,
                                                        BSTObjectArena &arRetDoors) {
  ScopedMemoryContext context(0x64);
  float fRadiusSq = afRadius * afRadius;
  FUN_1403c4720(this);
  for (int i = ReferencesSize - 1; i >= 0; --i) {
    NiPointer<TESObjectREFR> spref(ReferencesData[i]);
    if (spref && !spref->IsDeleted() && !spref->IsDisabled() && spref->pObjectReference->formType == 0x20 &&
        spref->pObjectReference != DAT_1459d6f48 && spref->pExtraList->HasType(0x2b) &&
        !(FUN_14040f5b0(spref, arLocation) > fRadiusSq))
      FUN_1403cd540(&arRetDoors, spref);
  }
  kSpinLock.Unlock();
  return arRetDoors.uiSize;
}
}   // namespace f4m_1403bac30

// @f4 0x1403bafb0
namespace f4m_1403bafb0 {
// A three-component vector.  src: reasoned name
struct Vector3 {
    float m_x;
    float m_y;
    float m_z;
};

// The sub-object the reference's position is read from.  src: reasoned name
struct PositionSource {
    uint8_t m_pad00[0x1c];
    float m_field1c;  // +0x1c
    float m_field20;  // +0x20
};

// The reference whose world position and rotation are produced.  src: reasoned name
struct Reference {
    uint8_t m_pad00[0x40];
    uint8_t m_flags40;       // +0x40
    uint8_t m_pad41[0x0f];
    PositionSource* m_field50;  // +0x50
};

// The base world position adjustment.  src: reasoned name
extern "C" float DAT_142c4cfe8;
// The default rotation components.  src: reasoned name
extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;
// The global switch that skips the final update.  src: reasoned name
extern "C" uint8_t DAT_1436e9cf0;

// Returns the world object the reference belongs to.  src: traced callee
extern "C" void* FUN_1403b1530(Reference* self);
// Applies the position to the world object.  src: traced callee
extern "C" void FUN_1403a3930(void* world, void* position, void* height);
// Applies a reference's local transform.  src: traced callee
extern "C" void FUN_1403bd6a0(Reference* self);
// Updates the reference's world data with the new position and rotation.
// src: traced callee
extern "C" void FUN_1403bb0b0(Reference* self, Vector3* position, Vector3* rotation);

// Produces the reference's world position and rotation, refreshing the world
// object when the reference is not yet attached.  src: reasoned name
void UpdateWorldPosition(Reference* self, Vector3* position, Vector3* rotation,
                         bool localOnly)
{
    float x;
    float y;

    if ((self->m_flags40 & 1) == 0 && self->m_field50 != 0) {
        x = self->m_field50->m_field1c;
        y = self->m_field50->m_field20;
    } else {
        x = 0.0f;
        y = 0.0f;
    }

    x += DAT_142c4cfe8;
    y += DAT_142c4cfe8;

    position->m_z = 0.0f;
    position->m_x = x;
    position->m_y = y;

    rotation->m_x = DAT_145c08da0;
    rotation->m_y = DAT_145c08da4;
    rotation->m_z = DAT_145c08da8;

    if ((self->m_flags40 & 1) == 0) {
        void* world = FUN_1403b1530(self);
        FUN_1403a3930(world, position, &position->m_z);
    }

    if (DAT_1436e9cf0 != 0 && (self->m_flags40 & 1) == 0)
        return;

    if (localOnly)
        FUN_1403bd6a0(self);

    FUN_1403bb0b0(self, position, rotation);
}
}   // namespace f4m_1403bafb0
