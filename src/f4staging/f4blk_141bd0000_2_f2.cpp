// src/f4staging/f4blk_141bd0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x141bd2420
namespace f4m_141bd2420 {
// FUN_141bd2420: geometry data LoadBinary: reads the vertex count and flags, the vertex, normal,
// bound, colour, texture-coordinate and extra data arrays from the stream (older stream versions keep
// some arrays inline), then the consistency flags and the two radius values.

struct NiBinaryStream
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual size_t DoRead(void* buffer, size_t bytes);
    size_t absolutePos;
};

struct NiStream
{
    char pad000[8];
    uint32_t version;
    char pad00c[0x38c];
    NiBinaryStream* istr;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* mm, int* state);

static inline void* HeapAlloc(size_t size) {
    if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct NiColorA
{
    float r, g, b, a;
    static void* operator new[](size_t size) { return HeapAlloc(size); }
};

struct TexCoordSet
{
    float u, v, w;
    static void* operator new[](size_t size) { return HeapAlloc(size); }
};

struct NiBound { float x, y, z, radius; };

struct NiGeometryData
{
    char pad00[0x10];
    uint8_t keepFlags;
    uint8_t pad11;
    uint16_t vertexCount;
    uint16_t unk14;
    uint8_t pad16[0xa];
    NiBound bound;
    NiColorA* colors;
    NiPoint3* vertices;
    NiColorA* normals;
    float* unk48;
    float* unk50;
    float* unk58;
    TexCoordSet* texSets;
    NiColorA* extra;
    uint8_t* unk70;
    uint32_t extraCount;
    uint32_t unk7c;
    uint32_t unk80;
    float unk84;
    float unk88;
    uint16_t flags;
};

extern NiColorA DAT_143848c00;

void FUN_141b94a40(NiGeometryData* self, NiStream* stream);
void FUN_141bba2c0(NiStream* stream, uint32_t id);
void* FUN_141b3d6c0(size_t size);
void FUN_141bb2520(NiBound* bound, NiStream* stream);
void FUN_141bb9fe0(NiStream* stream);
void FUN_141ba96e0(NiColorA* color, NiStream* stream);
void FUN_141b8f960(TexCoordSet* set, NiStream* stream);
void FUN_141ba9bc0(NiColorA* color, NiStream* stream);

static inline void StreamRead(NiStream* stream, void* value, size_t size)
{
    NiBinaryStream* s = stream->istr;
    s->absolutePos += s->DoRead(value, size);
}

template <class T>
static inline void StreamReadArray(NiStream* stream, T* data, uint32_t count)
{
    NiBinaryStream* s = stream->istr;
    s->absolutePos += s->DoRead(data, count * sizeof(T));
}

void FUN_141bd2420(NiGeometryData* self, NiStream* stream)
{
    FUN_141b94a40(self, stream);
    uint32_t linkID;
    StreamRead(stream, &linkID, 4);
    FUN_141bba2c0(stream, linkID);
    StreamRead(stream, &self->vertexCount, 2);
    uint8_t flagA;
    StreamRead(stream, &flagA, 1);
    StreamRead(stream, &flagA, 1);
    uint8_t flagB;
    StreamRead(stream, &flagB, 1);
    self->vertices = (NiPoint3*)FUN_141b3d6c0(self->vertexCount * sizeof(NiPoint3));
    memset(self->vertices, 0, self->vertexCount * sizeof(NiPoint3));
    uint16_t texSetCount;
    StreamRead(stream, &texSetCount, 2);
    uint32_t extraFlags;
    StreamRead(stream, &extraFlags, 4);
    StreamRead(stream, &flagB, 1);
    FUN_141bb2520(&self->bound, stream);
    uint8_t hasColors;
    StreamRead(stream, &hasColors, 1);
    self->normals = (NiColorA*)FUN_141b3d6c0(self->vertexCount * sizeof(NiColorA));
    StreamRead(stream, &texSetCount, 2);
    FUN_141bb9fe0(stream);
    self->unk48 = (float*)FUN_141b3d6c0(self->vertexCount * sizeof(float));
    uint8_t hasWeights;
    StreamRead(stream, &hasWeights, 1);
    if (hasWeights && stream->version < 0x13) {
        StreamReadArray(stream, self->unk48, self->vertexCount);
    } else {
        for (uint16_t i = 0; i < self->vertexCount; ++i) self->unk48[i] = 1.0f;
    }
    StreamRead(stream, &self->unk14, 2);
    uint8_t hasUnk50;
    StreamRead(stream, &hasUnk50, 1);
    self->unk50 = (float*)FUN_141b3d6c0(self->vertexCount * sizeof(float));
    for (uint16_t i = 0; i < self->vertexCount; ++i) self->unk50[i] = 1.0f;
    {
    if (self->keepFlags) {
        uint8_t flagD;
        StreamRead(stream, &flagD, 1);
        self->colors = new NiColorA[self->vertexCount];
        if (flagD) {
            for (uint32_t i = 0; i < self->vertexCount; ++i) FUN_141ba96e0(&self->colors[i], stream);
        } else {
            for (uint32_t i = 0; i < self->vertexCount; ++i) self->colors[i] = DAT_143848c00;
        }
    } else {
        uint8_t flagD;
        StreamRead(stream, &flagD, 1);
        if (flagD) {
            self->colors = new NiColorA[self->vertexCount];
            if (stream->version < 0x13) {
                for (uint16_t i = 0; i < self->vertexCount; ++i) FUN_141ba96e0(&self->colors[i], stream);
            }
        }
    }
    }
    {
    uint8_t hasUnk58;
    StreamRead(stream, &hasUnk58, 1);
    if (hasUnk58) {
        self->unk58 = (float*)FUN_141b3d6c0(self->vertexCount * sizeof(float));
        if (stream->version < 0x13) {
            for (uint16_t i = 0; i < self->vertexCount; ++i) StreamRead(stream, &self->unk58[i], 4);
        }
    }
    }
    uint8_t hasTexSets;
    StreamRead(stream, &hasTexSets, 1);
    if (hasTexSets) {
        self->texSets = new TexCoordSet[self->vertexCount];
        if (stream->version < 0x13) {
            for (uint16_t i = 0; i < self->vertexCount; ++i) FUN_141b8f960(&self->texSets[i], stream);
        }
    }
    uint8_t hasUnk70;
    StreamRead(stream, &hasUnk70, 1);
    if (hasUnk70) {
        self->unk70 = (uint8_t*)FUN_141b3d6c0(self->vertexCount);
        memset(self->unk70, 0, self->vertexCount);
    }
    StreamRead(stream, &self->extraCount, 4);
    if (self->extraCount) {
        self->extra = (NiColorA*)FUN_141b3d6c0(self->extraCount * sizeof(NiColorA));
        for (uint16_t i = 0; i < self->extraCount; ++i) FUN_141ba9bc0(&self->extra[i], stream);
    }
    StreamRead(stream, &self->unk7c, 4);
    StreamRead(stream, &self->flags, 2);
    StreamRead(stream, &self->unk80, 4);
    StreamRead(stream, &self->unk84, 4);
    StreamRead(stream, &self->unk88, 4);
    if ((self->flags & 0x100) && self->unk84 == self->unk88) self->flags &= 0xfeff;
}
}   // namespace f4m_141bd2420
