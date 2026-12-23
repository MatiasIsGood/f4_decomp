// src/f4staging/f4blk_1402f0000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <math.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <DirectXMath.h>

// @f4 0x1402ff8e0
namespace f4m_1402ff8e0 {
extern bool DAT_1436e25b8;

enum COL_LAYER
{
};

namespace BSContainer
{
    enum ForEachResult
    {
        FOR_EACH_STOP,
        FOR_EACH_CONTINUE
    };
}

namespace BSVisit
{
    enum BSVisitControl
    {
        BS_VISIT_CONTINUE,
        BS_VISIT_STOP
    };
}

// hkString::memCmp; the game has it as a static class member, the shared Havok header as a namespace function.
int FUN_141655100(const void* apBuf1, const void* apBuf2, int aiSize);

// Havok 2014.1 physics material.

class hknpMaterial
{
public:
    hknpMaterial();

    bool operator==(const hknpMaterial& other) const
    {
        return (m_name == other.m_name) &&
            (FUN_141655100(&m_isExclusive, &other.m_isExclusive, sizeof(hknpMaterial) - sizeof(hkStringPtr)) == 0);
    }

    hkStringPtr m_name;                                  // 0x00
    hkUint32 m_isExclusive;                              // 0x08
    hkInt32 m_flags;                                     // 0x0C
    hkUint8 m_triggerType;                               // 0x10
    hkUint8 m_triggerManifoldTolerance;                  // 0x11
    hkHalf m_dynamicFriction;                            // 0x12
    hkHalf m_staticFriction;                             // 0x14
    hkHalf m_restitution;                                // 0x16
    hkUint8 m_frictionCombinePolicy;                     // 0x18
    hkUint8 m_restitutionCombinePolicy;                  // 0x19
    hkHalf m_weldingTolerance;                           // 0x1A
    hkReal m_maxContactImpulse;                          // 0x1C
    hkReal m_fractionOfClippedImpulseToApply;            // 0x20
    hkUint8 m_massChangerCategory;                       // 0x24
    hkHalf m_massChangerHeavyObjectFactor;               // 0x26
    hkHalf m_softContactForceFactor;                     // 0x28
    hkHalf m_softContactDampFactor;                      // 0x2A
    hkUint8 m_softContactSeperationVelocity;             // 0x2C
    void* m_surfaceVelocity;                             // 0x30
    hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;   // 0x38
    hkUint64 m_userData;                                 // 0x40
};

struct hknpBodyCinfo
{
    void* m_shape;               // 0x00
    hkUint32 m_reservedBodyId;   // 0x08
    hkUint32 m_motionId;         // 0x0C
    hkUint8 m_qualityId;         // 0x10
    hkUint16 m_materialId;       // 0x12
};

class bhkPhysicsSystem
{
public:
    unsigned int GetNumMotionCinfo() const;
};

const hknpBodyCinfo* FUN_141d83fb0(bhkPhysicsSystem* apSystem, unsigned int auiIndex);         // body info by index
const hknpMaterial* FUN_141d83ff0(bhkPhysicsSystem* apSystem, unsigned short ausMaterialId);   // material by id

class CFilter
{
public:
    unsigned int filter;   // the low 7 bits hold the collision layer
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0)
    {
        m_pObject = pObject;
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& ptr) : m_pObject(ptr.m_pObject)
    {
        T* pObject = ptr.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        Set(arPoint.x, arPoint.y, arPoint.z, arPoint.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    union
    {
        struct
        {
            float x, y, z, w;
        };
        __m128 m128;
    };
};

class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& arMat)
    {
        for (int i = 0; i < 3; ++i)
            m_pEntry[i] = arMat.m_pEntry[i];
        return *this;
    }
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;      // 0x00
    NiPoint3 m_Translate;    // 0x30
    float m_fScale;          // 0x3C
};

class NiAVObject;

class NiCollisionObject : public NiRefObject
{
public:
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void SetSceneObject(NiAVObject* apSceneObject);   // slot 40 (+0x140)

