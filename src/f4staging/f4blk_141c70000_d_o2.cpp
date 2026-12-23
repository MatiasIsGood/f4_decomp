// src/f4staging/f4blk_141c70000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141c7d160
namespace f4m_141c7d160 {
void* NiMalloc(size_t uiSize);

class NiCloningProcess;

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiObject
{
public:
    virtual ~NiObject();
    long uiRefCount;
};

class NiAdditionalGeometryData;
class NiPoint2;

template <class T> class NiPointer
{
public:
    T* m_pObject;
};

// Layout not in the pdb (8 bytes).
class BSReadWriteLock
{
public:
    unsigned long long uiUnknown00;   // meaning unknown
};

class NiGeometryData : public NiObject
{
public:
    // Layout not in the pdb (8 bytes).
    template <class T> class TPtrAllocation
    {
    public:
        unsigned long long uiUnknown00;   // meaning unknown
    };

    unsigned short m_usVertices;
    unsigned short m_usID;
    unsigned short m_usDirtyFlags;
    unsigned short m_usDataFlags;
    unsigned long long uiUnknown18;   // no field here in the pdb
    NiBound m_kBound;
    TPtrAllocation<NiPoint3> VertexA;
    TPtrAllocation<NiPoint3> NormalA;
    TPtrAllocation<NiColorA> ColorA;
    TPtrAllocation<NiPoint2> TextureA;
    BSReadWriteLock VBLock;
    unsigned int m_uiMaterialCRC;
    NiPointer<NiAdditionalGeometryData> m_spAdditionalGeomData;
    unsigned char m_ucKeepFlags;
    unsigned char m_ucCompressFlags;
    bool m_bSaveVertexData;
    bool m_bIgnoreKeepFlags;
};

// The pdb size of NiPSysData (176) needs 16-byte alignment.
class __declspec(align(16)) NiParticlesData : public NiGeometryData
{
public:
    unsigned long long uiUnknown70;   // meaning unknown
    unsigned long long uiUnknown78;   // meaning unknown
    unsigned long long uiUnknown80;   // meaning unknown
    unsigned long long uiUnknown88;   // meaning unknown
};

struct NiParticleInfo;

class NiPSysData : public NiParticlesData
{
public:
    void CopyMembers(NiPSysData* pkDest, NiCloningProcess& kCloning);

    NiParticleInfo* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles;
    unsigned short m_usAddedParticlesBase;
};

class BSStripPSysData : public NiPSysData
{
public:
    // One point of a strip (184 bytes, see UpdatePoints); type and field names are guesses.
    struct StripPoint
    {
        NiPoint3 kPosition;
        NiPoint3 kUnknown0C;   // meaning unknown
        NiPoint3 kUnknown18;   // meaning unknown
        NiPoint3 kUnknown24;   // meaning unknown
        NiPoint3 kUnknown30;   // meaning unknown
        NiPoint3 kUnknown3C;   // meaning unknown
        NiPoint3 kUnknown48;   // meaning unknown
        NiPoint3 kUnknown54;   // meaning unknown
        NiPoint3 kUnknown60;   // meaning unknown
        NiPoint3 kUnknown6C;   // meaning unknown
        NiPoint3 kUnknown78;   // meaning unknown
        NiPoint3 kUnknown84;   // meaning unknown
        NiPoint3 kUnknown90;   // meaning unknown
        NiColorA kColor;
        float fUnknownAC;      // meaning unknown
        float fUnknownB0;      // meaning unknown
        float fTime;
    };

    // Field names are guesses (from CreatePointData, GetPointCount and UpdatePoints).
    struct StripData
    {
        StripPoint* pPoints;
        int iPointCount;
        int iUnknown0C;        // meaning unknown
        int iMaxPointCount;
        int iUnknown14;        // meaning unknown
        int iUnknown18;        // meaning unknown
        float fLastUpdateTime;
        float fUnknown20;      // meaning unknown
    };

    void CopyMembers(BSStripPSysData* pkDest, NiCloningProcess& kCloning);

