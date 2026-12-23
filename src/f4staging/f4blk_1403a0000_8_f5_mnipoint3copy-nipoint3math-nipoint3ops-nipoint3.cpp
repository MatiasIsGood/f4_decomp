// src/f4staging/f4blk_1403a0000_8_f5_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <math.h>
#include <string.h>

// @f4 0x1403a8040
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1403a8040 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

class BSGeometry;
class BSShaderData;
class BSShaderMaterial;
class BSTextureSet;
class NiNode;
extern __declspec(thread) unsigned DAT_146a8c9c0;

// Tags the allocations of one scope with a memory context.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
private:
    unsigned uiPrevious;
};
template <class T> class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& aOther)
    {
        T* const pold = pObject;
        T* const pnew = aOther.pObject;
        if (pold != pnew) {
            if (pnew)
                pnew->IncRefCount();
            pObject = pnew;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* apObject)
    {
        T* const pold = pObject;
        if (pold != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};
struct NiColorA
{
    NiColorA() {}
    NiColorA(float afR, float afG, float afB, float afA) : r(afR), g(afG), b(afB), a(afA) {}
    float r, g, b, a;
};
class NiTexture : public NiRefObject
{
public:
    static unsigned QLoadLevel();
    static void SetLoadLevel(unsigned auiLevel);
};
extern NiPointer<NiTexture> DAT_146541fc0;     // the texture a landscape material starts with
class NiBound
{
public:
    void ComputeFromData(int aiCount, const NiPoint3* apPoints);
    float unknown000[4];
};

// ---- graphics
namespace BSGraphics
{
class IndexBuffer;
class TriShape;
class Renderer
{
public:
    IndexBuffer* CreateIndexBuffer(unsigned auiSize, const unsigned short* apIndices);
    TriShape* CreateTriShape(unsigned& arSize, void* apVertices, unsigned __int64 aulDescription, IndexBuffer* apIndices);
};
}
extern BSGraphics::Renderer DAT_1461e0900;
extern BSGraphics::IndexBuffer* DAT_1459d6b08;     // the index buffer every land block shares
extern const unsigned short* DAT_1459d6b10;        // a land block's triangles
extern const NiPoint2* DAT_1459d6b68;              // a land block's texture coordinates
extern const float DAT_1459d6b38[4];               // the corner of each block
extern const float DAT_1459d6b48[4];
extern bool DAT_1436e9788;                         // bDisableLandTextureLoad:Display

class BSLightingShaderMaterialLandscape
{
public:
    BSLightingShaderMaterialLandscape();
    virtual ~BSLightingShaderMaterialLandscape();
    unsigned char unknown008[0x158];
    NiPointer<NiTexture> spTexture;
    unsigned char unknown168[0x28];
};
class BSShaderProperty : public NiRefObject
{
public:
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Unknown0C();
    virtual void Unknown0D();
    virtual void Unknown0E();
    virtual void Unknown0F();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown1A();
    virtual void Unknown1B();
    virtual void Unknown1C();
    virtual void Unknown1D();
    virtual void Unknown1E();
    virtual void Unknown1F();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void SetupGeometry(BSGeometry* apGeometry);
    void SetFlag(unsigned auiFlag, bool abOn);
    void SetMaterial(BSShaderMaterial* apMaterial, bool abCopy);
    unsigned char unknown010[0xd8];
};
class BSLightingShaderProperty : public BSShaderProperty
{
public:
    BSLightingShaderProperty();
    void SetLandscapeTextureSet(unsigned auiLayer, BSTextureSet* apSet, BSShaderData& arData);
    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};
class BSTriShape : public NiRefObject
{
public:
    BSTriShape(void* apRendererData, unsigned __int64 aulDescription, unsigned auiVertices, unsigned auiTriangles);
    void FUN_141bb15e0(BSGraphics::TriShape* apRendererData);
    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 16, true); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, true); }
    unsigned char unknown010[0x110];
    NiBound ModelBound;
    unsigned char unknown130[8];
    NiPointer<BSLightingShaderProperty> spShaderProperty;
    unsigned char unknown140[0x30];
};

