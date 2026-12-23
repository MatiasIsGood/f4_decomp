// src/f4staging/f4blk_142810000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x142810020
namespace f4m_142810020 {
class NiAVObject;
class BSPortalGraph;

class BSLensFlareRenderData
{
public:
    void ClearTextures();
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// Pointer iterator over a BSTArray's items.
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    bool operator!=(const BSTArrayIterator& arIter) const { return pItem != arIter.pItem; }

    T* pItem;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return (T*)this->data; }

    iterator begin()
    {
        T* pFirst = nullptr;
        if (this->size != 0)
            pFirst = GetData();
        return iterator(pFirst);
    }
    iterator end()
    {
        T* pLast;
        if (this->size == 0)
            pLast = nullptr;
        else
            pLast = GetData() + this->size;
        return iterator(pLast);
    }

    T& operator[](uint32_t auiIndex) { return GetData()[auiIndex]; }

    uint32_t GetIndex(const T& arItem)
    {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < this->size && uiFound == 0xFFFFFFFF; ++i)
        {
            if ((*this)[i].m_pObject == arItem.m_pObject)
                uiFound = i;
        }
        return uiFound;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount);
};

class BSLight
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual bool GetIsShadowLight();

    void RemoveFromPortalGraph();
    void RemoveAllObjects();

    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    NiPointer<NiAVObject> spLight;          // +0xb8
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    BSPortalGraph* pPortalGraph;            // +0x138
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint8_t unk170;
    bool bAmbientLight;                     // +0x171
    uint8_t unk172;
    uint8_t unk173;
    uint32_t unk174;
    uint64_t unk178;
    uint64_t unk180;
    BSLensFlareRenderData* pLensFlare;      // +0x188
};

class BSShadowLight : public BSLight
{
};

class NiNode
{
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
};

namespace BSPreCulledObjects {
void RemoveVisibilityCallBackForObj(NiAVObject* apObj);
}

namespace BSPrecomputedVisibility {
class MultiCellVisibilityData
{
public:
    void UnregisterDynamicObject(NiAVObject* apObj);
};
}

// The MultiCellVisibilityData singleton instance.
extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;

class ShadowSceneNode : public NiNode
{
public:
    void RemoveQueuedLight(const NiPointer<BSLight>& apSSLight);

    bool bFrustumAddedToVis;                                                 // +0x140
    float fStoredFarClip;                                                    // +0x144
    uint32_t uiVisibleNonShadowLights;                                       // +0x148
    uint32_t uiVisibleShadowLights;                                          // +0x14c
    uint32_t uiVisibleAmbientLights;                                         // +0x150
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightList;          // +0x158
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lShadowLightList;    // +0x170
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lAmbientLightList;   // +0x188
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightQueueAdd;      // +0x1a0
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightQueueRemove;   // +0x1b8
    uint64_t SSNLightQueueCrit;                                              // +0x1d0
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> DecalList;           // +0x1d8
    uint64_t DecalListLock;                                                  // +0x1f0
    BSLight* pSunLight;                                                      // +0x1f8
    BSLight* pCloudSunLight;                                                 // +0x200
    BSLight* pSunShadowLight;                                                // +0x208
    BSLight* pLocalSunLight;                                                 // +0x210
    float AverageLightPos[3];                                                // +0x218
    uint8_t cSceneGraphIndex;                                                // +0x224
    bool bDisableLightUpdate;                                                // +0x225
    bool bWireframe;                                                         // +0x226
    bool bOpaqueWireframe;                                                   // +0x227
    bool bAlwaysUpdateLights;                                                // +0x228
    void* spFog;                                                             // +0x230
    BSPortalGraph* pBSPortalGraph;                                           // +0x238
    BSTArray<BSShadowLight*, BSTArrayHeapAllocator> lShadowLightAccum;       // +0x240
};

