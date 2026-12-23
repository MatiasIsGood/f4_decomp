#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"

// src: PC_PDB_2019 0x141cd90d0 (function name and parameter names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes with no
// member names are gaps named by their offset)
class BSTriShape;
class NiBound;
class NiColorA;
class NiPoint2;
class NiPoint3;
namespace BSProceduralGeometry
{
    class Geometry;
}

// src: PDB 1.10.155 (the class template, from its instance NiGeometryData::TConstPtrAllocation<NiPoint3> (the parameter names are ours), the constructors, members at their offsets, the size, 0x8)
namespace NiGeometryData   // the PDB's NiGeometryData is a class: this namespace scope only names the nested type (decorated names are the same)
{
    template <class T0>
class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation(const T0* aPtr);
        TConstPtrAllocation();

        T0* Ptr;
    };
}

// src: PDB 1.10.155 (the class template, from its instance NiGeometryData::TPtrAllocation<NiPoint3> (the parameter names are ours), base, the constructors, the size, 0x8)
namespace NiGeometryData   // the PDB's NiGeometryData is a class: this namespace scope only names the nested type (decorated names are the same)
{
    template <class T0>
class TPtrAllocation : public NiGeometryData::TConstPtrAllocation<T0>
    {
    public:
        TPtrAllocation(T0* aPtr);
        TPtrAllocation();
    };
}

// src: PDB 1.10.155 (the constructor, the copy assignment, members at their offsets, static members, the size, 0x10)
class NiBound
{
public:
    NiBound();
    const NiBound& operator=(const NiBound& aRhs);

    static float ms_fFuzzFactor;
    static float ms_fTolerance;

    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

// src: PDB 1.10.155 (the constructors, parameter names, members at their offsets, static members, the size, 0x10)
class NiColor;
class NiColorA
{
public:
    NiColorA(const NiColorA&, float);
    NiColorA(const NiColor&, float);
    NiColorA(const NiColor& arColor);
    NiColorA(float fR, float fG, float fB, float fA);

    static const NiColorA WHITE;
    static const NiColorA BLACK;
    static const NiColorA GREY;
    static const NiColorA RED;
    static const NiColorA GREEN;
    static const NiColorA BLUE;
    static const NiColorA YELLOW;
    static const NiColorA PURPLE;
    static const NiColorA CYAN;

    float r;
    float g;
    float b;
    float a;
};

// src: PDB 1.10.155 (the constructors, parameter names, members at their offsets, static members, the size, 0x8)
class NiPoint2
{
public:
    NiPoint2(float fX, float fY);
    NiPoint2();

    static const NiPoint2 ZERO;
    static const NiPoint2 UNIT_X;
    static const NiPoint2 UNIT_Y;

    float x;
    float y;
};

// src: PDB 1.10.155 (the destructor, the constructor, the members used, at their offsets, the size, 0x50, gaps named by their offset)
namespace BSProceduralGeometry
{
    class Geometry
    {
    public:
        Geometry();
        ~Geometry();

        unsigned short QNumVerts() const { return usNumVerts; }
        unsigned short QNumTris() const { return usNumTris; }
        const NiGeometryData::TPtrAllocation<NiPoint3>& QVerts() const { return Verts; }
        const NiGeometryData::TPtrAllocation<NiPoint2>& QTexCoords() const { return TexCoords; }
        unsigned short* QTriIndices() const { return pTriIndices; }
        const NiGeometryData::TPtrAllocation<NiColorA>& QVertColors() const { return VertColors; }
        const NiGeometryData::TPtrAllocation<NiPoint3> QNormals() const { return Normals; }
        bool QTangentSpace() const { return bTangentSpace; }

        unsigned short usNumVerts;
        unsigned short usNumTris;
        NiGeometryData::TPtrAllocation<NiPoint3> Verts;
        NiGeometryData::TPtrAllocation<NiPoint2> TexCoords;
        unsigned short* pTriIndices;
        NiGeometryData::TPtrAllocation<NiColorA> VertColors;
        NiGeometryData::TPtrAllocation<NiPoint3> Normals;
        NiBound Bound;
        bool bFreeResources;
        bool bTangentSpace;
        unsigned char unknown042[0xe];
    };
}

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_RESOURCE_PROCEDURALGEOMETRY = 0x2d
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);   // the kit's Setting.h declares the thread's context as uint32_t
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

