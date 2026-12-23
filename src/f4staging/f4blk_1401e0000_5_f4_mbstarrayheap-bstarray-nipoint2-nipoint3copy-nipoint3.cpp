// src/f4staging/f4blk_1401e0000_5_f4_mbstarrayheap-bstarray-nipoint2-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "Setting.h"
#include <xmmintrin.h>

// @f4 0x1401e5280
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1401e5280 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class NiTexture : public NiRefObject
{
};

class NiObject : public NiRefObject
{
public:
    virtual void unknown010(); virtual void unknown018(); virtual void unknown020(); virtual void unknown028();
    virtual void unknown030(); virtual void unknown038(); virtual void unknown040(); virtual void unknown048();
    virtual void unknown050(); virtual void unknown058(); virtual void unknown060(); virtual void unknown068();
    virtual void unknown070(); virtual void unknown078(); virtual void unknown080(); virtual void unknown088();
    virtual void unknown090(); virtual void unknown098(); virtual void unknown0a0(); virtual void unknown0a8();
    virtual void unknown0b0(); virtual void unknown0b8(); virtual void unknown0c0(); virtual void unknown0c8();
    virtual void unknown0d0(); virtual void unknown0d8(); virtual void unknown0e0(); virtual void unknown0e8();
    virtual void unknown0f0(); virtual void unknown0f8(); virtual void unknown100(); virtual void unknown108();
    virtual void unknown110(); virtual void unknown118(); virtual void unknown120(); virtual void unknown128();
    virtual void unknown130(); virtual void unknown138(); virtual void unknown140(); virtual void unknown148();
};

class NiProperty : public NiObject
{
};

class BSGeometry;

class BSShaderProperty : public NiProperty
{
public:
    virtual bool SetupGeometry(BSGeometry* apGeometry);   // slot 0x150
};

class BSBloodSplatterShaderProperty : public BSShaderProperty
{
public:
    BSBloodSplatterShaderProperty();
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }

    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068;
    NiPointer<NiTexture> spBloodColorTexture;   // 0x70
    NiPointer<NiTexture> spBloodAlphaTexture;   // 0x78
    NiPointer<NiTexture> spFlareColorTexture;   // 0x80
    uint64_t unk088, unk090;
};

class NiAVObject : public NiObject
{
public:
    virtual void unknown150(); virtual void unknown158(); virtual void unknown160(); virtual void unknown168();
    virtual void unknown170(); virtual void unknown178(); virtual void unknown180(); virtual void unknown188();
    virtual void unknown190(); virtual void unknown198(); virtual void unknown1a0(); virtual void unknown1a8();
    virtual void unknown1b0(); virtual void unknown1b8(); virtual void unknown1c0(); virtual void unknown1c8();

    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068;
    uint64_t unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8;
    uint64_t unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118;
};

class BSGeometry : public NiAVObject
{
public:
    uint64_t unk120, unk128;
    NiPointer<NiProperty> spEffectProperty;   // 0x130
    NiPointer<NiProperty> spShaderProperty;   // 0x138
};

class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int uiChildArraySize = 0);
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0x10, true); }

    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // slot 0x1d0

    uint64_t unk120, unk128, unk130;
    uint32_t DirtyState;          // 0x138
    float fMeshLODFadeAmount;     // 0x13c
};

class NiColorA;

class NiGeometryData
{
public:
    template <class T>
    class TPtrAllocation
    {
    public:
        TPtrAllocation() {}

        T* m_pData;   // 0x0
    };

    static TPtrAllocation<NiPoint3> AllocateVertices(unsigned int uiCount, unsigned int uiAlign, bool bForce);
    static TPtrAllocation<NiPoint2> AllocateTextures(unsigned int uiCount, unsigned int uiAlign, bool bForce);
    static void DeallocateVertices(TPtrAllocation<NiPoint3>& kAlloc);
    static void DeallocateTextures(TPtrAllocation<NiPoint2>& kAlloc);
};

class TriShapeFactory
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual BSGeometry* CreateTriShape(unsigned int uiTriangles, unsigned int uiVertices, NiPoint3* pVertices,
        NiPoint2* pTextures, NiColorA* pColors, unsigned short* pIndices);
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    explicit BSTArray(uint32_t auiCount)
    {
        size = 0;
        if (InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiCount, sizeof(T)))
            size = auiCount ? auiCount : size;
    }
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    T* QBuffer() { return static_cast<T*>(Allocator::QBuffer()); }
};

extern TriShapeFactory* DAT_145c08f08;
extern NiTexture* DAT_1458def70;
extern NiTexture* DAT_1458def78;
extern NiTexture* DAT_1458def80;
class Matrix3A;
extern Matrix3A DAT_143848810;
extern float DAT_1436da740;
extern float DAT_1436da744;

extern SettingT<GameSettingCollection> fBloodSplatterMinSize;
extern SettingT<GameSettingCollection> fBloodSplatterMaxSize;
extern SettingT<GameSettingCollection> fBloodSplatterMinOpacity;
extern SettingT<GameSettingCollection> fBloodSplatterMaxOpacity;
extern SettingT<GameSettingCollection> fBloodSplatterMinOpacity2;
extern SettingT<GameSettingCollection> fBloodSplatterMaxOpacity2;
extern SettingT<GameSettingCollection> fBloodSplatterOpacityChance;
extern SettingT<GameSettingCollection> fBloodSplatterFlareSize;

