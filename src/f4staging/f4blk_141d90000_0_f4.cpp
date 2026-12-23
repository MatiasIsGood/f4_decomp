// src/f4staging/f4blk_141d90000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x141d90260
namespace f4m_141d90260 {
class hknpBSWorld;
class bhkPhysicsSystem;
struct hknpConstraintCinfo;

// src: PDB 1.10.155 (struct BSContainer and its ForEachResult enumerators)
struct BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
};

// src: PDB 1.10.155 (struct hknpBodyId, its base hkHandle and the discriminant type)
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (class hkpConstraintData, from the member type of hknpConstraintCinfo)
class hkpConstraintData;

// src: PDB 1.10.155 (struct hknpConstraintCinfo, its members at their offsets and the size)
struct hknpConstraintCinfo
{
    hkRefPtr<hkpConstraintData> m_constraintData;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned char unknown010[8];
};

// src: PDB 1.10.155 (class bhkPhysicsSystem and the size; the two constraint accessors have no shared-map name)
class bhkPhysicsSystem
{
public:
    unsigned int FUN_141d84050() const; // bhkPhysicsSystem::GetNumConstraintCinfo
    const hknpConstraintCinfo& FUN_141d84010(unsigned int auiConstraintIdx) const; // bhkPhysicsSystem::GetConstraintCinfo

    unsigned char unknown000[0x28];
};

// src: PDB 1.10.155 (class NiPointer over its object pointer)
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (class bhkNPCollisionObject, spSystem, uiSystemBodyIdx, the size and Getbhk)
class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBSWorld* apWorld, const hknpBodyId& aBodyId);

    unsigned int QSystemBodyIdx() const { return uiSystemBodyIdx; }

    unsigned char unknown000[0x20];
    NiPointer<bhkPhysicsSystem> spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PDB 1.10.155 (struct BSTObjectArenaScrapAllocBase, pScrapHeap and the size)
class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();

    void* pScrapHeap;
};

// src: PDB 1.10.155 (struct BSTObjectArenaScrapAlloc, its base and Allocate)
struct BSTObjectArenaScrapAlloc : private BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int auiSize) const;
};

template <class TMapKey, class TMapValue, class TEntry, class TAllocator, unsigned int NodeSizeParam, unsigned int NodeOrderParam>
class BSTBTreePolicy;

// src: PDB 1.10.155 (struct BSTHashMapTraits, its dependent types and the size)
template <class TMapKey, class TMapValue, class TPolicy>
struct BSTHashMapTraits
{
    typedef TMapKey KeyType;
    typedef TMapValue ValueType;
    typedef TPolicy PolicyType;
};

// src: PDB 1.10.155 (class BSTBTreePolicy, its base, members at their offsets, the nested Node, the constructor, SetAtImpl, QSizeImpl and QContainsKeyImpl)
template <class TMapKey, class TMapValue, class TEntry, class TAllocator, unsigned int NodeSizeParam, unsigned int NodeOrderParam>
class BSTBTreePolicy : protected TAllocator
{
public:
    struct Node
    {
        TEntry Entries[8];
        Node* pNodes[9];
        unsigned int uiUsedEntries;
    };

    BSTBTreePolicy()
    {
        uiActiveEntry = 0;
        uiAllocatedSize = 8;
        pRoot = 0;
        pAvailNodes = 0;
        Node* pNewNode = static_cast<Node*>(Allocate(NodeSizeParam));
        pNewNode->uiUsedEntries = 0;
        pNewNode->pNodes[0] = 0;
        pRoot = pNewNode;
    }

    typedef TEntry EntryType;

    ~BSTBTreePolicy();
    bool SetAtImpl(const TMapKey& arKey, const TMapValue& arValue);
    unsigned int QSizeImpl() const { return uiActiveEntry; }

