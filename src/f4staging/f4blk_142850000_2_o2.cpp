// src/f4staging/f4blk_142850000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "NiMatrix3.h"
#include "NiPoint3A.h"
#include <new>

// @f4 0x142852520
namespace f4m_142852520 {
void FUN_142852520(int64_t argument1)
{
  int64_t *value1;
  uint32_t value2;
  bool value3;
  uint32_t kind;
  uint32_t elementKind;

  value3 = false;
  if (*(int64_t *)(argument1 + 0x10) != 0) {
    kind = *(uint32_t *)(*(int64_t *)(argument1 + 0x10) + 0xc) & 0x70000000;
    value3 = (kind == 0x30000000) || (kind == 0x40000000);
  }
  value2 = 1;
  value1 = (int64_t *)(argument1 + 0x18);
  do {
    if (!value3) {
      return;
    }
    if ((*value1 == 0) ||
        (((elementKind = *(uint32_t *)(*value1 + 0xc) & 0x70000000),
          ((elementKind == 0x30000000) || (elementKind == 0x40000000))))) {
      value3 = true;
    }
    else {
      value3 = false;
    }
    value2 = value2 + 1;
    value1 = value1 + 1;
  } while (value2 < 10);
  return;
}
}   // namespace f4m_142852520

// @f4 0x1428527c0
namespace f4m_1428527c0 {
class NiAVObject;
class NiCamera;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class BSMultiBoundShape : public NiRefObject
{
public:
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void vf68();
    virtual void vf70();
    virtual void vf78();
    virtual void vf80();
    virtual void vf88();
    virtual void vf90();
    virtual void vf98();
    virtual void vfa0();
    virtual void vfa8();
    virtual void vfb0();
    virtual void vfb8();
    virtual void vfc0();
    virtual void vfc8();
    virtual void vfd0();
    virtual void vfd8();
    virtual void vfe0();
    virtual void vfe8();
    virtual void vff0();
    virtual void vff8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual bool IntersectsCamera(NiCamera* pCamera);

    enum BSMBCullResult
    {
        BSMB_CULL_UNKNOWN = 0,
        BSMB_CULL_VISIBLE = 1,
    };

    BSMBCullResult kCullResult;
};

class BSMultiBound : public NiRefObject
{
public:
    unsigned int uiBoundFrameCount;
    BSMultiBoundShape* spShape;
};

namespace BSDeferredDecal
{
    class BSDFDecal : public NiRefObject
    {
    public:
        unsigned char hTextureHandles[0x50];
        NiAVObject* spDynamicObject;
        BSMultiBound* pMultibound;
        NiMatrix3 kProjection;
        NiPoint3A kOrigin;
        float fDecalWidth;
        float fDecalHeight;
        float fDecalDepth;
        float fParallaxOcclusionScale;
        float fAlpha;
        unsigned short uiStencilRef;
        unsigned char ucSubTex;
        unsigned char maxParralaxOcclusionSteps;
        bool bMultiplicative;
        bool bUseGBufferNormals;
        bool bIsFirstInstance;
        bool bIntersectFrustrum;
        bool bParallaxOcclusionShadows;
    };
}

namespace DrawWorld
{
    int DecalSortCompare(BSDeferredDecal::BSDFDecal* apLeft, BSDeferredDecal::BSDFDecal* apRight);
}

bool FUN_142852520(BSDeferredDecal::BSDFDecal* apDecal);   // DrawWorld::DecalHasAllRequiredTextures

template <class T, class Compare, class Allocator, class Key>
uint32_t FindFirstGreaterThanSorted(const BSTArray<T, Allocator>& kArray, const Key& kKey, Compare& kCompare);

template <class T, class Allocator, class Compare>
__forceinline uint32_t InsertSorted(BSTArray<T, Allocator>& kArray, const T& kKey, T kItem, Compare& kCompare)
{
    uint32_t uiIndex = FindFirstGreaterThanSorted(kArray, kKey, kCompare);
    if (uiIndex == 0xFFFFFFFF)
    {
        uiIndex = kArray.AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(&kArray), kArray.QAllocSize(), sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(kArray.QBuffer()) + uiIndex) T(kItem);
    }
    else if (kArray.InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(&kArray), kArray.QBuffer(), kArray.QAllocSize(), uiIndex, sizeof(T)))
    {
        new (static_cast<T*>(kArray.QBuffer()) + uiIndex) T(kItem);
    }
    return uiIndex;
}

struct VisibleGeometryTraverser
{
    bool* pVisible;
};

void FUN_142858360(NiAVObject* apRoot, VisibleGeometryTraverser& kTraverser);   // BSVisit::TraverseScenegraphGeometries<lambda>

struct DecalVisibilityClosure
{
    NiCamera* pCamera;
    BSTArray<BSDeferredDecal::BSDFDecal*, BSScrapArrayAllocator>* pDecals;
    uint32_t* pVisibleCount;
};

// <lambda_013b46da927b473b7e31c8b1de839da0>::operator() in DrawWorld.cpp
BSContainer::ForEachResult FUN_1428527c0(DecalVisibilityClosure* apClosure, BSDeferredDecal::BSDFDecal* apDecal)
{
    BSDeferredDecal::BSDFDecal* pDecal = apDecal;
    bool bvisible;
    if (FUN_142852520(pDecal))
    {
        bvisible = false;
        if (pDecal->pMultibound)
        {
            bvisible = pDecal->pMultibound->spShape->kCullResult == BSMultiBoundShape::BSMB_CULL_VISIBLE;
        }
        else if (pDecal->spDynamicObject)
        {
            VisibleGeometryTraverser traverser = { &bvisible };
            FUN_142858360(pDecal->spDynamicObject, traverser);
        }

        if (bvisible)
        {
            if (pDecal->pMultibound)
                pDecal->bIntersectFrustrum = pDecal->pMultibound->spShape->IntersectsCamera(apClosure->pCamera);

            uint32_t uiIndex = InsertSorted(*apClosure->pDecals, apDecal, pDecal, DrawWorld::DecalSortCompare);

            BSDeferredDecal::BSDFDecal* pPrev;
            if (uiIndex == 0 || (pPrev = static_cast<BSDeferredDecal::BSDFDecal**>(apClosure->pDecals->QBuffer())[uiIndex - 1], DrawWorld::DecalSortCompare(pPrev, pDecal)))
            {
                pDecal->bIsFirstInstance = true;
                ++*apClosure->pVisibleCount;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_1428527c0
