// src/f4staging/f4blk_141ef0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141eff5a0
namespace f4m_141eff5a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x10];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void FUN_141f0f440(void*, void*);
void FUN_141f2f160(void*, void*);

void FUN_141eff5a0(Object* apArg1, void* apArg2)
{
    if (apArg1->m10 != 0)
    {
        FUN_141f0f440(apArg1->m10, apArg2);
    }
    if (apArg1->m18 != 0)
    {
        FUN_141f0f440(apArg1->m18, apArg2);
    }
    if (apArg1->m20 != 0)
    {
        FUN_141f2f160(apArg1->m20, apArg2);
    }
    if (apArg1->m38 != 0)
    {
        FUN_141f0f440(apArg1->m38->m20, apArg2);
    }
}
}   // namespace f4m_141eff5a0

// @f4 0x141eff610
namespace f4m_141eff610 {
// Registering a geometry source with a planar CSG operand: empty or already registered sources are ignored; a new
// source is appended and its first index set right after the previous source's range. Returns the stored source.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

class hkcdPlanarGeometry : public hkReferencedObject
{
};

class hkcdPlanarSolid : public hkReferencedObject
{
};

class hkcdConvexCellsTree3D : public hkReferencedObject
{
};

class hkcdPlanarCsgOperand : public hkReferencedObject
{
public:
    struct GeomSource
    {
        ~GeomSource();
        GeomSource& operator=(const GeomSource& other);

        hkRefPtr<hkcdPlanarGeometry> m_geometry;
        int m_unk08;   // first index of the source's range (field names not known)
        int m_unk0C;   // size of the range
        int m_unk10;   // compared to detect a source that is already registered
    };

    GeomSource* addGeometrySource(const GeomSource& geomSource);

    hkRefPtr<hkcdPlanarGeometry> m_geometry;
    hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
    hkRefPtr<hkcdPlanarSolid> m_solid;
    hkArray<GeomSource, ContainerHeap> m_geomSources;
    hkRefPtr<hkcdConvexCellsTree3D> m_regions;
};

// src: PC_PDB_2019 0x141eff610
hkcdPlanarCsgOperand::GeomSource* hkcdPlanarCsgOperand::addGeometrySource(const GeomSource& geomSource)
{
    if (!geomSource.m_geometry || geomSource.m_unk0C <= 0)
        return 0;

    for (int k = m_geomSources.getSize() - 1; k >= 0; k--)
    {
        const GeomSource& gs = m_geomSources[k];
        if (gs.m_geometry == geomSource.m_geometry && gs.m_unk10 == geomSource.m_unk10)
            return 0;
    }

    m_geomSources.pushBack(geomSource);
    const int numSources = m_geomSources.getSize();
    GeomSource& newSource = m_geomSources[numSources - 1];
    if (numSources > 1)
    {
        newSource.m_unk08 = m_geomSources[numSources - 2].m_unk0C + m_geomSources[numSources - 2].m_unk08;
    }
    else
    {
        newSource.m_unk08 = 0;
    }
    return &newSource;
}
}   // namespace f4m_141eff610
