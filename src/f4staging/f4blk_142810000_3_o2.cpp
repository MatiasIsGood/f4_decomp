// src/f4staging/f4blk_142810000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x142813310
namespace f4m_142813310 {
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long refCount;
  void release() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (count == 0)
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
  T *operator->() const { return ptr; }
};
struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() throw() {}
};
template <class T> struct ArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit ArrayIterator(T *p) throw() : current(p) {}
  T &operator*() const { return *current; }
  ArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const ArrayIterator &other) const {
    return current != other.current;
  }
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *elements() const { return static_cast<T *>(data); }
  T *begin() const {
    T *p = 0;
    if (size)
      p = elements();
    return p;
  }
  T *end() const {
    T *p;
    if (!size)
      p = 0;
    else
      p = elements() + size;
    return p;
  }
  void clear(bool release) {
    T *p = elements();
    if (p) {
      unsigned count = size;
      for (unsigned i = 0; i < count; ++i)
        p[i].~T();
      if (release)
        Deallocate();
      size = 0;
    }
  }
  __forceinline void remove(const T &value) {
    unsigned index = ~0u;
    const unsigned count = size;
    for (unsigned i = 0; i < count && index == ~0u; ++i) {
      if (elements()[i] == value)
        index = i;
    }
    if (index != ~0u) {
      if (size == 1)
        clear(false);
      else {
        MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
        --size;
      }
    }
  }
};
class BSPortal;
class BSMultiBoundRoom;
class BSLight;
template <class T> struct ListNode {
  ListNode *next;
  ListNode *prev;
  T value;
};
class BSPointerAllocator {
public:
  unsigned count;
  void Deallocate(void *);
};
template <class T> class NiTPointerList {
public:
  ListNode<T> *head;
  ListNode<T> *tail;
  BSPointerAllocator allocator;
  T &getNext(ListNode<T> *&it) const {
    T &value = it->value;
    it = it->next;
    return value;
  }
  void clear() {
    ListNode<T> *node = head;
    while (node) {
      ListNode<T> *old = node;
      node = node->next;
      old->value = 0;
      allocator.Deallocate(old);
    }
    allocator.count = 0;
    head = 0;
    tail = 0;
  }
};
class BSMultiBoundRoom : public NiRefObject {
public:
  char nodeState[0x140];
  NiTPointerList<BSPortal *> kPortalList;
  char otherLists[48];
  BSTArray<BSLight *> kLights;
};
class BSPortalSharedNode {
public:
  char nodeState[0x140];
  BSTArray<BSLight *> kLights;
};
class BSPortal {
public:
  char portalState[0x140];
  BSPortalSharedNode *spSharedGeometry;
};
class BSLight : public NiRefObject {
public:
  char lightState[0xe0];
  BSTArray<BSMultiBoundRoom *> kMultiboundRooms;
  BSTArray<BSPortal *> kPortals;
};
class BSPortalGraph {
public:
  char refState[16];
  NiTPointerList<void *> lOccluderList;
  NiTPointerList<BSPortal *> lPortalList;
  BSTArray<NiPointer<BSMultiBoundRoom>> lMultiBoundRoomList;
  void ProcessQueue();
};
template <class T> struct PointerIterator {
  T *current;
  explicit PointerIterator(T *first) : current(first) {}
  T &operator*() const { return *current; }
  void operator++() { ++current; }
  bool operator!=(const PointerIterator &other) const {
    return current != other.current;
  }
};
class BSCullingProcess;
class ShadowSceneNode {
public:
  char nodeState[0x1a0];
  BSTArray<NiPointer<BSLight>> lLightQueueAdd, lLightQueueRemove;
  BSSpinLock SSNLightQueueCrit;
  char lightingState[0x60];
  BSPortalGraph *pBSPortalGraph;
  char viewState[0xd8];
  bool bAllowLightRemoveQueues;
  void RemoveAllLights();
  void ProcessQueuedLights(BSCullingProcess *);
  void ProcessQueuedRemovals();
  void SetPortalGraph(BSPortalGraph *apBSPortalGraph);
};
// src: PC_PDB_2019 0x142813310
void ShadowSceneNode::SetPortalGraph(BSPortalGraph *apBSPortalGraph) {
  if (apBSPortalGraph != pBSPortalGraph) {
    SSNLightQueueCrit.Lock();
    bAllowLightRemoveQueues = false;
    lLightQueueAdd.clear(false);
    lLightQueueRemove.clear(false);
    if (pBSPortalGraph) {
      const BSTArray<NiPointer<BSMultiBoundRoom>> &rooms =
          pBSPortalGraph->lMultiBoundRoomList;
      PointerIterator<NiPointer<BSMultiBoundRoom>> cursor(rooms.begin()),
          end(rooms.end());
      for (; cursor != end; ++cursor) {
        NiPointer<BSMultiBoundRoom> &room = *cursor;
        if (!room.ptr)
          continue;
        {
          const BSTArray<BSLight *> &lights = room->kLights;
          ArrayIterator<BSLight *> first(lights.begin()), last(lights.end());
          for (; first != last; ++first) {
            BSLight *light = *first;
            light->kMultiboundRooms.remove(room.ptr);
          }
        }
        room->kLights.clear(true);
        ListNode<BSPortal *> *it = room->kPortalList.head;
        while (it) {
          BSPortal *portal = room->kPortalList.getNext(it);
          if (portal) {
            {
              const BSTArray<BSLight *> &lights =
                  portal->spSharedGeometry->kLights;
              ArrayIterator<BSLight *> first(lights.begin()),
                  last(lights.end());
              for (; first != last; ++first) {
                BSLight *light = *first;
                light->kPortals.remove(portal);
              }
            }
            portal->spSharedGeometry->kLights.clear(true);
          }
        }
      }
      pBSPortalGraph->lOccluderList.clear();
    }
    bAllowLightRemoveQueues = true;
    SSNLightQueueCrit.Unlock();
    RemoveAllLights();
    ProcessQueuedLights(0);
    ProcessQueuedRemovals();
    if (apBSPortalGraph)
      apBSPortalGraph->ProcessQueue();
  }
  pBSPortalGraph = apBSPortalGraph;
}
}   // namespace f4m_142813310

