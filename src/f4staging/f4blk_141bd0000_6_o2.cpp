// src/f4staging/f4blk_141bd0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>

// @f4 0x141bd6060
namespace f4m_141bd6060 {
class NiPoint3;
class NiPoint2;
class NiColorA;

class NiGeometryData
{
public:
    enum DataFlags
    {
        NBT_METHOD_NONE = 0
    };

    template <class T> class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation(T* pkData) : m_pkData(pkData) {}
        T* m_pkData;
    };

    template <class T> class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation(T* pkData) : TConstPtrAllocation<T>(pkData) {}
    };
};

class NiTriBasedGeomData : public NiGeometryData
{
protected:
    NiTriBasedGeomData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
        NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor,
        NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets,
        NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles);

    virtual ~NiTriBasedGeomData();

    unsigned char m_baseData[120];
};

// src: PC_PDB_2019 0x141bd6060
class NiTriShapeData : public NiTriBasedGeomData
{
public:
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
        NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
        NiGeometryData::DataFlags eNBTMethod, unsigned int auiTriangles, unsigned short* pusTriList);
    virtual ~NiTriShapeData();

    unsigned int m_uiTriListLength;
    unsigned short* m_pusTriList;
};

NiTriShapeData::NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
    NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
    NiGeometryData::DataFlags eNBTMethod, unsigned int auiTriangles, unsigned short* pusTriList)
    : NiTriBasedGeomData(usVertices, pkVertex, pkNormal, 0, pkTexture,
          pkTexture.m_pkData != 0, eNBTMethod, (unsigned short)auiTriangles)
{
    m_uiTriListLength = 3 * auiTriangles;
    m_pusTriList = pusTriList;
}
}   // namespace f4m_141bd6060

// @f4 0x141bd60f0
namespace f4m_141bd60f0 {
class NiPoint2;
class NiPoint3;
class NiColorA;

class NiGeometryData
{
public:
    enum DataFlags
    {
        NBT_METHOD_NONE = 0
    };

    template <class T>
    class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation(const T* pkData) : m_pkData(pkData) {}

        const T* m_pkData;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation(T* pkData) : TConstPtrAllocation<T>(pkData) {}
    };

    virtual ~NiGeometryData();

    char geometryDataState[0x70];
};

class NiTriBasedGeomData : public NiGeometryData
{
protected:
    NiTriBasedGeomData(unsigned short usVertices,
                       TPtrAllocation<NiPoint3> pkVertex,
                       TPtrAllocation<NiPoint3> pkNormal,
                       TPtrAllocation<NiColorA> pkColor,
                       TPtrAllocation<NiPoint2> pkTexture,
                       unsigned short usNumTextureSets,
                       DataFlags eNBTMethod,
                       unsigned short usTriangles);

public:
    virtual ~NiTriBasedGeomData();

    unsigned short m_usTriangles;
    unsigned short m_usActiveTriangles;
};

class NiTriShapeData : public NiTriBasedGeomData
{
public:
    NiTriShapeData(unsigned short usVertices,
                   TPtrAllocation<NiPoint3> pkVertex,
                   TPtrAllocation<NiPoint2> pkTexture,
                   unsigned int auiTriangles,
                   unsigned short* pusTriList);
    virtual ~NiTriShapeData();

    unsigned int m_uiTriListLength;
    unsigned short* m_pusTriList;
};

// src: PC_PDB_2019 0x141bd60f0
NiTriShapeData::NiTriShapeData(unsigned short usVertices,
                               TPtrAllocation<NiPoint3> pkVertex,
                               TPtrAllocation<NiPoint2> pkTexture,
                               unsigned int auiTriangles,
                               unsigned short* pusTriList)
    : NiTriBasedGeomData(usVertices, pkVertex, 0, 0, pkTexture, pkTexture.m_pkData ? 1 : 0, NBT_METHOD_NONE,
                         (unsigned short)auiTriangles)
{
    m_uiTriListLength = 3 * auiTriangles;
    m_pusTriList = pusTriList;
}
}   // namespace f4m_141bd60f0

// @f4 0x141bd6170
namespace f4m_141bd6170 {
class NiPoint3;
class NiPoint2;
class NiColorA;

class NiGeometryData
{
public:
    enum DataFlags { NBT_METHOD_NONE = 0 };

    template <class T>
    class TConstPtrAllocation
    {
    public:
        const T* m_pkData;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation() { this->m_pkData = 0; }
    };

