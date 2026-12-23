// src/f4staging/f4blk_142810000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x1428101e0
namespace f4m_1428101e0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void DecRefCount() {
        unsigned int uiNewRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiNewRefCount == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
};

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T* current;
    explicit BSTArrayIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;
    __forceinline Iterator begin() {
        T* first = 0;
        if (size) first = static_cast<T*>(this->data);
        return Iterator(first);
    }
    __forceinline Iterator end() { return Iterator(!size ? 0 : static_cast<T*>(this->data) + size); }
    void DestructItems(unsigned aiStartIndex, unsigned aiCount) {
        T* next = static_cast<T*>(this->data) + aiStartIndex;
        for (unsigned i = 0; i < aiCount; ++i, ++next)
            next->~T();
    }
    void Clear() {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }
};

class BSLight : public NiRefObject {
};
class BSCullingProcess;

class NiNode {
public:
    virtual ~NiNode();
    char pad08[0x138];
};

class ShadowSceneNode : public NiNode {
public:
    void ProcessQueuedLights(BSCullingProcess* apCullingProcess);
    BSLight* AddQueuedLight(BSLight* apLight);
    void RemoveQueuedLight(const NiPointer<BSLight>& apSSLight);

protected:
    unsigned int UpdateLightList(BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>& arLightList, BSCullingProcess* apCullingProcess);

public:
    bool bFrustumAddedToVis;
    float fStoredFarClip;
    unsigned int uiVisibleNonShadowLights;
    unsigned int uiVisibleShadowLights;
    unsigned int uiVisibleAmbientLights;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightList;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lShadowLightList;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lAmbientLightList;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightQueueAdd;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightQueueRemove;
    BSSpinLock SSNLightQueueCrit;
    char pad1d8[0x225 - 0x1d8];
    bool bDisableLightUpdate;
    char pad226[0x318 - 0x226];
    bool bAllowLightRemoveQueues;
};

// src: PC_PDB_2019 0x1428101e0
void ShadowSceneNode::ProcessQueuedLights(BSCullingProcess* apCullingProcess)
{
    SSNLightQueueCrit.Lock();
    for (NiPointer<BSLight>& spLight : lLightQueueAdd) {
        if (spLight)
            AddQueuedLight(spLight);
    }
    for (NiPointer<BSLight>& spLight : lLightQueueRemove) {
        if (spLight)
            RemoveQueuedLight(spLight);
    }
    lLightQueueAdd.Clear();
    lLightQueueRemove.Clear();
    bAllowLightRemoveQueues = true;
    if (!bDisableLightUpdate) {
        uiVisibleNonShadowLights = UpdateLightList(lLightList, apCullingProcess);
        uiVisibleShadowLights = UpdateLightList(lShadowLightList, apCullingProcess);
        uiVisibleAmbientLights = UpdateLightList(lAmbientLightList, apCullingProcess);
    }
    SSNLightQueueCrit.Unlock();
}
}   // namespace f4m_1428101e0

// @f4 0x142810960
namespace f4m_142810960 {
// src: PC_PDB_2019 0x142810960

extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;
extern const float DAT_142c54428;
extern const NiPoint3 DAT_145c08da0;

class MemoryContext {
public:
    MemoryContext(unsigned int context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
private:
    unsigned int previous;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

template <class T>
class NiPointer {
public:
    T* ptr;
};

class NiBound {
public:
    NiBound() : m_kCenter(DAT_145c08da0), m_iRadius(0) {}
    void SetCenterAndRadius(const NiPoint3& arCenter, float afRadius)
    {
        m_kCenter = arCenter;
        m_fRadius = afRadius;
    }
    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadius;
    };
};

class NiAVObject;
class BSLight;
class BSPortalGraph;
class BSPortalGraphEntry;
class ShadowSceneNode;

extern ShadowSceneNode* DAT_146721b70;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        explicit iterator(T* p) : current(p) {}
        T& operator*() const { return *current; }
        iterator& operator++() { ++current; return *this; }
        bool operator!=(const iterator& other) const { return current != other.current; }
        T* current;
    };