    StripData* pStripList;
    float fStartCapSize;
    float fEndCapSize;
    float fPointAge;
    unsigned short usMaxPointCount;
    bool bDoZPrePass;
};

// src: PC_PDB_2019 0x141c7d160
void BSStripPSysData::CopyMembers(BSStripPSysData* pkDest, NiCloningProcess& kCloning)
{
    NiPSysData::CopyMembers(pkDest, kCloning);

    pkDest->usMaxPointCount = usMaxPointCount;
    pkDest->fStartCapSize = fStartCapSize;
    pkDest->fEndCapSize = fEndCapSize;
    pkDest->bDoZPrePass = bDoZPrePass;
    pkDest->fPointAge = fPointAge;

    unsigned short usStripCount = m_usID;
    StripData* pNewList = (StripData*)NiMalloc(usStripCount * sizeof(StripData));
    for (unsigned int i = 0; i < usStripCount; i++)
    {
        pNewList[i].fLastUpdateTime = pStripList[i].fLastUpdateTime;
        pNewList[i].iPointCount = pStripList[i].iPointCount;
        pNewList[i].iUnknown0C = pStripList[i].iUnknown0C;
        pNewList[i].iMaxPointCount = pStripList[i].iMaxPointCount;
        pNewList[i].iUnknown14 = pStripList[i].iUnknown14;
        pNewList[i].iUnknown18 = pStripList[i].iUnknown18;
        pNewList[i].pPoints = (StripPoint*)NiMalloc(pNewList[i].iMaxPointCount * sizeof(StripPoint));
        memcpy(pNewList[i].pPoints, pStripList[i].pPoints, pStripList[i].iPointCount * sizeof(StripPoint));
    }
    pkDest->pStripList = pNewList;
}
}   // namespace f4m_141c7d160

// @f4 0x141c7d2c0
namespace f4m_141c7d2c0 {
// src: PC_PDB_2019 0x141c7d2c0
// BSStripPSysData::LoadBinary(NiStream&)

class NiStream;

class NiBinaryStream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual size_t Read(void* pvBuffer, size_t uiSize);
    size_t m_uiBytesRead;
};

class NiStream
{
public:
    void Read(void* pvBuffer, size_t uiSize)
    {
        NiBinaryStream* pkReader = m_pkReader;
        pkReader->m_uiBytesRead += pkReader->Read(pvBuffer, uiSize);
    }
private:
    uint8_t m_pad[0x398];
    NiBinaryStream* m_pkReader;
};

class NiPSysData
{
public:
    virtual void LoadBinary(NiStream& kStream);
protected:
    uint8_t m_pad0[0xA];
    uint16_t m_usNumVertices;
    uint32_t m_uiPadding;
};

struct StripPointData
{
    float m_fValue[10];
};

class BSStripPSysData : public NiPSysData
{
public:
    virtual void LoadBinary(NiStream& kStream);
protected:
    void CreatePointData(uint16_t usCount);
    uint8_t m_pad18[0xB0 - 0x18];
    StripPointData* m_pkPointData;
    uint32_t m_uiDataFlags;
    uint32_t m_uiDataCount;
    float m_fPointSpacing;
    uint16_t m_usPointCount;
    uint8_t m_ucStripFlags;
};

extern void* NiMalloc(size_t uiSize);

void BSStripPSysData::LoadBinary(NiStream& kStream)
{
    NiPSysData::LoadBinary(kStream);

    kStream.Read(&m_usPointCount, 2);
    kStream.Read(&m_uiDataFlags, 4);
    kStream.Read(&m_uiDataCount, 4);
    kStream.Read(&m_ucStripFlags, 1);

    uint16_t usNumVertices = m_usNumVertices;

    m_fPointSpacing = (float)m_usPointCount * (1.0f / 60.0f);
    m_usPointCount += 3;

    m_pkPointData = (StripPointData*)NiMalloc(sizeof(StripPointData) * usNumVertices);
    CreatePointData(usNumVertices);
}
}   // namespace f4m_141c7d2c0

// @f4 0x141c7d3d0
namespace f4m_141c7d3d0 {
void FUN_141c63f40();

void FUN_141c7d3d0(void)
{
    FUN_141c63f40();
    return;
}
}   // namespace f4m_141c7d3d0

// @f4 0x141c7d3e0
namespace f4m_141c7d3e0 {
void FUN_141c63f50();

void FUN_141c7d3e0(void)
{
    FUN_141c63f50();
    return;
}
}   // namespace f4m_141c7d3e0