    virtual ~NiGeometryData();
};

class NiTriBasedGeomData : public NiGeometryData
{
protected:
    NiTriBasedGeomData(unsigned short usVertices, TPtrAllocation<NiPoint3> pkVertex, TPtrAllocation<NiPoint3> pkNormal,
        TPtrAllocation<NiColorA> pkColor, TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets,
        DataFlags eNBTMethod, unsigned short usTriangles);
    char m_pad[0x80 - 8];
};

class NiTriShapeData : public NiTriBasedGeomData
{
public:
    NiTriShapeData(unsigned short usVertices, TPtrAllocation<NiPoint3> pkVertex, TPtrAllocation<NiPoint3> pkNormal,
        TPtrAllocation<NiColorA> pkColor, DataFlags eNBTMethod, unsigned int auiTriangles, unsigned short* pusTriList);
    virtual ~NiTriShapeData();

    unsigned int m_uiTriListLength;
    unsigned short* m_pusTriList;
};

// src: PC_PDB_2019 0x141bd6170
NiTriShapeData::NiTriShapeData(unsigned short usVertices, TPtrAllocation<NiPoint3> pkVertex,
    TPtrAllocation<NiPoint3> pkNormal, TPtrAllocation<NiColorA> pkColor, DataFlags eNBTMethod,
    unsigned int auiTriangles, unsigned short* pusTriList)
    : NiTriBasedGeomData(usVertices, pkVertex, pkNormal, pkColor, TPtrAllocation<NiPoint2>(), 0, eNBTMethod,
        (unsigned short)auiTriangles)
{
    m_uiTriListLength = 3 * auiTriangles;
    m_pusTriList = pusTriList;
}
}   // namespace f4m_141bd6170

// @f4 0x141bd61f0
namespace f4m_141bd61f0 {
// src: PC_PDB_2019 0x141bd61f0
class NiPoint2; class NiPoint3; class NiColorA;
class NiGeometryData {
public:
    enum DataFlags { NONE = 0 };
    template <class T> class TPtrAllocation { public: T* m_pkData; TPtrAllocation() : m_pkData(0) {} };
    virtual ~NiGeometryData();
    char pad[0x78];
};
class NiTriBasedGeomData : public NiGeometryData {
protected:
    NiTriBasedGeomData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles);
};
class NiTriShapeData : public NiTriBasedGeomData {
public:
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkColor, unsigned int auiTriangles, unsigned short* pusTriList);
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::DataFlags eNBTMethod, unsigned int auiTriangles, unsigned short* pusTriList);
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, unsigned int auiTriangles, unsigned short* pusTriList);
    unsigned int m_uiTriListLength;
    unsigned short* m_pusTriList;
};
class NiTriStripsData : public NiTriBasedGeomData {
public:
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists);
    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkColor, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists);
};
NiTriShapeData::NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkColor, unsigned int auiTriangles, unsigned short* pusTriList)
    : NiTriBasedGeomData(usVertices, pkVertex, NiGeometryData::TPtrAllocation<NiPoint3>(), pkColor, NiGeometryData::TPtrAllocation<NiPoint2>(), 0, NiGeometryData::NONE, auiTriangles)
{ m_uiTriListLength = auiTriangles * 3; m_pusTriList = pusTriList; }
}   // namespace f4m_141bd61f0

// @f4 0x141bd6260
namespace f4m_141bd6260 {
// src: PC_PDB_2019 0x141bd6260
class NiPoint2; class NiPoint3; class NiColorA;
class NiGeometryData {
public:
    enum DataFlags { NONE = 0 };
    template <class T> class TPtrAllocation { public: T* m_pkData; TPtrAllocation() : m_pkData(0) {} };
    virtual ~NiGeometryData();
    char pad[0x78];
};
class NiTriBasedGeomData : public NiGeometryData {
protected:
    NiTriBasedGeomData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles);
};
class NiTriShapeData : public NiTriBasedGeomData {
public:
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkColor, unsigned int auiTriangles, unsigned short* pusTriList);
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::DataFlags eNBTMethod, unsigned int auiTriangles, unsigned short* pusTriList);
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, unsigned int auiTriangles, unsigned short* pusTriList);
    unsigned int m_uiTriListLength;
    unsigned short* m_pusTriList;
};
class NiTriStripsData : public NiTriBasedGeomData {
public:
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists);
    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkColor, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists);
};
NiTriShapeData::NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::DataFlags eNBTMethod, unsigned int auiTriangles, unsigned short* pusTriList)
    : NiTriBasedGeomData(usVertices, pkVertex, pkNormal, NiGeometryData::TPtrAllocation<NiColorA>(), NiGeometryData::TPtrAllocation<NiPoint2>(), 0, eNBTMethod, auiTriangles)
{ m_uiTriListLength = auiTriangles * 3; m_pusTriList = pusTriList; }
}   // namespace f4m_141bd6260

