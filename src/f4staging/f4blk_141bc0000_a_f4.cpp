// src/f4staging/f4blk_141bc0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>

// @f4 0x141bca2e0
namespace f4m_141bca2e0 {
// src: PC_PDB_2019 0x141bca2e0
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(char* manager, int32_t* state);

struct NiPoint3;

struct NiGeometryData
{
    enum DataFlags { NBT_METHOD_NONE = 0 };
    template <class T> struct TPtrAllocation { T* pointer; };
};

namespace FUN_141bd6260
{
struct NiTriShapeData
{
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                   NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::DataFlags eNBTMethod,
                   unsigned int uiTriangles, unsigned short* pusTriList);
    void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    void operator delete(void*) {}

    void* vtable;
    uint8_t geometryState[0x90 - 8];
};
}
using FUN_141bd6260::NiTriShapeData;

namespace FUN_141bc9bb0
{
struct NiTriBasedGeom
{
    NiTriBasedGeom(NiTriShapeData* pkModelData);
    virtual ~NiTriBasedGeom();
};
}
using FUN_141bc9bb0::NiTriBasedGeom;

struct NiTriShape : NiTriBasedGeom
{
    NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
               NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::DataFlags eNBTMethod,
               unsigned short usTriangles, unsigned short* pusTriList);
    virtual ~NiTriShape();
};

NiTriShape::NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                       NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::DataFlags eNBTMethod,
                       unsigned short usTriangles, unsigned short* pusTriList)
    : NiTriBasedGeom(new NiTriShapeData(usVertices, pkVertex, pkNormal, eNBTMethod, usTriangles, pusTriList))
{
}
}   // namespace f4m_141bca2e0

// @f4 0x141bca550
namespace f4m_141bca550 {
// src: PC_PDB_2019 0x141bca550

class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(ptrdiff_t offset);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* buffer, size_t bytes);

    virtual size_t DoWrite(const void* buffer, size_t bytes);
    template<class T> void Read(T& value) { absoluteCurrentPos += DoRead(&value, sizeof(T)); }
    void ReadBytes(void* data, unsigned int size) { absoluteCurrentPos += DoRead(data, size); }
    size_t absoluteCurrentPos;
};

class NiStream
{
public:
    unsigned char prefix[8];
    struct { unsigned int version; } m_BSStreamHeader;
    unsigned char state[0x38c];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    unsigned char remaining[0x350];
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void LoadBinary(NiStream& stream);
    // PC_PDB_2019 identifies this folded base routine as NiObject::LinkObject.
    void FUN_141b94a40(NiStream&);
    unsigned int refCount;
};
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class ScrapHeap
{
public:
    void* Allocate(size_t, size_t);
    void Deallocate(void*);
};
class MemoryManager
{
public:
    void* Allocate(size_t, unsigned int, bool);
    ScrapHeap* GetThreadScrapHeap();
    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};

class GeometryDataLoader;
struct GeometryDataLoaderVTable
{
    void* other[40];
    void* (*Acquire)(GeometryDataLoader*, unsigned int&, void*, unsigned int, unsigned __int64);
    void (*Release)(GeometryDataLoader*, void*);
};
class GeometryDataLoader { public: GeometryDataLoaderVTable* table; };
extern "C" GeometryDataLoader* DAT_145c08f08;

namespace BSGraphics { class TriShape; }

class NiSkinPartition : public NiObject
{
public:
    class Partition
    {
    public:
        static void* operator new[](size_t size) throw() { return MemoryManager::GetSingleton()->Allocate(size, 0, false); }
        BSGraphics::TriShape* shape;
        unsigned __int64 vertexDesc;
        void* buffers[8];
        unsigned int counts;
        Partition() : shape(0), vertexDesc(0)
        {
            buffers[0] = 0;
            buffers[1] = 0;
            buffers[2] = 0;
            buffers[3] = 0;
            buffers[4] = 0;
            buffers[5] = 0;
            buffers[6] = 0;
            buffers[7] = 0;
            counts = 0;
        }
        ~Partition();
        void LoadBinary(NiStream&, void*, bool);
    };
    virtual void LoadBinary(NiStream& kStream);
    unsigned int m_uiPartitions;
    Partition* m_pkPartitions;
    void* pPositions;
    unsigned int uiVertexCount;
};
static_assert(sizeof(NiSkinPartition::Partition) == 88, "partition layout");