// @f4 0x141c7d3f0
namespace f4m_141c7d3f0 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSStripPSysData@@); the fields this function streams
struct BSStripPSysDataStreamView {
    void* vtable;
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
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    uint32_t valueB8;  // B8
    uint32_t valueBC;  // BC
    uint32_t unkC0;
    uint16_t valueC4;  // C4
    uint8_t valueC6;  // C6
};

void FUN_141c63f60(BSStripPSysDataStreamView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by BSStripPSysData) and RTTI. Streams the base part, then
// 4 fields in the order the format keeps them.
void SaveBinary(BSStripPSysDataStreamView* object, PairStream& stream)
{
    FUN_141c63f60(object, stream);
    PairSaveBinary(stream, object->valueC4);
    PairSaveBinary(stream, object->valueB8);
    PairSaveBinary(stream, object->valueBC);
    PairSaveBinary(stream, object->valueC6);
}
}   // namespace f4m_141c7d3f0

// @f4 0x141c7d750
namespace f4m_141c7d750 {
void NiFree(void* memory) throw();

class NiPSysData
{
public:
    virtual ~NiPSysData() throw();

    char pad08[0xa];
    uint16_t activeCount;               // 0x12
    char pad14[0xb0 - 0x14];
};

struct Strip_141c7d750
{
    void* buffer;                       // 0x00
    char pad08[0x20];
};

class BSStripPSysData : public NiPSysData
{
public:
    virtual ~BSStripPSysData() throw();

    Strip_141c7d750* strips;            // 0xb0
};

BSStripPSysData::~BSStripPSysData() throw()
{
    uint32_t count = activeCount;
    for (uint32_t i = 0; i < count; ++i)
        NiFree(strips[i].buffer);
    NiFree(strips);
}
}   // namespace f4m_141c7d750

// @f4 0x141c7d7d0
namespace f4m_141c7d7d0 {
// One entry of the strip particle array.
struct StripParticleData {
    uint64_t unk00;
    int32_t refCount;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: RTTI (BSStripPSysData), virtual function slot 42.
class BSStripPSysData {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
    uint16_t particleCount;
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    StripParticleData* particles;
};

void FUN_141c643d0(BSStripPSysData* self, uint16_t index);

// Removes the strip particle at index, reusing the last slot.
void FUN_141c7d7d0(BSStripPSysData* self, uint16_t index) {
    if (self->particles[index].refCount > 1)
        return;
    uint16_t last = self->particleCount - 1;
    FUN_141c643d0(self, index);
    if (index == last)
        return;
    StripParticleData tmp = self->particles[index];
    self->particles[index] = self->particles[last];
    self->particles[last] = tmp;
}
}   // namespace f4m_141c7d7d0

// @f4 0x141c7d8b0
namespace f4m_141c7d8b0 {
struct Cls_141c7d8b0 {
    uint8_t unk00[0xb0];
    uint8_t* unk_b0;
    uint8_t unk_b8[0xc];
    uint16_t unk_c4;
};

extern "C" void FUN_141c7d8b0(Cls_141c7d8b0* self, uint16_t index)
{
    uint32_t r9d = 0;
    uint64_t r8 = static_cast<uint64_t>(index) * 5;
    uint8_t* rax = self->unk_b0;
    *reinterpret_cast<uint32_t*>(rax + r8 * 8 + 8) = r9d;
    rax = self->unk_b0;
    *reinterpret_cast<uint32_t*>(rax + r8 * 8 + 0xc) = r9d;
    rax = self->unk_b0;
    uint16_t edx = self->unk_c4;
    *reinterpret_cast<uint32_t*>(rax + r8 * 8 + 0x10) = edx;
    rax = self->unk_b0;
    *reinterpret_cast<uint32_t*>(rax + r8 * 8 + 0x1c) = 0xff7fffff;
    rax = self->unk_b0;
    *reinterpret_cast<uint32_t*>(rax + r8 * 8 + 0x14) = 0xffffffff;
    rax = self->unk_b0;
    *reinterpret_cast<uint32_t*>(rax + r8 * 8 + 0x18) = r9d;
    rax = self->unk_b0;
    *reinterpret_cast<uint32_t*>(rax + r8 * 8 + 0x20) = r9d;
}
}   // namespace f4m_141c7d8b0

// @f4 0x141c7dee0
namespace f4m_141c7dee0 {
struct Entry_141c7dee0 {
    void* items;           // 00
    unsigned short count;  // 08
    char unk0a[0x12];
    float weight;          // 1c
    char unk20[8];
};

struct Object_141c7dee0 {
    char unk00[0xb0];
    Entry_141c7dee0* entries;  // b0
};

// src: reasoned; the 16-bit count of entry i. Name unknown.
unsigned short FUN_141c7dee0(const Object_141c7dee0* object, unsigned short i)
{
    return object->entries[i].count;
}
}   // namespace f4m_141c7dee0

// @f4 0x141c7df00
namespace f4m_141c7df00 {
// One record in the bound list; the float source is the dword at +0x0c.
// src: reasoned name
struct SubBound {
    uint8_t pad00[0x0c];
    int32_t value;     // +0x0c
    uint8_t pad10[0x18];
};

// An owner holding the record array at +0xb0.  src: reasoned name
struct BoundOwner {
    uint8_t pad00[0xb0];
    SubBound* bounds;  // +0xb0
};

// Maps a record's integer value to a 0..1 ratio.  src: reasoned name
float FUN_141c7df00(BoundOwner* self, uint16_t index)
{
    float scale = 1.0f;
    return scale / ((float)self->bounds[index].value - scale);
}
}   // namespace f4m_141c7df00

// @f4 0x141c7df30
namespace f4m_141c7df30 {
// FUN_141c7df30: returns the 16-bit value at +0xC4.
// src: reasoned (name unknown)
struct Object_141c7df30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint32_t unkC0;  // C0
    uint16_t value;  // C4