namespace BSRandom
{
    float Float(float afMin, float afMax);
    float Float0To1();
    float FloatNeg1To1();
}

inline NiPoint2 OffsetUV(NiPoint2 kUV, float fU, float fV)
{
    kUV.x += fU;
    kUV.y += fV;
    return kUV;
}

class __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
public:
    AlignedPoint3A() {}
    AlignedPoint3A(float afX, float afY, float afZ) { x = afX; y = afY; z = afZ; }
    AlignedPoint3A(const NiPoint3& kPt) { x = kPt.x; y = kPt.y; z = kPt.z; }
    AlignedPoint3A(const __m128& kV) { *reinterpret_cast<__m128*>(this) = kV; }
    operator __m128() const { return *reinterpret_cast<const __m128*>(this); }
    const AlignedPoint3A& operator=(const __m128& kV) { *reinterpret_cast<__m128*>(this) = kV; return *this; }
    AlignedPoint3A operator+(const AlignedPoint3A& kB) const
    {
        AlignedPoint3A kResult;
        kResult = _mm_add_ps(kB, *this);
        return kResult;
    }
};

class Matrix3A : public NiMatrix3
{
public:
    Matrix3A() {}
    Matrix3A(const NiMatrix3& kOther) : NiMatrix3(kOther) {}
    AlignedPoint3A operator*(NiPoint3 pt) const
    {
        AlignedPoint3A kResult;
        kResult.x = m_pEntry[0].v.x * pt.x + m_pEntry[1].v.x * pt.y + m_pEntry[2].v.x * pt.z;
        kResult.y = m_pEntry[0].v.y * pt.x + m_pEntry[1].v.y * pt.y + m_pEntry[2].v.y * pt.z;
        kResult.z = m_pEntry[0].v.z * pt.x + m_pEntry[1].v.z * pt.y + m_pEntry[2].v.z * pt.z;
        return kResult;
    }
};

class ScreenSplatter
{
public:
    static NiNode* CreateGeometry(unsigned short auiCount);
};