// src: PC_PDB_2019 0x142810020
void ShadowSceneNode::RemoveQueuedLight(const NiPointer<BSLight>& apSSLight)
{
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>* pLightList = &lLightList;

    if (apSSLight.m_pObject->GetIsShadowLight())
    {
        pLightList = &lShadowLightList;
        for (BSShadowLight*& pShadowLight : lShadowLightAccum)
        {
            if (pShadowLight == apSSLight.m_pObject)
                pShadowLight = nullptr;
        }
    }
    else if (apSSLight.m_pObject->bAmbientLight)
    {
        pLightList = &lAmbientLightList;
    }

    if (apSSLight.m_pObject->pPortalGraph == pBSPortalGraph && pBSPortalGraph)
        apSSLight.m_pObject->RemoveFromPortalGraph();

    uint32_t uiIndex = pLightList->GetIndex(apSSLight);
    if (uiIndex < pLightList->size)
    {
        pLightList->Remove(uiIndex, 1);
        apSSLight.m_pObject->RemoveAllObjects();
    }

    if (apSSLight.m_pObject->pLensFlare)
        apSSLight.m_pObject->pLensFlare->ClearTextures();

    if (apSSLight.m_pObject->spLight.m_pObject)
    {
        BSPreCulledObjects::RemoveVisibilityCallBackForObj(apSSLight.m_pObject->spLight.m_pObject);
        DAT_1458d0aa8->UnregisterDynamicObject(apSSLight.m_pObject->spLight.m_pObject);
    }
}
}   // namespace f4m_142810020

// @f4 0x142810180
namespace f4m_142810180 {
struct Object_142810180 {
    char pad00[8];
    uint32_t count;      // 08
    char pad0c[0x134];
    char list[8];        // 140
};
uint32_t FUN_1428b9b90(void* list);
void FUN_1428b9840(void* list, Object_142810180* object);

// True when the object's count exceeds the list's (FUN_1428b9b90); then updates the list (FUN_1428b9840).
bool FUN_142810180(void* self, Object_142810180* object)
{
    uint32_t count = object->count;
    bool more = true;
    if (count <= FUN_1428b9b90(object->list)) {
        more = false;
    }
    FUN_1428b9840(object->list, object);
    return more;
}
}   // namespace f4m_142810180

