#define NDEBUG
#define BS_USE_DIRECTX_MATH
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"

#include "NiPointer.h"
#include <DirectXMath.h>
#include <DirectXPackedVector.h>

class NiBound
{
public:
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
};

template<class T, class Owner> class NiTFlags { public: T Flags; };
class NiObject : public NiRefObject {};
class NiTimeController;
class NiExtraDataContainer;
class NiExtraData : public NiObject { public: BSFixedString m_kName; };
class NiBinaryExtraData : public NiExtraData
{
public:
    char* m_pcBinaryData;
    unsigned int m_uiSize;
};
class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};
class NiNode;
class NiCollisionObject;
class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};
class NiProperty;
namespace BSSkin { class Instance; }
class BSGeometry : public NiAVObject
{
public:
    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
    NiPointer<BSSkin::Instance> spSkinInstance;
    void* pRendererData;
    unsigned __int64 uiVertexDesc;
    unsigned char ucType;
    bool Registered;
};
class BSTriShape : public BSGeometry
{
public:
    unsigned int TriangleCount;
    unsigned short VertexCount;
};
class NiParticleSystem;
class NiPSysModifier : public NiObject
{
public:
    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};
class NiColorA { public: float r, g, b, a; };
class NiPSysEmitter : public NiPSysModifier
{
public:
    float fEmissionRemainder;
    float m_fSpeed;
    float m_fSpeedVar;
    float m_fDeclination;
    float m_fDeclinationVar;
    float m_fPlanarAngle;
    float m_fPlanarAngleVar;
    NiColorA m_kInitialColor;
    float m_fInitialRadius;
    float m_fRadiusVar;
    float m_fLifeSpan;
    float m_fLifeSpanVar;
    float m_fScale;
};
template<class T> class NiTNewInterface {};
template<class T, class Policy> class NiTArray
{
public:
    virtual ~NiTArray();
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};
template<class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {};
class NiGeometry;
class NiPSysMeshEmitter : public NiPSysEmitter
{
protected:
    void RecomputeCDFs();
public:
    // PDB names and32-bit field storage; exact underlying signedness inferred.
    enum InitialVelocityType : int;
    enum MeshEmissionType : int;
    BSTArray<float, BSTArrayHeapAllocator> GeomAreaCDF;
    BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator> TriangleAreaCDF;
    bool bGeomListChanged;
    float fSurfaceArea;
    bool bUseEmitterSizeAdjustments;
    NiTObjectArray<NiPointer<BSTriShape> > m_kGeomEmitterArray;
    NiTObjectArray<NiPointer<NiGeometry> > m_kNiGeomEmitterArray;
    InitialVelocityType m_eInitVelocityType;
    MeshEmissionType m_eEmissionType;
    // The owning layout places this real aligned point at 0xf0.
    __declspec(align(16)) NiPoint3A m_kEmitAxis;
};

extern BSFixedString DAT_145c0a080;
extern const __m128 DAT_142c4a520;
extern const char DAT_142e25f60[];
namespace BSCoreMessage { void Assert(const char* apMessage, ...); }

// Existing member ABIs whose declarations are not in the generic shared array header.
bool FUN_1400dd1f0(BSTArray<float, BSTArrayHeapAllocator>*, unsigned int);
bool FUN_141c5c290(BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>*, unsigned int);

namespace {
// Q14: the three half-float components of a position written into a 16-byte aligned point
void ConvertHALFToVector(DirectX::XMFLOAT4A& aPoint, const unsigned short* apHalfs)
{
    using DirectX::PackedVector::XMConvertHalfToFloat;
    aPoint.x = XMConvertHalfToFloat(apHalfs[0]);
    aPoint.y = XMConvertHalfToFloat(apHalfs[1]);
    aPoint.z = XMConvertHalfToFloat(apHalfs[2]);
}

// Q14: the length of a SIMD point, zero when infinite
inline float LengthXM(const __m128& aXM)
{
    __m128 length = DirectX::XMVector3Length(aXM);
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(length, DAT_142c4a520), length));
}

// Q14: the float array's inline SetSize (clear when empty, grow through the heap allocator)
void ResizeTriangleCDF(BSTArray<float, BSTArrayHeapAllocator>& array, unsigned int count)
{
    if (count == 0)
    {
        if (array.QBuffer()) array.size = 0;
    }
    else if (count != array.size && count > array.capacity)
    {
        bool allocated;
        if (array.capacity == 0)
            allocated = array.Allocate(count, sizeof(float));
        else
            allocated = array.Reallocate(count, array.size, 0, 0, sizeof(float));
        if (!allocated) return;
    }
    array.size = count;
}
// Q14: the float array's element access through its buffer
float& CDFItem(BSTArray<float, BSTArrayHeapAllocator>& array, unsigned int index)
{
    return static_cast<float*>(array.QBuffer())[index];
}
}

