#include "f4_common.h"

// src: PC_PDB_2019 0x141bd7a60
// NiTriStrips constructor: allocates the strip data for the given vertices and
// strips, passes it to the triangle-based geometry base and takes the
// NiTriStrips vftable.

extern uint32_t DAT_1438cce00;    // MemoryManager init fence
extern uint8_t DAT_1438cc980[];   // MemoryManager buffer
extern char DAT_142e1b088;        // NiTriStrips vftable

void* FUN_141b0efd0(void* pMemoryManager, size_t uiSize, int aiAlign, bool abZero);
void FUN_141b0f450(char* pBuffer, uint32_t* puiFence);
void FUN_141bc9bb0(void* pSelf, void* pkData);

// The engine's allocation entry point; the manager initialises on first use.
inline void* operator new(size_t uiSize)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450((char*)DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, uiSize, 0, false);
}

class NiPoint3
{
public:
    float x;   // 0x00
    float y;   // 0x04
    float z;   // 0x08
};

class NiColorA
{
public:
    float r;   // 0x00
    float g;   // 0x04
    float b;   // 0x08
    float a;   // 0x0c
};

class NiGeometryData
{
public:
    // A pointer handed to the data, kept by the allocation that owns it.
    template <class T>
    class TConstPtrAllocation
    {
    public:
        T* m_pObject;   // 0x00
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    };
};

class NiTriStripsData
{
public:
    NiTriStripsData(unsigned short usVertices,
                    NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                    NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                    unsigned short usTriangles,
                    unsigned short usStrips,
                    unsigned short* pusStripLengths,
                    unsigned short* pusStripLists);

    char m_unknown000[0xa0];
};

class NiTriBasedGeom
{
public:
    void* m_pVftable;    // 0x000
    char m_unknown008[0x148];
};

class NiTriStrips : public NiTriBasedGeom
{
public:
    NiTriStrips(unsigned short usVertices,
                NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                unsigned short usTriangles,
                unsigned short usStrips,
                unsigned short* pusStripLengths,
                unsigned short* pusStripLists);
};

NiTriStrips::NiTriStrips(unsigned short usVertices,
                         NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                         NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                         unsigned short usTriangles,
                         unsigned short usStrips,
                         unsigned short* pusStripLengths,
                         unsigned short* pusStripLists)
{
    FUN_141bc9bb0(this, new NiTriStripsData(usVertices, pkVertex, pkColor,
                                            usTriangles, usStrips,
                                            pusStripLengths, pusStripLists));
    m_pVftable = &DAT_142e1b088;
}
