// src/f4staging/f4blk_141bc0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141bca000
namespace f4m_141bca000 {
struct Ptr {
    void* p;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142e18c08[];

void* FUN_141bd6060(void*, uint16_t, Ptr, Ptr, void*, uint32_t, int, void*);
void FUN_141bc9bb0(void*, void*) throw();
void FUN_141b0f450(void*, void*) throw();

void* FUN_141bca000(void* self, uint16_t count, Ptr a, Ptr b, void* c, uint32_t d, uint16_t e, void* f)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* data = DAT_1438cc980.Allocate(0x90, 0, false);
    if (data)
    {
        data = FUN_141bd6060(data, count, a, b, c, d, e, f);
    }
    FUN_141bc9bb0(self, data);
    ((void**)self)[0] = (void*)DAT_142e18c08;
    return self;
}
}   // namespace f4m_141bca000

// @f4 0x141bca0c0
namespace f4m_141bca0c0 {
struct Ptr {
    void* p;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142e18c08[];

void FUN_141b0f450(void*, void*) throw();
void* FUN_141bd60f0(void*, uint16_t, Ptr, Ptr, uint32_t, void*);
void FUN_141bc9bb0(void*, void*) throw();

void* FUN_141bca0c0(void* self, uint16_t usVertices, Ptr pkVertex, Ptr pkTexture, uint16_t usTriangles, void* pusTriList)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* data = DAT_1438cc980.Allocate(0x90, 0, false);
    if (data)
    {
        data = FUN_141bd60f0(data, usVertices, pkVertex, pkTexture, usTriangles, pusTriList);
    }
    FUN_141bc9bb0(self, data);
    ((void**)self)[0] = DAT_142e18c08;
    return self;
}
}   // namespace f4m_141bca0c0

// @f4 0x141bca170
namespace f4m_141bca170 {
struct Ptr {
    void* p;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142e18c08[];

void FUN_141b0f450(void*, void*) throw();
void* FUN_141bd6170(void*, uint16_t, Ptr, Ptr, void*, uint32_t, int, void*);
void FUN_141bc9bb0(void*, void*) throw();

void* FUN_141bca170(void* self, uint16_t usVertices, Ptr pkVertex, Ptr pkNormal, void* pkColor, uint32_t eNBTMethod, uint16_t usTriangles, void* pusTriList)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* data = DAT_1438cc980.Allocate(0x90, 0, false);
    if (data)
    {
        data = FUN_141bd6170(data, usVertices, pkVertex, pkNormal, pkColor, eNBTMethod, usTriangles, pusTriList);
    }
    FUN_141bc9bb0(self, data);
    ((void**)self)[0] = DAT_142e18c08;
    return self;
}
}   // namespace f4m_141bca170

// @f4 0x141bca230
namespace f4m_141bca230 {
struct Ptr {
    void* p;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142e18c08[];

void FUN_141b0f450(void*, void*) throw();
void* FUN_141bd61f0(void*, uint16_t, Ptr, Ptr, uint32_t, void*);
void FUN_141bc9bb0(void*, void*) throw();

void* FUN_141bca230(void* self, uint16_t usVertices, Ptr pkVertex, Ptr pkColor, uint16_t usTriangles, void* pusTriList)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* data = DAT_1438cc980.Allocate(0x90, 0, false);
    if (data)
    {
        data = FUN_141bd61f0(data, usVertices, pkVertex, pkColor, usTriangles, pusTriList);
    }
    FUN_141bc9bb0(self, data);
    ((void**)self)[0] = DAT_142e18c08;
    return self;
}
}   // namespace f4m_141bca230

// @f4 0x141bca390
namespace f4m_141bca390 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* manager, int* state);
extern "C" void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

struct NiPoint3;

class NiGeometryData {
public:
    template <class T>
    class TConstPtrAllocation {
    public:
        T* pointer;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T> {
    };
};

class NiTriShapeData;
class NiTriBasedGeom {
public:
    const void* vtable;
};
class NiTriShape;

extern "C" NiTriShapeData* FUN_141bd62e0(void* memory, uint16_t vertexCount,
                                         NiGeometryData::TPtrAllocation<NiPoint3> vertices,
                                         uint16_t triangleCount, uint16_t* triangles);
extern "C" NiTriBasedGeom* FUN_141bc9bb0(NiTriShape* shape, NiTriShapeData* data);

extern const void* const DAT_142e18c08[];

class NiTriShape : public NiTriBasedGeom {
public:
    NiTriShape(uint16_t usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
               uint16_t usTriangles, uint16_t* pusTriList);
};

// src: PC_PDB_2019 0x141bca390
NiTriShape::NiTriShape(uint16_t usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                       uint16_t usTriangles, uint16_t* pusTriList)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    void* memory = FUN_141b0efd0(DAT_1438cc980, 0x90, 0, false);
    NiTriShapeData* data = memory ? FUN_141bd62e0(memory, usVertices, pkVertex, usTriangles, pusTriList) : 0;

    FUN_141bc9bb0(this, data);
    vtable = DAT_142e18c08;
}
}   // namespace f4m_141bca390

