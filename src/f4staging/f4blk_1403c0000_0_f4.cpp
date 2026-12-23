// src/f4staging/f4blk_1403c0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1403c0770
namespace f4m_1403c0770 {
class CellHfCollision;
class ExtraDataList;
class NiAVObject;
class TESObjectCELL;
class bhkWorld;
struct bhkIAddToWorld;
extern class bhkWorld *FUN_140094f80(ExtraDataList const *self);
extern void FUN_1403b9cb0(TESObjectCELL *self, NiPoint3 &aOutCenter);
extern class bhkWorld *FUN_1403c5280(NiPoint3 &arCenter, TESObjectCELL *apCell);
extern void FUN_140094e80(ExtraDataList *self, class bhkWorld *apWorld);
extern class CellHfCollision *FUN_140095130(ExtraDataList const *self);
extern void FUN_140095030(ExtraDataList *self, class CellHfCollision *apHeightField);
extern bool FUN_141d70a50(bhkWorld *self, class NiAVObject *apObject, bool abRecurse, bool abNotify,
                          unsigned int aiGroup, bool abForce, struct bhkIAddToWorld const *apAddToWorld);

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct ScopedMemoryContext {
  unsigned uiPrevious;
  explicit ScopedMemoryContext(unsigned auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
  ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }
};

class CellHfCollision {
public:
  CellHfCollision();
  static void *operator new(size_t aSize) throw() { return MemoryManager::Instance().Allocate(aSize, 0, false); }
  char state[0x28];
};

class bhkWorld {
public:
  bool AddObjects(NiAVObject *apObject, bool abRecurse, bool abNotify, unsigned int aiGroup, bool abForce,
                  const bhkIAddToWorld *apAddToWorld);
};
struct WorldManager {
  bhkWorld *world;
};
extern WorldManager *DAT_1458d0a90;

class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  long refCount;
};
template <class T> class NiPointer {
  T *ptr;

public:
  NiPointer(const NiPointer &other) : ptr(other.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~NiPointer() {
    if (ptr) {
      unsigned count = _InterlockedDecrement(&ptr->refCount);
      if (!count)
        ptr->DeleteThis();
    }
  }
  operator T *() const { return ptr; }
};
class BSTIteratorBase {
public:
  ~BSTIteratorBase() {}
};
template <class T> struct ArrayIterator : BSTIteratorBase {
  T *current;
  ArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  bool operator!=(const ArrayIterator &rhs) const { return current != rhs.current; }
  void operator++() { ++current; }
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  ArrayIterator<T> begin() {
    T *first = nullptr;
    if (size)
      first = static_cast<T *>(data);
    return first;
  }
  ArrayIterator<T> end() { return !size ? nullptr : static_cast<T *>(data) + size; }
};
struct LOADED_CELL_DATA {
  char cellState[0xc0];
  BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> PreCombinedA;
};
class TESObjectCELL {
  char formAndLockState[0x40];
  unsigned short sCellFlags;
  char state[6];
  ExtraDataList *spExtraList;
  char referencesAndWorld[0x80];
  LOADED_CELL_DATA *pLoadedData;
  bool IsInterior() const { return (sCellFlags & 1) != 0; }
  bhkWorld *GetbhkWorld() const { return IsInterior() ? FUN_140094f80(spExtraList) : DAT_1458d0a90->world; }

public:
  void InitHavok();
};

// src: PC_PDB_2019 0x1403c0770
void TESObjectCELL::InitHavok() {
  bhkWorld *world = GetbhkWorld();
  if (IsInterior() && !world) {
    NiPoint3 org;
    FUN_1403b9cb0(this, org);
    world = FUN_1403c5280(org, this);
    FUN_140094e80(spExtraList, world);
  }
  if (!FUN_140095130(spExtraList)) {
    ScopedMemoryContext kContext(0x32);
    FUN_140095030(spExtraList, new CellHfCollision);
  }
  if (pLoadedData && pLoadedData->PreCombinedA.size && world) {
    for (auto object : pLoadedData->PreCombinedA)
      world->AddObjects(object, true, false, 0, false, 0);
  }
}
}   // namespace f4m_1403c0770

// @f4 0x1403c0d10
namespace f4m_1403c0d10 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

extern "C" void FUN_140152bb0(void*, void*) throw();
extern "C" void FUN_140094630(void*, uint32_t) throw();
extern "C" void FUN_14008f9c0(void*, uint32_t) throw();

struct TLSGuard {
    uint32_t old;
    TLSGuard(uint32_t v) throw() { old = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~TLSGuard() throw() { DAT_146a8c9c0 = old; }
};

struct Arg {
    uint8_t pad[0x44];
    uint32_t flags;

    bool GetBit30() const { return ((flags >> 30) & 1) != 0; }
};

struct Obj {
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
    virtual void v14(uint32_t) throw();

    uint8_t pad[0x3a];
    uint16_t flags;
    uint32_t pad2;
    void* sub;

    void FUN_1403c0d10(Arg* arg);
};

void Obj::FUN_1403c0d10(Arg* arg)
{
    TLSGuard guard(0x67);
    FUN_140152bb0(this, arg);
    this->flags = 0;
    if (arg->flags & 0x80000000)
    {
        FUN_140094630(this->sub, 0);
        this->flags &= 0xfffe;
        this->v14(0x80000000);
    }
    if (arg->GetBit30())
    {
        FUN_14008f9c0(this->sub, 0);
        this->v14(0x70000000);
    }
}
}   // namespace f4m_1403c0d10