void NiSkinPartition::LoadBinary(NiStream& kStream)
{
    NiObject::FUN_141b94a40(kStream);
    kStream.m_pkIstr->Read(m_uiPartitions);
    if (m_uiPartitions)
    {
        m_pkPartitions = new Partition[m_uiPartitions];
        bool keepPositions = false;
        void* geometry = 0;
        if (kStream.m_BSStreamHeader.version >= 101)
        {
            unsigned int uivertexDataSize, uivertexStride;
            unsigned __int64 uivertexDesc;
            kStream.m_pkIstr->Read(uivertexDataSize);
            kStream.m_pkIstr->Read(uivertexStride);
            kStream.m_pkIstr->Read(uivertexDesc);
            uiVertexCount = uivertexDataSize / uivertexStride;
            void* buffer = MemoryManager::GetSingleton()->GetThreadScrapHeap()->Allocate(2 * uivertexDataSize, 8);
            kStream.m_pkIstr->ReadBytes(buffer, uivertexDataSize);
            geometry = DAT_145c08f08->table->Acquire(DAT_145c08f08, uivertexDataSize, buffer, uivertexStride, uivertexDesc);
            if (uivertexDataSize)
            {
                keepPositions = true;
                pPositions = buffer;
            }
            else
            {
                MemoryManager::GetSingleton()->GetThreadScrapHeap()->Deallocate(buffer);
            }
        }
        for (unsigned int i = 0; i < m_uiPartitions; ++i)
            m_pkPartitions[i].LoadBinary(kStream, geometry, keepPositions);
        if (geometry)
            DAT_145c08f08->table->Release(DAT_145c08f08, geometry);
    }
}
}   // namespace f4m_141bca550

// @f4 0x141bcab50
namespace f4m_141bcab50 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
class NiObject {
public:
    virtual ~NiObject();
protected:
    // NiObject::NiObject  // src: PC_PDB_2019 0x141b94ee0
    NiObject();
    uint32_t refCount;
};

// src: RTTI
class NiSkinPartition : public NiObject {
public:
    NiSkinPartition() { field018 = 0; field010 = 0; field020 = 0; }
    static NiObject* CreateObject();

    uint32_t field010;  // src: reasoned (+0x10)
    uint32_t unk014;  // src: reasoned (not set by the constructor)
    void* field018;  // src: reasoned (+0x18)
    void* field020;  // src: reasoned (+0x20)
    uint64_t unk028;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141bcab50
NiObject* NiSkinPartition::CreateObject()
{
    MemoryContextScope context(0x3D);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(NiSkinPartition), 0, false);
    if (memory) {
        return new (memory) NiSkinPartition;
    }
    return 0;
}
}   // namespace f4m_141bcab50

// @f4 0x141bcad50
namespace f4m_141bcad50 {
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
    char streamHeader[8];
    unsigned m_uiNifFileVersion;
    char streamState[0x398 - 12];
    NiBinaryStream* m_pkIstr;
    void Read(void* dest, size_t bytes) { m_pkIstr->Read(dest, bytes); }
    template<class T> void Read(T& value) { m_pkIstr->Read(&value, sizeof(T)); }
};

class MemoryManager;
class ScrapHeap;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void* FUN_141b3d6c0(size_t stSizeInBytes);
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned* apuiInitFence);
extern ScrapHeap* FUN_141b0e470(MemoryManager* self);
extern void* FUN_141b13f70(ScrapHeap* self, size_t aSize, size_t aAlignment);
extern void FUN_141b14580(ScrapHeap* self, void* apMem);
extern void* FUN_141b0efd0(MemoryManager* self, size_t aSize, unsigned auiAlignment, bool abAlignmentRequired);

struct BSGeometrySegmentData;
struct NiObjectMethods {
    void* destructor;
    void (*deleteThis)(BSGeometrySegmentData*);
    void* inherited[25];
    void (*loadBinary)(BSGeometrySegmentData*, NiStream&);
};
struct BSGeometrySegmentData {
    const NiObjectMethods* methods;
    int refCount;
    char data[0x40 - 12];
    BSGeometrySegmentData();
    void EnableAllSegments();
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), size, 0, false);
    }
};

struct BSRendererMethods {
    void* destructor;
    void* inherited[3];
    void* (*createGeometry)(void*, void*, unsigned __int64, void*, int);
};
struct BSRenderer { const BSRendererMethods* methods; };
extern BSRenderer* DAT_145c08f08;

class NiSkinPartition {
public:
    class Partition {
    public:
        void* pRendererData;
        unsigned __int64 uiVertexDesc;
        BSGeometrySegmentData* spSegmentData;
        unsigned short* m_pusBones;
        float* m_pfWeights;
        unsigned short* m_pusVertexMap;
        unsigned char* m_pucBonePalette;
        unsigned short* m_pusTriList;
        unsigned short* m_pusStripLengths;
        unsigned short m_usVertices;
        unsigned short m_usTriangles;
        unsigned short m_usBones;
        unsigned short m_usStrips;
        unsigned short m_usBonesPerVertex;
        unsigned char m_ucLODLevel;
        bool m_bGlobalVB;

        __forceinline void AdjustOffset(unsigned attr) {
            unsigned off = (unsigned)(uiVertexDesc >> (4 * attr - 2)) & 0x3c;
            if (off >= 8) {
                off -= 8;
                uiVertexDesc = (uiVertexDesc & ~(0xfULL << (4 * attr))) | ((unsigned __int64)off << (4 * attr - 2));
            }
        }
        void LoadBinary(NiStream& kStream, void* apVB, bool abDynamicPos);
        unsigned GetStripLengthSum() const;
    };
};