// @f4 0x141bca440
namespace f4m_141bca440 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e18c08[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141bca440();
};
// Base class constructor.
void FUN_141bc9bb0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141bca440()
{
    FUN_141bc9bb0(this);
    vftable = DAT_142e18c08;
    return this;
}
}   // namespace f4m_141bca440

// @f4 0x141bca470
namespace f4m_141bca470 {
struct DispatchObject141bca470 { const void* dispatch; };
extern const char DAT_142e18c08[];
void FUN_141bc9b50(DispatchObject141bca470* self);

void FUN_141bca470(DispatchObject141bca470* self)
{
    self->dispatch = DAT_142e18c08;
    FUN_141bc9b50(self);
}
}   // namespace f4m_141bca470

// @f4 0x141bca490
namespace f4m_141bca490 {
void FUN_141bc9af0();

void FUN_141bca490(void)
{
    FUN_141bc9af0();
    return;
}
}   // namespace f4m_141bca490

// @f4 0x141bca4a0
namespace f4m_141bca4a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e18c08[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141bca4a0();
};
// Base class constructor.
void FUN_141bc9be0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141bca4a0()
{
    FUN_141bc9be0(this);
    vftable = DAT_142e18c08;
    return this;
}
}   // namespace f4m_141bca4a0

// @f4 0x141bca4e0
namespace f4m_141bca4e0 {
extern const void* const DAT_142e18c08[];
void FUN_141bc9b50(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI NiTriShape; REASONED; destroys the object and conditionally releases its storage.
void* DeleteNiTriShape(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142e18c08;
    FUN_141bc9b50(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, true);
    }
    return object;
}
}   // namespace f4m_141bca4e0

// @f4 0x141bca540
namespace f4m_141bca540 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a3e8;

class NiTriShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTriShape::GetRTTI() const
{
    return &DAT_145c0a3e8;
}
}   // namespace f4m_141bca540

// @f4 0x141bca800
namespace f4m_141bca800 {
void FUN_141b94a50();

void FUN_141bca800(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_141bca800

// @f4 0x141bca810
namespace f4m_141bca810 {
void FUN_141b94a60();

void FUN_141bca810(void)
{
    FUN_141b94a60();
    return;
}
}   // namespace f4m_141bca810

// @f4 0x141bca820
namespace f4m_141bca820 {
// src: PC_PDB_2019 0x141bca820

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
    template<class T> void Write(const T& value) { absoluteCurrentPos += DoWrite(&value, sizeof(T)); }
    template<class T> void WriteArray(const T* values, unsigned int count) { absoluteCurrentPos += DoWrite(values, count * static_cast<unsigned int>(sizeof(T))); }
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
    virtual void SaveBinary(NiStream& stream);
    unsigned int refCount;
};
namespace BSGraphics
{
    class TriShape;
    class TriShapeDataAccess
    {
    public:
        unsigned char state[40];
        const unsigned char* vertexData;
    };

    class Renderer
    {
    public:
        // BSGraphics::Renderer::GetDynamicTriShapeStaticDataAccess, PC_PDB_2019.
        TriShapeDataAccess* FUN_141d0dd30(TriShape* shape, bool readOnly);
        void ReleaseTriShapeDataAccess(TriShapeDataAccess* access);
    };
}
extern "C" BSGraphics::Renderer DAT_1461e0900;

class NiSkinPartition : public NiObject
{
public:
    class Partition
    {
    public:
        BSGraphics::TriShape* shape;
        unsigned __int64 vertexDesc;
        unsigned char remaining[72];
        void SaveBinary(NiStream& stream, unsigned int vertexCount);
    };
    virtual void SaveBinary(NiStream& kStream);
    unsigned int m_uiPartitions;
    Partition* m_pkPartitions;
    void* pPositions;
    unsigned int uiVertexCount;
};
static_assert(sizeof(NiSkinPartition::Partition) == 88, "partition layout");
static_assert(sizeof(NiSkinPartition) == 48, "packet layout");

void NiSkinPartition::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
    kStream.m_pkOstr->Write(m_uiPartitions);
    if (m_pkPartitions)
    {
        unsigned int uistride = static_cast<unsigned int>((m_pkPartitions->vertexDesc << 2) & 0x3c);
        unsigned int uivertexdatasize = uistride * uiVertexCount;
        kStream.m_pkOstr->Write(uivertexdatasize);
        kStream.m_pkOstr->Write(uistride);
        kStream.m_pkOstr->Write(m_pkPartitions->vertexDesc);
        BSGraphics::TriShapeDataAccess* access = DAT_1461e0900.FUN_141d0dd30(m_pkPartitions->shape, true);
        kStream.m_pkOstr->WriteArray(access->vertexData, uivertexdatasize);
        DAT_1461e0900.ReleaseTriShapeDataAccess(access);
        for (unsigned int i = 0; i < m_uiPartitions; ++i)
            m_pkPartitions[i].SaveBinary(kStream, uiVertexCount);
    }
}
}   // namespace f4m_141bca820

