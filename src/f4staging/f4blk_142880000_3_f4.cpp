// src/f4staging/f4blk_142880000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1428839a0
namespace f4m_1428839a0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        CheckDelete(lCount);
    }

    void CheckDelete(const long& lCount)
    {
        if (lCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer();

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class NiPoint2
{
public:
    NiPoint2() {}
    NiPoint2(float fX, float fY) : x(fX), y(fY) {}

    float x;
    float y;
};

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    float x;
    float y;
    float z;
};

class NiColorA;

class BSTriShape : public NiRefObject
{
};

BSTriShape* FUN_141d26960(unsigned int uiNumTriangles, unsigned short* pIndices, unsigned int uiNumVertices,
    NiPoint3* pPositions, NiPoint2* pTexCoords, NiColorA* pColors, NiPoint3* pNormals, NiPoint3* pBinormals,
    NiPoint3* pTangents, NiColorA* pSkinBoneWeights, NiColorA* pLandscapeData1, unsigned char* pSkinBoneIndices,
    NiColorA* pLandscapeData2, NiColorA* pEyeData, float* pPositionFloats, bool bDynamic);

class BSReloadShaderI
{
public:
    virtual void ReloadShaders(void* pStream) = 0;
};

class BSShader : public NiRefObject, public BSReloadShaderI
{
public:
    BSShader(const char* pcName);
    virtual ~BSShader();
    virtual void ReloadShaders(void* pStream);

    int m_eShaderType;
    char shaderState[0xfc];
};

class BSFaceCustomizationShader : public BSShader
{
public:
    BSFaceCustomizationShader();
    virtual ~BSFaceCustomizationShader();

    unsigned int uiCurrentTechniqueID;
    unsigned int uiCurrentDecl;
    NiPointer<BSTriShape> spScreenTriShape;
};

extern BSFaceCustomizationShader* DAT_146732c38;

// src: PC_PDB_2019 0x1428839a0
BSFaceCustomizationShader::BSFaceCustomizationShader() : BSShader("FaceCustomization")
{
    m_eShaderType = 11;
    DAT_146732c38 = this;

    NiPoint3 pos[3] =
    {
        NiPoint3(-1.0f, 1.0f, 0.0f),
        NiPoint3(-1.0f, -3.0f, 0.0f),
        NiPoint3(3.0f, 1.0f, 0.0f)
    };

    NiPoint2 texcoord[3] =
    {
        NiPoint2(0.0f, 0.0f),
        NiPoint2(0.0f, 2.0f),
        NiPoint2(2.0f, 0.0f)
    };

    unsigned short pindices[3] = { 0, 1, 2 };

    spScreenTriShape = FUN_141d26960(1, pindices, 3, pos, texcoord, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, false);
}
}   // namespace f4m_1428839a0
