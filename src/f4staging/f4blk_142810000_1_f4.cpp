// src/f4staging/f4blk_142810000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "NiTransform.h"
#include "NiRefObject.h"
#include "BSTArray.h"

// @f4 0x142811360
namespace f4m_142811360 {
// src: PC_PDB_2019 0x142811360

struct NiColor
{
    float r, g, b;
};

// The engine's allocation service. Its initialisation fence is the last datum of the block, so the service is
// brought up the first time it is asked for and every later request only reads the fence.
class MemoryManager
{
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiFence);

public:
    static MemoryManager& Instance();
    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abClear);

    char cbuffer[0x480];       // +0x000
    unsigned int uiinitFence;  // +0x480
};

extern MemoryManager DAT_1438cc980;

// The colour words a new sun light starts from: three for the diffuse term, three for the specular term.
extern uint32_t DAT_145c0a048;
extern uint32_t DAT_145c0a04c;
extern uint32_t DAT_145c0a050;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cc980.uiinitFence != 2)
        MemoryManager::UpdateInitState(DAT_1438cc980.cbuffer, &DAT_1438cc980.uiinitFence);
    return DAT_1438cc980;
}

class NiDirectionalLight;

// A light: the diffuse and the specular term are the two three-word colours a shadow scene writes into it.
class NiLight
{
public:
    char cUnk000[0x120];       // +0x000
    uint32_t uiDiffuse[3];     // +0x120
    uint32_t uiSpecular[3];    // +0x12c
    char cUnk138[0x38];        // +0x138
};

// The light a shadow scene takes its sun from. It comes from the allocation service, aligned and cleared.
class NiDirectionalLight : public NiLight
{
public:
    NiDirectionalLight();

    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0x10, true);
    }

    NiPoint3 m_kWorldDir;      // +0x170
    NiColor kEffectColor;      // +0x17c
    char cUnk188[0x8];         // +0x188
};

// A light as the shadow scene keeps it: the light it stands for is handed over through its third virtual function.
class BSLight
{
public:
    BSLight();
    virtual ~BSLight();                                  // +0x000
    virtual void Unk_008();                              // +0x008
    virtual void SetLight(NiDirectionalLight* apLight);  // +0x010

    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0x10, true);
    }
    static void operator delete(void* apBlock);

    char cUnk008[0x190 - 0x8];  // +0x008
};

// The light that casts the shadows of a scene, kept beside the sun light.
class BSShadowDirectionalLight : public BSLight
{
};

class NiNode
{
public:
    virtual ~NiNode();
};

// The scene node lit objects are queued in: it owns the sun light and the shadow light that follows it.
class ShadowSceneNode : public NiNode
{
public:
    void SetSunLight(NiDirectionalLight* apLight);

    char cUnk008[0x1F8 - 0x8];                  // +0x008
    BSLight* pSunLight;                         // +0x1F8
    BSLight* pCloudSunLight;                    // +0x200
    BSShadowDirectionalLight* pSunShadowLight;  // +0x208
};

// The sun light is dropped first, then rebuilt around the light that came in: a light of the caller's, or a fresh
// directional light when the scene is asked to have none, and the shadow light follows the same light.
void ShadowSceneNode::SetSunLight(NiDirectionalLight* apLight)
{
    if (pSunLight)
    {
        delete pSunLight;
        pSunLight = NULL;
    }

    if (apLight)
    {
        pSunLight = new BSLight;
        pSunLight->SetLight(apLight);

        if (pSunShadowLight)
            pSunShadowLight->SetLight(apLight);
    }
    else
    {
        NiDirectionalLight* pNewLight = new NiDirectionalLight;

        pNewLight->uiDiffuse[0] = DAT_145c0a048;
        pNewLight->uiDiffuse[1] = DAT_145c0a04c;
        pNewLight->uiDiffuse[2] = DAT_145c0a050;
        pNewLight->uiSpecular[0] = DAT_145c0a048;
        pNewLight->uiSpecular[1] = DAT_145c0a04c;
        pNewLight->uiSpecular[2] = DAT_145c0a050;

        pSunLight = new BSLight;
        pSunLight->SetLight(pNewLight);
    }
}
}   // namespace f4m_142811360