// @f4 0x1428103c0
namespace f4m_1428103c0 {
// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 (BSTArray<T>::iterator: a pointer to the element)
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Destroys every element and frees the block.
    void Clear()
    {
        if (data)
        {
            const uint32_t uiSize = size;
            T* pItem = static_cast<T*>(data);
            for (uint32_t i = 0; i < uiSize; ++i, ++pItem)
                pItem->~T();
            Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSLight)
class BSLight : public NiRefObject
{
};

// src: PC_PDB_2019 (BSPortalGraph)
class BSPortalGraph
{
public:
    void ProcessQueuedRemovals() throw();
};

// src: PC_PDB_2019 (ShadowSceneNode: the lights queued for removal at 0x1b8 under the lock at 0x1d0, the portal graph at
// 0x238)
class ShadowSceneNode
{
public:
    void ProcessQueuedRemovals() throw();
    void RemoveQueuedLight(const NiPointer<BSLight>& arspLight) throw();

    char cData00[0x1b8];
    BSTArray<NiPointer<BSLight> > kLightQueueRemove;   // 0x1b8
    BSSpinLock kLightQueueRemoveLock;                  // 0x1d0
    char cData1d8[0x238 - 0x1d8];
    BSPortalGraph* pPortalGraph;                       // 0x238
};

// Removes the lights queued for removal, then lets the portal graph do the same.
// src: PC_PDB_2019 0x1428103c0
void ShadowSceneNode::ProcessQueuedRemovals()
{
    {
        BSAutoLock<BSSpinLock> kLock(kLightQueueRemoveLock);
        BSTArray<NiPointer<BSLight> >::iterator it = kLightQueueRemove.begin();
        BSTArray<NiPointer<BSLight> >::iterator& rit = it;   // Q14: the loop runs through a reference to the iterator, which keeps it in its stack slot as in the game
        for (BSTArray<NiPointer<BSLight> >::iterator itEnd = kLightQueueRemove.end(); rit != itEnd; ++rit)
        {
            if ((*rit).m_pObject)
                RemoveQueuedLight(*rit);
        }
        kLightQueueRemove.Clear();
    }
    if (pPortalGraph)
        pPortalGraph->ProcessQueuedRemovals();
}
}   // namespace f4m_1428103c0

// @f4 0x1428104d0
namespace f4m_1428104d0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
inline void lockScene(BSSpinLock &lock) {
  unsigned thread = GetCurrentThreadId();
  long *count = (long*)&lock.lockCount;
  if (lock.owningThread == thread) {
    _InterlockedIncrement(count);
  } else {
    unsigned spins = 0;
    while (_InterlockedCompareExchange(count, 1, 0)) {
      if (spins < 10000) {
        ++spins;
        Sleep(0);
      } else {
        Sleep(1);
      }
    }
    lock.owningThread = thread;
    _mm_mfence();
  }
}
inline void unlockScene(BSSpinLock &lock) {
  long depth = lock.lockCount;
  long *count = (long*)&lock.lockCount;
  if (depth - 1 == 0) {
    lock.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange(count, 0, depth);
  } else {
    _InterlockedDecrement(count);
  }
}
struct SceneItem;
struct SceneItemMethods {
  void (*destruct)(SceneItem *);
  void (*deleteThis)(SceneItem *);
};
struct SceneItem {
  SceneItemMethods *methods;
  long refCount;
};
struct SceneItemPtr {
  SceneItem *object;
  void release() {
    SceneItem *p = object;
    if (p) {
      long remaining = _InterlockedDecrement(&p->refCount);
      if (!remaining)
        p->methods->deleteThis(p);
    }
  }
};
struct SceneItems {
  struct Iterator {
    SceneItemPtr *cursor;
    Iterator(SceneItemPtr *p) : cursor(p) {}
    SceneItemPtr &operator*() const { return *cursor; }
    bool operator!=(const Iterator &that) const {
      return cursor != that.cursor;
    }
    Iterator &operator++() {
      ++cursor;
      return *this;
    }
  };
  BSTArrayHeapAllocator allocator;
  BSTArrayBase storage;
  SceneItemPtr *data() const {
    return static_cast<SceneItemPtr *>(allocator.data);
  }
  bool empty() const { return !storage.size; }
  void clearStorage() {
    SceneItemPtr *first = data();
    if (first) {
      unsigned count = storage.size;
      if (count) {
        size_t left = count;
        do {
          first->release();
          ++first;
        } while (--left);
      }
      allocator.Deallocate();
      storage.size = 0;
    }
  }
  Iterator end() const { return empty() ? 0 : data() + storage.size; }
  Iterator begin() const { return empty() ? 0 : data(); }
};

struct RenderView;
struct RenderPass {
  char renderState[0x148];
  unsigned counts[3];
  SceneItems active[3];
  SceneItems added, removed;
  BSSpinLock lock;
  char viewState[0x4d];
  bool skipUpdate;
  char renderingFlags[0xf2];
  bool changed;
};
extern RenderPass *DAT_146721b70[5];
extern unsigned DAT_146723c20[], DAT_146732690;
extern void FUN_14280f950(RenderPass *, SceneItem *);
extern void FUN_142810020(RenderPass *, SceneItemPtr &);
extern unsigned FUN_142813990(RenderPass *, SceneItems &, RenderView *);
void FUN_1428104d0(RenderView *view) {
  DAT_146723c20[DAT_146732690] = 0;
  for (unsigned n = 0; n < 5; ++n) {
    RenderPass *pass = DAT_146721b70[n];
    if (!pass)
      continue;
    lockScene(pass->lock);
    {
      auto &&it = pass->added.begin();
      auto last = pass->added.end();
      for (; it != last; ++it) {
        SceneItemPtr &item = *it;
        if (item.object)
          FUN_14280f950(pass, item.object);
      }
    }
    {
      auto &&it = pass->removed.begin();
      auto last = pass->removed.end();
      for (; it != last; ++it) {
        SceneItemPtr &item = *it;
        if (item.object)
          FUN_142810020(pass, item);
      }
    }
    pass->added.clearStorage();
    pass->removed.clearStorage();
    pass->changed = true;
    if (!pass->skipUpdate) {
      pass->counts[0] = FUN_142813990(pass, pass->active[0], view);
      pass->counts[1] = FUN_142813990(pass, pass->active[1], view);
      pass->counts[2] = FUN_142813990(pass, pass->active[2], view);
    }
    unlockScene(pass->lock);
  }
}
}   // namespace f4m_1428104d0

// @f4 0x142810740
namespace f4m_142810740 {
class BSLight;

class BSShadowLight {
public:
    uint8_t prefix[0x1B0];
    uint32_t shadowAccumIndex;
};

template <class T>
class NiPointer {
public:
    operator T*() const { return pointer; }

private:
    T* pointer;
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator() : item(nullptr) {}
    explicit BSTArrayIterator(T* item) : item(item) {}

    T& operator*() const { return *item; }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    BSTArrayIterator operator++(int) { return BSTArrayIterator(item++); }

private:
    T* item;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        if (!size)
            return BSTArrayIterator<T>();
        return BSTArrayIterator<T>(static_cast<T*>(this->data));
    }

    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(size == 0 ? nullptr : static_cast<T*>(this->data) + size);
    }
};

class ShadowSceneNode {
public:
    void RemoveAllLights();
    void RemoveLight(const NiPointer<BSLight>& light);
    void InvalidateShadowAccumFlags();

private:
    uint8_t prefix[0x158];
    BSTArray<NiPointer<BSLight>> lights;
    BSTArray<NiPointer<BSLight>> shadowLights;
    BSTArray<NiPointer<BSLight>> ambientLights;
    uint8_t otherLightState[0xA0];
    BSTArray<BSShadowLight*> activeShadowLights;
};

