// src/f4staging/f4blk_140020000_8_f4_mbstarray-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSIntrusiveRefCounted.h"
#include <new>

// @f4 0x140028390
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140028390 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
template<class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* object) {
        if (m_pObject != object) {
            T* old = m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// The mutable handle lookup clears a stale handle as well as the output pointer.
// @f4-second-body 0x14000ab60
bool FUN_14000ab60(ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned bits = aHandle.iBits;
    if (bits) {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        spSmartPointerOut = static_cast<TESObjectREFR*>(entry.spPointer.m_pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) ||
            (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

extern __declspec(thread) unsigned DAT_146a8c9c0;
extern const void *DAT_142c4a948[];
extern const void *DAT_142c496c8[];

struct AvoidFunctor {
  AvoidFunctor(BSTArrayHeapAllocator *allocator) : allocator(allocator) {
    vtable = DAT_142c4a948;
  }
  const void *const *vtable;
  BSTArrayHeapAllocator *allocator;
};

class BSPathingAvoidNode {
public:
  // A single-point obstacle leaves Point2 unused.
  NiPoint3 Point1, Point2;
  float fRadius, fCost;
  int eType;
  BSPathingAvoidNode(const NiPoint3 &pos, float radius, float cost)
      : Point1(pos), fRadius(radius), fCost(cost), eType(0) {}
};

struct AvoidNodeStorage : BSTArrayHeapAllocator, BSTArrayBase {};

class BSPathingAvoidNodeArray : public AvoidNodeStorage, public BSIntrusiveRefCounted {
public:
  static void *operator new(size_t bytes) {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
  BSPathingAvoidNodeArray() { uiRefCount = 0; }
  void Reserve(unsigned count) {
    unsigned allocated = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    SetAllocSize(functor, allocated, count, sizeof(BSPathingAvoidNode));
  }
  void Add(const BSPathingAvoidNode& node) {
    unsigned allocated = capacity;
    AvoidFunctor functor(this);
    unsigned index = AddUninitialized(reinterpret_cast<const IAllocatorFunctor&>(functor),
                                      allocated, sizeof(node));
    functor.vtable = DAT_142c496c8;
    if (index != ~0u)
      new (static_cast<BSPathingAvoidNode*>(data) + index) BSPathingAvoidNode(node);
  }
};

struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x70; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

struct ReferenceMethods {
  void* preceding[192];
  bool (*IsDead)(const TESObjectREFR*, bool);
};
static inline bool IsDead(const TESObjectREFR* ref) {
  const ReferenceMethods* methods = *reinterpret_cast<const ReferenceMethods* const*>(ref);
  return methods->IsDead(ref, false);
}
static inline bool HasFormFlag(const TESObjectREFR* ref, unsigned bit) {
  return ((ref->iFormFlags >> bit) & 1) != 0;
}
struct AvoidRefs : BSTArrayHeapAllocator, BSTArrayBase {
  struct IteratorBase { ~IteratorBase() {} };
  struct Iter : IteratorBase {
    ObjectRefHandle *ptr;
    explicit Iter(ObjectRefHandle* p) : ptr(p) {}
    bool operator!=(const Iter& rhs) const { return ptr != rhs.ptr; }
    Iter& operator++() { ++ptr; return *this; }
    ObjectRefHandle& operator*() const { return *ptr; }
  };
  Iter begin() { return Iter(!size ? nullptr : static_cast<ObjectRefHandle*>(data)); }
  Iter end() { return Iter(!size ? nullptr : static_cast<ObjectRefHandle*>(data) + size); }
  void Remove(unsigned i) {
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, i, i + 1, size - i - 1, sizeof(ObjectRefHandle));
      --size;
    }
  }
};
class BGSProcedureStayAwayExecState {
  void *vtable;
  void *spRequest;
  float fStayAwayDist, fDestinationRadius, fAvoidNodeRadius;
  AvoidRefs AvoidRefsA;

protected:
  BSPathingAvoidNodeArray *CreateAvoidNodeArray();
};
// src: PC_PDB_2019 0x140028390
BSPathingAvoidNodeArray *BGSProcedureStayAwayExecState::CreateAvoidNodeArray() {
  MemoryContext context;
  BSPathingAvoidNodeArray *nodes = new BSPathingAvoidNodeArray;
  nodes->Reserve(AvoidRefsA.size);
  unsigned index = 0;
  for (ObjectRefHandle iter : AvoidRefsA) {
    NiPointer<TESObjectREFR> spref;
    FUN_14000ab60(iter, spref);
    TESObjectREFR *ref = spref.m_pObject;
    if (!ref || HasFormFlag(ref, 11) || IsDead(ref)) {
      AvoidRefsA.Remove(index);
      break;
    }
    const float cost = fAvoidNodeRadius * fAvoidNodeRadius;
    BSPathingAvoidNode avoidNode(ref->data.Location, fAvoidNodeRadius,
                                 cost > 100.0f ? cost : 100.0f);
    nodes->Add(avoidNode);
    ++index;
  }
  return nodes;
}
}   // namespace f4m_140028390
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