// @f4 0x142811840
namespace f4m_142811840 {
union AlignedPoint {
    NiPoint3 point;
    __m128 packed;
};

struct NiColor { float r, g, b; };

class NiLight {
public:
    char avObject[0x120];
    NiColor m_kAmb, m_kDiff, m_kSpec;
    float m_fDimmer;
};

class BSLight : public NiRefObject {
public:
    char shapeAndBounds[0xa8];
    NiLight *spLight;
    float GetLuminanceAtPoint(const NiPoint3 &apPoint, NiLight *apIgnore);
};

struct LightArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase storage;

    struct IteratorBase { ~IteratorBase() {} };
    struct Iterator : IteratorBase {
        BSLight **current;
        Iterator(BSLight **slot) : current(slot) {}
        BSLight *operator*() const { return *current; }
        Iterator &operator++() { ++current; return *this; }
        bool operator!=(const Iterator &other) const { return current != other.current; }
    };
    BSLight **data() const { return static_cast<BSLight **>(allocator.data); }
    Iterator begin() const { return Iterator(!storage.size ? 0 : data()); }
    Iterator end() const { return Iterator(!storage.size ? 0 : data() + storage.size); }
};

class BSBitFieldHeapAllocator;
template<class Allocator>
class BSBitField {
public:
    Allocator *allocator;
    union { unsigned local; unsigned *words; };
    unsigned size;

    bool test(unsigned bit) const {
        unsigned group = bit >> 5;
        unsigned word = group < size ? (size == 1 ? local : words[group]) : 0;
        return (word & (1u << (bit & 31))) != 0;
    }
};

class ShadowSceneNode {
public:
    char nodeAndVisibility[0x158];
    LightArray lLightList, lShadowLightList;
    char queuesAndDecals[0x70];
    BSLight *pSunLight, *pCloudSunLight, *pSunShadowLight, *pLocalSunLight;

    float GetLuminanceAtPoint(NiPoint3, int &, float &, float &, NiLight *, const BSBitField<BSBitFieldHeapAllocator> *);
};

extern NiTransform DAT_146721c70, DAT_146721c30;
extern void *DAT_146721d28;
extern const NiPoint3 DAT_1438487b0;

// src: PC_PDB_2019 0x142811840
float ShadowSceneNode::GetLuminanceAtPoint(NiPoint3 apPoint, int &inumberlights,
    float &afAmbientLum, float &afDirectionalLum, NiLight *apIgnore,
    const BSBitField<BSBitFieldHeapAllocator> *apShadowLightMask)
{
    float total = 0;
    for (BSLight *light : lLightList) {
        if (light) {
            light->IncRefCount();
            total += light->GetLuminanceAtPoint(apPoint, apIgnore);
            if (total > 0)
                ++inumberlights;
            light->DecRefCount();
        }
    }

    unsigned index = 0;
    for (BSLight *light : lShadowLightList) {
        if (light)
            light->IncRefCount();
        if (light && (!apShadowLightMask || apShadowLightMask->test(index))) {
            total += light->GetLuminanceAtPoint(apPoint, apIgnore);
            if (total > 0)
                ++inumberlights;
        }
        ++index;
        if (light)
            light->DecRefCount();
    }

    const NiPoint3 axis = DAT_1438487b0;
    const NiTransform &transform = DAT_146721d28 && pLocalSunLight ? DAT_146721c70 : DAT_146721c30;
    BSLight *sun = DAT_146721d28 && pLocalSunLight ? pLocalSunLight : pSunLight;
    __m128 scale = _mm_set1_ps(transform.m_fScale);
    AlignedPoint offset;
    offset.point.x = transform.m_Translate.x;
    offset.point.y = transform.m_Translate.y;
    offset.point.z = transform.m_Translate.z;
    AlignedPoint rotated;
    rotated.packed.m128_f32[0] =
        transform.m_Rotate.m_pEntry[0].m_pt[0] * axis.x +
        transform.m_Rotate.m_pEntry[1].m_pt[0] * axis.y +
        transform.m_Rotate.m_pEntry[2].m_pt[0] * axis.z;
    rotated.packed.m128_f32[1] =
        transform.m_Rotate.m_pEntry[0].m_pt[1] * axis.x +
        transform.m_Rotate.m_pEntry[1].m_pt[1] * axis.y +
        transform.m_Rotate.m_pEntry[2].m_pt[1] * axis.z;
    rotated.packed.m128_f32[2] =
        transform.m_Rotate.m_pEntry[0].m_pt[2] * axis.x +
        transform.m_Rotate.m_pEntry[1].m_pt[2] * axis.y +
        transform.m_Rotate.m_pEntry[2].m_pt[2] * axis.z;
    offset.packed = _mm_add_ps(offset.packed, _mm_mul_ps(rotated.packed, scale));
    const NiPoint3 &dir = offset.point;
    afAmbientLum = (dir.x + dir.y + dir.z) * (1.0f / 3.0f);
    if (sun) {
        float intensity = pSunLight->spLight->m_fDimmer;
        NiColor color = sun->spLight->m_kDiff;
        color.r *= intensity;
        color.g *= intensity;
        color.b *= intensity;
        afDirectionalLum = (color.r + color.g + color.b) * (1.0f / 3.0f);
    } else {
        afDirectionalLum = 0;
    }
    return total;
}
}   // namespace f4m_142811840