// @f4 0x142813780
namespace f4m_142813780 {
class BSFadeNode;
class NiNode;

class BSShaderPropertyLightData
{
public:
    void RemoveFromLights(BSFadeNode* apNode) throw();
};

class BSFadeNode
{
public:
    char pad00[0x140];
    BSShaderPropertyLightData kLightData;      // 0x140
};

class NiAVObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual NiNode* AsNode();           // 0x20
    virtual void Slot05();
    virtual BSFadeNode* AsFadeNode();   // 0x30

    bool IsFadeEnabled() const { return (m_uFlags >> 14) & 1; }

    char pad08[0x108 - 0x8];
    uint64_t m_uFlags;                  // 0x108
};

class ShadowSceneNode
{
protected:
    void RemoveObjectRecurse(NiNode* apNode) throw();
    void RemoveQueuedObject(NiAVObject* apObject) throw();
};

// src: PC_PDB_2019 0x142813780
void ShadowSceneNode::RemoveQueuedObject(NiAVObject* apObject) throw()
{
    if (apObject->IsFadeEnabled())
    {
        BSFadeNode* pFadeNode = apObject->AsFadeNode();
        if (pFadeNode)
        {
            pFadeNode->kLightData.RemoveFromLights(pFadeNode);
            return;
        }
    }
    NiNode* pNode = apObject->AsNode();
    if (pNode)
        RemoveObjectRecurse(pNode);
}
}   // namespace f4m_142813780

