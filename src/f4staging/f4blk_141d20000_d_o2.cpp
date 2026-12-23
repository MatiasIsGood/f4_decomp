// src/f4staging/f4blk_141d20000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141d2d280
namespace f4m_141d2d280 {
// Records one 32-bit field into a bit-packed mask and advances the slot.
// src: reasoned name
void FUN_141d2d280(const void* owner, uint32_t* out, uint32_t* base,
                   uint64_t* bits, uint32_t index, uint32_t value,
                   uint32_t flagIndex)
{
    uint32_t flag = (flagIndex >> index) & 1u;
    if (!owner && !flag)
        return;

    uint32_t* slot = base + flag;
    uint32_t current = *slot;
    *out = current;

    if (index != 0) {
        uint64_t keep = ~(0x0full << (index * 4 + 4));
        *bits = (*bits & keep) | ((uint64_t)current << (index * 4 + 2));
    }

    *bits |= (uint64_t)0x100000000000ull << (index + flag * 10);
    *slot += value;
}
}   // namespace f4m_141d2d280

// @f4 0x141d2d310
namespace f4m_141d2d310 {
// `BSGraphics::Utility::PackDynamicParticleData'::`2'::ParticleVertex::AddVertex
// src: PC_PDB_2019 0x141d2d310
namespace DirectX {
typedef __m128 XMVECTOR;
struct XMFLOAT3 { float x, y, z; };
inline void XMStoreFloat3(XMFLOAT3* pDestination, XMVECTOR V)
{
    XMVECTOR T1 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1));
    XMVECTOR T2 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
    _mm_store_ss(&pDestination->x, V);
    _mm_store_ss(&pDestination->y, T1);
    _mm_store_ss(&pDestination->z, T2);
}
namespace PackedVector {
unsigned short XMConvertFloatToHalf(float Value);
}
}

struct ParticleVertex_141d2d310
{
    unsigned short x, y, z, w;
    unsigned int uiColor;
    float fValue;

    void FUN_141d2d310(const DirectX::XMVECTOR& kPos, unsigned int auiColor, unsigned int auiIndex, float afValue);
};

void ParticleVertex_141d2d310::FUN_141d2d310(const DirectX::XMVECTOR& kPos, unsigned int auiColor, unsigned int auiIndex, float afValue)
{
    DirectX::XMFLOAT3 pos;
    DirectX::XMStoreFloat3(&pos, kPos);
    x = DirectX::PackedVector::XMConvertFloatToHalf(pos.x);
    y = DirectX::PackedVector::XMConvertFloatToHalf(pos.y);
    z = DirectX::PackedVector::XMConvertFloatToHalf(pos.z);
    w = DirectX::PackedVector::XMConvertFloatToHalf((float)auiIndex);
    uiColor = auiColor;
    fValue = afValue;
}
}   // namespace f4m_141d2d310

// @f4 0x141d2d3b0
namespace f4m_141d2d3b0 {
// src: Gamebryo (NiRTTI: class name and parent class)
class NiRTTI
{
public:
    const char* m_pcName;          // 00
    const NiRTTI* m_pkBaseRTTI;    // 08
};

class NiNode;
class NiParticleSystem;
class NiGeometry;
class NiPSysModifier;
class NiPSysMeshEmitter;

// src: Gamebryo (NiTPointerList node: next, previous, element)
template <class T>
struct NiTListItem
{
    NiTListItem* m_pkNext;         // 00
    NiTListItem* m_pkPrev;         // 08
    T m_element;                   // 10
};

// src: Gamebryo (NiTPointerList<T>; only the head)
template <class T>
class NiTPointerList
{
public:
    NiTListItem<T>* GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListItem<T>*& arPos) const
    {
        T& element = arPos->m_element;
        arPos = arPos->m_pkNext;
        return element;
    }

    NiTListItem<T>* m_pkHead;      // 00
};

// src: Gamebryo (NiTArray<T>; only the parts used here)
template <class T>
class NiTArray
{
public:
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    void* vtable;                  // 00
    T* m_pBase;                    // 08
    unsigned short m_usMaxSize;    // 10
    unsigned short m_usSize;       // 12
};

// src: PC_PDB_2019 (NiAVObject; only the virtuals used here)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual NiParticleSystem* IsParticleSystem();
};

// src: PC_PDB_2019 (NiNode; only the children)
class NiNode : public NiAVObject
{
public:
    char pad008[0x120 - 0x008];
    NiTArray<NiAVObject*> m_kChildren;              // 120
};