// @f4 0x142811e30
namespace f4m_142811e30 {
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
    unsigned previous;
    __forceinline MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    __forceinline ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

struct ScrapFunctor {
    const void* const* vtable;
    void* allocator;
};

class BSScrapArrayAllocator {
public:
    void Deallocate();
    void* allocator;
    void* data;
    uint32_t capacity;
};

extern void FUN_141b10d00(BSTArrayBase* self);
extern void FUN_141b10fc0(BSTArrayBase* self);

template <class T>
struct BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
    __forceinline BSScrapArray() {
        allocator = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(this);
    }
    __forceinline ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    __forceinline T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    __forceinline void Add(const T& value) {
        ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            T* slot = &static_cast<T*>(data)[index];
            if (slot)
                *slot = value;
        }
    }
    __forceinline void Push(const T& value) {
        ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        if (index != 0xffffffff) {
            T* slot = &static_cast<T*>(data)[index];
            if (slot)
                *slot = value;
        }
    }
    __forceinline void PushDefault() {
        ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        T* slot = &static_cast<T*>(data)[AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T))];
        if (slot)
            *slot = 0;
    }
    __forceinline void RemoveFirst() {
        if (size == 1) {
            size = 0;
        } else {
            MoveItems(data, 0, 1, size - 1, sizeof(T));
            --size;
        }
    }
};

template <class T>
struct NiTListItem {
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template <class T>
struct NiTPointerList {
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    unsigned m_uiCount;
    bool IsEmpty() const { return m_uiCount == 0; }
    NiTListItem<T>* GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListItem<T>*& pos) const {
        T& element = pos->m_element;
        pos = pos->m_pkNext;
        return element;
    }
};

class NiCamera;
class NiFrustumPlanes;
class BSOcclusionShape;
class BSOcclusionPlane;
class BSMultiBoundRoom;
class BSPortal;
class BSCompoundFrustum;
class BSPortalGraphEntry;