// @f4 0x141bd62e0
namespace f4m_141bd62e0 {
// src: PC_PDB_2019 0x141bd62e0
class NiPoint2; class NiPoint3; class NiColorA;
class NiGeometryData {
public:
    enum DataFlags { NONE = 0 };
    template <class T> class TPtrAllocation { public: T* m_pkData; TPtrAllocation() : m_pkData(0) {} };
    virtual ~NiGeometryData();
    char pad[0x78];
};
class NiTriBasedGeomData : public NiGeometryData {
protected:
    NiTriBasedGeomData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles);
};
class NiTriShapeData : public NiTriBasedGeomData {
public:
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkColor, unsigned int auiTriangles, unsigned short* pusTriList);
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::DataFlags eNBTMethod, unsigned int auiTriangles, unsigned short* pusTriList);
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, unsigned int auiTriangles, unsigned short* pusTriList);
    unsigned int m_uiTriListLength;
    unsigned short* m_pusTriList;
};
class NiTriStripsData : public NiTriBasedGeomData {
public:
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists);
    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkColor, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists);
};
NiTriShapeData::NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, unsigned int auiTriangles, unsigned short* pusTriList)
    : NiTriBasedGeomData(usVertices, pkVertex, NiGeometryData::TPtrAllocation<NiPoint3>(), NiGeometryData::TPtrAllocation<NiColorA>(), NiGeometryData::TPtrAllocation<NiPoint2>(), 0, NiGeometryData::NONE, auiTriangles)
{ m_uiTriListLength = auiTriangles * 3; m_pusTriList = pusTriList; }
}   // namespace f4m_141bd62e0

// @f4 0x141bd6350
namespace f4m_141bd6350 {
struct Object
{
	void** pVtable;
	char pad08[0x78];
	unsigned int u80;
	char pad84[0x4];
	unsigned __int64 u88;
};
extern void* DAT_142e1ad28[];
void FUN_141bdb180(Object* apThis);

Object* FUN_141bd6350(Object* apThis)
{
	FUN_141bdb180(apThis);
	apThis->pVtable = DAT_142e1ad28;
	apThis->u80 = 0;
	apThis->u88 = 0;
	return apThis;
}
}   // namespace f4m_141bd6350

// @f4 0x141bd6390
namespace f4m_141bd6390 {
extern "C" void* DAT_142e1ad28;
extern "C" void FUN_141b3d920(void* ptr);
extern "C" void FUN_141bdb0e0(void* self);

extern "C" void FUN_141bd6390(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142e1ad28;
    void* ptr = *reinterpret_cast<void**>(p + 0x88);
    if (ptr != nullptr) {
        FUN_141b3d920(ptr);
    }
    FUN_141bdb0e0(self);
}
}   // namespace f4m_141bd6390

// @f4 0x141bd63f0
namespace f4m_141bd63f0 {
struct NiTriShapeData {
    char unknown[0x88];
    const uint16_t* triangleIndices;

    void FUN_141bd63f0(uint16_t index, uint16_t& first, uint16_t& second, uint16_t& third) const;
};

void NiTriShapeData::FUN_141bd63f0(uint16_t index, uint16_t& first, uint16_t& second, uint16_t& third) const
{
    unsigned firstIndex = index * 3;
    const uint16_t* vertices = triangleIndices;
    unsigned secondIndex = firstIndex + 1;
    unsigned thirdIndex = secondIndex + 1;
    first = vertices[firstIndex];
    second = vertices[secondIndex];
    third = vertices[thirdIndex];
}
}   // namespace f4m_141bd63f0

// @f4 0x141bd6430
namespace f4m_141bd6430 {
void NiFree(void* pointer);

struct Object
{
    uint8_t unknown000[0x70];
    uint16_t unknown070;
    uint8_t unknown072[0xe];
    uint32_t unknown080;
    uint8_t unknown084[0x4];
    void* unknown088;
};

void FUN_141bd6430(Object* object, uint32_t value, void* pointer)
{
    void* previous = (void*)_InterlockedExchange64((int64_t*)&object->unknown088, (int64_t)pointer);
    if (pointer != previous && previous != NULL)
        NiFree(previous);
    object->unknown070 = value;
    object->unknown080 = value * 3;
}
}   // namespace f4m_141bd6430

// @f4 0x141bd64a0
namespace f4m_141bd64a0 {
// src: RTTI NiTriShapeData, virtual function slot 48
class NiTriShapeData
{
public:
	void FUN_141bd64a0(unsigned short& count, void** normals, void** triangles, unsigned int* indexCount);

	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	unsigned short triangleCount;   // 70
	unsigned short unk72;
	unsigned int unk74;
	void* unk78;
	void* unk80;
	void* triangleList;             // 88
};

void NiTriShapeData::FUN_141bd64a0(unsigned short& count, void** normals, void** triangles, unsigned int* indexCount)
{
	count = triangleCount;
	*normals = 0;
	*triangles = triangleList;
	*indexCount = triangleCount * 3;
}
}   // namespace f4m_141bd64a0