// ---- land
class BGSTextureSet
{
public:
    BSTextureSet* FUN_1404c3690();
    BSShaderData& QShaderData() { return *reinterpret_cast<BSShaderData*>(cShaderData); }
    unsigned char unknown000[0x170];
    unsigned char cShaderData[0x40];
};
class TESLandTexture
{
public:
    unsigned char unknown000[0x20];
    BGSTextureSet* pTextureSet;
};
extern TESLandTexture* DAT_1459d6b78;              // the default land texture
class BGSTerrainManager
{
public:
    bool QHasNormals() const { return bHasNormals; }
    unsigned char unknown000[0x3d];
    bool bHasNormals;
};
class TESWorldSpace { public: BGSTerrainManager* GetTerrainManager(bool abCreate); };
class TES { public: TESWorldSpace* GetWorldSpace() const; };
extern TES* DAT_145aa4288;

class TESObjectLAND
{
public:
    struct LoadedLandData
    {
        NiNode* ppMesh[4];
        float pfHeights[1156];
        unsigned char pPercentArrays[4][289][12];
        unsigned char pColors[4][867];
        signed char pNormals[4][867];
        unsigned char unknown6378[0x18];
        NiPointer<BSTriShape> spGeom[4];
        BSTriShape* pBorder;
        NiPoint2 HeightExtents;
        TESLandTexture* pDefQuadTexture[4];
        TESLandTexture* pQuadTextureArray[4][12];
    };
    static void CreateGeometry(LoadedLandData* apLoadedData, unsigned auiBlock);
    // Joins the layers that share a texture set, then makes layer 0 what the other layers leave of the default texture.
    static void MergeMatchingTextures(TESLandTexture* apDefault, TESLandTexture** appTextures, unsigned char (*const apWeights)[289])
    {
        const BGSTextureSet* const pdefaultSet = apDefault ? apDefault->pTextureSet : nullptr;
        for (short i = 0; i < 12; ++i) {
            const BGSTextureSet* const pset = appTextures[i] ? appTextures[i]->pTextureSet : nullptr;
            if (!pset)
                continue;
            for (short j = i + 1; j < 12; ++j) {
                const BGSTextureSet* const pother = appTextures[j] ? appTextures[j]->pTextureSet : nullptr;
                if (pother && pset == pother) {
                    for (int k = 0; k < 289; ++k) {
                        apWeights[i][k] += apWeights[j][k];
                        for (unsigned l = j + 1; l < 12; ++l)
                            apWeights[l - 1][k] = apWeights[l][k];
                        apWeights[11][k] = 0;
                    }
                    for (unsigned l = j + 1; l < 12; ++l)
                        appTextures[l - 1] = appTextures[l];
                    appTextures[11] = nullptr;
                    --j;
                }
            }
            if (pdefaultSet && pset == pdefaultSet) {
                for (int k = 0; k < 289; ++k) {
                    for (unsigned l = i + 1; l < 12; ++l)
                        apWeights[l - 1][k] = apWeights[l][k];
                    apWeights[11][k] = 0;
                }
                for (unsigned l = i + 1; l < 12; ++l)
                    appTextures[l - 1] = appTextures[l];
                appTextures[11] = nullptr;
                --i;
            }
        }
        for (unsigned k = 0; k < 289; ++k) {
            unsigned uisum = 0;
            for (unsigned l = 12; l > 0; --l) {
                const unsigned char ucweight = apWeights[l - 1][k];
                uisum += ucweight;
                apWeights[l][k] = ucweight;
            }
            int irest = 255 - static_cast<int>(uisum);
            if (irest < 0)
                irest = 0;
            if (irest > 255)
                irest = 255;
            apWeights[0][k] = static_cast<unsigned char>(irest);
        }
    }
    static void RemoveTextureFromArrays(unsigned char aucBlock, unsigned short ausLayer, LoadedLandData* apLoadedData, bool abShift);
};
// src: reasoned (the description of the vertices below is 0xBB00605430208)
struct LandVertex
{
    unsigned short usPosition[3];
    unsigned short usTangentX;
    unsigned short usTexCoord[2];
    unsigned char ucNormal[4];
    unsigned char ucBinormal[4];
    unsigned char ucColor[4];
    unsigned char ucWeight[6];
    unsigned short unknown01E;
};