// src: PC_PDB_2019 0x142810740
void ShadowSceneNode::RemoveAllLights()
{
    for (auto light = lights.begin(), end = lights.end(); light != end; light++) {
        if (*light)
            RemoveLight(*light);
    }

    for (auto light = shadowLights.begin(), end = shadowLights.end(); light != end; light++) {
        if (*light)
            RemoveLight(*light);
    }

    for (auto light = ambientLights.begin(), end = ambientLights.end(); light != end; light++) {
        if (*light)
            RemoveLight(*light);
    }

    InvalidateShadowAccumFlags();
}

// src: PC_PDB_2019 0x142811ce0
inline void ShadowSceneNode::InvalidateShadowAccumFlags()
{
    for (auto light = activeShadowLights.begin(), end = activeShadowLights.end(); light != end; light++) {
        if (*light) {
            (*light)->shadowAccumIndex = 0xFF;
            *light = nullptr;
        }
    }
}
}   // namespace f4m_142810740

// @f4 0x1428108a0
namespace f4m_1428108a0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1428108a0
{
    explicit ScopedMemoryContext_1428108a0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1428108a0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiAVObject
{
public:
    virtual void v0();
    char pad08[0x140 - 0x08];
};

class NiNode : public NiAVObject
{
};

class BSShaderPropertyLightData
{
public:
    void RemoveFromLights(class BSFadeNode* apFadeNode) throw();
    char pad[0x28];
};

class BSFadeNode : public NiNode
{
public:
    BSShaderPropertyLightData kLightData;   // 0x140
};

class BSGeometry
{
public:
    unsigned int UpdateShaderProperty() throw();
};

class BSPortalGraph
{
public:
    void DetachAlwaysRenderChild(NiAVObject* apObject) throw();
    void DetachQAlwaysRenderChild(NiAVObject* apObject) throw();
};

class ShadowSceneNode : public NiNode
{
public:
    char pad148[0x238 - 0x140];
    BSPortalGraph* pBSPortalGraph;          // 0x238

    void RemoveObject(BSFadeNode* apObject, bool abAlwaysRenderChild, bool abQueueAlwaysRenderDetach);
};

// src: PC_PDB_2019 0x1428108a0
void ShadowSceneNode::RemoveObject(BSFadeNode* apObject, bool abAlwaysRenderChild, bool abQueueAlwaysRenderDetach)
{
    if (apObject)
    {
        ScopedMemoryContext_1428108a0 scope(0x1e);
        ((BSGeometry*)apObject)->UpdateShaderProperty();
        if (abAlwaysRenderChild && pBSPortalGraph)
        {
            if (abQueueAlwaysRenderDetach)
                pBSPortalGraph->DetachAlwaysRenderChild(apObject);
            else
                pBSPortalGraph->DetachQAlwaysRenderChild(apObject);
        }
        BSShaderPropertyLightData* lightData = &apObject->kLightData;
        if (lightData)
            lightData->RemoveFromLights(apObject);
    }
}
}   // namespace f4m_1428108a0

// @f4 0x142810c00
namespace f4m_142810c00 {
class BSCullingProcess;
class BSLight;
class BSPortalGraph;
class NiAVObject;
class ShadowSceneNode;
class BSLight {
public:
    void AddObject(NiAVObject *, BSCullingProcess *, bool);
    void RemoveAllObjects();
};
class BSPortalGraph {
public:
    NiAVObject * GetAlwaysRenderAt(unsigned int) const;
    unsigned int GetAlwaysRenderArrayCount() const;
};
class ShadowSceneNode {
public:
    void UpdateLightHavokCaster(BSLight * apSSLight);
};

inline uint8_t * acc_0x238_2(uint8_t *r) { return *(uint8_t * *)(r + 0x238); }

// src: PC_PDB_2019 0x142810c00
void ShadowSceneNode::UpdateLightHavokCaster(BSLight * apSSLight)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apSSLight;
    int64_t *v1;
    uint8_t *v2;
    uint32_t v3;
    uint32_t v4;

