// src/f4staging/f4blk_1427b0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include <utility>
#include <xmmintrin.h>

// @f4 0x1427b1e90
namespace f4m_1427b1e90 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// `anonymous namespace'::GatherVisible3D_Recursive<Umbra::OcclusionBuffer,BSTArray<BSPreCulledObjects::ObjectRecord,BSTArrayHeapAllocator>,BSTArray<Umbra::Vector3,BSTArrayHeapAllocator> >  // src: PDB 1.10.155


class NiCamera;

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(*this, pt)); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
};

// src: PDB 1.10.155 (members)
class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Owner>
class NiTFlags
{
public:
    T Flags;
};

template <class T, class Interface>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    unsigned int GetEffectiveSize() const { return m_usESize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTNewInterface
{
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

class NiAVObject;
class NiNode;
class BSFadeNode;
class BSMultiBoundNode;

class NiObject : public NiRefObject
{
public:
    virtual void unknown010();
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void unknown028();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
};

class NiAVObject : public NiObject
{
public:
    bool GetAppCulled() const { return (m_uFlags.Flags & 1) != 0; }
    bool QTopFadeNode() const { return ((m_uFlags.Flags >> 14) & 1) != 0; }
    bool QScenegraphChange() const { return ((m_uFlags.Flags >> 29) & 1) != 0; }

    uint8_t unknown010[0xA0];
    NiBound m_kWorldBound;
    uint8_t unknown0c0[0x48];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    uint8_t unknown11c[0x4];
};

class BSGeometry : public NiAVObject
{
};

class NiNode : public NiAVObject
{
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    unsigned int GetChildCount() const { return m_kChildren.GetEffectiveSize(); }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint8_t unknown138[0x8];
};

// A BSTArray over the shared base types: its iterator and the members this function uses.
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

    const T* pCurrent;
};

template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase::QEmpty (src: PDB 1.10.155), declared here because the shared BSTArrayBase does not declare it
    bool QEmpty() const { return this->size == 0; }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T*>(this->data)); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T*>(this->data) + this->size); }

    unsigned int Add(const T& aValue);
    unsigned int Add(T&& amValue)
    {
        BSTArrayAllocatorFunctor<BlockAllocator> functor(this);
        const unsigned int uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(std::move(amValue));
        return uiIndex;
    }
};

class BSFadeNode : public NiNode
{
public:
    struct FlattenedGeometryData
    {
        NiBound kBound;
        NiPointer<BSGeometry> spGeometry;
        unsigned int uiFlags;
    };

    const BSTArray<FlattenedGeometryData, BSTArrayHeapAllocator>& QGeomArray() { return kGeomArray; }
    void OnVisible(const NiCamera& aCamera, bool abLockLightAdd);
    void OnVisibleFadeInOnly();
    bool UpdateGeomArray(unsigned int aRenderObjects);

    uint8_t unknown140[0x28];
    BSTArray<FlattenedGeometryData, BSTArrayHeapAllocator> kGeomArray;
    uint8_t unknown180[0x20];
    float fCurrentFade;
};

class BSMultiBoundShape : public NiObject
{
public:
    enum BSMBShapeType
    {
        BS_SHAPE_INVALID = 0,
        BS_SHAPE_AABB = 1
    };

    virtual BSMBShapeType QType() const = 0;

    int kCullResult;
};

class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    NiPoint3A Center;
    NiPoint3A HalfExtents;
};

class BSMultiBound : public NiObject
{
public:
    unsigned int uiBoundFrameCount;
    NiPointer<BSMultiBoundShape> spShape;
};

class BSMultiBoundNode : public NiNode
{
public:
    NiPointer<BSMultiBound> spMultiBound;
};

namespace Umbra
{
    class Vector3
    {
    public:
        float v[3];
    };

    // src: PDB 1.10.155 (the enumeration and its values)
    class OcclusionBuffer
    {
    public:
        enum VisibilityTestResult
        {
            OCCLUDED = 0,
            VISIBLE = 1,
            FULLY_VISIBLE = 3
        };

        VisibilityTestResult FUN_1428b8ba0(const Vector3&, const Vector3&, unsigned int, float*) const;   // Umbra::OcclusionBuffer::testAABBVisibility (src: PDB 1.10.155)
    };
}

namespace BSPreCulledObjects
{
    struct ObjectRecord
    {
        NiAVObject* pObj;
        unsigned int Flags;
    };
}

// The lambda's closure: its captures, all by reference, in the compiler's order (src: PDB 1.10.155, the closure type);
// the struct's name is ours.
struct GatherGeometryClosure
{
    // <lambda_bc444eb2347b2f877a69513b65529770>::operator() (src: PDB 1.10.155)
    bool FUN_1427b0ce0(const BSFadeNode::FlattenedGeometryData& rdata) const;

    Umbra::Vector3& umbraAABBMin;
    Umbra::Vector3& umbraAABBMax;
    const Umbra::OcclusionBuffer*& apUmbraObject;
    BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>*& apOUTVisibleObjects;
    BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>*& apOUTDynamicObjectBoundsA;
    bool& isVisible;
};

