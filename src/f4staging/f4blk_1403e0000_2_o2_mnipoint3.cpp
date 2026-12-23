// src/f4staging/f4blk_1403e0000_2_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"

// @f4 0x1403e26b0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1403e26b0 {
#define NIPOINT3_SPECIAL_MEMBERS

class TESObjectCELL;
class TESObjectREFR;
class ExtraDataList;
class BSMultiBoundNode;

struct __declspec(align(16)) MatrixRow {
  float x, y, z, w;
  __forceinline void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  __forceinline MatrixRow &operator=(const MatrixRow &v) {
    Set(v.x, v.y, v.z, v.w);
    return *this;
  }
};
class __declspec(align(16)) NiMatrix3 {
public:
  MatrixRow entry[3];
  __forceinline NiMatrix3 &operator=(const NiMatrix3 &m) {
    for (int i = 0; i < 3; i++)
      entry[i] = m.entry[i];
    return *this;
  }
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
  __forceinline void DecRefCount() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  char formData[8];
  unsigned flags, formID;
  unsigned short gameFlags;
  unsigned char formType;
  bool TestFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
  bool IsDeleted() const { return TestFlag(5); }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *value) throw() : ptr(value) {
    if (value)
      value->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) throw() : ptr(rhs.ptr) { Acquire(ptr); }
  void Acquire(T *value) throw() {
    if (value)
      value->IncRefCount();
    ptr = value;
  }
  NiPointer &operator=(const NiPointer &p) {
    Set(p.ptr);
    return *this;
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
  __forceinline ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned bits;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  bool operator==(const BSPointerHandle &h) const {
    return this->bits == h.bits;
  }
  BSPointerHandle() throw() {}
  BSPointerHandle(unsigned value) throw() { this->bits = value; }
  BSPointerHandle(const BSPointerHandle &rhs) throw() { this->bits = rhs.bits; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
extern unsigned DAT_1438cce04;
extern Handle FUN_14000a8a0(TESObjectREFR *) throw();
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0xc0 - 0x30];
  NiPoint3 angle;
  float anglePad;
  NiPoint3 position;
  float positionPad;
  TESForm *objectReference;
  char inventoryData[0x100 - 0xe8];
  ExtraDataList *extraList;
  static __forceinline Handle MakeHandle(TESObjectREFR *ref) throw() {
    if (ref && !(ref->refCount & 0x3ff))
      return Handle(DAT_1438cce04);
    return FUN_14000a8a0(ref);
  }
};

