// src/f4staging/f4blk_141f70000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f71c10
namespace f4m_141f71c10 {
extern void* (__stdcall *DAT_142c175d0)(unsigned long index);   // TlsGetValue import slot

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)DAT_142c175d0(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class Shared_141f71c10
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((desired & 0xffff) == 0)
                Destroy();
        }
    }
};

struct SharedRef_141f71c10
{
    ~SharedRef_141f71c10() throw()
    {
        Shared_141f71c10* s = shared;
        if (s)
            s->Release();
        shared = 0;
    }
    Shared_141f71c10* shared;
};

// Stand-in for the base class (destructor FUN_14171ccb0).
class Base_FUN_14171ccb0
{
public:
    virtual ~Base_FUN_14171ccb0();

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    char pad0C[0x98 - 0xC];
};

// src: RTTI (class name)
class BSPassByTargetTriggerModifier : public Base_FUN_14171ccb0
{
public:
    // HK_DECLARE_CLASS_ALLOCATOR: frees through the thread's Havok heap.
    void operator delete(void* p, size_t nbytes)
    {
        BSPassByTargetTriggerModifier* object = static_cast<BSPassByTargetTriggerModifier*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* FUN_141f71c10(uint32_t flags);

    SharedRef_141f71c10 shared;         // 0x98
    char pad0a0[0xb0 - 0xa0];
};

void* BSPassByTargetTriggerModifier::FUN_141f71c10(uint32_t flags)
{
    this->BSPassByTargetTriggerModifier::~BSPassByTargetTriggerModifier();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_141f71c10

// @f4 0x141f71f80
namespace f4m_141f71f80 {
class hkbCharacter;
struct hkbBoneIndexArray {
  char referencedObject[16];
  void *m_variableBindingSet;
  char bindingState[24];
  hkArray<short> m_boneIndices;
};
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int count) : m_initialCapacity(count) {
    this->m_data = count ? hkAllocateStack<T>(count) : 0;
    this->m_capacityAndFlags = count | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
template <class K, class V>
class hkLocalPointerMap : public hkPointerMap<K, V> {
  char *m_data;
  int m_numData;

public:
  __forceinline hkLocalPointerMap(int count)
      : hkPointerMap<K, V>(hkPointerMap<K, V>::UNINITIALIZED) {
    m_numData = this->m_map.getSizeInBytesFor(count);
    m_data = hkAllocateStack<char>(m_numData);
    this->m_map.init(m_data, m_numData);
  }
  __forceinline ~hkLocalPointerMap() {
    this->m_map.clearAndDeallocate(hkContainerHeapAllocator().get(this));
    hkDeallocateStack(m_data, m_numData);
  }
};
class BSRagdollContactListenerModifier {
  char modifierState[80];
  struct {
    int m_id;
    void *m_payload;
  } m_contactEvent;
  hkbBoneIndexArray *m_bones;
  hkBool m_throwEvent;

public:
  virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
};
// src: PC_PDB_2019 0x141f71f80
bool BSRagdollContactListenerModifier::isValid(
    const hkbCharacter *, hkStringPtr &arErrorString) const {
  bool valid = true;
  if (m_contactEvent.m_id == -1) {
    arErrorString = "No Event specified for contact.";
    valid = false;
  } else if (m_bones && !m_bones->m_variableBindingSet) {
    int count = m_bones->m_boneIndices.getSize();
    if (count > 0) {
      hkLocalArray<short> boneIndices(count);
      if (m_bones && !m_bones->m_variableBindingSet)
        for (int i = 0; i < m_bones->m_boneIndices.getSize(); ++i)
          boneIndices.pushBack(m_bones->m_boneIndices[i]);
      hkLocalPointerMap<hkUlong, int> boneIndexMap(count);
      for (int i = 0; i < boneIndices.getSize() && valid; ++i) {
        if (boneIndices[i] == -1) {
          arErrorString = "Unspecified bone index.";
          valid = false;
        }
        if (boneIndexMap.getWithDefault(boneIndices[i], -1) != -1) {
          arErrorString = "Duplicate bone index.";
          valid = false;
        } else if (valid)
          boneIndexMap.insert(boneIndices[i], 1);
      }
    }
  }
  return valid;
}
}   // namespace f4m_141f71f80