// src: PC_PDB_2019 0x1401e5280
NiNode* ScreenSplatter::CreateGeometry(unsigned short auiCount)
{
    NiNode* pNode = new NiNode;

    NiGeometryData::TPtrAllocation<NiPoint3> vertexAlloc = NiGeometryData::AllocateVertices(auiCount * 4, 4, true);
    NiGeometryData::TPtrAllocation<NiPoint2> textureAlloc = NiGeometryData::AllocateTextures(auiCount * 4, 4, true);
    BSTArray<unsigned short, BSTArrayHeapAllocator> pindicesA(auiCount * 6);

    NiGeometryData::TPtrAllocation<NiPoint3> flareVertexAlloc = NiGeometryData::AllocateVertices(auiCount * 4, 4, true);
    NiGeometryData::TPtrAllocation<NiPoint2> flareTextureAlloc = NiGeometryData::AllocateTextures(auiCount * 4, 4, true);
    BSTArray<unsigned short, BSTArrayHeapAllocator> pflareIndicesA(auiCount * 6);

    NiPoint3* pVertices = vertexAlloc.m_pData;
    NiPoint2* pTextures = textureAlloc.m_pData;
    NiPoint3* pFlareVertices = flareVertexAlloc.m_pData;
    NiPoint2* pFlareTextures = flareTextureAlloc.m_pData;

    for (unsigned short i = 0; i < auiCount; ++i)
    {
        unsigned short usVertex = i * 4;
        float fX = BSRandom::FloatNeg1To1() * DAT_1436da740;
        float fY = BSRandom::FloatNeg1To1() * DAT_1436da744;
        float fSize = BSRandom::Float(fBloodSplatterMinSize.uValue.f, fBloodSplatterMaxSize.uValue.f);
        float fOpacity = BSRandom::Float(fBloodSplatterMinOpacity.uValue.f, fBloodSplatterMaxOpacity.uValue.f);
        float fOpacity2 = BSRandom::Float(fBloodSplatterMinOpacity2.uValue.f, fBloodSplatterMaxOpacity2.uValue.f);
        Matrix3A rotationMatrix = DAT_143848810;
        float fChance = fBloodSplatterOpacityChance.uValue.f;
        if (!(BSRandom::Float0To1() > fChance))
            fOpacity = fOpacity2;
        float fU = BSRandom::FloatNeg1To1() > 0.0f ? 0.0f : 0.5f;
        float fV = BSRandom::FloatNeg1To1() > 0.0f ? 0.0f : 0.5f;

        float fFlareSize = fBloodSplatterFlareSize.uValue.f;
        pVertices[usVertex] = (rotationMatrix * AlignedPoint3A(-fSize, fSize, fOpacity)) + AlignedPoint3A(fX, fY, 0.0f);
        pVertices[usVertex + 1] = (rotationMatrix * AlignedPoint3A(fSize, fSize, fOpacity)) + AlignedPoint3A(fX, fY, 0.0f);
        pVertices[usVertex + 2] = (rotationMatrix * AlignedPoint3A(-fSize, -fSize, fOpacity)) + AlignedPoint3A(fX, fY, 0.0f);
        pVertices[usVertex + 3] = (rotationMatrix * AlignedPoint3A(fSize, -fSize, fOpacity)) + AlignedPoint3A(fX, fY, 0.0f);

        pFlareVertices[usVertex] = (rotationMatrix * AlignedPoint3A(-fFlareSize, fFlareSize, fOpacity)) + AlignedPoint3A(fX, fY, 0.0f);
        pFlareVertices[usVertex + 1] = (rotationMatrix * AlignedPoint3A(fFlareSize, fFlareSize, fOpacity)) + AlignedPoint3A(fX, fY, 0.0f);
        pFlareVertices[usVertex + 2] = (rotationMatrix * AlignedPoint3A(-fFlareSize, -fFlareSize, fOpacity)) + AlignedPoint3A(fX, fY, 0.0f);
        pFlareVertices[usVertex + 3] = (rotationMatrix * AlignedPoint3A(fFlareSize, -fFlareSize, fOpacity)) + AlignedPoint3A(fX, fY, 0.0f);

        __declspec(align(4)) NiPoint2 kUV0(0.5f, 0.5f);
        __declspec(align(4)) NiPoint2 kUV1(0.0f, 0.5f);
        NiPoint2 kUV2(0.5f, 0.0f);
        NiPoint2 kUV3(0.0f, 0.0f);
        __declspec(align(4)) NiPoint2 kFlareUV0(1.0f, 1.0f);
        __declspec(align(4)) NiPoint2 kFlareUV1(0.0f, 1.0f);
        __declspec(align(4)) NiPoint2 kFlareUV2(1.0f, 0.0f);
        NiPoint2 kFlareUV3(0.0f, 0.0f);
        pTextures[usVertex] = OffsetUV(kUV0, fU, fV);
        pTextures[usVertex + 1] = OffsetUV(kUV1, fU, fV);
        pTextures[usVertex + 2] = OffsetUV(kUV2, fU, fV);
        pTextures[usVertex + 3] = OffsetUV(kUV3, fU, fV);
        pFlareTextures[usVertex + 3] = kFlareUV3;
        pFlareTextures[usVertex] = kFlareUV0;
        pFlareTextures[usVertex + 1] = kFlareUV1;
        pFlareTextures[usVertex + 2] = kFlareUV2;

        uint32_t uiIndex = i * 6;
        pindicesA.QBuffer()[uiIndex] = usVertex;
        pindicesA.QBuffer()[uiIndex + 1] = usVertex + 2;
        pindicesA.QBuffer()[uiIndex + 2] = usVertex + 1;
        pindicesA.QBuffer()[uiIndex + 3] = usVertex + 1;
        pindicesA.QBuffer()[uiIndex + 4] = usVertex + 2;
        pindicesA.QBuffer()[uiIndex + 5] = usVertex + 3;
        pflareIndicesA.QBuffer()[uiIndex] = usVertex;
        pflareIndicesA.QBuffer()[uiIndex + 1] = usVertex + 2;
        pflareIndicesA.QBuffer()[uiIndex + 2] = usVertex + 1;
        pflareIndicesA.QBuffer()[uiIndex + 3] = usVertex + 1;
        pflareIndicesA.QBuffer()[uiIndex + 4] = usVertex + 2;
        pflareIndicesA.QBuffer()[uiIndex + 5] = usVertex + 3;
    }

    BSGeometry* pGeometry = DAT_145c08f08->CreateTriShape(auiCount * 2, auiCount * 4, pVertices,
        pTextures, 0, pindicesA.QBuffer());
    BSBloodSplatterShaderProperty* pProperty = new BSBloodSplatterShaderProperty;
    pProperty->spBloodColorTexture = DAT_1458def78;
    pProperty->spBloodAlphaTexture = DAT_1458def70;
    pProperty->SetupGeometry(pGeometry);
    pGeometry->spShaderProperty = pProperty;
    pNode->AttachChild(pGeometry, true);

    BSGeometry* pFlareGeometry = DAT_145c08f08->CreateTriShape(auiCount * 2, auiCount * 4, pFlareVertices,
        pFlareTextures, 0, pflareIndicesA.QBuffer());
    BSBloodSplatterShaderProperty* pFlareProperty = new BSBloodSplatterShaderProperty;
    pFlareProperty->spFlareColorTexture = DAT_1458def80;
    pFlareProperty->SetupGeometry(pFlareGeometry);
    pFlareGeometry->spShaderProperty = pFlareProperty;
    pNode->AttachChild(pFlareGeometry, true);

    NiGeometryData::DeallocateVertices(vertexAlloc);
    NiGeometryData::DeallocateTextures(textureAlloc);
    NiGeometryData::DeallocateVertices(flareVertexAlloc);
    NiGeometryData::DeallocateTextures(flareTextureAlloc);
    return pNode;
}
}   // namespace f4m_1401e5280
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