    ((BSLight *)(a1))->RemoveAllObjects();
    v4 = 0;
    for (v3 = 0; v3 < *(uint16_t *)(self + 0x132); v3 = v3 + 1) {
        v1 = *(int64_t **)(*(int64_t *)(self + 0x128) + (uint64_t)v3 * 8);
        if (v1 != (int64_t *)0x0) {
            v2 = (uint8_t *)(*(uint64_t (**)(int64_t *))(*v1 + 0x20))(v1);
            if (v2 != (uint8_t *)0x0) {
                ((BSLight *)(a1))->AddObject((NiAVObject *)(v2), (BSCullingProcess *)((uint8_t *)0x0), false);
            }
        }
    }
    if (*(uint8_t **)(self + 0x238) != (uint8_t *)0x0) {
        v3 = ((BSPortalGraph *)(*(uint8_t **)(self + 0x238)))->GetAlwaysRenderArrayCount();
        if (v3 != 0) {
            do {
                v2 = ((uint8_t *)(((BSPortalGraph *)(*(uint8_t **)(self + 0x238)))->GetAlwaysRenderAt(v4)));
                if (v2 != (uint8_t *)0x0) {
                    ((BSLight *)(a1))->AddObject((NiAVObject *)(v2), (BSCullingProcess *)((uint8_t *)0x0), false);
                }
                v4 = v4 + 1;
                v3 = ((BSPortalGraph *)(acc_0x238_2((uint8_t *)(self))))->GetAlwaysRenderArrayCount();
            } while (v4 < v3);
        }
    }
    return;
}
}   // namespace f4m_142810c00

// @f4 0x142810ce0
namespace f4m_142810ce0 {
// Three single-precision components.  src: reasoned name
struct Float3 {
    Float3() {}
    Float3(float a, float b, float c) : x(a), y(b), z(c) {}
    Float3(const Float3& other) : x(other.x), y(other.y), z(other.z) {}

    float x, y, z;
};

// The effect settings source.  src: reasoned name
struct EffectSettings {
    char pad00[0xa0];
    Float3 lightDirection;   // +0xa0
    char padac[0x108 - 0xac];
    uint8_t shadowFlag;      // +0x108
};

// The effect instance updated from the settings.  src: reasoned name
struct EffectInstance {
    char pad00[0x18];
    uint32_t type;           // +0x18
    char pad1c[0x90 - 0x1c];
    Float3 lightDirection;   // +0x90
    char pad9c[0xb8 - 0x9c];
    EffectSettings* settings;  // +0xb8
    char padc0[0x170 - 0xc0];
    uint8_t enabled;         // +0x170
    uint8_t pad171;
    uint8_t castShadow;      // +0x172
};

extern "C" void FUN_14285b9c0(EffectInstance* self);
extern "C" void FUN_142810960(void* owner, EffectInstance* self);

// Refreshes the effect's lighting from its settings.  src: reasoned name
void FUN_142810ce0(void* owner, EffectInstance* self)
{
    if (!self->enabled)
        return;
    if (!self->castShadow)
        return;

    EffectSettings* settings = self->settings;
    if ((settings->shadowFlag & 1) != 0) {
        FUN_14285b9c0(self);
        return;
    }

    if (self->type == 0xff)
        return;

    self->lightDirection = Float3(settings->lightDirection);
    FUN_142810960(owner, self);
}
}   // namespace f4m_142810ce0

// @f4 0x142810d50
namespace f4m_142810d50 {
class BSFadeNode;
class NiNode;
class NiSwitchNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
struct NiRTTI;
namespace BSStringPool { struct Entry; }
class BSFixedString { BSStringPool::Entry* entry; };
template <class T> class NiPointer { T* object; };
struct NiBound { NiPoint3 center; float radius; };
class NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
};
class NiObjectNET : public NiObject {
    BSFixedString name;
    NiPointer<NiTimeController> controllers;
    NiExtraDataContainer* extraData;
};
class NiAVObject : public NiObjectNET {
public:
    bool IsFadeNode() const { return (flags >> 14) & 1; }
    BSFadeNode* GetFadeNode()
    {
        return IsFadeNode() ? AsFadeNode() : 0;
    }
private:
    NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiPointer<NiCollisionObject> collisionObject;
    uint64_t flags;
};
class ShadowSceneNode {
public:
    static bool UpdateQueuedObjectLightingStart(NiAVObject* object, ShadowSceneNode* scene, bool update, bool queue);
    static bool UpdateQueuedObjectLightingStart(BSFadeNode* fadeNode, const ShadowSceneNode* scene, bool start, bool update, bool queue, bool force);
};

// src: PC_PDB_2019 0x142810d50
bool ShadowSceneNode::UpdateQueuedObjectLightingStart(NiAVObject* object, ShadowSceneNode* scene, bool update, bool queue)
{
    if (object)
        return UpdateQueuedObjectLightingStart(object->GetFadeNode(), scene, true, update, queue, false);
    return true;
}
}   // namespace f4m_142810d50
