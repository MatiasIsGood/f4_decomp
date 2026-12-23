// src/f4staging/f4blk_141bc0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include <string.h>

// @f4 0x141bc3090
namespace f4m_141bc3090 {
// src: PC_PDB_2019 0x141bc3090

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

class BSTriShape
{
public:
    virtual ~BSTriShape();
    virtual void LoadBinary(NiStream&);
    unsigned char state[360];
};
class BSDynamicTriShape : public BSTriShape
{
public:
    virtual void LoadBinary(NiStream& kStream);
    void SetDynamicDataSize(unsigned int);
    unsigned int uiDynamicDataSize;
    unsigned int uiFrameCount;
    BSSpinLock DynamicDataAccessSpinLock;
    void* pDynamicData;
    unsigned char remaining[40];
};
static_assert(sizeof(BSDynamicTriShape) == 432, "packet layout");

void BSDynamicTriShape::LoadBinary(NiStream& kStream)
{
    BSTriShape::LoadBinary(kStream);
    kStream.m_pkIstr->Read(uiDynamicDataSize);
    SetDynamicDataSize(uiDynamicDataSize);
    kStream.m_pkIstr->ReadBytes(pDynamicData, uiDynamicDataSize);
}
}   // namespace f4m_141bc3090

// @f4 0x141bc3120
namespace f4m_141bc3120 {
void FUN_141bb6340();

void FUN_141bc3120(void)
{
    FUN_141bb6340();
    return;
}
}   // namespace f4m_141bc3120

// @f4 0x141bc3130
namespace f4m_141bc3130 {
void FUN_141bb6350();

void FUN_141bc3130(void)
{
    FUN_141bb6350();
    return;
}
}   // namespace f4m_141bc3130

// @f4 0x141bc3140
namespace f4m_141bc3140 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x170.  src: reasoned name
struct Record {
    char unknown000[0x170];
    uint32_t value;

    void FUN_141bc3140(File* file);
};