extern void FUN_141cf12c0(BSCompoundFrustum* self, const NiCamera* apCamera);
extern void FUN_141cf1660(BSCompoundFrustum* self, BSOcclusionShape* apShape, const NiFrustumPlanes& aViewPlanes, bool& abAddIntersection);
extern void FUN_141cf13f0(BSCompoundFrustum* self);
extern BSCompoundFrustum* FUN_141cf0930();
extern void FUN_141cbc1f0(BSPortalGraphEntry* self, void* apSpace, BSCompoundFrustum* apCompoundFrustum);
extern void FUN_141cbbf10(BSPortalGraphEntry* self, BSMultiBoundRoom* apRoom);
extern BSCompoundFrustum* FUN_141cbc2b0(const BSPortalGraphEntry* self, const void* apSpace);
extern void FUN_141cf28f0(BSCompoundFrustum* self);
extern bool FUN_141cf1040(BSCompoundFrustum* self, BSOcclusionPlane* apPlane);
extern void FUN_141cf22a0(BSCompoundFrustum* self);
extern void FUN_141cf1340(BSCompoundFrustum* self);
extern void FUN_141cf1ee0(BSCompoundFrustum* self, BSCompoundFrustum* apFrustum);
extern void FUN_141cf1450(BSCompoundFrustum* self, BSPortal* apPortal, bool);
extern void FUN_141cf15a0(BSCompoundFrustum* self, BSOcclusionShape* apShape, BSCompoundFrustum* apCompoundFrustum);
extern void FUN_141cf0e40(BSCompoundFrustum* self);
extern void FUN_141cf24c0(BSCompoundFrustum* self, BSCompoundFrustum* apExistingFrustum, BSPortal* apPortal);

class BSCompoundFrustum {
public:
    char pad00[0xc4];
    int iFreeOp;
    int padC8;
    bool bPrethreaded;
};

extern BSCompoundFrustum DAT_146722320;

class BSPortalGraphEntry {
public:
    char pad00[0x68];
    BSCompoundFrustum QBCompoundFrustum;
    bool bExteriorVisible;
};

class BSPortalGraph {
public:
    char pad00[0x10];
    NiTPointerList<BSOcclusionShape*> QOccluderList;
    NiTPointerList<BSPortal*> QPortalList;
};

class BSPortal {
public:
    char pad00[0x108];
    bool bVertexInside[4];
    char pad10c[0x130 - 0x10c];
    BSMultiBoundRoom* pRooms[2];
    void* pKey;
    __forceinline bool AllOutside() const {
        return ((((((bVertexInside[3] == 0) << 1) | (bVertexInside[2] == 0)) << 1 | (bVertexInside[1] == 0)) << 1) |
                (bVertexInside[0] == 0)) == 0xf;
    }
};

class BSMultiBoundRoom {
public:
    char pad00[0x150];
    NiTPointerList<BSPortal*> PortalList;
    NiTPointerList<BSOcclusionShape*> OccluderList;
};

class BSCullingProcess {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual bool TestBaseVisibility(BSPortal* apPortal);
    void* pad08;
    void* pad10;
    NiCamera* m_pkCamera;
    char pad20[0x150 - 0x20];
    BSPortalGraphEntry* pPortalGraphEntry;
};

class ShadowSceneNode {
public:
    char pad00[0x238];
    BSPortalGraph* pBSPortalGraph;
    void UpdateRoomAndPortalVisibility(BSMultiBoundRoom* apRoom, BSCullingProcess* apCullProc, const NiFrustumPlanes& apPlanes, bool abFirstRoom, bool abSimple);
};