    NiAVObject* GetSceneObject() const { return m_pkSceneObject; }

    NiAVObject* m_pkSceneObject;   // 0x10
};

class NiAVObject : public NiRefObject
{
public:
    void SetCollisionObject(NiCollisionObject* apCollisionObject)
    {
        m_spCollisionObject = apCollisionObject;
        if (m_spCollisionObject && m_spCollisionObject->GetSceneObject() != this)
            m_spCollisionObject->SetSceneObject(this);
    }

    void* m_kName;                                   // 0x10
    void* m_spControllers;                           // 0x18
    void* m_pExtra;                                  // 0x20
    NiAVObject* m_pkParent;                          // 0x28
    NiTransform m_kLocal;                            // 0x30
    NiTransform m_kWorld;                            // 0x70
    float m_kWorldBound[4];                          // 0xB0
    NiTransform m_kPreviousWorld;                    // 0xC0
    NiPointer<NiCollisionObject> m_spCollisionObject;   // 0x100
    hkUint64 m_uFlags;                               // 0x108
    hkUint64 m_uiUserData;                           // 0x110
    float m_fFadeAmount;                             // 0x118
};

class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int auiChildArraySize);
    void* m_kChildrenVtbl;        // 0x120
    void* m_kChildrenBase;        // 0x128
    hkUint16 m_usMaxSize;         // 0x130
    hkUint16 m_usSize;            // 0x132
    hkUint16 m_usESize;           // 0x134
    hkUint16 m_usGrowBy;          // 0x136
    hkUint32 m_uiDirtyState;      // 0x138
    float m_fMeshLODFadeAmount;   // 0x13C
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    bool IsBodyStatic() const;
    bool IsTrigger() const;
    CFilter GetCollisionFilterInfo() const;

    unsigned int m_uiFlags;                    // 0x18
    NiPointer<bhkPhysicsSystem> spSystem;      // 0x20
    unsigned int uiSystemBodyIdx;              // 0x28
};

struct BSTObjectArenaScrapAlloc
{
    void* pHeap;
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T Items[N];
        Page* pNext;
    };

    unsigned int Add(const T& arItem)
    {
        new (Reserve()) T(arItem);
        return uiSize - 1;
    }

    Page* pHead;          // 0x08
    Page** ppTail;        // 0x10
    Page* pCurr;          // 0x18
    Page* pAvail;         // 0x20
    T* pCurrAddPos;       // 0x28
    T* pBegin;            // 0x30
    unsigned int uiSize;  // 0x38

private:
    void* Reserve();
};

class lambda_0b16fda26ca05d3ba1c840cc36a7c1e8
{
public:
    BSVisit::BSVisitControl operator()(bhkNPCollisionObject* apColObj) const;

    bool& bMergeStatics;
    BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>& NodeA;
    BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32>& StaticColObjA;
    BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>& LayerA;
};

