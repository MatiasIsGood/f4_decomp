// src/f4staging/f4blk_1405c0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x1405c63a0
namespace f4m_1405c63a0 {
// addr: 0x1405c63a0
// src: public PC_PDB_2019 0x1405c63a0

class NiAVObject_1405c63a0
{
public:
    virtual ~NiAVObject_1405c63a0();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        uint32_t uiNewCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiNewCount == 0)
        {
            DeleteThis();
        }
    }

    bool IsCulledFlagSet() const
    {
        return (uiFlags >> 6) & 1;
    }

    volatile long m_uiRefCount; // +0x08
    uint32_t m_uiPad0C;         // +0x0c
    uint32_t uiFlags;           // +0x10
};

template <class T>
class NiPointer_1405c63a0
{
public:
    NiPointer_1405c63a0(T* apObject) throw() : m_pObject(apObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }

    ~NiPointer_1405c63a0() throw()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

struct BIPOBJECT_1405c63a0
{
    char m_pad00[0x18];
    NiAVObject_1405c63a0* pPart;        // +0x18
    char m_pad20[0x10];
    NiAVObject_1405c63a0* pPartClone;   // +0x30
    char m_pad38[0x20];
};

// BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 6>::Reserve
void* FUN_1405d2650(void* apArena);

struct CollectBipedObjectsFunctor_1405c63a0
{
    NiAVObject_1405c63a0** ppTarget;    // +0x00
    NiAVObject_1405c63a0** ppOutMatch;  // +0x08
    void* pArena;                       // +0x10

    void operator()(const BIPOBJECT_1405c63a0& arObject) const
    {
        if (!arObject.pPart)
        {
            return;
        }
        NiAVObject_1405c63a0* pTarget = *ppTarget;
        if (pTarget && arObject.pPart == pTarget)
        {
            if (*ppOutMatch == 0)
            {
                *ppOutMatch = arObject.pPartClone;
            }
            return;
        }
        if (arObject.pPart->IsCulledFlagSet())
        {
            return;
        }
        NiPointer_1405c63a0<NiAVObject_1405c63a0> spClone(arObject.pPartClone);
        void* pSlot = FUN_1405d2650(pArena);
        if (pSlot)
        {
            *static_cast<NiAVObject_1405c63a0**>(pSlot) = spClone;
        }
    }
};

class BipedAnim_1405c63a0
{
public:
    char m_pad00[0x10];
    BIPOBJECT_1405c63a0 object[44];     // +0x10

    void FUN_1405c63a0(const CollectBipedObjectsFunctor_1405c63a0& arVisitor) const;
};

void BipedAnim_1405c63a0::FUN_1405c63a0(const CollectBipedObjectsFunctor_1405c63a0& arVisitor) const
{
    for (size_t i = 0; i < 44; ++i)
    {
        arVisitor(object[i]);
    }
}
}   // namespace f4m_1405c63a0

// @f4 0x1405c6650
namespace f4m_1405c6650 {
class NiRTTI;
class NiNode;
class NiExtraData;
class BSTriShape;
struct BSTDefaultScatterTable;

namespace BSSkin
{
class Instance;
}

template <class K, class V, class Table>
class BSTHashMap;

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (NiObject: GetRTTI, the IsNode pair, then the type queries; IsTriShape at slot 10 is a reasoned name)
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual BSTriShape* IsTriShape();   // slot 10 (+0x50)
};

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& akKey) const;
};

class NiAVObject : public NiObjectNET
{
};

// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiAVObject> > at NiNode +0x120)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int auiIndex) const { return m_pBase[auiIndex]; }

    T* m_pBase;                   // 0x08
    unsigned short m_usMaxSize;   // 0x10
    unsigned short m_usSize;      // 0x12
    unsigned short m_usESize;     // 0x14
    unsigned short m_usGrowBy;    // 0x16
};

class BSGeometry : public NiAVObject
{
public:
    char cPad010[0x130];
    NiPointer<BSSkin::Instance> spSkinInstance;   // 0x140
};

class BSTriShape : public BSGeometry
{
public:
    unsigned short GetNumVertices() const { return usNumVertices; }

    char cPad148[0x1c];
    unsigned short usNumVertices;   // 0x164
};

class BSFaceGenBaseMorphExtraData
{
public:
    void ResetAllBaseVertices(BSTriShape* apGeometry);
};

class TESNPC
{
public:
    static void ScaleSkinBones(BSSkin::Instance* apSkinInstance, const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>* apBoneScaleMap,
                               const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>* apBoneScaleMapPrev, const NiPoint3* apScale);
};