class BSMultiBoundShape {
public:
  struct Methods {
    void *dtor;
    void (*DeleteThis)(BSMultiBoundShape *);
    void *objectQueries[38];
    int (*GetType)(BSMultiBoundShape *);
    void *shapeQueries[7];
    void (*SetPosition)(BSMultiBoundShape *, const NiPoint3 &);
  } *methods;
  long refCount;
  char shapeBounds[0x40 - 12];
  NiMatrix3 rotation;
};
class BSMultiBound {
public:
  char boundData[0x18];
  BSMultiBoundShape *shape;
  __forceinline void SetShape(BSMultiBoundShape *value) throw() {
    BSMultiBoundShape *old = shape;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      shape = value;
      if (old) {
        long count = _InterlockedDecrement(&old->refCount);
        if (count == 0)
          old->methods->DeleteThis(old);
      }
    }
  }
};
class BSMultiBoundNode {
public:
  struct Methods {
    void *dtor;
    void (*DeleteThis)(BSMultiBoundNode *);
    void *nodeMethods[49];
    void (*UpdateNode)(BSMultiBoundNode *);
  } *methods;
  long refCount;
  char sceneData[0x140 - 12];
  BSMultiBound *multiBound;
  char cullingData[8];
  void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
  __forceinline void DecRefCount() throw() {
    long count = _InterlockedDecrement(&refCount);
    if (count == 0)
      methods->DeleteThis(this);
  }
};
class BSMultiBoundRoom : public BSMultiBoundNode {};
class BGSPrimitive {
public:
  struct Methods {
    void *queries[4];
    BSMultiBoundShape *(*GetShape)(BGSPrimitive *, const NiPoint3 &);
  } *methods;
};
class BGSLightingTemplate;
class ExtraDataList {
public:
  Handle GetMasterRoom() throw();
};
class TESObjectCELL {
  char cellState[0xd0];
  void *pLoadedData;

public:
  BSMultiBoundNode *AddMultiBoundRef(Handle ahRef, bool abIsOverlapped) throw();
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct ScopedMemoryContext {
  unsigned previous;
  ScopedMemoryContext() throw() : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = 103;
  }
  ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = previous; }
};
extern TESForm *DAT_1459d6ef0, *DAT_1459d6f00;
extern BSMultiBoundRoom *FUN_140480930(Handle) throw();
extern BSMultiBound *FUN_140480850(Handle) throw();
extern BSMultiBoundNode *FUN_141cd8790(void *) throw();
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T Object;
  // Clear a stale handle when resolving a mutable reference.
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.bits;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = DAT_1438cd030[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        aHandle.bits = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }

  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.bits;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = DAT_1438cd030[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
extern class BSMultiBoundRoom *FUN_140090e70(ExtraDataList *self) throw();
extern void FUN_1403e7f90(BSMultiBoundRoom *self,
                          class BSMultiBound *apJoinedShape) throw();
extern class BGSLightingTemplate *
FUN_140091a90(ExtraDataList const *self) throw();
extern void
FUN_140091af0(ExtraDataList *self,
              class BGSLightingTemplate *apLightingTemplate) throw();
extern void *FUN_140042a00(unsigned __int64 blocksize) throw();
extern void FUN_1400dfdc0(BSMultiBoundNode *self,
                          class BSMultiBound *apMultiBound) throw();
extern class BGSPrimitive *FUN_140093a10(ExtraDataList const *self) throw();
extern class NiMatrix3 &FUN_140408790(TESObjectREFR const *self,
                                      class NiMatrix3 &arRot) throw();
extern void *FUN_1403c2c10(TESObjectCELL *self) throw();
extern void FUN_141b107a0(unsigned int &aiCRC, unsigned int auiData,
                          unsigned int aInitialValue) throw();
extern void *FUN_1403c2c40(TESObjectCELL *self) throw();
extern void FUN_141b10830(unsigned int &aiCRC, unsigned __int64 auiData,
                          unsigned int aInitialValue) throw();

static __forceinline unsigned KeyHash(const Handle &key) throw() {
  unsigned hash;
  FUN_141b107a0(hash, key.bits, 0);
  return hash;
}
static __forceinline unsigned KeyHash(BSMultiBoundNode *const &key) throw() {
  unsigned hash;
  FUN_141b10830(hash, reinterpret_cast<size_t>(key), 0);
  return hash;
}
struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
  BSTScatterTableEntry(const K &k, const V &v, BSTScatterTableEntry *n)
      : key(k), value(v), next(n) {}
  void Init(const K &k, const V &value, BSTScatterTableEntry *n) {
    new (this) BSTScatterTableEntry(k, value, n);
  }
};
template <class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
  typedef K Key;
  typedef V Value;
  typedef BSTScatterTableEntry<K, V, S> Entry;
};
template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::Entry Entry;
  typedef typename Traits::Value V;
  struct NoOpPreviousValueFunctor {};
  unsigned traits, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned Hash(const typename Traits::Key &key) { return KeyHash(key); }
  Entry *GetNewEntry(Entry *);
  template <class Previous>
  bool SetAt(Entry *table, unsigned hash, const typename Traits::Key &key,
             const V &value, Previous &previous) {
    if (!table)
      return false;
    Entry *target = &table[hash & (capacity - 1)];
    if (!target->next) {
      target->Init(key, value, sentinel);
      --freeCount;
      return true;
    }
    for (Entry *entry = target; entry != sentinel; entry = entry->next) {
      if (entry->key == key) {
        entry->value = value;
        return true;
      }
    }
    Entry *fresh = GetNewEntry(table);
    if (!fresh)
      return false;
    Entry *home = &table[Hash(target->key) & (capacity - 1)];
    if (home == target) {
      fresh->Init(key, value, target->next);
      target->next = fresh;
    } else {
      while (home->next != target)
        home = home->next;
      memcpy_s(fresh, sizeof(*fresh), target, sizeof(*target));
      home->next = fresh;
      target->Init(key, value, sentinel);
    }
    return true;
  }
};
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
  typedef BSTScatterTableKernel<Traits> Kernel;
  void Rehash();

