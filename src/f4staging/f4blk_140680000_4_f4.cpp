// src/f4staging/f4blk_140680000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <string.h>

// @f4 0x140684130
namespace f4m_140684130 {
class BSTriShape;
struct WrinkleWeightData;

struct FffTriMorphS {
    int iUnused;
};
struct FffTriDiffMorphS : FffTriMorphS {
};
struct FffTriStatMorphS : FffTriMorphS {
};

class CompactingStore {
public:
    class Accessor {
    public:
        Accessor();
        ~Accessor();

        void* pStore;
        uint32_t uiLock;
    };
};

class FffTriFileDataS {
public:
    const FffTriDiffMorphS* GetDiffMorph(CompactingStore::Accessor& arAccess, unsigned int auiIndex) const;
    const FffTriStatMorphS* GetStatMorph(CompactingStore::Accessor& arAccess, unsigned int auiIndex) const;
};

namespace BSFaceGenMorph {
    void ApplyMorphs(unsigned int auiCount, FffTriMorphS** appMorphs, WrinkleWeightData** appWrinkles, float* apValues, BSTriShape* apGeom);
}

class BSFaceGenMorphData {
public:
    virtual ~BSFaceGenMorphData();

    char pad08[0x8];
    FffTriFileDataS* pTriData;   // 0x10
};

class BSFaceGenMorphDataHair : public BSFaceGenMorphData {
public:
    void ApplyMorph(BSTriShape* apGeom, float afModifierValue);

    // Inline in the game; the helper's name is assumed.
    const FffTriMorphS* GetMorph(CompactingStore::Accessor& arAccess) const {
        const FffTriMorphS* pMorph = 0;
        if (uiHairMorphIndex < 0xb0)
            pMorph = pTriData->GetDiffMorph(arAccess, uiHairMorphIndex);
        else if (uiHairMorphIndex < 0xff)
            pMorph = pTriData->GetStatMorph(arAccess, uiHairMorphIndex - 0xb0);
        return pMorph;
    }

    unsigned int uiHairMorphIndex;   // 0x18
};

// src: PC_PDB_2019 0x140684130
void BSFaceGenMorphDataHair::ApplyMorph(BSTriShape* apGeom, float afModifierValue)
{
    if (apGeom && uiHairMorphIndex != 0xff && afModifierValue >= 0.0f) {
        CompactingStore::Accessor maccess;
        FffTriMorphS* pm = (FffTriMorphS*)GetMorph(maccess);
        BSFaceGenMorph::ApplyMorphs(1, &pm, 0, &afModifierValue, apGeom);
    }
}
}   // namespace f4m_140684130

// @f4 0x1406842d0
namespace f4m_1406842d0 {
class BSFixedString;
extern BSFixedString DAT_145a00ef0;
class NiExtraData {
public:
    NiExtraData(const BSFixedString &);
    virtual ~NiExtraData();
    char objectData[16];
};
struct FffTriFileDataS {
    char header[0x30];
    NiPoint3 *additionalVerts;
    void *vertexData;
    unsigned additionalCount;
};
class BSDynamicTriShape;
class BSGeometry {
public:
    struct Table { void *slots[11]; BSDynamicTriShape *(*AsDynamicTriShape)(BSGeometry *); } *vtable;
};
class BSDynamicTriShape {
public:
    char geometry[0x150];
    unsigned __int64 vertexDesc;
    char triangleData[12];
    unsigned short numVertices;
    unsigned DynamicStride() const { return static_cast<unsigned>((vertexDesc >> 2) & 0x3c); }
};
namespace CompactingStore { class Accessor { void *state[2]; public: Accessor(); ~Accessor(); }; }
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class BSFaceGenBaseMorphExtraData : public NiExtraData {
    NiPoint3 *pBaseVerts;
    unsigned iVertsCount, iVertsModelCount;
public:
    virtual ~BSFaceGenBaseMorphExtraData();
    BSFaceGenBaseMorphExtraData(BSGeometry *, const FffTriFileDataS &);
};
extern void FUN_1406841f0(BSFaceGenBaseMorphExtraData *);
extern const void *FUN_141bc3460(BSDynamicTriShape *);
extern void FUN_141d27930(const unsigned short *, NiPoint3 *, unsigned, unsigned);
extern void FUN_141bc3490(BSDynamicTriShape *);

// src: PC_PDB_2019 0x1406842d0
BSFaceGenBaseMorphExtraData::BSFaceGenBaseMorphExtraData(BSGeometry *apMesh, const FffTriFileDataS &arData)
    : NiExtraData(DAT_145a00ef0) {
    MemoryContext context(0x50);
    BSDynamicTriShape *mesh = apMesh->vtable->AsDynamicTriShape(apMesh);
    if (mesh) {
        unsigned extra = arData.additionalCount;
        iVertsModelCount = mesh->numVertices;
        iVertsCount = iVertsModelCount + extra;
        FUN_1406841f0(this);
        CompactingStore::Accessor bvaccess;
        NiPoint3 *dest = pBaseVerts;
        const unsigned short *vertices = static_cast<const unsigned short *>(FUN_141bc3460(mesh));
        FUN_141d27930(vertices, dest, iVertsCount, mesh->DynamicStride());
        FUN_141bc3490(mesh);
        if (extra) {
            CompactingStore::Accessor maccess;
            CompactingStore::Accessor accessor;
            memcpy(dest + iVertsModelCount, arData.additionalCount ? arData.additionalVerts : 0, extra * sizeof(NiPoint3));
        }
    } else {
        pBaseVerts = 0;
        iVertsCount = iVertsModelCount = 0;
    }
}
}   // namespace f4m_1406842d0