// @f4 0x1428137f0
namespace f4m_1428137f0 {
// ShadowSceneNode::RemoveObjectRecurse  // src: PDB 1.10.155
// Walks a scene graph subtree: fade nodes hand their light data to the
// removal routine, plain nodes recurse into their children.

struct NiAVObject;
struct BSFadeNode;
struct ShadowSceneNode;

struct /*VFT*/ NiAVObject_vtbl
{
    void (__fastcall *dtr)(NiAVObject *apThis);
    void (__fastcall *DeleteThis)(NiAVObject *apThis);
    const void *(__fastcall *GetRTTI)(NiAVObject *apThis);
    NiAVObject *(__fastcall *IsNode)(NiAVObject *apThis);
    NiAVObject *(__fastcall *IsNode_2)(NiAVObject *apThis);
    NiAVObject *(__fastcall *IsSwitchNode)(NiAVObject *apThis);
    NiAVObject *(__fastcall *IsFadeNode)(NiAVObject *apThis);
}; // src: PDB 1.10.155

struct NiPointerNiAVObject
{
    NiAVObject *m_pObject;
}; // src: PDB 1.10.155

struct NiAVObject
{
    NiAVObject_vtbl *m_pVtbl;              // 0x000
    char cPad008[0x100];                   // 0x008
    uint64_t uiFlags;                      // 0x108
    char cPad110[0x18];                    // 0x110
    NiPointerNiAVObject *m_pChildrenBase;  // 0x128
    uint16_t m_usMaxSize;                  // 0x130
    uint16_t m_usSize;                     // 0x132
    uint16_t m_usESize;                    // 0x134
    uint16_t m_usGrowBy;                   // 0x136
}; // src: PDB 1.10.155

struct NiNode : NiAVObject
{
    uint32_t uiDirtyState;    // 0x138
    float fMeshLODFadeAmount; // 0x13c
}; // src: PDB 1.10.155

struct BSTArrayBSLight : BSTArrayHeapAllocator, BSTArrayBase
{
}; // src: PDB 1.10.155

struct __declspec(align(8)) BSShaderPropertyLightData
{
    uint32_t uiLightListFence;   // 0x00
    uint32_t uiShadowAccumFlags; // 0x04
    uint32_t uiLightListChanged; // 0x08
    BSTArrayBSLight *m_pLights;  // 0x0c
}; // src: PDB 1.10.155

struct BSFadeNode : NiNode
{
    BSShaderPropertyLightData kLightData; // 0x140
}; // src: PDB 1.10.155

struct ShadowSceneNode
{
    void RemoveObjectRecurse(BSFadeNode *apNode);
}; // src: PDB 1.10.155

void FUN_1428b9840(BSShaderPropertyLightData *apLightData, NiAVObject *apNode);

void ShadowSceneNode::RemoveObjectRecurse(BSFadeNode *apNode)
{
    bool bFadeCandidate = ((apNode->uiFlags >> 14) & 1) != 0;
    if (bFadeCandidate && apNode->m_pVtbl->IsFadeNode(apNode) != nullptr)
    {
        FUN_1428b9840(&apNode->kLightData, apNode);
        return;
    }

    for (uint32_t i = 0; i < apNode->m_usSize; ++i)
    {
        NiAVObject *pObject = apNode->m_pChildrenBase[i].m_pObject;
        if (pObject != nullptr)
        {
            NiAVObject *pNode = pObject->m_pVtbl->IsNode_2(pObject);
            if (pNode != nullptr)
                RemoveObjectRecurse((BSFadeNode *)pNode);
        }
    }
}
}   // namespace f4m_1428137f0

