// src/f4staging/f4blk_1427e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x1427e0e70
namespace f4m_1427e0e70 {
// Geometry helper types of the renderer front end.
struct NiPoint2
{
    float x;
    float y;
};

struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

// The white colour of the renderer (NiColorA::WHITE).  // src: PDB 1.10.155
extern const NiColorA DAT_143848ca0;

// Screen area ratios of the current render target.  // src: PDB 1.10.155
extern float DAT_143850cb8;
extern float DAT_143850cbc;

// Memory allocation tag of the calling thread.
extern __declspec(thread) int DAT_146a8c9c0;

// Keeps the calling thread's allocation tag and puts it back when restored.
struct AllocationTagScope
{
    int iSaved;
    AllocationTagScope(int iTag) : iSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = iTag; }
};

// One vertex of the dynamic screen shape, as it is locked for writing.
struct DynamicScreenVertex
{
    unsigned int uiColor;     // 0x00
    unsigned short usPosZ;    // 0x04
    unsigned short usHalfU;   // 0x06
    unsigned short usHalfV;   // 0x08
    unsigned short usPad0A;   // 0x0a
};

// NiRefObject  // src: CommonLibF4
class NiRefObject
{
public:
    virtual ~NiRefObject();   // 0x00
    virtual void DeleteThis(); // 0x08

    unsigned int m_uiRefCount; // 0x08

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }
};

class BSDynamicTriShape;

// BSTriShape, only the virtual slots this file calls.  // src: CommonLibF4
class BSTriShape : public NiRefObject
{
public:
    virtual void Unk02();  // 0x10
    virtual void Unk03();  // 0x18
    virtual void Unk04();  // 0x20
    virtual void Unk05();  // 0x28
    virtual void Unk06();  // 0x30
    virtual void Unk07();  // 0x38
    virtual void Unk08();  // 0x40
    virtual void Unk09();  // 0x48
    virtual void Unk0A();  // 0x50
    virtual BSDynamicTriShape* IsDynamicTriShape(); // 0x58
};

// BSDynamicTriShape, only the vertex buffer entry points this file calls.  // src: CommonLibF4
class BSDynamicTriShape
{
public:
    DynamicScreenVertex* FUN_141bc3430();
    void UnlockDynamicData();
};

// NiPointer  // src: CommonLibF4
template <class T>
class NiPointer
{
public:
    T* m_pObject;