// @f4 0x141bca970
namespace f4m_141bca970 {
// NiSkinPartition equality: the base NiObject comparison, the partition count, then every
// partition's scalars, bones, vertex map, weights, triangles or strips, and bone palette.

class NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    void* m_pUnk08;                         // 0x08
};

class NiSkinPartition : public NiObject
{
public:
    class Partition
    {
    public:
        unsigned int GetStripLengthSum() const;

        void* pRendererData;                // 0x00
        unsigned __int64 uiVertexDesc;      // 0x08
        void* pSegmentData;                 // 0x10
        unsigned short* m_pusBones;         // 0x18
        float* m_pfWeights;                 // 0x20
        unsigned short* m_pusVertexMap;     // 0x28
        unsigned char* m_pucBonePalette;    // 0x30
        unsigned short* m_pusTriList;       // 0x38
        unsigned short* m_pusStripLengths;  // 0x40
        unsigned short m_usVertices;        // 0x48
        unsigned short m_usTriangles;       // 0x4a
        unsigned short m_usBones;           // 0x4c
        unsigned short m_usStrips;          // 0x4e
        unsigned short m_usBonesPerVertex;  // 0x50
        unsigned char m_ucLODLevel;         // 0x52
        bool m_bGlobalVB;                   // 0x53
    };

    virtual bool IsEqual(NiObject* pkObject);

    unsigned int m_uiPartitions;            // 0x10
    Partition* m_pkPartitions;              // 0x18
    void* pPositions;                       // 0x20
    unsigned int uiVertexCount;             // 0x28
};

// src: PC_PDB_2019 0x141bca970
bool NiSkinPartition::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiSkinPartition* pkPart = (NiSkinPartition*)pkObject;
    unsigned int uiPartitions = m_uiPartitions;
    if (uiPartitions != pkPart->m_uiPartitions)
        return false;

    unsigned int ui = 0;
    if (uiPartitions != 0)
    {
        Partition* pkThis = m_pkPartitions;
        Partition* pkOther = pkPart->m_pkPartitions;
        while (ui < uiPartitions)
        {
            if (pkThis->m_usVertices != pkOther->m_usVertices)
                return false;
            if (pkThis->m_usTriangles != pkOther->m_usTriangles)
                return false;
            if (pkThis->m_usBones != pkOther->m_usBones)
                return false;
            if (pkThis->m_usStrips != pkOther->m_usStrips)
                return false;
            if (pkThis->m_usBonesPerVertex != pkOther->m_usBonesPerVertex)
                return false;

            if (memcmp(pkThis->m_pusBones, pkOther->m_pusBones,
                pkThis->m_usBones * sizeof(unsigned short)) != 0)
                return false;
            if (memcmp(pkThis->m_pusVertexMap, pkOther->m_pusVertexMap,
                pkThis->m_usVertices * sizeof(unsigned short)) != 0)
                return false;

            unsigned int uiBoneCount = pkThis->m_usBonesPerVertex * pkThis->m_usVertices;
            if (memcmp(pkThis->m_pfWeights, pkOther->m_pfWeights,
                uiBoneCount * sizeof(float)) != 0)
                return false;

            if (pkThis->m_usStrips == 0)
            {
                if (memcmp(pkThis->m_pusTriList, pkOther->m_pusTriList,
                    pkThis->m_usTriangles * (3 * sizeof(unsigned short))) != 0)
                    return false;
            }
            else
            {
                if (memcmp(pkThis->m_pusStripLengths, pkOther->m_pusStripLengths,
                    pkThis->m_usStrips * sizeof(unsigned short)) != 0)
                    return false;
                if (memcmp(pkThis->m_pusTriList, pkOther->m_pusTriList,
                    pkThis->GetStripLengthSum() * sizeof(unsigned short)) != 0)
                    return false;
            }

            if ((NULL == pkThis->m_pucBonePalette) != (NULL == pkOther->m_pucBonePalette))
                return false;
            if (pkThis->m_pucBonePalette != NULL &&
                memcmp(pkThis->m_pucBonePalette, pkOther->m_pucBonePalette, uiBoneCount) != 0)
                return false;

            ui++;
            pkOther++;
            pkThis++;
        }
    }

    return true;
}
}   // namespace f4m_141bca970

// @f4 0x141bcac50
namespace f4m_141bcac50 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7(void*);
};


extern Object3* DAT_145c08f08;
void FUN_141b3d920(void*);

void FUN_141bcac50(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        apArg1->m10 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    FUN_141b3d920(apArg1->m18);
    FUN_141b3d920(apArg1->m20);
    FUN_141b3d920(apArg1->m28);
    FUN_141b3d920(apArg1->m30);
    FUN_141b3d920(apArg1->m38);
    FUN_141b3d920(apArg1->m40);
    if (apArg1->m0 != 0)
    {
        DAT_145c08f08->vf7(apArg1->m0);
        apArg1->m0 = 0;
    }
    if (apArg1->m10 != 0)
    {
        Object2* value10 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value10->vf1();
        }
    }
}
}   // namespace f4m_141bcac50