// @f4 0x1428138a0
namespace f4m_1428138a0 {
class NiNode;
class NiLight;

class NiObject {
public:
    virtual ~NiObject();
    virtual void o1(); virtual void o2(); virtual void o3();
    virtual NiNode* GetAsNiNode();      // 0x20
    virtual void o5(); virtual void o6(); virtual void o7(); virtual void o8(); virtual void o9(); virtual void o10(); virtual void o11(); virtual void o12(); virtual void o13(); virtual void o14(); virtual void o15(); virtual void o16(); virtual void o17(); virtual void o18(); virtual void o19();
    virtual NiLight* GetAsNiLight();    // 0xa0
};

class NiAVObject : public NiObject {
public:
    char pad08[0x120];
};

class NiLight : public NiAVObject {
public:
    virtual void l21(); virtual void l22(); virtual void l23(); virtual void l24(); virtual void l25(); virtual void l26(); virtual void l27(); virtual void l28(); virtual void l29(); virtual void l30(); virtual void l31(); virtual void l32(); virtual void l33(); virtual void l34(); virtual void l35(); virtual void l36(); virtual void l37(); virtual void l38(); virtual void l39(); virtual void l40(); virtual void l41(); virtual void l42(); virtual void l43(); virtual void l44();
    virtual void SetCulled(bool abCull);   // 0x168
};

class NiNode : public NiAVObject {
public:
    NiAVObject** m_pData;       // 0x128
    uint16_t m_usCapacity;      // 0x130
    uint16_t m_usSize;          // 0x132
};

class ShadowSceneNode : public NiNode {
public:
    void RemoveLight(NiLight* apLight);
    void FindAndCullLightRecurse(NiNode* apNode, bool abCull, bool abRemove);
};

// src: PC_PDB_2019 0x1428138a0
void ShadowSceneNode::FindAndCullLightRecurse(NiNode* apNode, bool abCull, bool abRemove)
{
    uint32_t count = apNode->m_usSize;
    for (uint32_t i = 0; i < count; ++i)
    {
        NiAVObject* child = apNode->m_pData[i];
        if (child)
        {
            NiLight* light = child->GetAsNiLight();
            if (light)
            {
                light->SetCulled(abCull);
                if (abRemove)
                    RemoveLight(light);
            }
            else
            {
                NiNode* node = child->GetAsNiNode();
                if (node)
                    FindAndCullLightRecurse(node, abCull, abRemove);
            }
        }
    }
}
}   // namespace f4m_1428138a0

