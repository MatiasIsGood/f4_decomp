// src/f4staging/f4blk_141bc0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141bc9f50
namespace f4m_141bc9f50 {
// src: PC_PDB_2019 0x141bc9f50
class MemoryManager
{
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);
    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class NiPoint3;
class NiColorA;
class NiPoint2;

class NiGeometryData
{
public:
    template <class T> class TConstPtrAllocation
    {
    public:
        T* m_pPtr;
    };
    template <class T> class TPtrAllocation : public TConstPtrAllocation<T>
    {
    };
};

class NiTriShapeData
{
public:
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
        NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
        unsigned int uiTriangles, unsigned short* pusTriList);
    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    char data[0x90];
};

void FUN_141bc9bb0(void* apThis, NiTriShapeData* apData); // NiTriBasedGeom::NiTriBasedGeom

class __declspec(novtable) NiTriBasedGeom
{
public:
    NiTriBasedGeom(NiTriShapeData* apData) { FUN_141bc9bb0(this, apData); }
    virtual ~NiTriBasedGeom();
    char pad08[0x148];
};

class NiTriShape : public NiTriBasedGeom
{
public:
    NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
        NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
        unsigned short usTriangles, unsigned short* pusTriList);
    virtual ~NiTriShape();
};

NiTriShape::NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
    NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
    unsigned short usTriangles, unsigned short* pusTriList)
    : NiTriBasedGeom(new NiTriShapeData(usVertices, pkVertex, pkColor, pkTexture, usTriangles, pusTriList))
{
}
}   // namespace f4m_141bc9f50
