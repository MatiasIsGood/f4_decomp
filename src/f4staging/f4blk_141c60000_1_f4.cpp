// src/f4staging/f4blk_141c60000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x141c61100
namespace f4m_141c61100 {
class NiObject : public NiRefObject {};
class NiAVObject : public NiObject {};
template <class T> class NiPointer {
public:
  NiPointer(T *object = 0) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &other) : m_pObject(other.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *object) {
    T *old = m_pObject;
    if (old != object) {
      if (object)
        object->IncRefCount();
      m_pObject = object;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  NiPointer &operator=(const NiPointer &other) {
    T *next = other.m_pObject;
    if (m_pObject != next) {
      T *previous = m_pObject;
      if (next)
        next->IncRefCount();
      m_pObject = next;
      if (previous)
        previous->DecRefCount();
    }
    return *this;
  }
  T *m_pObject;
};

template <class T> class NiTNewInterface;
template <class T, class Alloc> class NiTArray {
public:
  virtual ~NiTArray();
  T *m_pBase;
  unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
  void SetSize(unsigned uiMaxSize);
};

typedef NiPointer<NiAVObject> MeshPointer;
typedef NiTArray<MeshPointer, NiTNewInterface<MeshPointer>> MeshArray;
extern unsigned DAT_145c08ed8;
extern MeshPointer DAT_145c08ed0;
extern void FUN_142bfdfb0();
extern "C" int __cdecl atexit(void(__cdecl *)());

// The array uses one shared empty element and registers its destructor on first
// use. The array object is passed first to the element setter.
// @f4-second-body 0x141b9a460
void FUN_141b9a460(MeshArray *array, unsigned uiIndex,
                   const MeshPointer &element) {
  if (!(DAT_145c08ed8 & 1)) {
    DAT_145c08ed8 |= 1;
    DAT_145c08ed0.m_pObject = 0;
    atexit(FUN_142bfdfb0);
  }
  if (uiIndex >= array->m_usSize) {
    array->m_usSize = static_cast<unsigned short>(uiIndex + 1);
    if (element.m_pObject != DAT_145c08ed0.m_pObject)
      ++array->m_usESize;
  } else if (element.m_pObject != DAT_145c08ed0.m_pObject) {
    if (array->m_pBase[uiIndex].m_pObject == DAT_145c08ed0.m_pObject)
      ++array->m_usESize;
  } else if (array->m_pBase[uiIndex].m_pObject != DAT_145c08ed0.m_pObject) {
    --array->m_usESize;
  }
  array->m_pBase[uiIndex] = element;
}
static inline void SetAtGrow(MeshArray &array, unsigned uiIndex,
                             const MeshPointer &element) {
  if (uiIndex >= array.m_usMaxSize)
    array.SetSize(uiIndex + array.m_usGrowBy);
  FUN_141b9a460(&array, uiIndex, element);
}
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};
class NiParticleSystem;
class NiPSysModifier : public NiObject {
  BSFixedString m_kName;
  unsigned m_uiOrder;
  NiParticleSystem *m_pkTarget;
  bool m_bActive;
};
class NiPSysMeshUpdateModifier : public NiPSysModifier {
  NiTObjectArray<NiPointer<NiAVObject>> m_kMeshes;

public:
  void SetMeshAt(unsigned uiIndex, NiAVObject *pkMesh,
                 NiPointer<NiAVObject> &aspAVObject);
};

// src: PC_PDB_2019 0x141c61100
void NiPSysMeshUpdateModifier::SetMeshAt(unsigned uiIndex, NiAVObject *pkMesh,
                                         NiPointer<NiAVObject> &aspAVObject) {
  if (uiIndex < m_kMeshes.m_usSize) {
    NiPointer<NiAVObject> old = m_kMeshes.m_pBase[uiIndex].m_pObject;
    FUN_141b9a460(&m_kMeshes, uiIndex, pkMesh);
    aspAVObject = old;
  } else {
    SetAtGrow(m_kMeshes, uiIndex, pkMesh);
    aspAVObject = 0;
  }
}
}   // namespace f4m_141c61100

// @f4 0x141c613c0
namespace f4m_141c613c0 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
class NiObject {
public:
    virtual ~NiObject();
protected:
    uint32_t refCount;
};

// src: RTTI
class NiParticleSystem : public NiObject {
protected:
    // NiParticleSystem::NiParticleSystem  // src: PC_PDB_2019 0x141c57f20
    NiParticleSystem();
    uint8_t pad010[0x190];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiMeshParticleSystem : public NiParticleSystem {
public:
    NiMeshParticleSystem() : field1a0(0.0f), field1a4(1) {}
    static NiObject* CreateObject();

    float field1a0;  // src: reasoned (+0x1a0)
    uint8_t field1a4;  // src: reasoned (+0x1a4)
    uint8_t unk1a5;  // src: reasoned (not set by the constructor)
    uint8_t unk1a6;  // src: reasoned (not set by the constructor)
    uint8_t unk1a7;  // src: reasoned (not set by the constructor)
    uint64_t unk1a8;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c613c0
NiObject* NiMeshParticleSystem::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(NiMeshParticleSystem), 0x10, true);
    if (memory) {
        return new (memory) NiMeshParticleSystem;
    }
    return 0;
}
}   // namespace f4m_141c613c0