    bool empty() const { return size == 0; }
    iterator begin() { return iterator(empty() ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(empty() ? 0 : static_cast<T*>(this->data) + size); }

    void Clear(bool abFreeMemory);

    int Find(const T& arKey) const
    {
        int iResult = -1;
        for (unsigned int i = 0; i < size && iResult == -1; ++i) {
            if (static_cast<const T*>(this->data)[i] == arKey) {
                iResult = static_cast<int>(i);
            }
        }
        return iResult;
    }
};

class NiLight : public NiRefObject {
public:
    unsigned char pad10[0x90];
    NiPoint3 m_kWorldTranslate;   // +0xa0
    unsigned char padAC[0x5c];
    unsigned int m_uFlags;        // +0x108
    unsigned char pad10C[0x2c];
    float m_fRadius;              // +0x138
    unsigned char pad13C[0x08];
    float m_fDimmer;              // +0x144
};

class BSMultiBoundRoom {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23();
    virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26(); virtual void VFunc27();
    virtual void VFunc28(); virtual void VFunc29(); virtual void VFunc30(); virtual void VFunc31();
    virtual void VFunc32(); virtual void VFunc33(); virtual void VFunc34(); virtual void VFunc35();
    virtual void VFunc36(); virtual void VFunc37(); virtual void VFunc38(); virtual void VFunc39();
    virtual void VFunc40(); virtual void VFunc41(); virtual void VFunc42(); virtual void VFunc43();
    virtual void VFunc44(); virtual void VFunc45(); virtual void VFunc46(); virtual void VFunc47();
    virtual void VFunc48(); virtual void VFunc49(); virtual void VFunc50(); virtual void VFunc51();
    virtual void VFunc52(); virtual void VFunc53(); virtual void VFunc54(); virtual void VFunc55();
    virtual void VFunc56(); virtual void VFunc57(); virtual void VFunc58(); virtual void VFunc59();
    virtual void VFunc60(); virtual void VFunc61(); virtual void VFunc62(); virtual void VFunc63();
    virtual void VFunc64(); virtual void VFunc65(); virtual void VFunc66(); virtual void VFunc67();
    virtual void VFunc68(); virtual void VFunc69();
    virtual int QIntersects(const NiBound& arBound); // slot 70 (+0x230)

    unsigned char pad08[0x190];
    BSTArray<BSLight*, BSTArrayHeapAllocator> kLights; // +0x198
};

class BSPortalGraph {
public:
    unsigned char pad00[0x40];
    BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> kRooms; // +0x40
};

class BSLight : public NiRefObject {
public:
    virtual void SetLight(NiLight*);
    virtual bool IsShadowLight() const;

    void InsertUnusedFence();
    void RemoveUnusedGeom();
    void RemoveAllObjects();
    void UpdateGoboProjection();
    void AddLightToRoomAndPortals(BSPortalGraphEntry* apEntry, BSMultiBoundRoom* apRoom, bool abFlag);
    void RemoveLightFromRoomAndPortals(BSPortalGraphEntry* apEntry, BSMultiBoundRoom* apRoom);

    unsigned char pad10[0xa8];
    NiPointer<NiLight> spLight;       // +0xb8
    unsigned char padC0[0x78];
    BSPortalGraph* pPortalGraph;      // +0x138
    unsigned char pad140[0x18];
    void* pGoboData;                  // +0x158
    unsigned char pad160[0x12];
    bool bFlag172;                    // +0x172
    unsigned char pad173[0x45];
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kAccumArray; // +0x1b8
};

void FUN_142814ee0(ShadowSceneNode* apNode, BSLight* apLight, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>* apArray, bool abFlag);

class ShadowSceneNode {
public:
    unsigned char pad00[0x238];
    BSPortalGraph* pPortalGraph; // +0x238

    void UpdateQueuedLight(BSLight* apLight);
};

// src: PC_PDB_2019 0x142810960
void ShadowSceneNode::UpdateQueuedLight(BSLight* apLight)
{
    MemoryContext context(27);

    if (!apLight->IsShadowLight() || (pPortalGraph && pPortalGraph->kRooms.size != 0)) {
        NiLight* pNiLight = apLight->spLight.ptr;
        if ((pNiLight->m_uFlags & 1) != 0 || pNiLight->m_fDimmer < DAT_142c54428) {
            apLight->RemoveAllObjects();
        } else {
            apLight->pPortalGraph = pPortalGraph;
            const bool bUseMainScene = apLight->bFlag172 && (this == DAT_146721b70);

            if (!apLight->IsShadowLight()) {
                apLight->InsertUnusedFence();
            }

            BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>* pAccum = apLight->IsShadowLight() ? &apLight->kAccumArray : nullptr;
            if (pAccum) {
                pAccum->Clear(false);
                FUN_142814ee0(this, apLight, pAccum, bUseMainScene);
            } else if (pPortalGraph && pPortalGraph->kRooms.size != 0) {
                NiBound kBound;
                NiLight* pLight = apLight->spLight.ptr;
                kBound.SetCenterAndRadius(pLight->m_kWorldTranslate, pLight->m_fRadius);

                for (auto& spRoom : pPortalGraph->kRooms) {
                    BSMultiBoundRoom* pRoom = spRoom.ptr;
                    if (pRoom) {
                        if (pRoom->QIntersects(kBound)) {
                            if (spRoom.ptr->kLights.Find(apLight) == -1) {
                                apLight->AddLightToRoomAndPortals(nullptr, spRoom.ptr, false);
                            }
                        } else {
                            apLight->RemoveLightFromRoomAndPortals(nullptr, spRoom.ptr);
                        }
                    }
                }
            }

            if (!apLight->IsShadowLight()) {
                apLight->RemoveUnusedGeom();
            }
        }
    }

    if (apLight->pGoboData && !apLight->IsShadowLight()) {
        apLight->UpdateGoboProjection();
    }
}
}   // namespace f4m_142810960