    uint16_t FUN_141c7df30();
};

uint16_t Object_141c7df30::FUN_141c7df30()
{
    return value;
}
}   // namespace f4m_141c7df30

// @f4 0x141c7df40
namespace f4m_141c7df40 {
struct Entry_141c7df40 {
    void* items;           // 00
    unsigned short count;  // 08
    char unk0a[0x12];
    float weight;          // 1c
    char unk20[8];
};

struct Object_141c7df40 {
    char unk00[0xb0];
    Entry_141c7df40* entries;  // b0
};

// src: reasoned; the +0x1c float of entry i. Name unknown.
float FUN_141c7df40(const Object_141c7df40* object, unsigned short i)
{
    return object->entries[i].weight;
}
}   // namespace f4m_141c7df40

// @f4 0x141c7df60
namespace f4m_141c7df60 {
struct Item_141c7df60 {
    char data[0xb8];
};

struct Entry_141c7df60 {
    Item_141c7df60* items;  // 00
    char unk08[0x20];
};

struct Object_141c7df60 {
    char unk00[0xb0];
    Entry_141c7df60* entries;  // b0
};

// src: reasoned; address of item j of entry i. Name unknown.
Item_141c7df60* FUN_141c7df60(const Object_141c7df60* object, unsigned short i, unsigned short j)
{
    return &object->entries[i].items[j];
}
}   // namespace f4m_141c7df60

// @f4 0x141c7df90
namespace f4m_141c7df90 {
struct Object;
struct Type1_b0;

struct Object
{
	char pad00[0xb0];
	Type1_b0* pb0;
};

struct Type1_b0
{
	unsigned __int64 a0[1];
};



unsigned __int64 FUN_141c7df90(Object* apThis, unsigned short auiArg1, unsigned short auiArg2)
{

	return apThis->pb0->a0[(unsigned __int64)((unsigned short)auiArg1) * 5] + (((unsigned __int64)((unsigned short)auiArg2) * 0xb8) + 0x90);
}
}   // namespace f4m_141c7df90

// @f4 0x141c7dfc0
namespace f4m_141c7dfc0 {
extern "C" void* DAT_143848ca0;

extern "C" void* FUN_141c7dfc0(void* self, uint16_t a, uint16_t b)
{
    if (*(void**)((uint8_t*)self + 0x40) != nullptr) {
        uint64_t idx = (uint64_t)a + (uint64_t)a * 4;
        uint8_t* base = *(uint8_t**)((uint8_t*)self + 0xB0);
        uint8_t* entry = *(uint8_t**)(base + idx * 8);
        uint64_t offset = (uint64_t)b * 0xB8 + 0x9C;
        return entry + offset;
    }
    return &DAT_143848ca0;
}
}   // namespace f4m_141c7dfc0
