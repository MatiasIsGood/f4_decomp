// src/f4staging/f4blk_140170000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>
#include <new>

// @f4 0x140175320
namespace f4m_140175320 {
class NiNode;
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
class __declspec(align(16)) NiPoint4 {
public:
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &p) {
    Set(p.x, p.y, p.z, p.w);
    return *this;
  }
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
};
extern const NiPoint3 DAT_145c08da0;
extern const NiMatrix3 DAT_143848810;
struct NiTransform {
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};
class NiAVObject {
public:
  void **methods;
  long m_uiRefCount;
  char objectState[36];
  NiTransform m_kLocal;
  char worldState[176];
  NiNode *AsNode() {
    typedef NiNode *(*AsNodeFn)(NiAVObject *);
    return reinterpret_cast<AsNodeFn>(methods[4])(this);
  }
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    unsigned count = _InterlockedDecrement(&m_uiRefCount);
    if (count == 0) {
      typedef void (*DeleteFn)(NiAVObject *);
      reinterpret_cast<DeleteFn>(methods[1])(this);
    }
  }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer(T *p) : m_pObject(p) {
    if (p)
      p->IncRefCount();
  }
  NiPointer(const NiPointer &p) : m_pObject(p.m_pObject) {
    Acquire(p.m_pObject);
  }
  void Acquire(T *p) {
    if (p)
      p->IncRefCount();
    m_pObject = p;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(const NiPointer &p) {
    T *old = m_pObject;
    if (old != p.m_pObject) {
      if (p.m_pObject)
        p.m_pObject->IncRefCount();
      m_pObject = p.m_pObject;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
class NiNode : public NiAVObject {
public:
  void *arrayVtable;
  NiPointer<NiAVObject> *m_children;
  unsigned short m_capacity, m_emptyRunStart;
};
extern const void *DAT_142c4a948[], *DAT_142c496c8[];
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  bool contains(const T &item) const {
    unsigned found = ~0u;
    for (unsigned i = 0; i < size && found == ~0u; ++i)
      if (static_cast<T *>(data)[i].m_pObject == item.m_pObject)
        found = i;
    return found != ~0u;
  }
  void push(const T &item) {
    struct Functor {
      const void **table;
      Allocator *allocator;
    } functor = {DAT_142c4a948, this};
    unsigned i = AddUninitialized(
        reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.table = DAT_142c496c8;
    if (i != ~0u)
      new (static_cast<T *>(data) + i) T(item);
  }
};
struct RefAttachTechniqueInput {
  void *attachState[2];
  NiPointer<NiAVObject> pAttachNode;
};
extern const void *DAT_142c5a998[], *DAT_142c5a980[];
namespace BGSAttachTechniquesUtil {
struct ProcessTechniquesFunctor {
  const void **table;
};
struct AttachTechniquesFunctor : ProcessTechniquesFunctor {
  AttachTechniquesFunctor() { table = DAT_142c5a998; }
  ~AttachTechniquesFunctor() { table = DAT_142c5a980; }
};
bool ProcessAttachTechniques(RefAttachTechniqueInput &,
                             ProcessTechniquesFunctor &);
} // namespace BGSAttachTechniquesUtil
class BGSMultiTechniqueAttach {
  static void PerformMultiAttach(BSTArray<NiPointer<NiAVObject>> &,
                                 RefAttachTechniqueInput &);
};
// src: PC_PDB_2019 0x140175320
void BGSMultiTechniqueAttach::PerformMultiAttach(
    BSTArray<NiPointer<NiAVObject>> &arAttachObjsA,
    RefAttachTechniqueInput &arData) {
  NiPointer<NiNode> root = arData.pAttachNode.m_pObject->AsNode();
  for (unsigned i = 0; i < root.m_pObject->m_emptyRunStart; ++i) {
    NiPointer<NiAVObject> child = root.m_pObject->m_children[i].m_pObject;
    if (child.m_pObject) {
      arData.pAttachNode = child.m_pObject;
      BGSAttachTechniquesUtil::AttachTechniquesFunctor attachFunctor;
      if (BGSAttachTechniquesUtil::ProcessAttachTechniques(arData,
                                                           attachFunctor)) {
        child.m_pObject->m_kLocal.m_Translate = DAT_145c08da0;
        child.m_pObject->m_kLocal.m_Rotate = DAT_143848810;
        child.m_pObject->m_kLocal.m_fScale = static_cast<float>(fabs(1.0));
        if (!arAttachObjsA.contains(child))
          arAttachObjsA.push(child);
      }
    }
  }
  arData.pAttachNode = root.m_pObject;
}
}   // namespace f4m_140175320
