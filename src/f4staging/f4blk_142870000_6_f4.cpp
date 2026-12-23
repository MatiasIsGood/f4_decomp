// src/f4staging/f4blk_142870000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x1428761e0
namespace f4m_1428761e0 {
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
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
    float x;
    float y;
};

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class BSTriShape : public NiRefObject
{
};

namespace BSGraphics
{
namespace Utility
{
BSTriShape* CreateTriShape(unsigned int auiTriangles, unsigned short* apIndices, unsigned int auiVertices,
                           NiPoint3* apPositions, NiPoint2* apUVs, NiColorA* apColors, NiPoint3* apNormals,
                           NiPoint3* apTangents, NiPoint3* apBitangents, NiColorA* apExtraColorA,
                           NiColorA* apExtraColorB, unsigned char* apSkinData, NiColorA* apExtraColorC,
                           NiColorA* apExtraColorD, float* apExtraFloats, bool abDynamic);
}
}

class BSReloadShaderI
{
public:
    virtual void ReloadShaders(void* apStream) = 0;
};

class BSShader : public NiRefObject, public BSReloadShaderI
{
public:
    BSShader(const char* apName);

    int iShaderType;
    char cShaderState[0xFC];
};

class BSDFCompositeShader : public BSShader
{
public:
    BSDFCompositeShader();
    virtual ~BSDFCompositeShader();
    virtual void ReloadShaders(void* apStream);

    unsigned int uiCurrentTechniqueID;
    unsigned int uiCurrentDecl;
    NiPointer<BSTriShape> spScreenTriShape;
};

extern BSDFCompositeShader* DAT_146732948;

// src: PC_PDB_2019 0x1428761e0
BSDFCompositeShader::BSDFCompositeShader() : BSShader("DFComposite")
{
    iShaderType = 6;
    DAT_146732948 = this;

    NiPoint3 pos[3] = { { -1.0f, 1.0f, 1.0f }, { -1.0f, -3.0f, 1.0f }, { 3.0f, 1.0f, 1.0f } };
    NiPoint2 texcoord[3] = { { 0.0f, 0.0f }, { 0.0f, 2.0f }, { 2.0f, 0.0f } };
    unsigned short pindices[3] = { 0, 1, 2 };
    spScreenTriShape = BSGraphics::Utility::CreateTriShape(1, pindices, 3, pos, texcoord, 0, 0, 0, 0, 0, 0, 0, 0,
                                                           0, 0, false);
}
}   // namespace f4m_1428761e0