static_assert(sizeof(NiObjectNET) == 40 && sizeof(NiAVObject) == 288
              && sizeof(BSGeometry) == 352 && sizeof(BSTriShape) == 368, "PDB scene layouts");
static_assert(sizeof(NiPSysModifier) == 48 && sizeof(NiPSysEmitter) == 112
              && sizeof(NiPSysMeshEmitter) == 256, "PDB emitter layouts");

// src: PC_PDB_2019 0x141c5a0e0
void NiPSysMeshEmitter::RecomputeCDFs()
{
    using namespace DirectX;
    unsigned int geometryCount = m_kGeomEmitterArray.m_usSize;
    if (TriangleAreaCDF.size < geometryCount)
        FUN_141c5c290(&TriangleAreaCDF, geometryCount);
    for (unsigned int i = 0; i < geometryCount; ++i)
    {
        BSTriShape* shape = m_kGeomEmitterArray.m_pBase[i];
        const unsigned int triangleCount = shape->TriangleCount;
        BSTArray<float, BSTArrayHeapAllocator>& cdf =
            static_cast<BSTArray<float, BSTArrayHeapAllocator>*>(TriangleAreaCDF.QBuffer())[i];
        ResizeTriangleCDF(cdf, triangleCount);
        const unsigned int vertexCount = shape->VertexCount;
        const NiBinaryExtraData* extra = static_cast<const NiBinaryExtraData*>(
            shape->GetExtraData(DAT_145c0a080));
        if (!extra)
        {
            BSCoreMessage::Assert(DAT_142e25f60, shape, shape->m_kName.QString());
            memset(cdf.QBuffer(), 0, cdf.size * sizeof(float));
        }
        else
        {
            const unsigned short* positions = reinterpret_cast<const unsigned short*>(extra->m_pcBinaryData);
            const float scale = shape->m_kWorld.m_fScale;
            const unsigned short* normals = positions + vertexCount * 3;
            for (unsigned int j = 0; j < triangleCount; ++j)
            {
                const unsigned short* indices = normals + vertexCount * 3;
                // Q14: the triangle's first index as a 64-bit offset
                const size_t k = j * 3;
                const unsigned int i0 = indices[k];
                const unsigned int i1 = indices[k + 1];
                const unsigned int i2 = indices[k + 2];
                XMFLOAT4A vertex0, vertex1, vertex2;
                ConvertHALFToVector(vertex0, positions + i0 * 3u);
                ConvertHALFToVector(vertex1, positions + i1 * 3u);
                ConvertHALFToVector(vertex2, positions + i2 * 3u);
                XMVECTOR normal = XMVector3Cross(XMVectorSubtract(XMLoadFloat4A(&vertex1), XMLoadFloat4A(&vertex0)), XMVectorSubtract(XMLoadFloat4A(&vertex2), XMLoadFloat4A(&vertex0)));
                static_cast<float*>(cdf.QBuffer())[j] = LengthXM(normal) * scale;


            }
            for (unsigned int j = 1; j < triangleCount; ++j)
                CDFItem(cdf, j) += CDFItem(cdf, j - 1);
        }
    }
    geometryCount = m_kGeomEmitterArray.m_usSize;
    if (GeomAreaCDF.size < geometryCount)
        FUN_1400dd1f0(&GeomAreaCDF, geometryCount);
    fSurfaceArea = 0.0f;
    for (unsigned int i = 0; i < geometryCount; ++i)
    {
        BSTArray<float, BSTArrayHeapAllocator>& cdf =
            static_cast<BSTArray<float, BSTArrayHeapAllocator>*>(TriangleAreaCDF.QBuffer())[i];
        const float area = CDFItem(cdf, cdf.size - 1);
        fSurfaceArea += area;
        CDFItem(GeomAreaCDF, i) = area;
    }
    for (unsigned int i = 1; i < geometryCount; ++i)
        CDFItem(GeomAreaCDF, i) += CDFItem(GeomAreaCDF, i - 1);
    for (unsigned int i = 0; i < geometryCount; ++i)
        CDFItem(GeomAreaCDF, i) = CDFItem(GeomAreaCDF, i) / fSurfaceArea;
    for (unsigned int i = 0; i < geometryCount; ++i)
    {
        const BSTriShape* shape = m_kGeomEmitterArray.m_pBase[i];
        const unsigned int triangleCount = shape->TriangleCount;
        BSTArray<float, BSTArrayHeapAllocator>& cdf =
            static_cast<BSTArray<float, BSTArrayHeapAllocator>*>(TriangleAreaCDF.QBuffer())[i];
        const float area = CDFItem(cdf, cdf.size - 1);
        for (unsigned int j = 0; j < triangleCount; ++j)

            CDFItem(cdf, j) *= (1.0f / area);


    }
}