    bool QContainsKeyImpl(const TMapKey& arKey) const
    {
        if (!pRoot)
            return false;

        const Node* pNode = pRoot;
        do
        {
            unsigned int uiUsedEntries = pNode->uiUsedEntries;
            unsigned int uiLo = 0;
            unsigned int uiHi = uiUsedEntries;
            while (uiLo < uiHi)
            {
                unsigned int uiMid = (uiLo + uiHi) / 2;
                if (arKey <= pNode->Entries[uiMid].Elem)
                    uiHi = uiMid;
                else
                    uiLo = uiMid + 1;
            }
            if (uiHi < uiUsedEntries && pNode->Entries[uiHi].Elem == arKey)
                return true;
            pNode = pNode->pNodes[uiHi];
        } while (pNode);
        return false;
    }

    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

// src: PDB 1.10.155 (class BSTHashMapBase, its bases, QContainsKey, SetAt, QSize and ForEach)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::PolicyType
{
public:
    typedef typename TTraits::PolicyType PolicyType;
    typedef typename PolicyType::Node Node;

    BSTHashMapBase() {}

    bool QContainsKey(const typename TTraits::KeyType& arKey) const { return this->QContainsKeyImpl(arKey); }
    bool SetAt(const typename TTraits::KeyType& arKey, const typename TTraits::ValueType& arValue) { return this->SetAtImpl(arKey, arValue); }
    unsigned int QSize() const { return this->QSizeImpl(); }

    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor) const;
};

// src: PDB 1.10.155 (class BSTBTree, its base BSTHashMapBase)
template <class TMapKey, class TMapValue, class TEntry, class TAllocator, unsigned int NodeSizeParam, unsigned int NodeOrderParam>
class BSTBTree : public BSTHashMapBase<BSTHashMapTraits<TMapKey, TMapValue, BSTBTreePolicy<TMapKey, TMapValue, TEntry, TAllocator, NodeSizeParam, NodeOrderParam> > >
{
public:
    BSTBTree() {}
};

// The lambda of GatherConstrainedSystemBodiesHelper, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
struct Lambda_141d905c0
{
    hkArray<hknpBodyId, hkContainerHeapAllocator>& arConstrainedBodiesA;
    bhkPhysicsSystem* pphysicsSystem;
    const hknpBodyId aBodyId;

    BSContainer::ForEachResult operator()(unsigned int auiSystemBodyIdx) const;
};

// src: PDB 1.10.155 (class BSTScrapSet, the nested Entry and SetForEachConstShimFunctor, Map, the constructor, GetIsElement, AddElement, AddElementUnique and ForEach)
template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        T Elem;

        const T& QKey() const { return Elem; }
        const T& QValue() const { return Elem; }
    };

    template <class TFunctor>
    class SetForEachConstShimFunctor
    {
    public:
        SetForEachConstShimFunctor(const TFunctor& arFunctor) : rFunctor(arFunctor) {}

        BSContainer::ForEachResult operator()(const T& arKey, const T& arValue) const
        {
            return rFunctor(arKey);
        }

        const TFunctor& rFunctor;
    };

    BSTScrapSet() {}

    unsigned int QSize() const { return Map.QSize(); }
    bool GetIsElement(const T& arElem) const { return Map.QContainsKey(arElem); }
    bool AddElement(const T& arElem) { return Map.SetAt(arElem, arElem); }

    bool AddElementUnique(const T& arElem)
    {
        if (GetIsElement(arElem))
            return false;
        AddElement(arElem);
        return true;
    }

    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor) const
    {
        Map.ForEach(SetForEachConstShimFunctor<TFunctor>(arFunctor));
    }

    BSTBTree<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Map;
};

BSContainer::ForEachResult FUN_141d91140(const BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node* apNode, const BSTScrapSet<unsigned int>::SetForEachConstShimFunctor<Lambda_141d905c0>& arFunctor); // BSTBTreePolicy<...>::IterateNode<...>

template <class TTraits>
template <class TFunctor>
void BSTHashMapBase<TTraits>::ForEach(const TFunctor& arFunctor) const
{
    typedef typename TTraits::PolicyType PolicyType;
    typedef typename PolicyType::Node Node;

    if (QSize() > 1)
    {
        const Node* pRootNode = this->pRoot;
        if (pRootNode)
        {
            unsigned int uiUsedEntries = pRootNode->uiUsedEntries;
            if (uiUsedEntries != 0)
            {
                const typename PolicyType::EntryType* pEntry = pRootNode->Entries;
                Node* const* pNodes = pRootNode->pNodes;
                do
                {
                    if (*pNodes && FUN_141d91140(*pNodes, arFunctor) != BSContainer::Continue)
                        return;
                    if (arFunctor(pEntry->QKey(), pEntry->QValue()) != BSContainer::Continue)
                        return;
                    ++pEntry;
                    ++pNodes;
                    --uiUsedEntries;
                } while (uiUsedEntries != 0);

                if (*pNodes)
                    FUN_141d91140(*pNodes, arFunctor);
            }
        }
    }
}