// src: PC_PDB_2019 (NiParticleSystem; only the modifier list)
class NiParticleSystem : public NiAVObject
{
public:
    char pad008[0x170 - 0x008];
    NiTPointerList<NiPSysModifier*> m_kModifierList;   // 170
};

// src: Gamebryo (NiPSysModifier: an NiObject)
class NiPSysModifier
{
public:
    virtual ~NiPSysModifier();
    virtual void VirtualSlot01();
    virtual const NiRTTI* GetRTTI() const;
};

// src: Gamebryo (NiPSysMeshEmitter; only the emitter geometry array)
class NiPSysMeshEmitter : public NiPSysModifier
{
public:
    static const NiRTTI ms_RTTI;

    unsigned int GetGeometryEmitterCount() const { return m_kGeomEmitterArray.GetSize(); }
    NiGeometry* GetGeometryEmitter(unsigned int uiWhichEmitter) const
    {
        if (uiWhichEmitter < m_kGeomEmitterArray.GetSize())
            return m_kGeomEmitterArray.GetAt(uiWhichEmitter);
        return 0;
    }

    char pad008[0xc8 - 0x008];
    NiTArray<NiGeometry*> m_kGeomEmitterArray;      // c8
};

// The RTTI record of NiPSysMeshEmitter.
extern const NiRTTI DAT_145c0bd68;

// src: Gamebryo (NiIsKindOf)
inline bool IsMeshEmitter(const NiPSysModifier* apModifier)
{
    for (const NiRTTI* pRTTI = apModifier->GetRTTI(); pRTTI; pRTTI = pRTTI->m_pkBaseRTTI)
    {
        if (pRTTI == &DAT_145c0bd68)
            return true;
    }
    return false;
}

namespace BSGraphics
{
    namespace Utility
    {
        // src: PC_PDB_2019 (BSGraphics::Utility::EmitTarget)
        struct EmitTarget
        {
            NiGeometry* pNiGeom;                    // 00
            NiPSysMeshEmitter* pEmitter;            // 08
        };

        void FindSpecialGeometry(NiAVObject* apObject, EmitTarget* apEmitTargets, unsigned int& auiNumEmitTargets);
    }
}

// src: PC_PDB_2019 0x141d2d3b0 (BSGraphics/BSGraphicsUtility.cpp)
// Collects every geometry that a mesh emitter in this subtree emits from.
void BSGraphics::Utility::FindSpecialGeometry(NiAVObject* apObject, EmitTarget* apEmitTargets, unsigned int& auiNumEmitTargets)
{
    if (apObject->IsParticleSystem())
    {
        NiParticleSystem* pSystem = static_cast<NiParticleSystem*>(apObject);
        NiTListItem<NiPSysModifier*>* pPos = pSystem->m_kModifierList.GetHeadPos();
        while (pPos)
        {
            NiPSysModifier* pModifier = pSystem->m_kModifierList.GetNext(pPos);
            if (pModifier && IsMeshEmitter(pModifier))
            {
                NiPSysMeshEmitter* pEmitter = static_cast<NiPSysMeshEmitter*>(pModifier);
                for (unsigned int i = 0; i < pEmitter->GetGeometryEmitterCount(); ++i)
                {
                    apEmitTargets[auiNumEmitTargets].pEmitter = pEmitter;
                    apEmitTargets[auiNumEmitTargets].pNiGeom = pEmitter->GetGeometryEmitter(i);
                    ++auiNumEmitTargets;
                }
            }
        }
    }

    if (apObject->IsNode())
    {
        NiNode* pNode = static_cast<NiNode*>(apObject);
        for (unsigned int i = 0; i < pNode->m_kChildren.GetSize(); ++i)
        {
            NiAVObject* pChild = pNode->m_kChildren.GetAt(i);
            if (pChild)
                FindSpecialGeometry(pChild, apEmitTargets, auiNumEmitTargets);
        }
    }
}
}   // namespace f4m_141d2d3b0

// @f4 0x141d2d4f0
namespace f4m_141d2d4f0 {
struct Result_141d2d4f0;

class Source_141d2d4f0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual Result_141d2d4f0* Slot59();
};

void FUN_141b9c710(Result_141d2d4f0* result, void* dest);
void FUN_141b9cd00(Result_141d2d4f0* result);

class Owner_141d2d4f0
{
public:
    void FUN_141d2d4f0(Source_141d2d4f0* source);

    char pad00[0x150];
    char field150[0x10];        // 0x150
};

void Owner_141d2d4f0::FUN_141d2d4f0(Source_141d2d4f0* source)
{
    Result_141d2d4f0* result = source->Slot59();
    FUN_141b9c710(result, field150);
    FUN_141b9cd00(result);
}
}   // namespace f4m_141d2d4f0

