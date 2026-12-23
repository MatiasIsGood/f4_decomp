// src/f4staging/f4blk_140680000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1406849c0
namespace f4m_1406849c0 {
class BSGeometry;
class BSTriShape;

extern unsigned __int64 FUN_141bb1620(BSGeometry const *self);
extern void * FUN_141d2c2a0(class BSTriShape * apTriShape, bool abWaitUntilReady);
extern void FUN_141d27f50(float * apDestBuffer, unsigned int auiDestStride, unsigned char const * apSourceBuffer, unsigned int auiSourceStride, unsigned int auiCount, float afMin, float afMax, unsigned short * apVertexMap);
extern void FUN_141d0dec0(void *self, void * apTSDA);
extern unsigned char DAT_1461e0900[];

namespace BSVisit { enum BSVisitControl { BS_VISIT_CONTINUE = 0, BS_VISIT_STOP = 1 }; }

struct TriShapeDataAccess {
    char pad0[0x28];
    unsigned char *pVertexData;
};

class BSGeometry {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual BSTriShape *IsTriShape();
};

class BSTriShape : public BSGeometry {
public:
    char pad8[0x140];
    void *pRendererData;        // 0x148
    unsigned __int64 vertexDesc; // 0x150
    char pad158[0x0c];
    unsigned short usVertices;  // 0x164
};

class ExtractWrinkleDataFunctor {
public:
    float *pfWeights;
    unsigned int &uiRLE;
    unsigned int &uiLastNonZero;
    unsigned int uiMaxWeights;
    unsigned int uiCurrWeights;
    BSVisit::BSVisitControl operator()(BSGeometry *apGeometry);
};

// src: PC_PDB_2019 0x1406849c0
BSVisit::BSVisitControl ExtractWrinkleDataFunctor::operator()(BSGeometry *apGeometry)
{
    BSTriShape *pTriShape = apGeometry->IsTriShape();
    if (pTriShape && (FUN_141bb1620(pTriShape) & 0x802000000000000ull)) {
        unsigned int uiVerts = pTriShape->usVertices;
        if (pTriShape->pRendererData && uiCurrWeights + uiVerts <= uiMaxWeights) {
            uiCurrWeights += uiVerts;
            TriShapeDataAccess *pAccess = (TriShapeDataAccess *)FUN_141d2c2a0(pTriShape, true);
            unsigned __int64 desc = pTriShape->vertexDesc;
            FUN_141d27f50(pfWeights, 1,
                pAccess->pVertexData + ((desc >> 22) & 0x3c) + 3,
                (unsigned int)(desc << 2) & 0x3c, uiVerts, 0.0f, 1.0f, 0);
            FUN_141d0dec0(DAT_1461e0900, pAccess);
            bool bFound = false;
            for (unsigned int i = 0; i < uiVerts; ++i) {
                if (pfWeights[i] != 0.0f) {
                    uiLastNonZero = i;
                    bFound = true;
                } else if (!bFound) {
                    ++uiRLE;
                }
            }
        }
    }
    return BSVisit::BS_VISIT_CONTINUE;
}
}   // namespace f4m_1406849c0