class BSDynamicLines;
class BSDynamicTriShape;
class BSLines;
class BSMeshLODTriShape;
class BSMultiStreamInstanceTriShape;
class BSSubIndexTriShape;
class NiAVObject;
class NiDefaultAVObjectPalette;
class NiNode;
class NiPick;
class NiShadeProperty;
class NiStream;
class NiTexture;
namespace BSGraphics
{
    class Texture;
}

// src: PDB 1.10.155 (the destructor, virtual slots 1 to 51 (overload groups in descending slot order), parameter names, static members, the size, 0x8)
class IRendererResourceManager
{
public:
    struct FadeNodeSettings;

    virtual ~IRendererResourceManager();
    virtual void* CreateTriShape(NiStream&, unsigned __int64, unsigned int, unsigned int, char*&) = 0;
    virtual BSTriShape* CreateTriShape(unsigned int, unsigned int, NiPoint3*, NiPoint2*, NiColorA*, unsigned short*) = 0;
    virtual BSTriShape* CreateTriShape(unsigned int, unsigned short*, unsigned int, NiPoint3*, NiPoint2*, NiColorA*, NiPoint3*, NiPoint3*, NiPoint3*, NiColorA*, NiColorA*, unsigned char*, NiColorA*, NiColorA*, float*, bool) = 0;
    virtual void* CreateTriShapeRendererData(void*, unsigned __int64, unsigned short*, unsigned int) = 0;
    virtual BSSubIndexTriShape* CreateSubIndexTriShape(unsigned int, unsigned int, unsigned short*, unsigned int, NiPoint3*, NiPoint2*, NiColorA*, NiPoint3*, NiPoint3*, NiPoint3*, NiColorA*, NiColorA*, unsigned char*, NiColorA*, NiColorA*, float*) = 0;
    virtual void IncRefTriShape(void*) = 0;
    virtual void DecRefTriShape(void*) = 0;
    virtual BSDynamicTriShape* CreateDynamicTriShape(unsigned int, unsigned int, unsigned int, NiPoint3*, NiPoint2*, NiColorA*, unsigned short*) = 0;
    virtual BSDynamicTriShape* CreateDynamicTriShape(unsigned int, unsigned int, unsigned short*, unsigned int, NiPoint3*, NiPoint2*, NiColorA*, NiPoint3*, NiPoint3*, NiPoint3*, NiColorA*, NiColorA*, unsigned char*, NiColorA*, NiColorA*, float*) = 0;
    virtual void IncRefDynamicTriShape(void*) = 0;
    virtual void DecRefDynamicTriShape(void*) = 0;
    virtual void ConvertBSTriShapeToBSDynamicTriShape(NiNode*, NiDefaultAVObjectPalette*) = 0;
    virtual void ApplyMaterials(NiAVObject*) = 0;
    virtual void SetTriShapeStreamDynamicFlags(unsigned int) = 0;
    virtual void* CreateParticleShape() = 0;
    virtual void IncRefParticleShape(void*) = 0;
    virtual void DecRefParticleShape(void*) = 0;
    virtual BSLines* CreateLineShape(unsigned int, unsigned short*, unsigned int, NiPoint3*, NiPoint2*, NiColorA*, NiPoint3*, NiPoint3*, NiPoint3*, NiColorA*, NiColorA*, unsigned char*, NiColorA*, NiColorA*, float*) = 0;
    virtual BSDynamicLines* CreateDynamicLineShape(unsigned int, unsigned int, unsigned short*, unsigned int, NiPoint3*, NiPoint2*, NiColorA*, NiPoint3*, NiPoint3*, NiPoint3*, NiColorA*, NiColorA*, unsigned char*, NiColorA*, NiColorA*, float*) = 0;
    virtual void* CreateDynamicLineShape(NiStream&, unsigned __int64, unsigned int, unsigned int) = 0;
    virtual BSDynamicLines* CreateDynamicLineShape(unsigned int, unsigned int, unsigned int, NiPoint3*, NiPoint2*, NiColorA*, NiPoint3*, NiPoint3*, NiPoint3*, NiColorA*, NiColorA*, unsigned char*, NiColorA*, NiColorA*, float*) = 0;
    virtual void IncRefLines(void*) = 0;
    virtual void DecRefLines(void*) = 0;
    virtual void IncRefDynamicLines(void*) = 0;
    virtual void DecRefDynamicLines(void*) = 0;
    virtual void LoadTexture(NiTexture*) = 0;
    virtual void CreateStreamingTexture(NiTexture*, const void*, void*) = 0;
    virtual bool ReadStreamingTextureData(NiTexture*, void*) = 0;
    virtual bool CreateStreamingTextureArraySlice(NiTexture*, const void*, void*, unsigned int) = 0;
    virtual bool ReadStreamingTextureDataToArraySlice(NiTexture*, void*, unsigned int) = 0;
    virtual void FinishStreamingTexture(NiTexture*) = 0;
    virtual void IncRefTexture(BSGraphics::Texture*) = 0;
    virtual void DecRefTexture(BSGraphics::Texture*) = 0;
    virtual void GetTextureWidthHeight(NiTexture*, unsigned int&, unsigned int&) = 0;
    virtual unsigned int GetTextureFormat(NiTexture*) = 0;
    virtual bool UpdateTextureToDesiredMipLevel(NiTexture*, unsigned int&) = 0;
    virtual void LoadUpgradeTextureData(NiTexture*) = 0;
    virtual bool UpdateStreamingTextureToDesiredMipLevel(NiTexture*, unsigned int&, void*, void*) = 0;
    virtual void FinishStreamingTextureUpgade(NiTexture*) = 0;
    virtual void* CreateVertexBuffer(unsigned int&, void*, unsigned int, unsigned __int64) = 0;
    virtual void DecRefVertexBuffer(void*) = 0;
    virtual NiShadeProperty* CreateDefaultEffectShaderProperty(bool, bool) = 0;
    virtual BSMeshLODTriShape* CreateMeshLODTriShape(BSTriShape*, unsigned int*, unsigned int) = 0;
    virtual BSMeshLODTriShape* CreateMeshLODTriShape(unsigned int*, unsigned int, unsigned __int64, unsigned int, unsigned int, void*) = 0;
    virtual unsigned int UpdateIndexBufferForInstancing(BSMultiStreamInstanceTriShape*, unsigned int) = 0;
    virtual bool FindIntersectionsTriShapeFastPath(const NiPoint3&, const NiPoint3&, NiPick&, BSTriShape*) = 0;
    virtual void CreateTangentSpace(unsigned int, unsigned short*, unsigned int, NiPoint3*, NiPoint2*, NiPoint3*, NiPoint3*, NiPoint3*) = 0;
    virtual float GetShaderFrameCount() = 0;
    virtual float GetShaderTimerDelta() = 0;
    virtual void GetFadeNodeSettings(IRendererResourceManager::FadeNodeSettings&) = 0;
    virtual void GetCameraVectors(NiPoint3&, NiPoint3&, NiPoint3&) = 0;