public:
  __forceinline void set(const typename Traits::Key &key,
                         const typename Traits::Value &value) {
    unsigned hash = Kernel::Hash(key);
    typename Kernel::NoOpPreviousValueFunctor previous;
    while (!this->SetAt(this->entries, hash, key, value, previous))
      Rehash();
  }
};

template <class K, class V> struct MultiBoundMap {
  typedef BSTScatterTableDefaultKVStorage Storage;
  typedef BSTScatterTableEntry<K, V, Storage> Entry;
  typedef BSTScatterTableTraits<K, V, Storage,
                                BSTScatterTableDefaultHashPolicy<K>,
                                BSTScatterTableHeapAllocator<Entry>, 8>
      Traits;
  void *allocator;
  BSTScatterTableBase<Traits> table;
};
typedef MultiBoundMap<Handle, NiPointer<BSMultiBoundNode>> ForwardMap;
typedef MultiBoundMap<BSMultiBoundNode *, Handle> ReverseMap;

// src: PC_PDB_2019 0x1403e26b0
BSMultiBoundNode *TESObjectCELL::AddMultiBoundRef(Handle ahRef,
                                                  bool abIsOverlapped) throw() {
  ScopedMemoryContext context;
  NiPointer<TESObjectREFR> spref(0);
  RefManager::GetSmartPointer(ahRef, spref);
  if (!pLoadedData || !spref.ptr ||
      (spref.ptr->objectReference != DAT_1459d6ef0 &&
       spref.ptr->objectReference != DAT_1459d6f00))
    return 0;
  BSMultiBoundNode *pmbnode = FUN_140090e70(spref.ptr->extraList);
  BSMultiBound *bound;
  if (!pmbnode) {
    if (spref.ptr->objectReference == DAT_1459d6f00) {
      pmbnode = FUN_140480930(TESObjectREFR::MakeHandle(spref.ptr));
      if (!pmbnode) {
        if (spref.ptr->extraList->GetMasterRoom().bits && !abIsOverlapped) {
          bound = FUN_140480850(ahRef);
          Handle hmasterRef = spref.ptr->extraList->GetMasterRoom();
          BSMultiBoundRoom *master = FUN_140480930(hmasterRef);
          if (master) {
            FUN_1403e7f90(master, bound);
            NiPointer<TESObjectREFR> spmasterRef(0);
            RefManager::GetSmartPointer(hmasterRef, spmasterRef);
            if (FUN_140091a90(spref.ptr->extraList) &&
                !FUN_140091a90(spmasterRef.ptr->extraList)) {
              ExtraDataList *dest = spmasterRef.ptr->extraList;
              FUN_140091af0(dest, FUN_140091a90(spref.ptr->extraList));
            }
          }
        }
        return 0;
      }
      bound = pmbnode->multiBound;
    } else {
      void *mem = FUN_140042a00(sizeof(BSMultiBoundNode));
      pmbnode = mem ? FUN_141cd8790(mem) : 0;
      bound = FUN_140480850(ahRef);
      FUN_1400dfdc0(pmbnode, bound);
    }
  } else
    bound = pmbnode->multiBound;
  BSMultiBoundShape *shape = bound->shape;
  if (!shape) {
    BGSPrimitive *primitive = FUN_140093a10(spref.ptr->extraList);
    if (primitive) {
      NiPoint3 akangle;
      akangle.x = spref.ptr->angle.x;
      akangle.y = spref.ptr->angle.y;
      akangle.z = spref.ptr->angle.z;
      shape = primitive->methods->GetShape(primitive, akangle);
      bound->SetShape(shape);
    }
  }
  if (shape) {
    shape->methods->SetPosition(shape, spref.ptr->position);
    if (shape->methods->GetType(shape) == 2) {
      NiMatrix3 rot;
      shape->rotation = FUN_140408790(spref.ptr, rot);
    }
    FUN_1400dfdc0(pmbnode, bound);
    static_cast<ForwardMap *>(FUN_1403c2c10(this))->table.set(ahRef, pmbnode);
    static_cast<ReverseMap *>(FUN_1403c2c40(this))->table.set(pmbnode, ahRef);
  }
  pmbnode->methods->UpdateNode(pmbnode);
  return pmbnode;
}
}   // namespace f4m_1403e26b0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