// src: PC_PDB_2019 0x1402ff8e0
BSVisit::BSVisitControl lambda_0b16fda26ca05d3ba1c840cc36a7c1e8::operator()(bhkNPCollisionObject* apColObj) const
{
    if (apColObj)
    {
        const hknpBodyCinfo* pBodyInfo = FUN_141d83fb0(apColObj->spSystem, apColObj->uiSystemBodyIdx);
        hknpMaterial defaultPhysicsStaticMaterial;
        defaultPhysicsStaticMaterial.m_restitution.setReal<true>(0.4f);
        if (DAT_1436e25b8 && bMergeStatics && apColObj->IsBodyStatic() && !apColObj->IsTrigger() &&
            !apColObj->spSystem->GetNumMotionCinfo() &&
            defaultPhysicsStaticMaterial == *FUN_141d83ff0(apColObj->spSystem, pBodyInfo->m_materialId))
        {
            StaticColObjA.Add(apColObj);
            CFilter colInfo = apColObj->GetCollisionFilterInfo();
            bool bFound = false;
            BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::Page* pPage = LayerA.pHead;
            COL_LAYER* pPos = LayerA.pBegin;
            COL_LAYER* pPageEnd = pPage->Items + 32;
            BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_CONTINUE;
            for (unsigned int uiCount = LayerA.uiSize; uiCount; )
            {
                --uiCount;
                if (eResult != BSContainer::FOR_EACH_CONTINUE)
                    break;
                if (*pPos == static_cast<COL_LAYER>(colInfo.filter & 0x7F))
                {
                    bFound = true;
                    eResult = BSContainer::FOR_EACH_STOP;
                }
                else
                {
                    eResult = BSContainer::FOR_EACH_CONTINUE;
                }
                if (++pPos >= pPageEnd)
                {
                    pPage = pPage->pNext;
                    if (pPage)
                    {
                        pPos = pPage->Items;
                        pPageEnd = pPage->Items + 32;
                    }
                }
            }
            if (!bFound)
                LayerA.Add(static_cast<COL_LAYER>(colInfo.filter & 0x7F));
        }
        else
        {
            NiPointer<bhkNPCollisionObject> spColObj(apColObj);
            NiAVObject* pSceneObject = apColObj->GetSceneObject();
            pSceneObject->SetCollisionObject(0);
            NiPointer<NiNode> spNode(new (MemoryManager::Instance().Allocate(sizeof(NiNode), 16, true)) NiNode(0));
            spNode->SetCollisionObject(apColObj);
            spNode->m_kLocal.m_Translate = pSceneObject->m_kWorld.m_Translate;
            spNode->m_kLocal.m_Rotate = pSceneObject->m_kWorld.m_Rotate;
            spNode->m_kLocal.m_fScale = fabsf(pSceneObject->m_kWorld.m_fScale);
            NodeA.Add(spNode);
        }
    }
    return BSVisit::BS_VISIT_CONTINUE;
}
}   // namespace f4m_1402ff8e0

// @f4 0x1402ffd80
namespace f4m_1402ffd80 {
// src: PC_PDB_2019 0x1402ffd80

extern const DirectX::XMVECTORF32 DAT_1458e3140;

class hknpShape : public hkReferencedObject {
};

struct hknpBodyCinfo {
    hknpBodyCinfo();
    hknpBodyCinfo& operator=(const hknpBodyCinfo& arOther);

    const hknpShape* m_shape;
    unsigned int m_reservedBodyId;
    unsigned int m_motionId;
    unsigned char m_qualityId;
    unsigned short m_materialId;
    unsigned int m_collisionFilterInfo;
    int m_flags;
    float m_collisionLookAheadDistance;
    const char* m_name;
    unsigned __int64 m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    unsigned char m_spuFlags;
    void* m_localFrame;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); m_pObject = arOther.m_pObject; }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject;

class NiCollisionObject : public NiRefObject {
public:
    virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05(); virtual void vf06();
    virtual void vf07(); virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16();
    virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20(); virtual void vf21();
    virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25(); virtual void vf26();
    virtual void vf27(); virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31();
    virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35(); virtual void vf36();
    virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual void SetSceneObject(NiAVObject* apSceneObject);   // +0x140

    NiAVObject* m_pSceneObject;   // 10
};

class bhkPhysicsSystem {
public:
    const hknpBodyCinfo* FUN_141d83fb0(unsigned int auiIndex);
};

class bhkNPCollisionObject : public NiCollisionObject {
public:
    const hknpShape* GetShape() const;

    unsigned short usFlags;              // 18
    bhkPhysicsSystem* spSystem;         // 20
    unsigned int uiSystemBodyIdx;       // 28
};

namespace bhkUtilFunctions {
bool CanAddToCombinedShape(const hknpShape* apShape);
}