    T* operator->() const
    {
        return m_pObject;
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
};

struct NiRectInt
{
    int left;
    int right;
    int top;
    int bottom;
};

// ImageSpaceManager  // src: PDB 1.10.155
class ImageSpaceManager
{
protected:
    void InitGeometry();

private:
    NiRectInt ScissorRect;                           // 0x00
    unsigned char pEffectList[0x18];                 // 0x10  NiTPrimitiveArray<ImageSpaceEffect*>
    NiPointer<BSTriShape> spScreenTriShape;          // 0x28
    NiPointer<BSTriShape> spScreenTriShapeColors;    // 0x30
    NiPointer<BSTriShape> spDynamicScreenTriShape;   // 0x38
    NiPointer<BSTriShape> spPartialScreenTriShape;    // 0x40
};

BSTriShape* FUN_141d26960(unsigned int auiType, const unsigned short* apusIndices, unsigned int auiVertexCount,
                          const NiPoint3* apkPositions, const NiPoint2* apkTexCoords, const void* apUnused6,
                          const void* apUnused7, const void* apUnused8, const void* apUnused9, const void* apUnused10,
                          const NiColorA* apkColors, const void* apUnused12, const void* apUnused13,
                          const void* apUnused14, const void* apUnused15, bool abUnused16);
BSTriShape* FUN_141d26d40(unsigned int auiType, unsigned int auiUnused2, const unsigned short* apusIndices,
                          unsigned int auiVertexCount, const NiPoint3* apkPositions, const NiPoint2* apkTexCoords,
                          const void* apUnused7, const void* apUnused8, const void* apUnused9, const void* apUnused10,
                          const void* apUnused11, const void* apUnused12, const void* apUnused13,
                          const void* apUnused14, const void* apUnused15, const void* apUnused16);
unsigned short FUN_1403aa990(float afValue);

// src: PC_PDB_2019 0x1427e0e70
void ImageSpaceManager::InitGeometry()
{
    AllocationTagScope kTagScope(0x1f);

    unsigned short partialindices[6];
    NiPoint2 texcoord[3];
    NiPoint3 pos[3];
    NiPoint2 partialtexcoord[4];
    NiPoint3 partialpos[4];
    NiColorA colors[3];
    unsigned short pindices[3];

    partialpos[0].x = -1.0f;
    partialpos[0].y = 1.0f;
    partialpos[0].z = 0.0f;
    partialpos[1].x = -1.0f;
    partialpos[1].y = -1.0f;
    partialpos[1].z = 0.0f;
    partialpos[2].x = 1.0f;
    partialpos[2].y = -1.0f;
    partialpos[2].z = 0.0f;
    partialpos[3].x = 1.0f;
    partialpos[3].y = 1.0f;
    partialpos[3].z = 0.0f;

    partialtexcoord[0].x = 0.0f;
    partialtexcoord[0].y = 0.0f;
    partialtexcoord[1].x = 0.0f;
    partialtexcoord[1].y = 1.0f;
    partialtexcoord[2].x = 1.0f;
    partialtexcoord[2].y = 1.0f;
    partialtexcoord[3].x = 1.0f;
    partialtexcoord[3].y = 0.0f;

    partialindices[0] = 0;
    partialindices[1] = 1;
    partialindices[2] = 2;
    partialindices[3] = 0;
    partialindices[4] = 2;
    partialindices[5] = 3;

    this->spPartialScreenTriShape = FUN_141d26960(2, partialindices, 4, partialpos, partialtexcoord,
                                                  nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
                                                  nullptr, nullptr, nullptr, nullptr, false);

    pos[0].x = -1.0f;
    pos[0].y = 1.0f;
    pos[0].z = 0.0f;
    pos[1].x = -1.0f;
    pos[1].y = -3.0f;
    pos[1].z = 0.0f;
    pos[2].x = 3.0f;
    pos[2].y = 1.0f;
    pos[2].z = 0.0f;

    texcoord[0].x = 0.0f;
    texcoord[0].y = 0.0f;
    texcoord[1].x = 0.0f;
    texcoord[1].y = 2.0f;
    texcoord[2].x = 2.0f;
    texcoord[2].y = 0.0f;

    colors[0] = DAT_143848ca0;
    colors[1] = DAT_143848ca0;
    colors[2] = DAT_143848ca0;

    pindices[0] = 0;
    pindices[1] = 1;
    pindices[2] = 2;

    this->spScreenTriShape = FUN_141d26960(1, pindices, 3, pos, texcoord,
                                           nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
                                           nullptr, nullptr, nullptr, nullptr, false);

    this->spScreenTriShapeColors = FUN_141d26960(1, pindices, 3, pos, nullptr,
                                                 nullptr, nullptr, nullptr, nullptr, colors, nullptr,
                                                 nullptr, nullptr, nullptr, nullptr, false);

    this->spDynamicScreenTriShape = FUN_141d26d40(2, 1, pindices, 3, pos, texcoord,
                                                  nullptr, nullptr, nullptr, nullptr, nullptr,
                                                  nullptr, nullptr, nullptr, nullptr, nullptr);

    BSDynamicTriShape* pDynamicTriShape = this->spDynamicScreenTriShape->IsDynamicTriShape();
    DynamicScreenVertex* pVertex = pDynamicTriShape->FUN_141bc3430();
    pVertex->uiColor = 0;
    pVertex->usPosZ = 0;
    pVertex->usHalfU = FUN_1403aa990(DAT_143850cbc * 2.0f);
    pVertex->usHalfV = FUN_1403aa990(DAT_143850cb8 * 2.0f);
    pVertex->usPad0A = 0;
    pDynamicTriShape->UnlockDynamicData();

    DAT_146a8c9c0 = kTagScope.iSaved;
}
}   // namespace f4m_1427e0e70
