// src/f4staging/f4blk_142840000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x14284ef00
namespace f4m_14284ef00 {
extern "C" {
    void FUN_141cccc30(void* param_rcx, void* param_rdx, void* param_r8, uint32_t param_r9);
}

int32_t FUN_14284ef00(void* param_rcx, void* param_rdx)
{
    void* param_rcx_deref = *(void**)param_rcx;
    void* param_r8_adj = (void*)((uint8_t*)param_rdx + 0xb0);
    uint32_t param_r9_zero = 0;

    FUN_141cccc30(param_rcx_deref, param_rdx, param_r8_adj, param_r9_zero);

    return 1;
}
}   // namespace f4m_14284ef00

// @f4 0x14284ef40
namespace f4m_14284ef40 {
extern "C" {
    void FUN_141cccc30(void* param_rcx, void* param_rdx, void* param_r8, uint32_t param_r9);
}

int32_t FUN_14284ef40(void* param_rcx, void* param_rdx)
{
    void* param_rcx_deref = *(void**)param_rcx;
    void* param_r8_adj = (void*)((uint8_t*)param_rdx + 0xb0);
    uint32_t param_r9_zero = 0;

    FUN_141cccc30(param_rcx_deref, param_rdx, param_r8_adj, param_r9_zero);

    return 1;
}
}   // namespace f4m_14284ef40

// @f4 0x14284ef70
namespace f4m_14284ef70 {
class NiNode;
class BSGeometry;
class NiCamera;
class NiBound {
public:
  NiPoint3 m_kCenter;
  float m_fRadius;
};
class NiRTTI;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class NiObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
};
class NiAVObject : public NiObject {
public:
  char sceneTransforms[0xb0 - 0x10];
  NiBound m_kWorldBound;
  char previousTransformAndCollision[0x108 - 0xc0];
  uint64_t m_uFlags, uiUserData;
  float fFadeAmount;
  unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel,
      ucPreviousMeshLODLevel;
};
class BSGeometry : public NiAVObject {};
template <class T> class NiPointer {
public:
  T *Get() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *m_pObject;
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
template <class T> class NiTObjectArray {
public:
  virtual ~NiTObjectArray();
  T &GetAt(unsigned i) const { return m_pBase[i]; }
  T *m_pBase;
  unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};
class NiNode : public NiAVObject {
public:
  NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
};
class BSCullingGroup {
public:
  void StartAdding(const NiCamera *);
  void Add(NiAVObject *, const NiBound &, unsigned);
  char cullingState[0x160];
  NiCamera *pCamera;
  bool bUseExistingVis, bCallFadeNodeOnVisible, bIgnorePrecull;
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  struct Iterator {
    T *entry;
    Iterator(T *first) : entry(first) {}
    bool operator!=(const Iterator &other) const {
      return entry != other.entry;
    }
    Iterator &operator++() {
      ++entry;
      return *this;
    }
    T &operator*() const { return *entry; }
  };
  Iterator begin() const {
    T *first = static_cast<T *>(data);
    if (!size)
      first = 0;
    return first;
  }
  Iterator end() const {
    T *last = 0;
    if (size)
      last = static_cast<T *>(data) + size;
    return last;
  }
  void clear() {
    T *items = static_cast<T *>(data);
    unsigned count = size;
    if (items) {
      for (unsigned i = 0; i < count; ++i)
        items[i].~T();
      size = 0;
    }
  }
};
namespace BSVisit {
enum BSVisitControl { Continue, Stop };
struct DrawWorldGeometryFunctor {

  BSVisitControl operator()(NiAVObject *object) const {
    object->m_uFlags |= 0x800;
    object->m_kWorldBound.m_fRadius = 1.f;
    return Continue;
  }
};
template <class Visitor>
BSVisitControl TraverseScenegraphGeometries(NiAVObject *object,
                                            const Visitor &visitor) {
  BSVisitControl result = Continue;
  if (object) {
    if (BSGeometry *geometry = object->IsGeometry())
      result = visitor(geometry);
    else if (NiNode *node = object->IsNode()) {
      unsigned count = node->m_kChildren.m_usSize;
      for (unsigned i = 0; i < count && result != Stop; ++i)
        result = TraverseScenegraphGeometries(node->m_kChildren.GetAt(i).Get(),
                                              visitor);
    }
  }
  return result;
}
} // namespace BSVisit
extern NiAVObject *DAT_146723200;
extern NiCamera *DAT_1467232f8;
extern BSCullingGroup DAT_1467236a0;
extern BSTArray<NiPointer<NiAVObject>> DAT_1467239c8;
extern void (*DAT_1467232b0)(BSTArray<NiPointer<NiAVObject>> &);
namespace DrawWorld {
void Add1stPersonGeomToCuller();
}
// src: PC_PDB_2019 0x14284ef70
void DrawWorld::Add1stPersonGeomToCuller() {
  NiNode *root = DAT_146723200->IsNode();
  if (root) {
    DAT_1467236a0.StartAdding(DAT_1467232f8);
    DAT_1467236a0.bCallFadeNodeOnVisible = true;
    unsigned count = root->m_kChildren.m_usSize;
    for (unsigned i = 0; i < count; ++i) {
      NiAVObject *child = root->m_kChildren.GetAt(i).Get();
      if (child)
        DAT_1467236a0.Add(child, child->m_kWorldBound, 0);
    }
    DAT_1467239c8.clear();
    if (DAT_1467232b0)
      DAT_1467232b0(DAT_1467239c8);
    for (const auto &item : DAT_1467239c8) {
      NiAVObject *object = item.Get();
      object->m_uFlags |= 0x800;
      NiAVObject *subtree = item.Get();
      object->m_kWorldBound.m_fRadius = 1.0f;
      BSVisit::DrawWorldGeometryFunctor visitor = {};
      BSVisit::TraverseScenegraphGeometries(subtree, visitor);
      DAT_1467236a0.Add(item.Get(), item.Get()->m_kWorldBound, 0);
    }
  }
}
}   // namespace f4m_14284ef70