void FUN_141bb6360(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141bc3140(File* file)
{
    FUN_141bb6360(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141bc3140

// @f4 0x141bc3190
namespace f4m_141bc3190 {
class BSDynamicTriShape;

bool FUN_141bc3190(const BSDynamicTriShape*)
{
    return false;
}
}   // namespace f4m_141bc3190

// @f4 0x141bc3230
namespace f4m_141bc3230 {
// src: PC_PDB_2019 0x141bc3230
// BSDynamicTriShape::BSDynamicTriShape(unsigned __int64 auiVertexDesc, unsigned int auiVertexCount,
//     unsigned int auiTriangleCount, unsigned int auiDynamicBufferSize) (Gamebryo/CoreLibs/NiMain/BSDynamicTriShape.cpp):
// builds an empty tri shape, sets its vertex layout and counts, allocates the CPU-side dynamic vertex buffer and asks
// the renderer for the matching GPU buffer.

void* NiMalloc(unsigned __int64 auiSize) throw();

class BSGeometrySegmentData;
class BSGeometry;

// BSGeometry::SetVertexDesc (not bound in the symbol map yet).
void FUN_141bb1600(BSGeometry* apGeometry, unsigned __int64 auiVertexDesc) throw();

namespace BSGraphics
{
    // src: PC_PDB_2019 (BSGraphics::DynamicTriShapeData)
    class DynamicTriShapeData
    {
    public:
        DynamicTriShapeData() : pBuffer(0), uiSize(0) {}

        void* pBuffer;          // 00
        unsigned int uiSize;    // 08
    };

    // src: PC_PDB_2019 (BSGraphics::DynamicTriShapeDrawData)
    class DynamicTriShapeDrawData
    {
    public:
        DynamicTriShapeDrawData() : pData(0), uiOffset(0) {}

        void* pData;              // 00
        unsigned int uiOffset;    // 08
    };

    // src: PC_PDB_2019 (BSGraphics::Renderer)
    class Renderer
    {
    public:
        void BuildDynamicTriShapeData(DynamicTriShapeData& arData, unsigned int auiSize) throw();
    };
}

// The renderer singleton.  src: PC_PDB_2019 (BSGraphics::Renderer)
extern BSGraphics::Renderer DAT_1461e0900;

// src: PC_PDB_2019 (NiPointer<T>, construction only)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (BSGeometry), the fields this constructor sets
class BSGeometry
{
public:
    virtual ~BSGeometry();

    void SetVertexDesc(unsigned __int64 auiVertexDesc) { FUN_141bb1600(this, auiVertexDesc); }

    char pad08[0x158 - 0x8];
    unsigned char ucType;              // 158
};

// src: PC_PDB_2019 (BSTriShape)
class BSTriShape : public BSGeometry
{
public:
    BSTriShape() throw();
    virtual ~BSTriShape();

    unsigned int uiTriangleCount;      // 160
    unsigned short usVertexCount;      // 164
    char pad166[0x170 - 0x166];
};

struct ConstructedSpinLock : public BSSpinLock
{
    ConstructedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// src: PC_PDB_2019 (BSDynamicTriShape)
class BSDynamicTriShape : public BSTriShape
{
public:
    BSDynamicTriShape(unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount,
        unsigned int auiDynamicBufferSize);
    virtual ~BSDynamicTriShape();

    unsigned int uiDynamicDataSize;                            // 170
    unsigned int uiFrameCount;                                 // 174
    ConstructedSpinLock DynamicDataAccessSpinLock;             // 178
    void* pDynamicData;                                        // 180
    NiPointer<BSGeometrySegmentData> spSegments;               // 188
    BSGraphics::DynamicTriShapeData DynamicData;               // 190
    BSGraphics::DynamicTriShapeDrawData DynamicDrawData;       // 1a0
};

// Geometry type of a dynamic tri shape.  src: reasoned (BSGeometry type byte this constructor sets)
enum { GEOMETRY_TYPE_DYNAMIC_TRISHAPE = 4 };

BSDynamicTriShape::BSDynamicTriShape(unsigned __int64 auiVertexDesc, unsigned int auiVertexCount,
    unsigned int auiTriangleCount, unsigned int auiDynamicBufferSize)
    : uiFrameCount(0)
{
    ucType = GEOMETRY_TYPE_DYNAMIC_TRISHAPE;
    SetVertexDesc(auiVertexDesc);
    usVertexCount = (unsigned short)auiVertexCount;
    uiTriangleCount = auiTriangleCount;
    uiDynamicDataSize = auiDynamicBufferSize;
    pDynamicData = NiMalloc(uiDynamicDataSize);
    DAT_1461e0900.BuildDynamicTriShapeData(DynamicData, uiDynamicDataSize);
}
}   // namespace f4m_141bc3230

// @f4 0x141bc3320
namespace f4m_141bc3320 {
class BSTriShape
{
public:
    BSTriShape() throw();
    virtual ~BSTriShape() throw();
    char pad08[0x158 - 8];
    uint8_t ucType;                 // 0x158
    char pad159[0x170 - 0x159];
};

struct DynamicDataAccessLock : BSSpinLock
{
    DynamicDataAccessLock() throw() { owningThread = 0; lockCount = 0; }
};

struct BSGeometrySegmentData;

struct DynamicTriShapeData
{
    DynamicTriShapeData() throw() : pBuffer(0), uiSize(0) {}
    void* pBuffer;
    uint32_t uiSize;
};

// src: RTTI (class name)
class BSDynamicTriShape : public BSTriShape
{
public:
    BSDynamicTriShape() throw();
    virtual ~BSDynamicTriShape() throw();

    uint32_t uiDynamicDataSize;                 // 0x170
    uint32_t uiFrameCount;                      // 0x174
    DynamicDataAccessLock DynamicDataAccessSpinLock;   // 0x178
    void* pDynamicData;                         // 0x180
    BSGeometrySegmentData* spSegments;          // 0x188
    DynamicTriShapeData DynamicData;            // 0x190
    DynamicTriShapeData DynamicDrawData;        // 0x1a0
};

// src: PC_PDB_2019 0x141bc3320
BSDynamicTriShape::BSDynamicTriShape() throw()
    : BSTriShape(), uiDynamicDataSize(0), uiFrameCount(0), pDynamicData(0), spSegments(0)
{
    ucType = 4;
}
}   // namespace f4m_141bc3320

// @f4 0x141bc33a0
namespace f4m_141bc33a0 {
struct RenderGeometry;
struct RenderDevice;
struct RenderContext;
struct DynamicBuffer;
struct RenderRegistration;

struct RenderDevice {
    typedef void (*GeometryOperation)(RenderDevice*, RenderGeometry*);
    const GeometryOperation* dispatch;

    void ReleaseGeometry(RenderGeometry* geometry)
    {
        dispatch[11](this, geometry);
    }
};

struct DynamicBuffer {
    virtual ~DynamicBuffer();
    virtual void DeleteThis();

    volatile long references;

    void Release()
    {
        if (_InterlockedDecrement(&references) == 0)
            DeleteThis();
    }
};

struct DynamicTriShape {
    const void* dispatch;
    uint8_t shapeData[0x140];
    RenderGeometry* renderGeometry;
    uint8_t geometryData[0x30];
    void* dynamicVertices;
    DynamicBuffer* buffer;
    uint64_t renderRegistration;
};

extern const void* const DAT_142e17ba8[];
extern RenderDevice* DAT_145c08f08;
extern RenderContext DAT_1461e0900;

void FUN_141b3d920(void*);
void FUN_141bb15e0(DynamicTriShape*, RenderGeometry*);
void FUN_141d14a60(RenderContext*, uint64_t*);
void FUN_141bb6680(DynamicTriShape*);

void FUN_141bc33a0(DynamicTriShape* shape)
{
    shape->dispatch = DAT_142e17ba8;
    if (shape->dynamicVertices)
        FUN_141b3d920(shape->dynamicVertices);
    if (shape->renderGeometry) {
        DAT_145c08f08->ReleaseGeometry(shape->renderGeometry);
        FUN_141bb15e0(shape, 0);
    }
    FUN_141d14a60(&DAT_1461e0900, &shape->renderRegistration);
    if (shape->buffer)
        shape->buffer->Release();
    return FUN_141bb6680(shape);
}
}   // namespace f4m_141bc33a0

// @f4 0x141bc3430
namespace f4m_141bc3430 {
struct Object;

struct Member178_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x178];
	Member178_Object k178;
	unsigned __int64 u180;
};

void FUN_1400244d0(void*, unsigned int);

unsigned __int64 FUN_141bc3430(Object* apThis)
{
	FUN_1400244d0(&apThis->k178, 0);
	return apThis->u180;
}
}   // namespace f4m_141bc3430

// @f4 0x141bc3460
namespace f4m_141bc3460 {
// Acquires the engine lock stored at the given address.  src: reasoned name
extern "C" void FUN_1400244d0(void* lock, bool wait);

// The object owning the lock at 0x178 and the value at 0x180.  src: reasoned name
struct Object {
    uint8_t pad000[0x178];
    uint32_t lock;       // 0x178
    uint32_t pad17c;     // 0x17c
    void* value;         // 0x180
};

// Takes the object's lock and reads its value.  src: reasoned name
void* FUN_141bc3460(Object* self)
{
    FUN_1400244d0(&self->lock, false);
    return self->value;
}
}   // namespace f4m_141bc3460

// @f4 0x141bc3490
namespace f4m_141bc3490 {
struct RefCounted
{
    uint8_t unknown000[0x178];
    long flag;
    long refCount;
};

void FUN_141bc3490(RefCounted* object)
{
    long count = object->refCount;
    long remaining = count - 1;
    if (remaining == 0)
    {
        object->flag = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&object->refCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&object->refCount);
    }
}
}   // namespace f4m_141bc3490

// @f4 0x141bc34c0
namespace f4m_141bc34c0 {
extern "C" void FUN_141b3d920(void* ptr);
extern "C" void* FUN_141b3d6c0(uint32_t size);
extern "C" void FUN_141d14a60(void* a, void* b);
extern "C" void FUN_141d149c0(void* a, void* b, uint32_t c);
extern "C" char DAT_1461e0900;

struct Cls_141bc34c0 {
    uint8_t unk00[0x170];
    uint32_t unk170;
    uint8_t unk174[0xc];
    void* unk180;
    uint8_t unk188[8];
    uint8_t unk190;
};

extern "C" void FUN_141bc34c0(Cls_141bc34c0* self, uint32_t size)
{
    if (size == self->unk170) {
        return;
    }
    FUN_141b3d920(self->unk180);
    void* mem = FUN_141b3d6c0(size);
    self->unk180 = mem;
    self->unk170 = size;
    FUN_141d14a60(&DAT_1461e0900, &self->unk190);
    FUN_141d149c0(&DAT_1461e0900, &self->unk190, self->unk170);
}
}   // namespace f4m_141bc34c0

// @f4 0x141bc3540
namespace f4m_141bc3540 {
struct NiBound
{
    void ComputeFromData(int aiQuantity, const NiPoint3* apData);
    char data[0x10];
};

namespace DirectX
{
    namespace PackedVector
    {
        unsigned short* XMConvertFloatToHalfStream(unsigned short* pOutputStream, size_t OutputStride, const float* pInputStream, size_t InputStride, size_t VectorCount);
    }
}

class BSTriShape
{
public:
    char pad00[0x120];
    NiBound kModelBound;            // 0x120
    char pad130[0x150 - 0x130];
    uint64_t uiVertexDesc;          // 0x150
    char pad158[0x164 - 0x158];
    uint16_t usNumVertices;         // 0x164
    char pad166[0x170 - 0x166];
};

struct BSGeometrySegmentData;

// src: RTTI (class name)
class BSDynamicTriShape : public BSTriShape
{
public:
    void UpdateDynamicPositions(NiPoint3* apPositions, bool abComputeBound);

    uint32_t uiDynamicDataSize;                 // 0x170
    uint32_t uiFrameCount;                      // 0x174
    BSSpinLock DynamicDataAccessSpinLock;       // 0x178
    unsigned short* pDynamicData;               // 0x180
};

// src: PC_PDB_2019 0x141bc3540
void BSDynamicTriShape::UpdateDynamicPositions(NiPoint3* apPositions, bool abComputeBound)
{
    DynamicDataAccessSpinLock.Lock();
    unsigned short* pData = pDynamicData;
    uint32_t uiVertexSize = (uint32_t)((uiVertexDesc >> 2) & 0x3c);
    const float* pPositions = (const float*)apPositions;
    DirectX::PackedVector::XMConvertFloatToHalfStream(pData, uiVertexSize, pPositions, 12, usNumVertices);
    DirectX::PackedVector::XMConvertFloatToHalfStream(pData + 1, uiVertexSize, pPositions + 1, 12, usNumVertices);
    DirectX::PackedVector::XMConvertFloatToHalfStream(pData + 2, uiVertexSize, pPositions + 2, 12, usNumVertices);
    if (abComputeBound)
        kModelBound.ComputeFromData(usNumVertices, apPositions);
    DynamicDataAccessSpinLock.Unlock();
}
}   // namespace f4m_141bc3540

// @f4 0x141bc3650
namespace f4m_141bc3650 {
namespace DirectX {
namespace PackedVector {
uint16_t* __cdecl XMConvertFloatToHalfStream(uint16_t* pOutputStream, size_t OutputStride, const float* pInputStream, size_t InputStride, size_t FloatCount);
}
}

class NiBound {
public:
    void ComputeFromData(int count, const NiPoint3* data);
    uint64_t m00, m08;
};

struct Pad64 { uint64_t q0, q1, q2, q3, q4, q5, q6, q7; };
struct Pad256 { Pad64 b0, b1, b2, b3; };

class BSGeometry {
public:
    uint64_t GetVertexDesc() const;

    Pad256 m000;
    uint64_t m100[4];
    NiBound bound;
    uint64_t m130[4];
    uint64_t vertexDesc;
    uint32_t m158[3];
    uint16_t numVertices;
    uint16_t m166;
    uint32_t m168[4];
    BSSpinLock lock;
    uint8_t* dynamicData;
};

static inline int GetEyeDataFlag(uint64_t desc) {
    if (desc & 0x10000000000000ULL) return 0;
    return (desc & 0x4000000000000000ULL) ? 1 : -1;
}

void FUN_141bc3650(BSGeometry* self, const float* pos, const float* eyeData, bool computeBound) {
    self->lock.Lock();
    uint32_t stride = (uint32_t)(self->vertexDesc >> 2) & 0x3c;
    uint8_t* dst = self->dynamicData;
    bool hasEye = (GetEyeDataFlag(self->GetVertexDesc()) == 1);
    if (pos) {
        DirectX::PackedVector::XMConvertFloatToHalfStream((uint16_t*)dst, stride, pos, 12, self->numVertices);
        DirectX::PackedVector::XMConvertFloatToHalfStream((uint16_t*)(dst + 2), stride, pos + 1, 12, self->numVertices);
        DirectX::PackedVector::XMConvertFloatToHalfStream((uint16_t*)(dst + 4), stride, pos + 2, 12, self->numVertices);
    }
    if (eyeData && hasEye) {
        uint8_t* eyeDst = dst + ((uint32_t)(self->vertexDesc >> 34) & 0x3c);
        for (uint32_t i = 0; i < self->numVertices; ++i) {
            memcpy_s(eyeDst, 4, eyeData, 4);
            eyeDst += stride;
            eyeData += 1;
        }
    }
    if (computeBound) {
        self->bound.ComputeFromData(self->numVertices, (const NiPoint3*)pos);
    }
    self->lock.Unlock();
}
}   // namespace f4m_141bc3650

// @f4 0x141bc3820
namespace f4m_141bc3820 {
struct Object_141bc3820 { float x, y, z; };
struct ColorA_141bc3820 { float r, g, b, a; };

struct Shape_141bc3820 {
    char pad0[0x120];
    char bound[0x30];
    unsigned __int64 vertexDesc;
    char pad1[0x164 - 0x158];
    unsigned short vertexCount;
    char pad2[0x178 - 0x166];
    BSSpinLock lock;
    unsigned char* pDynamicData;
};

extern float DAT_142c48d60;
extern float DAT_142c4b1f0;

unsigned short* FUN_141bc40c0(unsigned short*, unsigned __int64, const float*, unsigned __int64, unsigned __int64);
void FUN_141d27a40(unsigned short*, unsigned int, float*, unsigned int, unsigned int, unsigned short*);
void FUN_141d27dc0(unsigned char*, unsigned int, float*, unsigned int, unsigned int, float, float, unsigned short*);
void FUN_141bb1a90(void*, int, const Object_141bc3820*);

static inline unsigned int AttrOffset_141bc3820(unsigned __int64 desc, unsigned int attr)
{
    return (unsigned int)(desc >> (4 * attr + 2)) & 0x3c;
}

// src: PC_PDB_2019 0x141bc3820
void FUN_141bc3820(Shape_141bc3820* self, Object_141bc3820* apPositions, Object_141bc3820* apNormals,
                   Object_141bc3820* apBinormals, Object_141bc3820* apTangents, ColorA_141bc3820* apColors,
                   bool abComputeBound)
{
    self->lock.Lock();
    unsigned char* data = self->pDynamicData;
    unsigned int posOff = (unsigned int)(self->vertexDesc >> 2) & 0x3c;

    if (apPositions) {
        FUN_141bc40c0((unsigned short*)data, posOff, (const float*)apPositions, 12, self->vertexCount);
        FUN_141bc40c0((unsigned short*)(data + 2), posOff, (const float*)apPositions + 1, 12, self->vertexCount);
        FUN_141bc40c0((unsigned short*)(data + 4), posOff, (const float*)apPositions + 2, 12, self->vertexCount);
    }
    float hi = DAT_142c48d60;
    float lo = DAT_142c4b1f0;
    if (apNormals) {
        unsigned int off = AttrOffset_141bc3820(self->vertexDesc, 3);
        float* in = (float*)apNormals;
        FUN_141d27dc0(data + off, posOff, in, 12, self->vertexCount, lo, hi, 0);
        FUN_141d27dc0(data + off + 1, posOff, in + 1, 12, self->vertexCount, lo, hi, 0);
        FUN_141d27dc0(data + off + 2, posOff, in + 2, 12, self->vertexCount, lo, hi, 0);
    }
    if (apBinormals) {
        unsigned int off = AttrOffset_141bc3820(self->vertexDesc, 4);
        float* in = (float*)apBinormals;
        FUN_141d27dc0(data + off, posOff, in, 12, self->vertexCount, lo, hi, 0);
        FUN_141d27dc0(data + off + 1, posOff, in + 1, 12, self->vertexCount, lo, hi, 0);
        FUN_141d27dc0(data + off + 2, posOff, in + 2, 12, self->vertexCount, lo, hi, 0);
    }
    if (apTangents) {
        unsigned int nOff = (unsigned int)(self->vertexDesc >> 0xe) & 0x3c;
        unsigned int bOff = (unsigned int)(self->vertexDesc >> 0x12) & 0x3c;
        float* in = (float*)apTangents;
        FUN_141d27a40((unsigned short*)(data + 6), posOff, in, 12, self->vertexCount, 0);
        FUN_141d27dc0(data + 3 + nOff, posOff, in + 1, 12, self->vertexCount, lo, hi, 0);
        FUN_141d27dc0(data + 3 + bOff, posOff, in + 2, 12, self->vertexCount, lo, hi, 0);
    }
    if (apColors) {
        unsigned int off = AttrOffset_141bc3820(self->vertexDesc, 5);
        float* in = (float*)apColors;
        FUN_141d27dc0(data + off, posOff, in, 16, self->vertexCount, 0.0f, hi, 0);
        FUN_141d27dc0(data + off + 1, posOff, in + 1, 16, self->vertexCount, 0.0f, hi, 0);
        FUN_141d27dc0(data + off + 2, posOff, in + 2, 16, self->vertexCount, 0.0f, hi, 0);
        FUN_141d27dc0(data + off + 3, posOff, in + 3, 16, self->vertexCount, 0.0f, hi, 0);
    }
    if (apPositions && abComputeBound)
        FUN_141bb1a90(self->bound, self->vertexCount, apPositions);
    self->lock.Unlock();
}
}   // namespace f4m_141bc3820

// @f4 0x141bc3ca0
namespace f4m_141bc3ca0 {
struct VertexChannels {
  char geometry[0x150];
  unsigned __int64 descriptor;
  char skinData[12];
  unsigned short vertexCount;
  char geometryData[18];
  BSSpinLock lock;
  unsigned char *vertices;
};
struct Color4 { float red, green, blue, alpha; };
extern void FUN_1400244d0(BSSpinLock *, const char *);
extern void FUN_141d27dc0(unsigned char *, unsigned, const float *, unsigned,
                         unsigned, float, float, const unsigned short *);
inline void UnlockVertices(BSSpinLock &spinLock) {
  long count = spinLock.lockCount;
  long *depth = (long*)&spinLock.lockCount;
  if (count - 1 == 0) {
    spinLock.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange(depth, 0, count);
  } else
    _InterlockedDecrement(depth);
}

void FUN_141bc3ca0(VertexChannels *mesh, const Color4 *first, const Color4 *second) {
  FUN_1400244d0(&mesh->lock, 0);
  unsigned char *data = mesh->vertices;
  unsigned stride = static_cast<unsigned>((mesh->descriptor >> 2) & 60);
  unsigned offset = static_cast<unsigned>((mesh->descriptor >> 30) & 60);
  if (first) {
    unsigned char *dest = data + offset;
    FUN_141d27dc0(dest + 0, stride, &first->red, sizeof(Color4), mesh->vertexCount, 0.0f, 1.0f, 0);
    FUN_141d27dc0(dest + 1, stride, &first->green, sizeof(Color4), mesh->vertexCount, 0.0f, 1.0f, 0);
    FUN_141d27dc0(dest + 2, stride, &first->blue, sizeof(Color4), mesh->vertexCount, 0.0f, 1.0f, 0);
    FUN_141d27dc0(dest + 3, stride, &first->alpha, sizeof(Color4), mesh->vertexCount, 0.0f, 1.0f, 0);
  }
  if (second) {
    FUN_141d27dc0(data + 4 + offset, stride, &second->red, sizeof(Color4), mesh->vertexCount, 0.0f, 1.0f, 0);
    FUN_141d27dc0(data + 5 + offset, stride, &second->green, sizeof(Color4), mesh->vertexCount, 0.0f, 1.0f, 0);
    FUN_141d27dc0(data + 6 + offset, stride, &second->blue, sizeof(Color4), mesh->vertexCount, 0.0f, 1.0f, 0);
    FUN_141d27dc0(data + 7 + offset, stride, &second->alpha, sizeof(Color4), mesh->vertexCount, 0.0f, 1.0f, 0);
  }
  UnlockVertices(mesh->lock);
}
}   // namespace f4m_141bc3ca0

// @f4 0x141bc3f70
namespace f4m_141bc3f70 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141bc3f70(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141bc3f70

// @f4 0x141bc3fb0
namespace f4m_141bc3fb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141bc33a0(void*, int);

void* FUN_141bc3fb0(void* apArg1, int apArg2)
{
    FUN_141bc33a0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141bc3fb0