// src: PC_PDB_2019 0x141bcad50
void NiSkinPartition::Partition::LoadBinary(NiStream& kStream, void* apVB, bool abDynamicPos) {
    kStream.Read(m_usVertices);
    kStream.Read(m_usTriangles);
    kStream.Read(m_usBones);
    kStream.Read(m_usStrips);
    kStream.Read(m_usBonesPerVertex);

    m_pusBones = static_cast<unsigned short*>(FUN_141b3d6c0(m_usBones * sizeof(unsigned short)));
    kStream.Read(m_pusBones, m_usBones * sizeof(unsigned short));

    bool bHasMap;
    kStream.Read(bHasMap);
    if (bHasMap) {
        m_pusVertexMap = static_cast<unsigned short*>(FUN_141b3d6c0(m_usVertices * sizeof(unsigned short)));
        kStream.Read(m_pusVertexMap, m_usVertices * sizeof(unsigned short));
    }

    unsigned uiNumWeights = m_usVertices * m_usBonesPerVertex;
    bool bHasWeights;
    kStream.Read(bHasWeights);
    if (bHasWeights) {
        m_pfWeights = static_cast<float*>(FUN_141b3d6c0(uiNumWeights * sizeof(float)));
        kStream.Read(m_pfWeights, uiNumWeights * sizeof(float));
    }

    unsigned uiNumIndices;
    if (m_usStrips == 0) {
        uiNumIndices = m_usTriangles * 3;
    } else {
        m_pusStripLengths = static_cast<unsigned short*>(FUN_141b3d6c0(m_usStrips * sizeof(unsigned short)));
        kStream.Read(m_pusStripLengths, m_usStrips * sizeof(unsigned short));
        uiNumIndices = GetStripLengthSum();
    }

    bool bHasList;
    kStream.Read(bHasList);
    if (bHasList) {
        m_pusTriList = static_cast<unsigned short*>(FUN_141b3d6c0(uiNumIndices * sizeof(unsigned short)));
        kStream.Read(m_pusTriList, uiNumIndices * sizeof(unsigned short));
    }

    bool bHasPalette;
    kStream.Read(bHasPalette);
    if (bHasPalette) {
        m_pucBonePalette = static_cast<unsigned char*>(FUN_141b3d6c0(uiNumWeights));
        kStream.Read(m_pucBonePalette, uiNumWeights);
    }

    kStream.Read(m_ucLODLevel);
    if (kStream.m_uiNifFileVersion >= 0x4f)
        kStream.Read(m_bGlobalVB);

    if (kStream.m_uiNifFileVersion >= 0x65) {
        kStream.Read(uiVertexDesc);
        if (abDynamicPos) {
            unsigned __int64* pDesc = &uiVertexDesc;
            *pDesc &= ~(1ULL << 44);
            *pDesc |= (1ULL << 62) | (1ULL << 54);
            unsigned size = (unsigned)(uiVertexDesc << 2) & 0x3c;
            uiVertexDesc = (uiVertexDesc & ~0xcfULL) | ((((size - 8) & ~0x300ULL) | 0xc0ULL) >> 2);
            AdjustOffset(2); AdjustOffset(3); AdjustOffset(4); AdjustOffset(5); AdjustOffset(6);
            AdjustOffset(7); AdjustOffset(8); AdjustOffset(9); AdjustOffset(10);
            uiVertexDesc &= 0xffffff2fffffffffULL;
            uiVertexDesc |= 0x2000000000ULL;
        }

        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        unsigned short* pusIndices = static_cast<unsigned short*>(
            FUN_141b13f70(FUN_141b0e470(reinterpret_cast<MemoryManager*>(DAT_1438cc980)),
                          (int)(m_usTriangles * 3) * sizeof(unsigned short), 8));
        unsigned uiNumTriIndices = m_usTriangles * 3;
        kStream.Read(pusIndices, uiNumTriIndices * sizeof(unsigned short));
        pRendererData = DAT_145c08f08->methods->createGeometry(DAT_145c08f08, apVB, uiVertexDesc, pusIndices,
                                                              m_usTriangles * 3);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(reinterpret_cast<MemoryManager*>(DAT_1438cc980)), pusIndices);
    }

    if (kStream.m_uiNifFileVersion >= 0x66) {
        bool bhassegdata;
        kStream.Read(bhassegdata);
        if (bhassegdata) {
            BSGeometrySegmentData* pSegData = new BSGeometrySegmentData();
            BSGeometrySegmentData* old = spSegmentData;
            if (old != pSegData) {
                if (pSegData)
                    _InterlockedIncrement((long*)&pSegData->refCount);
                spSegmentData = pSegData;
                if (old && _InterlockedDecrement((long*)&old->refCount) == 0)
                    old->methods->deleteThis(old);
            }
            spSegmentData->methods->loadBinary(spSegmentData, kStream);
            spSegmentData->EnableAllSegments();
        }
    }
}
}   // namespace f4m_141bcad50