namespace
{
    // src: PC_PDB_2019 0x141d90260
    void GatherConstrainedSystemBodiesHelper(const hknpBSWorld& arWorld, hknpBodyId aBodyId, hkArray<hknpBodyId, hkContainerHeapAllocator>& arConstrainedBodiesA)
    {
        bhkNPCollisionObject* pNPCollisionObject = bhkNPCollisionObject::Getbhk(&arWorld, aBodyId);
        if (!pNPCollisionObject)
            return;
        bhkPhysicsSystem* pPhysicsSystem = pNPCollisionObject->spSystem.m_pObject;
        if (!pPhysicsSystem)
            return;

        BSTScrapSet<unsigned int> bodyIdxSet;
        unsigned int uiNumConstraints = pPhysicsSystem->FUN_141d84050();
        bodyIdxSet.AddElement(pNPCollisionObject->QSystemBodyIdx());

        bool bChanged;
        do
        {
            bChanged = false;
            for (unsigned int uiConstraint = 0; uiConstraint < uiNumConstraints; ++uiConstraint)
            {
                const hknpConstraintCinfo& arCinfo = pPhysicsSystem->FUN_141d84010(uiConstraint);
                if (bodyIdxSet.GetIsElement(arCinfo.m_bodyA.value()) && arCinfo.m_bodyB.value() != 0x7fffffff && !bodyIdxSet.GetIsElement(arCinfo.m_bodyB.value()))
                {
                    bodyIdxSet.AddElement(arCinfo.m_bodyB.value());
                    bChanged = true;
                }
                else if (bodyIdxSet.GetIsElement(arCinfo.m_bodyB.value()) && arCinfo.m_bodyA.value() != 0x7fffffff && !bodyIdxSet.GetIsElement(arCinfo.m_bodyA.value()))
                {
                    bodyIdxSet.AddElement(arCinfo.m_bodyA.value());
                    bChanged = true;
                }
            }
        } while (bChanged);

        if (bodyIdxSet.QSize() > 1)
        {
            Lambda_141d905c0 lambda = { arConstrainedBodiesA, pPhysicsSystem, aBodyId };
            bodyIdxSet.ForEach(lambda);
        }
    }
}
}   // namespace f4m_141d90260

// @f4 0x141d90840
namespace f4m_141d90840 {
// src: PC_PDB_2019 0x141d90840

namespace DirectX
{
    struct XMVECTORI32
    {
        union
        {
            hkInt32 i[4];
            __m128 v;
        };
    };
    struct XMVECTORF32
    {
        union
        {
            float f[4];
            __m128 v;
        };
    };
    extern const XMVECTORI32 g_XMMask3;
    extern const XMVECTORF32 g_XMIdentityR3;

    __forceinline __m128 XMVectorAndInt(__m128 V1, __m128 V2) { return _mm_and_ps(V1, V2); }
    __forceinline __m128 XMVectorOrInt(__m128 V1, __m128 V2)
    {
        __m128i V = _mm_or_si128(_mm_castps_si128(V1), _mm_castps_si128(V2));
        return reinterpret_cast<__m128 *>(&V)[0];
    }
    __forceinline __m128 XMVectorMultiply(__m128 V1, __m128 V2) { return _mm_mul_ps(V1, V2); }
}

extern __m128 DAT_146543dd0;   // vBS2HkScaleSC
extern float DAT_146542c2c;    // hard keyframe time step

extern __declspec(thread) bool DAT_146a8d539;

class __declspec(align(16)) NiMatrix3
{
public:
    NiMatrix3() {}
    NiMatrix3(const NiMatrix3& arSrc)
    {
        _mm_store_ps(entry[0], _mm_load_ps(arSrc.entry[0]));
        _mm_store_ps(entry[1], _mm_load_ps(arSrc.entry[1]));
        _mm_store_ps(entry[2], _mm_load_ps(arSrc.entry[2]));
    }
    float entry[3][4];
};

class __declspec(align(16)) NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}
    NiTransform(const NiTransform& arSrc) : m_Rotate(arSrc.m_Rotate), m_fScale(1.0f)
    {
        _mm_store_ps(&m_Translate.x, _mm_load_ps(&arSrc.m_Translate.x));
    }

    NiTransform operator*(const NiTransform& arXform) const;

    NiMatrix3 m_Rotate;      // 00
    NiPoint3 m_Translate;    // 30
    float m_fScale;          // 3C
};

class NiNode;

class NiObject : public NiRefObject
{
public:
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual NiNode* IsNode();   // +0x20
};