// `anonymous namespace'::GatherVisible3D_Recursive<Umbra::OcclusionBuffer,BSTArray<BSPreCulledObjects::ObjectRecord,
// BSTArrayHeapAllocator>,BSTArray<Umbra::Vector3,BSTArrayHeapAllocator> >  (src: PDB 1.10.155)
bool FUN_1427b1e90(const NiCamera* apCamera, NiAVObject* const ap3D, const Umbra::OcclusionBuffer* apUmbraObject, const bool abUpdateFadeNodes,
                   BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>* apOUTVisibleObjects,
                   BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>* apOUTDynamicObjectBoundsA)
{
    bool isVisible = false;
    if (!ap3D->GetAppCulled() && ap3D->m_kWorldBound.m_fRadius > 0.0f)
    {
        Umbra::Vector3 umbraAABBMin = { 0.0f, 0.0f, 0.0f };
        Umbra::Vector3 umbraAABBMax = { 0.0f, 0.0f, 0.0f };
        BSMultiBoundNode* multiBoundNode = ap3D->IsMultiBoundNode();
        if (multiBoundNode && multiBoundNode->spMultiBound && multiBoundNode->spMultiBound->spShape
            && multiBoundNode->spMultiBound->spShape->QType() == BSMultiBoundShape::BS_SHAPE_AABB)
        {
            const BSMultiBoundAABB* aabb = static_cast<const BSMultiBoundAABB*>(static_cast<BSMultiBoundShape*>(multiBoundNode->spMultiBound->spShape));
            const NiPoint3A minPoint = aabb->Center - aabb->HalfExtents;
            umbraAABBMin.v[0] = minPoint.x;
            umbraAABBMin.v[1] = minPoint.y;
            umbraAABBMin.v[2] = minPoint.z;
            const NiPoint3A maxPoint = aabb->Center + aabb->HalfExtents;
            umbraAABBMax.v[0] = maxPoint.x;
            umbraAABBMax.v[1] = maxPoint.y;
            umbraAABBMax.v[2] = maxPoint.z;
        }
        else
        {
            const NiBound& bound = ap3D->m_kWorldBound;
            const float fRadius = bound.m_fRadius;
            umbraAABBMin.v[0] = bound.m_kCenter.x - fRadius;
            umbraAABBMin.v[1] = bound.m_kCenter.y - fRadius;
            umbraAABBMin.v[2] = bound.m_kCenter.z - fRadius;
            umbraAABBMax.v[0] = bound.m_kCenter.x + fRadius;
            umbraAABBMax.v[1] = bound.m_kCenter.y + fRadius;
            umbraAABBMax.v[2] = bound.m_kCenter.z + fRadius;
        }

        if (apUmbraObject->FUN_1428b8ba0(umbraAABBMin, umbraAABBMax, 0, 0) != Umbra::OcclusionBuffer::OCCLUDED)
        {
            BSFadeNode* fadeNode = ap3D->QTopFadeNode() ? ap3D->IsFadeNode() : 0;
            if (fadeNode)
            {
                if (abUpdateFadeNodes)
                    fadeNode->OnVisible(*apCamera, false);
                else
                    fadeNode->OnVisibleFadeInOnly();
                if (fadeNode->fCurrentFade > 0.0f && fadeNode->fFadeAmount > 0.0f)
                {
                    if (fadeNode->QScenegraphChange())
                        fadeNode->UpdateGeomArray(0xFFFFFFFF);
                    const BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>& geomArray = fadeNode->QGeomArray();
                    GatherGeometryClosure gatherGeometry = { umbraAABBMin, umbraAABBMax, apUmbraObject, apOUTVisibleObjects,
                                                            apOUTDynamicObjectBoundsA, isVisible };
                    for (const BSFadeNode::FlattenedGeometryData& rdata : geomArray)
                    {
                        if (!gatherGeometry.FUN_1427b0ce0(rdata))
                            break;
                    }
                }
            }
            else
            {
                NiNode* node = ap3D->IsNode();
                if (node && node->GetChildCount())
                {
                    const int childCount = node->GetArrayCount();
                    for (int i = 0; i < childCount; ++i)
                    {
                        NiAVObject* child = node->m_kChildren.GetAt(i);
                        if (child)
                        {
                            const bool childVisible = FUN_1427b1e90(apCamera, child, apUmbraObject, abUpdateFadeNodes, apOUTVisibleObjects,
                                                                    apOUTDynamicObjectBoundsA);
                            isVisible = isVisible || childVisible;
                        }
                    }
                }
                else
                {
                    BSPreCulledObjects::ObjectRecord newRecord;
                    newRecord.pObj = ap3D;
                    newRecord.Flags = 0;
                    apOUTVisibleObjects->Add(std::move(newRecord));
                    if (apOUTDynamicObjectBoundsA)
                    {
                        apOUTDynamicObjectBoundsA->Add(umbraAABBMin);
                        apOUTDynamicObjectBoundsA->Add(umbraAABBMax);
                    }
                    isVisible = true;
                }
            }
        }
    }
    return isVisible;
}
}   // namespace f4m_1427b1e90