// @f4 0x142813990
namespace f4m_142813990 {
struct __declspec(align(16)) Vector4 {
  float x, y, z, w;
  void set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
};
extern const Vector4 DAT_142de1f50;
struct Axis3 {
  float x, y, z;
  Axis3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct RenderMatrix {
  Vector4 rows[4];
  void fromAxes(const Axis3 &axis0, const Axis3 &axis1, const Axis3 &axis2) {
    rows[0].set(axis2.x, axis1.x, axis0.x, 0.f);
    rows[1].set(axis2.y, axis1.y, axis0.y, 0.f);
    rows[2].set(axis2.z, axis1.z, axis0.z, 0.f);
    _mm_store_ps(&rows[3].x, _mm_load_ps(&DAT_142de1f50.x));
  }
};
struct RenderTransform {
  char sceneState[0x70];
  Vector4 basis[3];
  Vector4 translation;
};
struct RenderView {
  char viewState[0x18];
  RenderTransform *transform;
};
struct RenderItem;
struct RenderItems;
struct ItemIterator {
  RenderItem **slot;
  ItemIterator(RenderItem **entry) : slot(entry) {}
  ItemIterator(const RenderItems &a, unsigned index);
  ~ItemIterator() {}
  bool operator!=(const ItemIterator &rhs) const { return slot != rhs.slot; }
  ItemIterator &operator++() {
    ++slot;
    return *this;
  }
};
struct RenderItems {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  RenderItem **data() const { return static_cast<RenderItem **>(storage.data); }
  void FUN_142817d40(unsigned index, unsigned amount);
};

inline ItemIterator::ItemIterator(const RenderItems &a, unsigned index) {
  if (a.count.size == 0)
    slot = 0;
  else
    slot = a.data() + index;
}
struct RenderPass {
  char passState[0x158];
  RenderItems items;
  char passFlags[0x224 - 0x158 - sizeof(RenderItems)];
  bool disabled;
};
struct RenderContext {
  RenderPass *pass;
  RenderView **view;
  unsigned *result;
  bool *enabled;
  unsigned *processed;
  unsigned *minimum;
  Vector4 *translation;
  Vector4 *basis;
  int FUN_142813ce0(RenderItem **item, bool &remove);
};
extern unsigned DAT_1438c9428;
extern bool DAT_1438c9410;

extern void FUN_142857c20(bool);

unsigned FUN_142813990(RenderPass *pass, RenderItems &items, RenderView *view) {
  unsigned result = 0;
  bool enabled;
  Vector4 translation;
  RenderMatrix matrix;
  if (view) {
    _mm_store_ps(&translation.x, _mm_load_ps(&view->transform->translation.x));
    const Vector4 *source = view->transform->basis;
    matrix.fromAxes(Axis3(source[0].x, source[0].y, source[0].z),
                    Axis3(source[1].x, source[1].y, source[1].z),
                    Axis3(source[2].x, source[2].y, source[2].z));
  }
  unsigned threshold = DAT_1438c9428;
  bool primary = &items == &pass->items && !pass->disabled;
  enabled = DAT_1438c9410 && items.count.size >= threshold && primary;
  unsigned processed = 0, minimum = 625;
  RenderContext context = {pass,       &view,    &result,      &enabled,
                           &processed, &minimum, &translation, matrix.rows};
  ItemIterator it(!items.count.size ? 0 : items.data());
  int status = 1;
  for (; it != ItemIterator(items, items.count.size) && status == 1;) {
    bool remove = false;
    status = context.FUN_142813ce0(it.slot, remove);
    if (remove) {
      unsigned index = unsigned(it.slot - items.data());
      items.FUN_142817d40(index, 1);
      it = ItemIterator(!items.count.size ? 0 : items.data() + index);
    } else {
      ++it;
    }
  }
  if (primary)
    FUN_142857c20(enabled && processed >= threshold);
  return result;
}
}   // namespace f4m_142813990

// @f4 0x142813ce0
namespace f4m_142813ce0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class NiColor {
public:
  float r, g, b;
  NiColor Linearize() const {
    NiColor result;
    result.r = powf(r, 2.2f);
    result.g = powf(g, 2.2f);
    result.b = powf(b, 2.2f);
    return result;
  }
  NiColor() {}
  NiColor operator*(float scale) const {
    NiColor result = *this;
    result *= scale;
    return result;
  }
  NiColor &operator*=(float scale) {
    r *= scale;
    g *= scale;
    b *= scale;
    return *this;
  }
};
class NiAVObject {
public:
  void *virtualTable;
  unsigned refCount;
  char sceneState[0xa0 - 12];
  __m128 worldPosition;
  char objectState[0x120 - 0xb0];
};
class NiLight : public NiAVObject {
public:
  NiColor m_kAmb, m_kDiff, m_kSpec;
  float m_fDimmer;
  float GetDimmer() const { return m_fDimmer; }
  const NiColor &GetDiffuseColor() const { return m_kDiff; }