// Converts a float to the 16-bit format of the vertex buffers.
inline unsigned short ConvertFloatToHalf(float afValue)
{
    unsigned uiresult;
    unsigned uivalue = reinterpret_cast<unsigned*>(&afValue)[0];
    const unsigned uisign = (uivalue & 0x80000000U) >> 16U;
    uivalue = uivalue & 0x7FFFFFFFU;
    if (uivalue > 0x47FFEFFFU)
        uiresult = 0x7FFFU;
    else {
        if (uivalue < 0x38800000U) {
            const unsigned uishift = 113U - (uivalue >> 23U);
            uivalue = (0x800000U | (uivalue & 0x7FFFFFU)) >> uishift;
        } else
            uivalue += 0xC8000000U;
        uiresult = ((uivalue + 0x0FFFU + ((uivalue >> 13U) & 1U)) >> 13U) & 0x7FFFU;
    }
    return static_cast<unsigned short>(uiresult | uisign);
}
inline float PackUnit(float afValue) { return (afValue + 1.0f) * 0.5f; }
inline unsigned char PackByte(float afValue) { return static_cast<unsigned char>(static_cast<unsigned>(PackUnit(afValue) * 255.0f)); }

const unsigned uiVertexCount = 289;
const unsigned uiTriangleCount = 512;
const unsigned __int64 ulLandVertexDescription = 0xBB00605430208ui64;