// @f4 0x141bd64d0
namespace f4m_141bd64d0 {
void FUN_141bd5e70();

void FUN_141bd64d0(void)
{
    FUN_141bd5e70();
    return;
}
}   // namespace f4m_141bd64d0

// @f4 0x141bd64e0
namespace f4m_141bd64e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x80];
    void* m88; // +0x88
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e1ad28[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b3d920(void*, int);
void* FUN_141bdb0e0(void*);

void* FUN_141bd64e0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e1ad28;
    if (apArg1->m88 != 0)
    {
        FUN_141b3d920(apArg1->m88, apArg2);
    }
    FUN_141bdb0e0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141bd64e0

// @f4 0x141bd6560
namespace f4m_141bd6560 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint16_t unk70;
};

unsigned int FUN_141bd6560(UnkObject* self) {
    return self->unk70;
}
}   // namespace f4m_141bd6560

// @f4 0x141bd6570
namespace f4m_141bd6570 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a588;

class NiTriShapeData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTriShapeData::GetRTTI() const
{
    return &DAT_145c0a588;
}
}   // namespace f4m_141bd6570

// @f4 0x141bd6580
namespace f4m_141bd6580 {
class NiTriShapeData;

NiTriShapeData* FUN_141bd6580(NiTriShapeData* self)
{
    return self;
}
}   // namespace f4m_141bd6580

// @f4 0x141bd6590
namespace f4m_141bd6590 {
class NiTriShapeData;

void FUN_141bd6590(NiTriShapeData*)
{
}
}   // namespace f4m_141bd6590

// @f4 0x141bd65a0
namespace f4m_141bd65a0 {
class NiBinaryStream {
public:
    struct Methods {
        void* operations[5];
        size_t (*read)(NiBinaryStream*, void*, size_t);
    } *methods;
    size_t absolutePosition;
    void Read(void* destination, size_t bytes) {
        absolutePosition += methods->read(this, destination, bytes);
    }
};
class NiStream {
public:
    char streamState[0x398];
    NiBinaryStream* m_pkIstr;
    template<class T> void Read(T& value) { m_pkIstr->Read(&value, sizeof(T)); }
};
class NiStream;
class NiTriBasedGeomData;
extern void FUN_141bdafe0(NiTriBasedGeomData *self, class NiStream & kStream);
extern void * FUN_141b3d6c0(unsigned __int64 stSizeInBytes);
template<class T>
inline void NiStreamLoadBinary(NiStream& stream, T* values, unsigned count) {
    stream.m_pkIstr->Read(values, count * sizeof(T));
}
class NiObjectGroup {
    char allocationState[0x10];
    char* next;
    unsigned allocations;
public:
    void* Allocate(unsigned bytes) {
        char* start = next;
        next += bytes;
        ++allocations;
        return start;
    }
};
class NiTriBasedGeomData {
protected:
    struct Methods {
        void (*geometryMethods[37])();
        NiObjectGroup* (*GetGroup)(NiTriBasedGeomData*);
    } *methods;
    char geometryState[0x68];
    unsigned short m_usTriangles;
    char triangleState[14];
    NiObjectGroup* GetGroup() { return methods->GetGroup(this); }
};
class NiTriStripsData : public NiTriBasedGeomData {
    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
public:
    void LoadBinary(NiStream&);
};

// src: PC_PDB_2019 0x141bd65a0
void NiTriStripsData::LoadBinary(NiStream& kStream)
{
    FUN_141bdafe0(this, kStream);
    kStream.Read(m_usStrips);
    if (m_usStrips > 0) {
        if (GetGroup()) {
            unsigned bytes = m_usStrips * sizeof(unsigned short);
            m_pusStripLengths = static_cast<unsigned short*>(GetGroup()->Allocate(bytes));
        } else
            m_pusStripLengths = static_cast<unsigned short*>(FUN_141b3d6c0(m_usStrips * sizeof(unsigned short)));
        NiStreamLoadBinary(kStream, m_pusStripLengths, m_usStrips);
        bool bHasList;
        kStream.Read(bHasList);
        if (bHasList) {
            unsigned count = static_cast<unsigned short>(m_usTriangles + 2 * m_usStrips);
            if (GetGroup())
                m_pusStripLists = static_cast<unsigned short*>(GetGroup()->Allocate(count * sizeof(unsigned short)));
            else
                m_pusStripLists = static_cast<unsigned short*>(FUN_141b3d6c0(count * sizeof(unsigned short)));
            kStream.m_pkIstr->Read(m_pusStripLists, count * sizeof(unsigned short));
        }
    }
}
}   // namespace f4m_141bd65a0

// @f4 0x141bd6720
namespace f4m_141bd6720 {
void FUN_141bdb030();

void FUN_141bd6720(void)
{
    FUN_141bdb030();
    return;
}
}   // namespace f4m_141bd6720