// @f4 0x141d2d550
namespace f4m_141d2d550 {
void FUN_141b978c0(void* target, void* source);

int FUN_141d2d550(void*** handle, void* source)
{
    if (source != 0)
        FUN_141b978c0(**handle, source);
    return 1;
}
}   // namespace f4m_141d2d550

// @f4 0x141d2dd20
namespace f4m_141d2dd20 {
void FUN_141b978c0(void* target, void* source);

int FUN_141d2dd20(void*** handle, void* source)
{
    if (source != 0)
        FUN_141b978c0(**handle, source);
    return 1;
}
}   // namespace f4m_141d2dd20

// @f4 0x141d2dd50
namespace f4m_141d2dd50 {
typedef __m128 XMVECTOR;
struct XMMATRIX {
    XMVECTOR r[4];
    XMMATRIX() {}
    XMMATRIX(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
    }
    XMMATRIX &operator=(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
        return *this;
    }
};

inline XMMATRIX XMMatrixTranspose(const XMMATRIX &m) {
    XMVECTOR temp1 = _mm_shuffle_ps(m.r[0], m.r[1], 0x44);
    XMVECTOR temp3 = _mm_shuffle_ps(m.r[0], m.r[1], 0xee);
    XMVECTOR temp2 = _mm_shuffle_ps(m.r[2], m.r[3], 0x44);
    XMVECTOR temp4 = _mm_shuffle_ps(m.r[2], m.r[3], 0xee);
    XMMATRIX result;
    result.r[0] = _mm_shuffle_ps(temp1, temp2, 0x88);
    result.r[1] = _mm_shuffle_ps(temp1, temp2, 0xdd);
    result.r[2] = _mm_shuffle_ps(temp3, temp4, 0x88);
    result.r[3] = _mm_shuffle_ps(temp3, temp4, 0xdd);
    return result;
}
inline XMVECTOR XMMatrixRow(XMVECTOR w, const XMMATRIX &m) {
    XMVECTOR x = _mm_shuffle_ps(w, w, 0x00);
    XMVECTOR y = _mm_shuffle_ps(w, w, 0x55);
    XMVECTOR z = _mm_shuffle_ps(w, w, 0xaa);
    w = _mm_shuffle_ps(w, w, 0xff);
    x = _mm_mul_ps(x, m.r[0]);
    y = _mm_mul_ps(y, m.r[1]);
    z = _mm_mul_ps(z, m.r[2]);
    w = _mm_mul_ps(w, m.r[3]);
    x = _mm_add_ps(x, z);
    y = _mm_add_ps(y, w);
    return _mm_add_ps(x, y);
}
inline XMMATRIX XMMatrixMultiply(const XMMATRIX &m1, const XMMATRIX &m2) {
    XMMATRIX result;
    result.r[0] = XMMatrixRow(m1.r[0], m2);
    result.r[1] = XMMatrixRow(m1.r[1], m2);
    result.r[2] = XMMatrixRow(m1.r[2], m2);
    result.r[3] = XMMatrixRow(m1.r[3], m2);
    return result;
}
inline XMMATRIX XMMatrixMultiplyTranspose(const XMMATRIX &m1, const XMMATRIX &m2) {
    return XMMatrixTranspose(XMMatrixMultiply(m1, m2));
}
extern const XMVECTOR DAT_142c49380, DAT_142c5af40, DAT_142c48f50;
extern const XMVECTOR DAT_142c5aeb0, DAT_142c5aec0, DAT_142c5aed0;
inline XMMATRIX XMMatrixTranslationFromVector(XMVECTOR position) {
    XMMATRIX offset;
    offset.r[0] = DAT_142c5aeb0;
    offset.r[1] = DAT_142c5aec0;
    offset.r[2] = DAT_142c5aed0;
    offset.r[3] = _mm_or_ps(_mm_and_ps(DAT_142c5af40, position),
                            _mm_andnot_ps(DAT_142c5af40, DAT_142c48f50));
    return offset;
}


class MemoryManager;
class ScrapHeap;
class BSDynamicTriShape;
class BSTriShape;
class BSGeometry;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence);
extern ScrapHeap *FUN_141b0e470(MemoryManager *self);
extern void *FUN_141b13f70(ScrapHeap *self, size_t aSize, size_t aAlignment);
extern unsigned __int64 FUN_141bb1620(const BSGeometry *self);
extern const void *FUN_141bc3460(BSDynamicTriShape *self);
extern void FUN_141d23a20(const BSGeometry &arGeometry);

