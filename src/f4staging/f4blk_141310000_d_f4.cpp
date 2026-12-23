// src/f4staging/f4blk_141310000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14131d590
namespace f4m_14131d590 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
class BSFixedString {
  const char *data;

public:
  ~BSFixedString();
};
class ScrapHeap {
public:
  void Deallocate(void *);
};
namespace BSScript {
class Variable {
public:
  size_t type, value;

private:
  void Cleanup();

public:
  ~Variable() { Cleanup(); }
};
class ObjectTypeInfo {
public:
  virtual ~ObjectTypeInfo();
  long refCount;
};
class BoundScript {
public:
  char refState[8];
  BSFixedString typeName;
  unsigned countAndFlags;
  unsigned propertyState;
  struct Property {
    BSFixedString name;
    char simpleValue[24];
  } properties[1];
};
} // namespace BSScript
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(const BSTSmartPointer &o) : ptr(o.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~BSTSmartPointer() {
    T *held = ptr;
    if (held && !_InterlockedDecrement(&held->refCount))
      delete held;
  }
};
extern void FUN_141325b60(const BSFixedString &, const BSScript::Variable &);
template <class K, class V> class BSTScrapHashMap;
using BSScript::Variable;
typedef BSTScrapHashMap<BSFixedString, Variable> PropertyMap;
extern void FUN_141322f20(void *, unsigned);
extern void FUN_141323ac0(void *);
template <class T> void SwapField(T &l, T &r) {
  T x = l;
  l = r;
  r = x;
}
template <class K, class V> class BSTScrapHashMap {
public:
  struct Entry {
    K name;
    V value;
    Entry *next;
  };
  size_t storageBase;
  unsigned tableState, capacity, freeCount, freeOffset;
  Entry *sentinel;
  ScrapHeap *allocator;
  Entry *entries;
  explicit BSTScrapHashMap(unsigned n) { FUN_141322f20(&tableState, n); }
  ~BSTScrapHashMap() { FUN_141323ac0(&tableState); }
  void Swap(BSTScrapHashMap &other) {
    SwapField(capacity, other.capacity);
    SwapField(freeCount, other.freeCount);
    SwapField(freeOffset, other.freeOffset);
    SwapField(sentinel, other.sentinel);
    SwapField(entries, other.entries);
  }
};
typedef BSTSmartPointer<BSScript::ObjectTypeInfo> TypePtr;
struct ScriptVM {
  struct Ops {
    void *methods[8];
    bool (*GetType)(ScriptVM *, const BSFixedString &, TypePtr &);
  } *ops;
};
namespace GameScript {
struct ConvertPropertyFunctor {
  unsigned __int64 target;
  TypePtr type;
  ScriptVM *vm;
  void *policy;
  PropertyMap *properties;
  unsigned nonConverted;
  bool constOnly;
  ConvertPropertyFunctor(unsigned __int64 ref, const TypePtr &t, ScriptVM *v,
                         void *p, PropertyMap &map, bool c)
      : target(ref), type(t), vm(v), policy(p), properties(&map),
        nonConverted(0), constOnly(c) {}
};
extern int FUN_14131f2f0(ConvertPropertyFunctor *, const BSFixedString &,
                         const void *);
class ObjectBindPolicy {
  ScriptVM *vm;
  void *policy;

protected:
  virtual void ConvertProperties(unsigned __int64,
                                 const BSTSmartPointer<BSScript::BoundScript> &,
                                 bool, PropertyMap &, unsigned &) const;
};
struct MemoryContext {
  unsigned saved;
  MemoryContext(unsigned &s) : saved(s) { s = 20; }
  ~MemoryContext() { DAT_146a8c9c0 = saved; }
};
// src: PC_PDB_2019 0x14131d590
void ObjectBindPolicy::ConvertProperties(
    unsigned __int64 auiCObjTarget,
    const BSTSmartPointer<BSScript::BoundScript> &akBoundScript,
    bool abConstOnly, PropertyMap &arkProperties,
    unsigned &aruiNonConvertedProperties) const {
  MemoryContext context(DAT_146a8c9c0);
  {
    TypePtr pobjType;
    if (vm->ops->GetType(vm, akBoundScript.ptr->typeName, pobjType) &&
        pobjType.ptr) {
      PropertyMap tempProperties(akBoundScript.ptr->countAndFlags >> 3);
      ConvertPropertyFunctor kfunctor(auiCObjTarget, pobjType, vm, policy,
                                      tempProperties, abConstOnly);
      const BSScript::BoundScript *script = akBoundScript.ptr;
      unsigned count = script->countAndFlags >> 3;
      int result = 1;
      for (unsigned i = 0; i < count && result == 1; ++i) {
        const BSScript::BoundScript::Property &prop = script->properties[i];
        result = FUN_14131f2f0(&kfunctor, prop.name, prop.simpleValue);
      }
      tempProperties.Swap(arkProperties);
      aruiNonConvertedProperties = kfunctor.nonConverted;
    } else {
      PropertyMap::Entry *p = arkProperties.entries;
      if (p) {
        for (unsigned n = arkProperties.capacity; n--; ++p)
          if (p->next) {
            FUN_141325b60(p->name, p->value);
            p->next = 0;
            p->~Entry();
          }
        arkProperties.allocator->Deallocate(arkProperties.entries);
        arkProperties.entries = 0;
        arkProperties.capacity = 0;
      } else
        arkProperties.capacity = 0;
      arkProperties.freeCount = arkProperties.freeOffset = 0;
      aruiNonConvertedProperties = 0;
    }
  }
}
} // namespace GameScript
}   // namespace f4m_14131d590
