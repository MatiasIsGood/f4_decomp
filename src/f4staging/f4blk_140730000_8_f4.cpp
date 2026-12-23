// src/f4staging/f4blk_140730000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x140738ec0
namespace f4m_140738ec0 {
class MemoryManager;
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
  unsigned previous;
  __forceinline MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  __forceinline ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class NiAVObject;

class BSTempEffectWeaponBlood {
public:
  virtual ~BSTempEffectWeaponBlood();
  virtual void DeleteThis();
  long m_uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    if (!_InterlockedDecrement(&m_uiRefCount))
      DeleteThis();
  }
  static BSTempEffectWeaponBlood *GetEffectForWeapon(NiAVObject *apWeapon3D);
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  __forceinline NiPointer() : m_pObject(0) {}
  __forceinline ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  __forceinline NiPointer &operator=(T *value) {
    if (m_pObject != value)
      Assign(value);
    return *this;
  }
  __forceinline void Assign(T *value) {
    if (value)
      value->IncRefCount();
    T *old = m_pObject;
    m_pObject = value;
    if (old)
      old->DecRefCount();
  }
  __forceinline NiPointer &operator=(const NiPointer &other) {
    if (m_pObject != other.m_pObject)
      Assign(other.m_pObject);
    return *this;
  }
  __forceinline operator T *() const { return m_pObject; }
  __forceinline NiPointer(const NiPointer &other) : m_pObject(other.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
};

extern void FUN_141b10830(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern BSTempEffectWeaponBlood *FUN_140738e40(void *self, float afBloodAmount, NiAVObject *apWeapon3D);


struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
  BSTScatterTableEntry(const K &k, const V &v, BSTScatterTableEntry *link) : key(k), value(v), next(link) {}
};
template <class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits {
  typedef K Key;
  typedef V Value;
  typedef BSTScatterTableEntry<K, V, S> Entry;
};
template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::Key Key;
  typedef typename Traits::Value Value;
  typedef typename Traits::Entry Entry;
  unsigned flags, capacity, freeCount, freeIndex;
  Entry *sentinel;
  Entry *GetNewEntry(Entry *apTable);
  struct NoOpPreviousValueFunctor {
    void operator()(Value &) {}
  };
  template <class Handler>
  bool SetAt(Entry *apTable, unsigned auiHashValue, const Key &aKey, const Value &aValue, Handler &arPreviousValueHandler) {
    if (apTable) {
      Entry *home = apTable + (static_cast<unsigned __int64>(auiHashValue) & (capacity - 1));
      if (!home->next) {
        new (home) Entry(aKey, aValue, sentinel);
        --freeCount;
        return true;
      }
      Entry *p = home;
      do {
        if (p->key == aKey) {
          arPreviousValueHandler(p->value);
          p->value = aValue;
          return true;
        }
        p = p->next;
      } while (p != sentinel);
      Entry *slot = GetNewEntry(apTable);
      if (slot) {
        unsigned hash;
        FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(home->key), 0);
        Entry *prev = apTable + (static_cast<unsigned __int64>(hash) & (capacity - 1));
        if (home == prev) {
          new (slot) Entry(aKey, aValue, home->next);
          home->next = slot;
        } else {
          while (prev->next != home)
            prev = prev->next;
          memcpy_s(slot, sizeof(Entry), home, sizeof(Entry));
          prev->next = slot;
          new (home) Entry(aKey, aValue, sentinel);
        }
        return true;
      }
    }
    return false;
  }
};
typedef NiPointer<BSTempEffectWeaponBlood> BloodPtr;
typedef BSTScatterTableEntry<NiAVObject *, BloodPtr, BSTScatterTableDefaultKVStorage> BloodEntry;
typedef BSTScatterTableTraits<NiAVObject *, BloodPtr, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>,
                              BSTScatterTableHeapAllocator<BloodEntry>, 8>
    BloodTraits;
typedef BSTScatterTableKernel<BloodTraits> BloodKernel;

struct BloodMap : BloodKernel {
  void *allocator;
  BloodEntry *entries;
  bool GetAt(NiAVObject *const &aKey, NiPointer<BSTempEffectWeaponBlood> &arValue);
  void SetAt(NiAVObject *const &aKey, const NiPointer<BSTempEffectWeaponBlood> &aValue);
};
extern void FUN_14073a440(BloodMap *self);
extern BloodMap DAT_143743c90;
extern float DAT_143743cc0;

__forceinline unsigned Hash(NiAVObject *key) {
  unsigned crc;
  FUN_141b10830(crc, (unsigned __int64)key, 0);
  return crc;
}

__forceinline bool BloodMap::GetAt(NiAVObject *const &aKey, NiPointer<BSTempEffectWeaponBlood> &arValue) {
  unsigned hash = Hash(aKey);
  BloodEntry *found = 0;
  if (entries) {
    BloodEntry *e = &entries[hash & (capacity - 1)];
    if (e && e->next) {
      do {
        if (e->key == aKey) {
          found = e;
          break;
        }
        e = e->next;
      } while (e && e != sentinel);
    }
  }
  bool bFound = found != 0;
  if (bFound)
    arValue = found->value;
  return bFound;
}

__forceinline void BloodMap::SetAt(NiAVObject *const &aKey, const NiPointer<BSTempEffectWeaponBlood> &aValue) {
  unsigned hash = Hash(aKey);
  NoOpPreviousValueFunctor handler;
  while (!BloodKernel::SetAt(entries, hash, aKey, aValue, handler))
    FUN_14073a440(this);
}

// src: PC_PDB_2019 0x140738ec0
BSTempEffectWeaponBlood *BSTempEffectWeaponBlood::GetEffectForWeapon(NiAVObject *apWeapon3D) {
  MemoryContext context(0x5c);
  NiPointer<BSTempEffectWeaponBlood> peffect;
  if (!DAT_143743c90.GetAt(apWeapon3D, peffect)) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450((char *)&DAT_1438cc980, &DAT_1438cce00);
    void *mem = FUN_141b0efd0(&DAT_1438cc980, 0x40, 0, false);
    if (mem)
      peffect = FUN_140738e40(mem, DAT_143743cc0, apWeapon3D);
    DAT_143743c90.SetAt(apWeapon3D, peffect);
  }
  return peffect;
}
}   // namespace f4m_140738ec0