struct SkinInstance {
    char skinObject[0x38];
    unsigned boneCount;
    char skinningState[0xa0 - 0x3c];
    float *boneMatrices;
};
struct GeometryMethods {
    void *objectQueries[11];
    BSDynamicTriShape *(*AsDynamicTriShape)(BSGeometry *);
};
class BSGeometry {
public:
    GeometryMethods *methods;
    char localTransformAndWorldRotation[0xa0 - sizeof(void *)];
    XMVECTOR worldTranslateAndScale;
    char boundsAndProperties[0x90];
    SkinInstance *skin;
    void *rendererData;
    unsigned __int64 vertexDesc;
    unsigned char type;
};
class BSTriShape : public BSGeometry {
public:
    unsigned numTriangles;
    unsigned short numVertices;
};
namespace BSGraphics {
    struct TriShapeDataAccess {
        char streamInfo[0x28];
        unsigned char *vertexData;
    };
    struct Renderer;
    namespace Utility {
        struct SoftwareSkinningData {
            void *rendererData;
            TriShapeDataAccess *staticData;
            BSDynamicTriShape *dynamicShape;
            unsigned numVertices;
            void *staticVertices;
            unsigned dynamicPositions;
            const void *positions;
            unsigned numBones;
            const void *weights;
            unsigned weightOffset, vertexStride, positionStride;
            XMMATRIX *boneTransforms;
        };
    }
}
extern BSGraphics::Renderer DAT_1461e0900;
extern BSGraphics::TriShapeDataAccess *FUN_141d0dd30(BSGraphics::Renderer *, void *, bool);
extern BSGraphics::TriShapeDataAccess *FUN_141d0dd50(BSGraphics::Renderer *, void *, bool);
extern const XMVECTOR DAT_142de1f50;

namespace BSGraphics { namespace Utility {
// src: PC_PDB_2019 0x141d2dd50
void PrepareSkinningData(BSTriShape *apTriShape, SoftwareSkinningData *apSkinningData) {
    if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    ScrapHeap *heap = FUN_141b0e470(reinterpret_cast<MemoryManager *>(DAT_1438cc980));
    unsigned __int64 desc = FUN_141bb1620(apTriShape);
    SkinInstance *skin = apTriShape->skin;
    apSkinningData->rendererData = apTriShape->rendererData;
    apSkinningData->staticData = apTriShape->type != 4
        ? FUN_141d0dd30(&DAT_1461e0900, apTriShape->rendererData, true)
        : FUN_141d0dd50(&DAT_1461e0900, apTriShape->rendererData, true);
    apSkinningData->dynamicShape = apTriShape->methods->AsDynamicTriShape(apTriShape);
    apSkinningData->numVertices = apTriShape->numVertices;
    apSkinningData->staticVertices = apSkinningData->staticData->vertexData;
    apSkinningData->dynamicPositions = ((desc >> 44) & 1) == 0;
    apSkinningData->positions = !apSkinningData->dynamicPositions
        ? apSkinningData->staticData->vertexData : FUN_141bc3460(apSkinningData->dynamicShape);
    apSkinningData->numBones = skin->boneCount;
    apSkinningData->weights = apSkinningData->staticData->vertexData + ((desc >> 26) & 60);
    apSkinningData->weightOffset = (unsigned)(desc >> 26) & 60;
    apSkinningData->positionStride = apSkinningData->vertexStride = (unsigned)(desc << 2) & 60;
    if (apSkinningData->dynamicShape)
        apSkinningData->positionStride = static_cast<unsigned>((apTriShape->vertexDesc & 0xf0) >> 2);
    apSkinningData->boneTransforms = static_cast<XMMATRIX *>(FUN_141b13f70(heap,
        sizeof(XMMATRIX) * apSkinningData->numBones, 16));
    FUN_141d23a20(*apTriShape);
    const float *matrices = skin->boneMatrices;
    for (unsigned i = 0; i < apSkinningData->numBones; ++i) {
        XMMATRIX kbonetransf;
        memcpy_s(&kbonetransf, sizeof(kbonetransf), matrices + i * 12, sizeof(float) * 12);
        kbonetransf.r[3] = DAT_142de1f50;
        kbonetransf = XMMatrixTranspose(kbonetransf);
        XMVECTOR position = _mm_and_ps(apTriShape->worldTranslateAndScale, DAT_142c49380);
        XMMATRIX offset = XMMatrixTranslationFromVector(_mm_sub_ps(_mm_setzero_ps(), position));
        apSkinningData->boneTransforms[i] =
            XMMatrixMultiplyTranspose(kbonetransf, offset);
    }
}
}}
}   // namespace f4m_141d2dd50