    static IRendererResourceManager* pInstance;
};

extern IRendererResourceManager* DAT_145c08f08;   // IRendererResourceManager::pInstance (src: PDB 1.10.155)

namespace BSProceduralGeometry
{

BSDynamicTriShape* CreateDynamicTriShape(Geometry& arGeom)
{
    AutoMemContext memContext(MC_RESOURCE_PROCEDURALGEOMETRY, false, __FILE__, __LINE__);
    // Q14: the copy of the geometry's vertex allocation, kept for the bytes (the PDB lists no such local)
    NiGeometryData::TPtrAllocation<NiPoint3> verts = arGeom.QVerts();
    // Q14: the copy of the geometry's texture-coordinate allocation, kept for the bytes (the PDB lists no such local)
    NiGeometryData::TPtrAllocation<NiPoint2> texCoords = arGeom.QTexCoords();
    // Q14: the copy of the geometry's vertex-colour allocation, kept for the bytes (the PDB lists no such local)
    NiGeometryData::TPtrAllocation<NiColorA> vertColors = arGeom.QVertColors();
    NiPoint3* pNormals = 0;
    NiPoint3* pTangents = 0;
    NiPoint3* pBitangents = 0;
    if (arGeom.QTangentSpace())
    {
        pNormals = arGeom.QNormals().Ptr;
        pTangents = pNormals + arGeom.QNumVerts();
        pBitangents = pNormals + arGeom.QNumVerts() * 2;
    }
    BSDynamicTriShape* apTriShape = DAT_145c08f08->CreateDynamicTriShape(
        1,
        arGeom.QNumTris(),
        arGeom.QTriIndices(),
        arGeom.QNumVerts(),
        verts.Ptr,
        texCoords.Ptr,
        0,
        pNormals,
        pTangents,
        pBitangents,
        vertColors.Ptr,
        0,
        0,
        0,
        0,
        0);
    arGeom.bFreeResources = false;
    return apTriShape;
}

}