// @f4 0x141bd6730
namespace f4m_141bd6730 {
void FUN_141bdb040();

void FUN_141bd6730(void)
{
    FUN_141bdb040();
    return;
}
}   // namespace f4m_141bd6730

// @f4 0x141bd6740
namespace f4m_141bd6740 {
class NiBinaryStream {
    size_t absoluteCurrentPos;

public:
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int64_t offset) = 0;
    virtual uint64_t GetPosition() const;
    struct BufferInfo;
    virtual void GetBufferInfo(BufferInfo& info);

    void Write(const void* buffer, size_t size)
    {
        absoluteCurrentPos += DoWrite(buffer, size);
    }

protected:
    virtual size_t DoRead(void* buffer, size_t size) = 0;
    virtual size_t DoWrite(const void* buffer, size_t size) = 0;
};

class NiStream {
    unsigned char objectStreamState[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;

public:
    template <class T> void Save(const T* elements, unsigned count = 1)
    {
        output->Write(elements, count * static_cast<unsigned>(sizeof(T)));
    }
};

class NiGeometryData {
public:
    virtual void SaveBinary(NiStream& stream);

private:
    unsigned char geometryState[0x68];
};

class NiTriBasedGeomData : public NiGeometryData {
public:
    void SaveBinary(NiStream& stream) override;

protected:
    unsigned short triangleCount;

private:
    unsigned char triangleState[0xe];
};

class NiTriStripsData : public NiTriBasedGeomData {
public:
    void SaveBinary(NiStream& stream) override;

private:
    unsigned short stripCount;
    unsigned short* stripLengths;
    unsigned short* stripIndices;
};

// src: PC_PDB_2019 0x141bd6740
void NiTriStripsData::SaveBinary(NiStream& stream)
{
    NiTriBasedGeomData::SaveBinary(stream);
    stream.Save(&stripCount);
    if (stripCount) {
        stream.Save(stripLengths, stripCount);
        bool hasIndices = stripIndices != nullptr;
        stream.Save(&hasIndices);
        if (hasIndices) {
            unsigned short indexCount = static_cast<unsigned short>(triangleCount + 2 * stripCount);
            stream.Save(stripIndices, indexCount);
        }
    }
}
}   // namespace f4m_141bd6740

// @f4 0x141bd6840
namespace f4m_141bd6840 {
// src: RTTI (class name)
class NiTriStripsData;
bool FUN_141bdb0a0(NiTriStripsData* self, NiTriStripsData* other);

// src: RTTI (class name; this is its virtual function slot 31)
class NiTriStripsData {
public:
    uint8_t unk00[0x70];
    uint16_t unk70;
    uint8_t unk72[0xe];
    uint16_t stripCount;    // 0x80
    uint16_t unk82;
    uint32_t unk84;
    uint16_t* stripLengths; // 0x88
    uint16_t* points;       // 0x90

    bool FUN_141bd6840(NiTriStripsData* other);
};

bool NiTriStripsData::FUN_141bd6840(NiTriStripsData* other)
{
    if (!FUN_141bdb0a0(this, other))
        return false;
    if (stripCount != other->stripCount)
        return false;
    for (uint32_t i = 0; i < stripCount; ++i) {
        if (stripLengths[i] != other->stripLengths[i])
            return false;
    }
    uint16_t total = stripCount + stripCount + unk70;
    uint32_t pointCount = total;
    for (uint32_t i = 0; i < pointCount; ++i) {
        if (points[i] != other->points[i])
            return false;
    }
    return true;
}
}   // namespace f4m_141bd6840

// @f4 0x141bd69e0
namespace f4m_141bd69e0 {
extern const void* const DAT_142e1aed8[];

class NiPoint3;
class NiColorA;
class NiPoint2;

namespace NiGeometryData
{
    template <class T>
    class TPtrAllocation
    {
    public:
        T* m_pData;
    };

    enum DataFlags : unsigned int
    {
        DATA_FLAG_NONE = 0
    };
}

using NiGeometryData::DataFlags;

struct NiTriBasedGeomData
{
    unsigned char m_data[128];

protected:
    NiTriBasedGeomData(unsigned short usVertices,
                       NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                       NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                       NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                       NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                       unsigned short a6, DataFlags eNBTMethod, unsigned short usTriangles);
};

struct NiTriStripsData : NiTriBasedGeomData
{
    unsigned short m_usStrips;
    unsigned short m_pad;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;