struct NiPoint4 {
    void Set(float ax, float ay, float az, float aw) { x = ax; y = ay; z = az; w = aw; }
    NiPoint4& operator=(const NiPoint4& o) { Set(o.x, o.y, o.z, o.w); return *this; }
    float x;
    float y;
    float z;
    float w;
};

struct NiMatrix3 {
    NiPoint4 entry[3];
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiAVObject : public NiRefObject {
public:
    __forceinline void SetCollisionObject(NiCollisionObject* apObject)
    {
        m_spCollisionObject = apObject;
        if (m_spCollisionObject && m_spCollisionObject->m_pSceneObject != this)
            m_spCollisionObject->SetSceneObject(this);
    }

    NiAVObject* m_pParent;              // 10
    void* unk18;
    void* unk20;
    void* unk28;
    NiTransform m_kLocal;               // 30
    NiTransform m_kWorld;               // 70
    NiTransform m_kPreviousWorld;       // b0
    void* unkf0;
    void* unkf8;
    NiPointer<NiCollisionObject> m_spCollisionObject;   // 100
    void* unk108;
    void* unk110;
    void* unk118;
};

class NiNode : public NiAVObject {
public:
    NiNode(unsigned int auiChildArraySize);
    void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0x10, true); }
    void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, true); }

    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
};

template <class T>
class BSTObjectArenaStub {
public:
    void* FUN_140305770();
};

struct CombineLambda {
    hkArray<hknpBodyCinfo>* pBodies;
    BSTObjectArenaStub<NiPointer<NiNode> >* pNodes;
    int FUN_1402ffd80(bhkNPCollisionObject* apColObj);
};

int CombineLambda::FUN_1402ffd80(bhkNPCollisionObject* apColObj)
{
    NiPointer<bhkNPCollisionObject> spColObj(apColObj);
    if (bhkUtilFunctions::CanAddToCombinedShape(apColObj->GetShape())) {
        hknpBodyCinfo& kCinfo = pBodies->expandOne();
        kCinfo = *apColObj->spSystem->FUN_141d83fb0(apColObj->uiSystemBodyIdx);
        const NiTransform& kWorld = apColObj->m_pSceneObject->m_kWorld;
        hkTransformf bodyTransfWS;
        bodyTransfWS.getRotation().getColumn<0>().m_quad = _mm_and_ps(*reinterpret_cast<const __m128*>(&kWorld.m_Rotate.entry[0]), DirectX::g_XMMask3);
        bodyTransfWS.getRotation().getColumn<1>().m_quad = _mm_and_ps(*reinterpret_cast<const __m128*>(&kWorld.m_Rotate.entry[1]), DirectX::g_XMMask3);
        bodyTransfWS.getRotation().getColumn<2>().m_quad = _mm_and_ps(*reinterpret_cast<const __m128*>(&kWorld.m_Rotate.entry[2]), DirectX::g_XMMask3);
        bodyTransfWS.getTranslation().m_quad = DirectX::XMVectorOrInt(_mm_mul_ps(*reinterpret_cast<const __m128*>(&kWorld.m_Translate), DAT_1458e3140), DirectX::g_XMIdentityR3);
        kCinfo.m_position = bodyTransfWS.getTranslation();
        kCinfo.m_orientation.set(bodyTransfWS.getRotation());
        kCinfo.m_shape->addReference();
    } else {
        NiAVObject* pSceneObject = apColObj->m_pSceneObject;
        const NiTransform& kWorld = pSceneObject->m_kWorld;
        pSceneObject->SetCollisionObject(0);
        NiPointer<NiNode> spNode = new NiNode(0);
        spNode->SetCollisionObject(apColObj);
        spNode->m_kLocal.m_Translate = kWorld.m_Translate;
        spNode->m_kLocal.m_Rotate = kWorld.m_Rotate;
        spNode->m_kLocal.m_fScale = fabsf(kWorld.m_fScale);
        new (pNodes->FUN_140305770()) NiPointer<NiNode>(spNode);
    }
    return 1;
}
}   // namespace f4m_1402ffd80