  char renderState[0x170 - 0x148];
};
class NiPointLight : public NiLight {
public:
  float m_fAtten0, m_fAtten1, m_fAtten2;
};
class BSLight;
struct LightMethods {
  void *lightMethods[3];
  bool (*GetIsShadowLight)(const BSLight *);
};
class BSLight {
public:
  LightMethods *methods;
  char lightState[8];
  float fLODDimmer;
  float GetLODDimmer() const { return fLODDimmer; }
  bool GetIgnoreRoughness() const { return bIgnoreRoughness; }
  bool GetIgnoreRim() const { return bIgnoreRim; }
  bool GetAttenuationOnly() const { return bAttenuationOnly; }
  bool GetSpecular() const { return bSpecular; }
  float fLuminance;
  unsigned usFrustumCull;
  char renderState[0xb8 - 0x1c];
  NiLight *spLight;
  char sceneState[0x138 - 0xc0];
  void *pPortalGraph;
  char portalState[0x158 - 0x140];
  void *spGoboTexture;
  char runtimeState[0x172 - 0x160];
  bool bDynamicLight;
  char flags[5];
  bool bSpecular, bAttenuationOnly, bIgnoreRoughness, bIgnoreRim;
  unsigned shadowFlags, kShape;
};
class ShadowSceneNode {
public:
  char node[0x238];
  void *pBSPortalGraph;
};
class NiCullingProcess;
extern void FUN_142810ce0(ShadowSceneNode *, BSLight *);
extern unsigned FUN_14285acb0(BSLight *, NiCullingProcess &);
extern void FUN_14286dbd0(unsigned, const NiPoint3 &, float, const NiColor &,
                          const NiPoint3 &, bool, bool, bool, bool);
extern void FUN_14285cb80(BSLight *);
extern void FUN_142809820(NiAVObject *);
extern void FUN_1427af590(void *, NiAVObject *);
extern void *DAT_1458d0aa8;
struct ViewTransform {
  __m128 rows[4];
  NiPoint3 project(__m128 point) const {
    __m128 result = _mm_add_ps(
        _mm_mul_ps(_mm_shuffle_ps(point, point, 0), rows[0]),
        _mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(point, point, 0x55), rows[1]),
            _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(point, point, 0xaa), rows[2]),
                       rows[3])));
    result = _mm_div_ps(result, _mm_shuffle_ps(result, result, 0xff));
    return NiPoint3(result.m128_f32[0], result.m128_f32[1], result.m128_f32[2]);
  }
};

struct UpdateLightListVisitor {
  ShadowSceneNode *scene;
  NiCullingProcess *&culler;
  unsigned &numVisible;
  const bool &tiled;
  unsigned &numTiled;
  const unsigned &maxTiled;
  const __m128 &eye;
  const ViewTransform &view;
  unsigned operator()(BSLight *const &pscenelight, bool &abRemove) const;
};
// ShadowSceneNode::UpdateLightList,
// <lambda_024759aa3974c863099415bbd0383369>::operator(). src: PC_PDB_2019
// 0x142813ce0
unsigned UpdateLightListVisitor::operator()(BSLight *const &pscenelight,
                                            bool &abRemove) const {
  if (pscenelight) {
    NiAVObject *source = pscenelight->spLight;
    if (!source || source->refCount == 1) {
      if (pscenelight->pPortalGraph == scene->pBSPortalGraph &&
          scene->pBSPortalGraph)
        FUN_14285cb80(pscenelight);
      if (source) {
        FUN_142809820(source);
        FUN_1427af590(DAT_1458d0aa8, source);
      }
      abRemove = true;
    } else {
      if (pscenelight->bDynamicLight)
        FUN_142810ce0(scene, pscenelight);
      if (culler && FUN_14285acb0(pscenelight, *culler) != 255) {
        ++numVisible;
        if (tiled && numTiled < maxTiled &&
            !pscenelight->methods->GetIsShadowLight(pscenelight) &&
            pscenelight->kShape == 2 && !pscenelight->spGoboTexture) {
          NiPointLight *light =
              static_cast<NiPointLight *>(pscenelight->spLight);
          NiPoint3 katt(light->m_fAtten0, light->m_fAtten1, light->m_fAtten2);
          NiPoint3 pos = view.project(_mm_sub_ps(light->worldPosition, eye));

          FUN_14286dbd0(0, pos, light->m_kSpec.r,
                        light->GetDiffuseColor().Linearize() *
                            pscenelight->GetLODDimmer() * light->GetDimmer(),
                        katt, pscenelight->GetIgnoreRoughness(),
                        pscenelight->GetIgnoreRim(),
                        pscenelight->GetAttenuationOnly(),
                        pscenelight->GetSpecular());
          pscenelight->usFrustumCull = 254;
          ++numTiled;
        }
      }
    }
  }
  return 1;
}
}   // namespace f4m_142813ce0