    NiTriStripsData(unsigned short usVertices,
                    NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                    NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                    NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                    NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                    DataFlags eNBTMethod, unsigned short usTriangles, unsigned short usStrips,
                    unsigned short* pusStripLengths, unsigned short* pusStripLists);
};

// src: PC_PDB_2019 0x141bd69e0
NiTriStripsData::NiTriStripsData(unsigned short usVertices,
                                 NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                                 NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                                 NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                                 NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                                 DataFlags eNBTMethod, unsigned short usTriangles, unsigned short usStrips,
                                 unsigned short* pusStripLengths, unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, pkNormal, pkColor, pkTexture,
                         (unsigned short)(pkTexture.m_pData != 0), eNBTMethod, usTriangles)
{
    *(const void**)this = DAT_142e1aed8;
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace f4m_141bd69e0

// @f4 0x141bd6a80
namespace f4m_141bd6a80 {
class NiPoint2;
class NiPoint3;
class NiColorA;

class NiGeometryData
{
public:
    enum DataFlags
    {
        NBT_METHOD_NONE = 0
    };

    template <class T>
    class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation(const T* pkData) : m_pkData(pkData) {}

        const T* m_pkData;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation(T* pkData) : TConstPtrAllocation<T>(pkData) {}
    };

    virtual ~NiGeometryData();

    char geometryDataState[0x70];
};

class NiTriBasedGeomData : public NiGeometryData
{
protected:
    NiTriBasedGeomData(unsigned short usVertices,
                       TPtrAllocation<NiPoint3> pkVertex,
                       TPtrAllocation<NiPoint3> pkNormal,
                       TPtrAllocation<NiColorA> pkColor,
                       TPtrAllocation<NiPoint2> pkTexture,
                       unsigned short usNumTextureSets,
                       DataFlags eNBTMethod,
                       unsigned short usTriangles);

public:
    virtual ~NiTriBasedGeomData();

    unsigned short m_usTriangles;
    unsigned short m_usActiveTriangles;
};

class NiTriStripsData : public NiTriBasedGeomData
{
public:
    NiTriStripsData(unsigned short usVertices,
                    TPtrAllocation<NiPoint3> pkVertex,
                    TPtrAllocation<NiColorA> pkColor,
                    TPtrAllocation<NiPoint2> pkTexture,
                    unsigned short usTriangles,
                    unsigned short usStrips,
                    unsigned short* pusStripLengths,
                    unsigned short* pusStripLists);
    virtual ~NiTriStripsData();

    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
};

// src: PC_PDB_2019 0x141bd6a80
NiTriStripsData::NiTriStripsData(unsigned short usVertices,
                                 TPtrAllocation<NiPoint3> pkVertex,
                                 TPtrAllocation<NiColorA> pkColor,
                                 TPtrAllocation<NiPoint2> pkTexture,
                                 unsigned short usTriangles,
                                 unsigned short usStrips,
                                 unsigned short* pusStripLengths,
                                 unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, 0, pkColor, pkTexture, pkTexture.m_pkData ? 1 : 0, NBT_METHOD_NONE, usTriangles)
{
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace f4m_141bd6a80

// @f4 0x141bd6b10
namespace f4m_141bd6b10 {
struct NiPoint2;
struct NiPoint3;
struct NiColorA;

namespace NiGeometryData
{
    enum DataFlags : uint32_t
    {
        DATA_FLAGS_NONE = 0
    };

    template <class T>
    class TConstPtrAllocation
    {
    public:
        T* m_ptr;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    };
}

struct NiTriBasedGeomData
{
    void* vtable;
    uint8_t pad08[0x78];
};

void FUN_141bdb120(NiTriBasedGeomData* data, uint16_t vertices,
                   NiGeometryData::TPtrAllocation<NiPoint3> vertex,
                   NiGeometryData::TPtrAllocation<NiPoint3> normal,
                   NiGeometryData::TPtrAllocation<NiColorA> color,
                   NiGeometryData::TPtrAllocation<NiPoint2> texture,
                   uint16_t uvSets, NiGeometryData::DataFlags flags, uint16_t triangles);

extern unsigned char DAT_142e1aed8[];

struct NiTriStripsData : NiTriBasedGeomData
{
    uint16_t m_usStrips;
    uint8_t pad82[6];
    uint16_t* m_pusStripLengths;
    uint16_t* m_pusStripLists;

    NiTriStripsData(uint16_t usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                    NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                    NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                    NiGeometryData::DataFlags eNBTMethod, uint16_t usTriangles,
                    uint16_t usStrips, uint16_t* pusStripLengths, uint16_t* pusStripLists);
};

// src: PC_PDB_2019 0x141bd6b10
NiTriStripsData::NiTriStripsData(uint16_t usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                                 NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                                 NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                                 NiGeometryData::DataFlags eNBTMethod, uint16_t usTriangles,
                                 uint16_t usStrips, uint16_t* pusStripLengths, uint16_t* pusStripLists)
{
    NiTriBasedGeomData* base = this;
    NiGeometryData::TPtrAllocation<NiColorA> color;
    color.m_ptr = nullptr;
    uint16_t uvSets = pkTexture.m_ptr != nullptr ? 1 : 0;

    FUN_141bdb120(base, usVertices, pkVertex, pkNormal, color, pkTexture, uvSets, eNBTMethod, usTriangles);

    vtable = DAT_142e1aed8;
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace f4m_141bd6b10

// @f4 0x141bd6bb0
namespace f4m_141bd6bb0 {
// src: PC_PDB_2019 0x141bd6bb0
class NiPoint2; class NiPoint3; class NiColorA;
class NiGeometryData {
public:
    enum DataFlags { NONE = 0 };
    template <class T> class TPtrAllocation { public: T* m_pkData; TPtrAllocation() : m_pkData(0) {} };
    virtual ~NiGeometryData();
    char pad[0x78];
};
class NiTriBasedGeomData : public NiGeometryData {
protected:
    NiTriBasedGeomData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles);
};
class NiTriStripsData : public NiTriBasedGeomData {
public:
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists);
    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
};
NiTriStripsData::NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, NiGeometryData::TPtrAllocation<NiPoint3>(), NiGeometryData::TPtrAllocation<NiColorA>(), pkTexture, (unsigned short)(pkTexture.m_pkData != 0), NiGeometryData::NONE, usTriangles)
{
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace f4m_141bd6bb0

// @f4 0x141bd6c40
namespace f4m_141bd6c40 {
// src: PC_PDB_2019 0x141bd6c40
class NiPoint2; class NiPoint3; class NiColorA;
class NiGeometryData {
public:
    enum DataFlags { NONE = 0 };
    template <class T> class TPtrAllocation { public: T* m_pkData; TPtrAllocation() : m_pkData(0) {} };
    virtual ~NiGeometryData();
    char pad[0x78];
};
class NiTriBasedGeomData : public NiGeometryData {
protected:
    NiTriBasedGeomData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles);
};
class NiTriStripsData : public NiTriBasedGeomData {
public:
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists);
    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
};
NiTriStripsData::NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, pkNormal, pkColor, NiGeometryData::TPtrAllocation<NiPoint2>(), 0, eNBTMethod, usTriangles)
{
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace f4m_141bd6c40

// @f4 0x141bd6cd0
namespace f4m_141bd6cd0 {
// src: PC_PDB_2019 0x141bd6cd0
class NiPoint2; class NiPoint3; class NiColorA;
class NiGeometryData {
public:
    enum DataFlags { NONE = 0 };
    template <class T> class TPtrAllocation { public: T* m_pkData; TPtrAllocation() : m_pkData(0) {} };
    virtual ~NiGeometryData();
    char pad[0x78];
};
class NiTriBasedGeomData : public NiGeometryData {
protected:
    NiTriBasedGeomData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles);
};
class NiTriShapeData : public NiTriBasedGeomData {
public:
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkColor, unsigned int auiTriangles, unsigned short* pusTriList);
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::DataFlags eNBTMethod, unsigned int auiTriangles, unsigned short* pusTriList);
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, unsigned int auiTriangles, unsigned short* pusTriList);
    unsigned int m_uiTriListLength;
    unsigned short* m_pusTriList;
};
class NiTriStripsData : public NiTriBasedGeomData {
public:
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists);
    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkColor, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists);
};
NiTriStripsData::NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkColor, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, NiGeometryData::TPtrAllocation<NiPoint3>(), pkColor, NiGeometryData::TPtrAllocation<NiPoint2>(), 0, NiGeometryData::NONE, usTriangles)
{ m_usStrips = usStrips; m_pusStripLengths = pusStripLengths; m_pusStripLists = pusStripLists; }
}   // namespace f4m_141bd6cd0