// Builds the geometry of one quarter of a land record from its heights, normals, colors and texture percents.
// src: PC_PDB_2019 0x1403a8040
void TESObjectLAND::CreateGeometry(LoadedLandData* apLoadedData, unsigned auiBlock)
{
    MemoryContextScope context(0x69);
    if (!DAT_1459d6b08)
        DAT_1459d6b08 = DAT_1461e0900.CreateIndexBuffer(uiTriangleCount * 3, DAT_1459d6b10);
    MemoryManager::AutoScrapBuffer buf(0xa714, 8);
    LandVertex* const pvertices = static_cast<LandVertex*>(buf.pPtr);
    NiPoint3* const ppositions = reinterpret_cast<NiPoint3*>(pvertices + uiVertexCount);
    NiPoint3* const pnormals = ppositions + uiVertexCount;
    NiPoint3* const psums = pnormals + uiVertexCount;
    NiPoint3* const pbinormals = psums + uiVertexCount;
    NiPoint3* const ptangents = pbinormals + uiVertexCount;
    NiColorA* const pweights0 = reinterpret_cast<NiColorA*>(ptangents + uiVertexCount);
    NiColorA* const pweights1 = pweights0 + uiVertexCount;
    NiColorA* const pcolors = pweights1 + uiVertexCount;
    NiPoint2* const ptexCoords = reinterpret_cast<NiPoint2*>(pcolors + uiVertexCount);
    unsigned char ard[14][uiVertexCount];
    const float fcornerX = DAT_1459d6b38[auiBlock];
    const float fcornerY = DAT_1459d6b48[auiBlock];
    for (unsigned i = 0; i < uiVertexCount; ++i) {
        ppositions[i].x = static_cast<float>((i % 17) * 128) + fcornerX;
        ppositions[i].y = static_cast<float>((i / 17) * 128) + fcornerY;
        ppositions[i].z = apLoadedData->pfHeights[auiBlock * uiVertexCount + i];
        ptexCoords[i].x = DAT_1459d6b68[i].x;
        ptexCoords[i].y = DAT_1459d6b68[i].y;
        pnormals[i].x = apLoadedData->pNormals[auiBlock][i * 3] * (1.0f / 127.0f);
        pnormals[i].y = apLoadedData->pNormals[auiBlock][i * 3 + 1] * (1.0f / 127.0f);
        pnormals[i].z = apLoadedData->pNormals[auiBlock][i * 3 + 2] * (1.0f / 127.0f);
        pnormals->Unitize();
        for (unsigned j = 0; j < 12; ++j)
            ard[j][i] = apLoadedData->pPercentArrays[auiBlock][i][j];
        ard[12][i] = 0;
        ard[13][i] = 0;
        pcolors[i].r = apLoadedData->pColors[auiBlock][i * 3] * (1.0f / 255.0f);
        pcolors[i].g = apLoadedData->pColors[auiBlock][i * 3 + 1] * (1.0f / 255.0f);
        pcolors[i].b = apLoadedData->pColors[auiBlock][i * 3 + 2] * (1.0f / 255.0f);
        pcolors[i].a = 1.0f;
        pvertices[i].usPosition[0] = ConvertFloatToHalf(ppositions[i].x);
        pvertices[i].usPosition[1] = ConvertFloatToHalf(ppositions[i].y);
        pvertices[i].usPosition[2] = ConvertFloatToHalf(ppositions[i].z);
        pvertices[i].usTexCoord[0] = ConvertFloatToHalf(DAT_1459d6b68[i].x);
        pvertices[i].usTexCoord[1] = ConvertFloatToHalf(DAT_1459d6b68[i].y);
        pvertices[i].ucNormal[0] = apLoadedData->pNormals[auiBlock][i * 3] + 128;
        pvertices[i].ucNormal[1] = apLoadedData->pNormals[auiBlock][i * 3 + 1] + 128;
        pvertices[i].ucNormal[2] = apLoadedData->pNormals[auiBlock][i * 3 + 2] + 128;
        pvertices[i].ucColor[0] = apLoadedData->pColors[auiBlock][i * 3];
        pvertices[i].ucColor[1] = apLoadedData->pColors[auiBlock][i * 3 + 1];
        pvertices[i].ucColor[2] = apLoadedData->pColors[auiBlock][i * 3 + 2];
        pvertices[i].ucColor[3] = 255;
    }
    unsigned short uslayers = 12;
    for (unsigned short i = 0; i < uslayers; ++i) {
        while (!apLoadedData->pQuadTextureArray[auiBlock][i] && i < uslayers) {
            RemoveTextureFromArrays(static_cast<unsigned char>(auiBlock), i, apLoadedData, true);
            --uslayers;
        }
    }
    TESLandTexture* const pdefault = apLoadedData->pDefQuadTexture[auiBlock];
    TESLandTexture* ptexarray[12];
    memcpy_s(ptexarray, sizeof(ptexarray), apLoadedData->pQuadTextureArray[auiBlock], sizeof(ptexarray));
    MergeMatchingTextures(pdefault, ptexarray, ard);

    memset(psums, 0, uiVertexCount * sizeof(NiPoint3));
    for (unsigned i = 0; i < uiTriangleCount; ++i) {
        const unsigned ui0 = DAT_1459d6b10[i * 3];
        const unsigned ui1 = DAT_1459d6b10[i * 3 + 1];
        const unsigned ui2 = DAT_1459d6b10[i * 3 + 2];
        if (ui0 != ui1 && ui1 != ui2 && ui0 != ui2) {
            const NiPoint3& rp0 = ppositions[ui0];
            const NiPoint3& rp1 = ppositions[ui1];
            const NiPoint3& rp2 = ppositions[ui2];
            const NiPoint2& rt0 = ptexCoords[ui0];
            const NiPoint2& rt1 = ptexCoords[ui1];
            const NiPoint2& rt2 = ptexCoords[ui2];
            const float fx1 = rp1.x - rp0.x;
            const float fx2 = rp2.x - rp0.x;
            const float fy1 = rp1.y - rp0.y;
            const float fy2 = rp2.y - rp0.y;
            const float fz1 = rp1.z - rp0.z;
            const float fz2 = rp2.z - rp0.z;
            const float fs1 = rt1.x - rt0.x;
            const float fs2 = rt2.x - rt0.x;
            const float ft1 = rt1.y - rt0.y;
            const float ft2 = rt2.y - rt0.y;
            const float fr = 1.0f / (fs1 * ft2 - fs2 * ft1);
            const NiPoint3 sum((ft2 * fx1 - ft1 * fx2) * fr, (ft2 * fy1 - ft1 * fy2) * fr, (ft2 * fz1 - ft1 * fz2) * fr);
            psums[ui0] += sum;
            psums[ui1] += sum;
            psums[ui2] += sum;
        }
    }
    for (unsigned i = 0; i < uiVertexCount; ++i) {
        const NiPoint3& rnormal = pnormals[i];
        const NiPoint3& rsum = psums[i];
        NiPoint3 tangent = rnormal * -rnormal.Dot(rsum);
        tangent += rsum;
        NiPoint3 binormal = rnormal.Cross(tangent);
        tangent.Unitize();
        binormal.Unitize();
        ptangents[i] = tangent;
        pbinormals[i].x = binormal.x;
        pbinormals[i].y = binormal.y;
        pbinormals[i].z = binormal.z;
        pvertices[i].usTangentX = ConvertFloatToHalf(PackUnit(tangent.x));
        pvertices[i].ucNormal[3] = PackByte(tangent.y);
        pvertices[i].ucWeight[1] = ard[1][i];
        pvertices[i].ucWeight[2] = ard[2][i];
        pvertices[i].ucWeight[3] = ard[3][i];
        pvertices[i].ucWeight[4] = ard[4][i];
        pvertices[i].ucWeight[5] = ard[5][i];
        pvertices[i].ucBinormal[3] = PackByte(tangent.z);
        pvertices[i].ucBinormal[0] = PackByte(binormal.x);
        pvertices[i].ucBinormal[1] = PackByte(binormal.y);
        pvertices[i].ucBinormal[2] = PackByte(binormal.z);
        pvertices[i].ucWeight[0] = ard[0][i];
        pweights0[i].r = ard[0][i] * (1.0f / 255.0f);
        pweights0[i].g = ard[1][i] * (1.0f / 255.0f);
        pweights0[i].b = ard[2][i] * (1.0f / 255.0f);
        pweights0[i].a = ard[3][i] * (1.0f / 255.0f);
        pweights1[i].r = ard[4][i] * (1.0f / 255.0f);
        pweights1[i].g = ard[5][i] * (1.0f / 255.0f);
        pweights1[i].b = 0.0f;
        pweights1[i].a = 0.0f;
    }
    unsigned uitotalVertSize = uiVertexCount * sizeof(LandVertex);
    BSGraphics::TriShape* const prendererData = DAT_1461e0900.CreateTriShape(uitotalVertSize, pvertices, ulLandVertexDescription, DAT_1459d6b08);
    BSTriShape* pgeom;
    if (!apLoadedData->spGeom[auiBlock]) {
        pgeom = new BSTriShape(prendererData, ulLandVertexDescription, uiVertexCount, uiTriangleCount);
        apLoadedData->spGeom[auiBlock] = pgeom;
    } else {
        apLoadedData->spGeom[auiBlock]->FUN_141bb15e0(prendererData);
        pgeom = apLoadedData->spGeom[auiBlock];
    }
    pgeom->ModelBound.ComputeFromData(uiVertexCount, ppositions);

    BSLightingShaderProperty* const pproperty = new BSLightingShaderProperty;
    BSLightingShaderMaterialLandscape mat;
    mat.spTexture = DAT_146541fc0;
    pproperty->SetMaterial(reinterpret_cast<BSShaderMaterial*>(&mat), true);
    if (!DAT_1436e9788) {
        const unsigned uilevel = NiTexture::QLoadLevel();
        NiTexture::SetLoadLevel(0);
        BGSTextureSet* const pset = pdefault && pdefault->pTextureSet ? pdefault->pTextureSet : DAT_1459d6b78->pTextureSet;
        pproperty->SetLandscapeTextureSet(0, pset->FUN_1404c3690(), pset->QShaderData());
        for (int i = 1; i < 13; ++i) {
            if (ptexarray[i - 1]) {
                BGSTextureSet* const playerSet = ptexarray[i - 1]->pTextureSet;
                if (playerSet)
                    pproperty->SetLandscapeTextureSet(i, playerSet->FUN_1404c3690(), playerSet->QShaderData());
            }
        }
        NiTexture::SetLoadLevel(uilevel);
    }
    const bool bnormals = DAT_145aa4288->GetWorldSpace() && DAT_145aa4288->GetWorldSpace()->GetTerrainManager(false) ? DAT_145aa4288->GetWorldSpace()->GetTerrainManager(false)->QHasNormals() : false;
    pproperty->SetFlag(14, true);
    pproperty->SetFlag(9, false);
    pproperty->SetFlag(46, bnormals);
    pproperty->SetFlag(0, true);
    if (pproperty)
        pproperty->SetupGeometry(reinterpret_cast<BSGeometry*>(pgeom));
    pgeom->spShaderProperty = pproperty;
}
}   // namespace f4m_1403a8040
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