// src: PC_PDB_2019 0x142811e30
void ShadowSceneNode::UpdateRoomAndPortalVisibility(BSMultiBoundRoom* apRoom, BSCullingProcess* apCullProc, const NiFrustumPlanes& apPlanes, bool abFirstRoom, bool abSimple)
{
    MemoryContext context(30);
    BSScrapArray<BSPortal*> lportalStack;
    BSScrapArray<BSMultiBoundRoom*> lroomQueue;
    NiCamera* pCamera = apCullProc->m_pkCamera;
    BSPortalGraphEntry* pEntry = apCullProc->pPortalGraphEntry;
    if (abFirstRoom)
        pEntry->bExteriorVisible = false;
    BSCompoundFrustum* pExterior = &pEntry->QBCompoundFrustum;
    FUN_141cf12c0(pExterior, pCamera);
    bool& bfirstocc = abFirstRoom;
    if (!apRoom) {
        if (!abSimple) {
            BSPortalGraph* pGraph = pBSPortalGraph;
            if (!pGraph->QOccluderList.IsEmpty()) {
                bfirstocc = true;
                NiTListItem<BSOcclusionShape*>* pos = pGraph->QOccluderList.GetHeadPos();
                while (pos) {
                    BSOcclusionShape* pShape = pGraph->QOccluderList.GetNext(pos);
                    if (pShape)
                        FUN_141cf1660(pExterior, pShape, apPlanes, bfirstocc);
                }
                if (!bfirstocc)
                    FUN_141cf13f0(pExterior);
            }
        }
        lroomQueue.PushDefault();
    } else {
        BSCompoundFrustum* pFrustum = FUN_141cf0930();
        FUN_141cf12c0(pFrustum, pCamera);
        bfirstocc = true;
        if (!abSimple && !apRoom->OccluderList.IsEmpty()) {
            NiTListItem<BSOcclusionShape*>* pos = apRoom->OccluderList.GetHeadPos();
            while (pos) {
                BSOcclusionShape* pShape = apRoom->OccluderList.GetNext(pos);
                if (pShape)
                    FUN_141cf1660(pFrustum, pShape, apPlanes, bfirstocc);
            }
            if (!bfirstocc)
                FUN_141cf13f0(pFrustum);
        }
        FUN_141cbc1f0(pEntry, apRoom, pFrustum);
        lroomQueue.Push(apRoom);
    }
    while (lroomQueue.size) {
        BSMultiBoundRoom* pRoom = lroomQueue[0];
        lroomQueue.RemoveFirst();
        NiTPointerList<BSPortal*>* pPortals;
        BSCompoundFrustum* pRoomFrustum;
        if (pRoom) {
            FUN_141cbbf10(pEntry, pRoom);
            pPortals = &pRoom->PortalList;
            pRoomFrustum = FUN_141cbc2b0(pEntry, pRoom);
        } else {
            pEntry->bExteriorVisible = true;
            pRoomFrustum = pExterior;
            pPortals = &pBSPortalGraph->QPortalList;
        }
        FUN_141cf28f0(pRoomFrustum);
        NiTListItem<BSPortal*>* portalPos = pPortals->GetHeadPos();
        while (portalPos) {
            BSPortal* pPortal = pPortals->GetNext(portalPos);
            if (!pPortal)
                continue;
            if (FUN_141cbc2b0(pEntry, pPortal->pKey))
                continue;
            if (!pRoomFrustum->bPrethreaded && !apCullProc->TestBaseVisibility(pPortal))
                continue;
            if (!abSimple && !FUN_141cf1040(pRoomFrustum, (BSOcclusionPlane*)pPortal))
                continue;
            BSMultiBoundRoom* pOther = pPortal->pRooms[0];
            if (pOther == pRoom) {
                pOther = pPortal->pRooms[1];
                if (pOther == pRoom)
                    continue;
            }
            if (pOther != apRoom) {
                lroomQueue.Add(pOther);
                if (abSimple) {
                    if (pOther && !FUN_141cbc2b0(pEntry, pOther))
                        FUN_141cbc1f0(pEntry, pOther, FUN_141cf0930());
                } else if (pOther) {
                    BSCompoundFrustum* pFrustum = FUN_141cbc2b0(pEntry, pOther);
                    if (pFrustum && pFrustum->iFreeOp) {
                        FUN_141cf22a0(pFrustum);
                        if (pRoomFrustum->iFreeOp || !pOther->OccluderList.IsEmpty()) {
                            FUN_141cf1340(pFrustum);
                            if (pRoomFrustum->iFreeOp)
                                FUN_141cf1ee0(pFrustum, pRoomFrustum);
                        }
                        FUN_141cf1450(pFrustum, pPortal, false);
                        NiTListItem<BSOcclusionShape*>* pos = pOther->OccluderList.GetHeadPos();
                        while (pos)
                            FUN_141cf15a0(pFrustum, pOther->OccluderList.GetNext(pos), pRoomFrustum);
                        FUN_141cf13f0(pFrustum);
                        if (pRoomFrustum->iFreeOp || !pOther->OccluderList.IsEmpty())
                            FUN_141cf13f0(pFrustum);
                    } else {
                        if (!pFrustum)
                            pFrustum = FUN_141cf0930();
                        FUN_141cf12c0(pFrustum, pCamera);
                        BSCompoundFrustum* pSavedFrustum = pRoomFrustum;
                        if (pRoomFrustum->iFreeOp > 25)
                            pRoomFrustum = 0;
                        if ((pRoomFrustum && pRoomFrustum->iFreeOp) || !pOther->OccluderList.IsEmpty()) {
                            FUN_141cf1340(pFrustum);
                            if (pRoomFrustum && pRoomFrustum->iFreeOp) {
                                FUN_141cf0e40(&DAT_146722320);
                                FUN_141cf24c0(&DAT_146722320, pRoomFrustum, pPortal);
                                FUN_141cf1ee0(pFrustum, &DAT_146722320);
                            }
                        }
                        FUN_141cf1450(pFrustum, pPortal, false);
                        NiTListItem<BSOcclusionShape*>* pos = pOther->OccluderList.GetHeadPos();
                        while (pos)
                            FUN_141cf15a0(pFrustum, pOther->OccluderList.GetNext(pos), pRoomFrustum);
                        if ((pRoomFrustum && pRoomFrustum->iFreeOp) || !pOther->OccluderList.IsEmpty()) {
                            if (pFrustum->iFreeOp == 1)
                                FUN_141cf12c0(pFrustum, pCamera);
                            else
                                FUN_141cf13f0(pFrustum);
                        }
                        if (!pRoomFrustum || pRoomFrustum->bPrethreaded || (!pRoomFrustum->iFreeOp && pPortal->AllOutside()))
                            pFrustum->bPrethreaded = true;
                        pRoomFrustum = pSavedFrustum;
                        if (!FUN_141cbc2b0(pEntry, pOther))
                            FUN_141cbc1f0(pEntry, pOther, pFrustum);
                    }
                } else {
                    BSPortalGraph* pGraph = pBSPortalGraph;
                    if (!pExterior->iFreeOp) {
                        if (pRoomFrustum->iFreeOp || !pGraph->QOccluderList.IsEmpty()) {
                            FUN_141cf1340(pExterior);
                            if (pRoomFrustum->iFreeOp) {
                                FUN_141cf0e40(&DAT_146722320);
                                FUN_141cf24c0(&DAT_146722320, pRoomFrustum, pPortal);
                                FUN_141cf1ee0(pExterior, &DAT_146722320);
                            }
                        }
                        FUN_141cf1450(pExterior, pPortal, false);
                        NiTListItem<BSOcclusionShape*>* pos = pGraph->QOccluderList.GetHeadPos();
                        while (pos)
                            FUN_141cf15a0(pExterior, pGraph->QOccluderList.GetNext(pos), pRoomFrustum);
                        if (pRoomFrustum->iFreeOp || !pGraph->QOccluderList.IsEmpty())
                            FUN_141cf13f0(pExterior);
                        if (!pRoomFrustum->iFreeOp && pPortal->AllOutside())
                            pExterior->bPrethreaded = true;
                    } else {
                        FUN_141cf22a0(pExterior);
                        if (pRoomFrustum->iFreeOp || !pGraph->QOccluderList.IsEmpty()) {
                            FUN_141cf1340(pExterior);
                            if (pRoomFrustum->iFreeOp)
                                FUN_141cf1ee0(pExterior, pRoomFrustum);
                        }
                        FUN_141cf1450(pExterior, pPortal, false);
                        NiTListItem<BSOcclusionShape*>* pos = pGraph->QOccluderList.GetHeadPos();
                        while (pos)
                            FUN_141cf15a0(pExterior, pGraph->QOccluderList.GetNext(pos), pRoomFrustum);
                        FUN_141cf13f0(pExterior);
                        if (pRoomFrustum->iFreeOp || !pGraph->QOccluderList.IsEmpty())
                            FUN_141cf13f0(pExterior);
                    }
                }
            }
            FUN_141cbc1f0(pEntry, pPortal->pKey, FUN_141cf0930());
        }
    }
}
}   // namespace f4m_142811e30