// @f4 0x141bd6d50
namespace f4m_141bd6d50 {
class NiPoint2;
class NiPoint3;
class NiColorA;

class NiGeometryData
{
public:
    enum DataFlags
    {
        NBT_METHOD_NONE = 0
    };

    template <class T>
    class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation(const T* pkData) : m_pkData(pkData) {}

        const T* m_pkData;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation(T* pkData) : TConstPtrAllocation<T>(pkData) {}
    };

    virtual ~NiGeometryData();

    char geometryDataState[0x70];
};

class NiTriBasedGeomData : public NiGeometryData
{
protected:
    NiTriBasedGeomData(unsigned short usVertices,
                       TPtrAllocation<NiPoint3> pkVertex,
                       TPtrAllocation<NiPoint3> pkNormal,
                       TPtrAllocation<NiColorA> pkColor,
                       TPtrAllocation<NiPoint2> pkTexture,
                       unsigned short usNumTextureSets,
                       DataFlags eNBTMethod,
                       unsigned short usTriangles);

public:
    virtual ~NiTriBasedGeomData();

    unsigned short m_usTriangles;
    unsigned short m_usActiveTriangles;
};

class NiTriStripsData : public NiTriBasedGeomData
{
public:
    NiTriStripsData(unsigned short usVertices,
                    TPtrAllocation<NiPoint3> pkVertex,
                    TPtrAllocation<NiPoint3> pkNormal,
                    DataFlags eNBTMethod,
                    unsigned short usTriangles,
                    unsigned short usStrips,
                    unsigned short* pusStripLengths,
                    unsigned short* pusStripLists);
    virtual ~NiTriStripsData();

    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
};