namespace BSGraphics
{
namespace Utility
{
unsigned char* GetCustomizationRemapExtraData(BSTriShape* apGeometry);
bool ApplyExtraDataRemapBones(BSTriShape* apGeometry, bool& abScaleBones);
bool CreateCustomizationRemapData(BSTriShape* apSource, BSTriShape* apSkinned, unsigned char* apRemapData);
void BakeSkinningToSkinnedGeometry(BSTriShape* apSource, BSTriShape* apSkinned, unsigned char* apRemapData);
}
}

extern const BSFixedString DAT_145a00ef0;   // the base-morph extra data's name (no map name)

// The closure of the inner lambda (captures the shape and the skinned geometry by reference).
struct lambda_3566300ad7e65a34460ec788c255b07d
{
    lambda_3566300ad7e65a34460ec788c255b07d(BSTriShape*& arpShape, BSTriShape*& arpSkinnedGeometry)
        : rpShape(arpShape), rpSkinnedGeometry(arpSkinnedGeometry)
    {
    }

    BSTriShape*& rpShape;
    BSTriShape*& rpSkinnedGeometry;
};

struct lambda_eff6b177c3625158bbdc37e2ee7911d3;

class NiNode : public NiAVObject
{
public:
    // Calls the functor on every child until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEachChild(const F& aFunctor) const;

    BSContainer::ForEachResult FUN_1405c65b0(const lambda_3566300ad7e65a34460ec788c255b07d& aFunctor) const;   // NiNode::ForEachChild<lambda_3566...>

    char cPad010[0x110];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

// The closure of the TESNPC.cpp lambda this visit runs (captures the root node, an unused value and the bone scale map by reference).
struct lambda_eff6b177c3625158bbdc37e2ee7911d3
{
    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        BSTriShape* pShape = apChild->IsTriShape();
        if (pShape && pShape->spSkinInstance)
        {
            BSTriShape* pSkinnedGeometry = 0;
            // Q14: the root is read into a local here; calling through rpRoot directly loads it after the closure stores.
            NiNode* pRoot = rpRoot;
            pRoot->FUN_1405c65b0(lambda_3566300ad7e65a34460ec788c255b07d(pShape, pSkinnedGeometry));
            if (pSkinnedGeometry)
            {
                unsigned char* pRemapData = BSGraphics::Utility::GetCustomizationRemapExtraData(pSkinnedGeometry);
                if (pRemapData)
                {
                    bool bScaleBones = false;
                    if (BSGraphics::Utility::ApplyExtraDataRemapBones(pSkinnedGeometry, bScaleBones))
                    {
                        if (bScaleBones)
                            TESNPC::ScaleSkinBones(pSkinnedGeometry->spSkinInstance, rpBoneScaleMap, 0, 0);
                        BSGraphics::Utility::BakeSkinningToSkinnedGeometry(pShape, pSkinnedGeometry, pRemapData);
                    }
                }
                else
                {
                    MemoryManager::AutoScrapBuffer kBuffer(pShape->GetNumVertices() * 12u, 8);
                    unsigned char* pData = static_cast<unsigned char*>(kBuffer.pPtr);
                    if (BSGraphics::Utility::CreateCustomizationRemapData(pShape, pSkinnedGeometry, pData))
                        BSGraphics::Utility::BakeSkinningToSkinnedGeometry(pShape, pSkinnedGeometry, pData);
                }
            }
            if (pShape)
            {
                BSFaceGenBaseMorphExtraData* pMorphData = reinterpret_cast<BSFaceGenBaseMorphExtraData*>(pShape->GetExtraData(DAT_145a00ef0));
                if (pMorphData)
                    pMorphData->ResetAllBaseVertices(pShape);
            }
        }
        return BSContainer::kContinue;
    }

    NiNode*& rpRoot;
    void*& rpCapture08;   // captured by the closure but not read in this body (type unknown)
    const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>*& rpBoneScaleMap;
};

template <class F>
BSContainer::ForEachResult NiNode::ForEachChild(const F& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    unsigned int i = 0;
    while (eResult == BSContainer::kContinue && i < m_kChildren.GetSize())
    {
        NiAVObject* pChild = m_kChildren.GetAt(i);
        if (pChild)
            eResult = aFunctor(pChild);
        ++i;
    }
    return eResult;
}

// src: PC_PDB_2019 0x1405c6650
template BSContainer::ForEachResult NiNode::ForEachChild<lambda_eff6b177c3625158bbdc37e2ee7911d3>(
    const lambda_eff6b177c3625158bbdc37e2ee7911d3& aFunctor) const;
}   // namespace f4m_1405c6650