class NiObjectNET : public NiObject
{
public:
    hkUint8 m_pad10[0x28 - 0x10];
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;                  // 28
    NiTransform m_kLocal;                // 30
    NiTransform m_kWorld;                // 70
    hkUint8 m_padB0[0x108 - 0xb0];
    hkUint64 m_uFlags;                   // 108
    bool GetBit45() const { return (m_uFlags >> 45) & 1; }
    hkUint8 m_pad110[0x120 - 0x110];
};

class NiNode : public NiAVObject
{
public:
    hkUint8 m_pad120[0x128 - 0x120];
    NiAVObject** m_pChildren;            // 128
    hkUint16 m_usCapacity;               // 130
    hkUint16 m_usSize;                   // 132
};

class hknpBSWorld
{
public:
    void FUN_141d6d890();   // markForWrite
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead
};

class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    bhkAutoWorldMark(hknpBSWorld* apWorld, MarkType aeMark) : pWorld(apWorld), eMark(aeMark)
    {
        if (!DAT_146a8d539)
        {
            if (pWorld)
                Mark();
        }
        else
        {
            pWorld = 0;
            eMark = kNone;
        }
    }

    ~bhkAutoWorldMark()
    {
        if (pWorld)
            Unmark();
    }

    bhkAutoWorldMark& operator=(bhkAutoWorldMark&& arRhs)
    {
        if (pWorld != arRhs.pWorld)
        {
            if (pWorld)
            {
                Unmark();
                pWorld = 0;
                eMark = kNone;
            }
            pWorld = arRhs.pWorld;
            eMark = arRhs.eMark;
            arRhs.pWorld = 0;
            arRhs.eMark = kNone;
        }
        return *this;
    }

    void Mark()
    {
        if (eMark == kRead)
            pWorld->FUN_141d6d8d0();
        else
            pWorld->FUN_141d6d890();
    }

    void Unmark()
    {
        if (eMark == kRead)
            pWorld->FUN_141d6d8f0();
        else
            pWorld->FUN_141d6d8b0();
    }

    hknpBSWorld* pWorld;
    MarkType eMark;
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
    bool IsBodyKeyframed() const;
    bool IsBodyFirstAttachedToMotion() const;
    hknpBSWorld* FUN_141d7f880();   // AccessWorld
    bool ApplyHardKeyframe(const hkTransformf& arTransform, float afTimeStep);
};

namespace
{
void TraverseScenegraphUpdateBodyVelocities(NiAVObject* apAVObject, const NiTransform& arParentWorldTransform, bhkAutoWorldMark& aWriteMark)
{
    if (apAVObject)
    {
        NiTransform worldTransf = apAVObject->GetBit45() ? arParentWorldTransform : arParentWorldTransform * apAVObject->m_kLocal;

        bhkNPCollisionObject* pCollision = bhkNPCollisionObject::GetbhkNPCollisionObject(apAVObject);
        if (pCollision && pCollision->IsBodyKeyframed() && pCollision->IsBodyFirstAttachedToMotion())
        {
            hkTransformf xform;
            xform.getColumn(0).m_quad = DirectX::XMVectorAndInt(_mm_load_ps(worldTransf.m_Rotate.entry[0]), DirectX::g_XMMask3.v);
            xform.getColumn(1).m_quad = DirectX::XMVectorAndInt(_mm_load_ps(worldTransf.m_Rotate.entry[1]), DirectX::g_XMMask3.v);
            xform.getColumn(2).m_quad = DirectX::XMVectorAndInt(_mm_load_ps(worldTransf.m_Rotate.entry[2]), DirectX::g_XMMask3.v);
            xform.getTranslation().m_quad = DirectX::XMVectorOrInt(DirectX::XMVectorMultiply(_mm_load_ps(&worldTransf.m_Translate.x), DAT_146543dd0), DirectX::g_XMIdentityR3.v);

            aWriteMark = bhkAutoWorldMark(pCollision->FUN_141d7f880(), bhkAutoWorldMark::kWrite);
            pCollision->ApplyHardKeyframe(xform, DAT_146542c2c);
        }

        NiNode* pNode = apAVObject->IsNode();
        if (pNode)
        {
            unsigned int uiCount = pNode->m_usSize;
            for (unsigned int i = 0; i < uiCount; ++i)
                TraverseScenegraphUpdateBodyVelocities(pNode->m_pChildren[i], worldTransf, aWriteMark);
        }
    }
}
}
}   // namespace f4m_141d90840