// src: PC_PDB_2019 0x141bd6d50
NiTriStripsData::NiTriStripsData(unsigned short usVertices,
                                 TPtrAllocation<NiPoint3> pkVertex,
                                 TPtrAllocation<NiPoint3> pkNormal,
                                 DataFlags eNBTMethod,
                                 unsigned short usTriangles,
                                 unsigned short usStrips,
                                 unsigned short* pusStripLengths,
                                 unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, pkNormal, 0, 0, 0, eNBTMethod, usTriangles)
{
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace f4m_141bd6d50

// @f4 0x141bd6de0
namespace f4m_141bd6de0 {
class NiPoint2;
class NiPoint3;
class NiColorA;

class NiGeometryData
{
public:
    enum DataFlags
    {
        NBT_METHOD_NONE = 0
    };

    template <class T>
    class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation(const T* pkData) : m_pkData(pkData) {}

        const T* m_pkData;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation(T* pkData) : TConstPtrAllocation<T>(pkData) {}
    };

    virtual ~NiGeometryData();

    char geometryDataState[0x70];
};

class NiTriBasedGeomData : public NiGeometryData
{
protected:
    NiTriBasedGeomData(unsigned short usVertices,
                       TPtrAllocation<NiPoint3> pkVertex,
                       TPtrAllocation<NiPoint3> pkNormal,
                       TPtrAllocation<NiColorA> pkColor,
                       TPtrAllocation<NiPoint2> pkTexture,
                       unsigned short usNumTextureSets,
                       DataFlags eNBTMethod,
                       unsigned short usTriangles);

public:
    virtual ~NiTriBasedGeomData();

    unsigned short m_usTriangles;
    unsigned short m_usActiveTriangles;
};

class NiTriStripsData : public NiTriBasedGeomData
{
public:
    NiTriStripsData(unsigned short usVertices,
                    TPtrAllocation<NiPoint3> pkVertex,
                    unsigned short usTriangles,
                    unsigned short usStrips,
                    unsigned short* pusStripLengths,
                    unsigned short* pusStripLists);
    virtual ~NiTriStripsData();

    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
};

// src: PC_PDB_2019 0x141bd6de0
NiTriStripsData::NiTriStripsData(unsigned short usVertices,
                                 TPtrAllocation<NiPoint3> pkVertex,
                                 unsigned short usTriangles,
                                 unsigned short usStrips,
                                 unsigned short* pusStripLengths,
                                 unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, 0, 0, 0, 0, NBT_METHOD_NONE, usTriangles)
{
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace f4m_141bd6de0

// @f4 0x141bd6e60
namespace f4m_141bd6e60 {
struct Object
{
	void** pVtable;
	char pad08[0x78];
	unsigned short u80;
	char pad82[0x6];
	unsigned __int64 u88;
	unsigned __int64 u90;
};
extern void* DAT_142e1aed8[];
void FUN_141bdb180(Object* apThis);

Object* FUN_141bd6e60(Object* apThis)
{
	FUN_141bdb180(apThis);
	apThis->pVtable = DAT_142e1aed8;
	apThis->u80 = 0;
	apThis->u88 = 0;
	apThis->u90 = 0;
	return apThis;
}
}   // namespace f4m_141bd6e60

// @f4 0x141bd6fa0
namespace f4m_141bd6fa0 {
// src: RTTI (.?AVNiTriStripsData@@); fields from this function, names from the modding community (Gamebryo)
class NiTriStripsData {
public:
    virtual ~NiTriStripsData();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    uint16_t* stripLengths;  // 88
    uint16_t* stripLists;    // 90
};

// src: modding community (NiTriBasedGeomData::GetTriangleIndices, overridden by NiTriStripsData) and RTTI. Finds the
// strip that holds triangle index and returns its three vertex indices, swapping the first two on odd triangles so
// every triangle keeps the same winding.
void GetTriangleIndices(NiTriStripsData* data, uint16_t index, uint16_t& i0, uint16_t& i1, uint16_t& i2)
{
    uint16_t* strip = data->stripLists;
    uint16_t triangles;
    uint16_t j = 0;
    while (index >= (triangles = data->stripLengths[j] - 2)) {
        index -= triangles;
        strip += data->stripLengths[j++];
    }
    if (index & 1) {
        i0 = strip[index + 1];
        i1 = strip[index];
    } else {
        i0 = strip[index];
        i1 = strip[index + 1];
    }
    i2 = strip[index + 2];
}
}   // namespace f4m_141bd6fa0
