// src/f4staging/f4blk_141ff0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141fff300
namespace f4m_141fff300 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*, unsigned char, void*);
    virtual void vf6(void*);
};

void FUN_141ffee70(void*, void*);

void FUN_141fff300(Object* apArg1, void* apArg2, void* apArg3)
{
    unsigned char tmp[64];
    apArg1->vf5(apArg2, 1, tmp);
    FUN_141ffee70(tmp, apArg3);
    apArg1->vf6(tmp);
}
}   // namespace f4m_141fff300

// @f4 0x141fff390
namespace f4m_141fff390 {
struct hkMeshSection {
    enum PrimitiveType { INVALID, POINTS, LINES, TRIANGLES, STRIP };
    enum MeshSectionIndexType { NONE, INDEX16, INDEX32 };
};

struct Triangle {
    int a, b, c;
    bool contains(int value) const { return value == a || value == b || value == c; }
};

struct IndexReader {
    const void* data;
    hkMeshSection::MeshSectionIndexType format;
    hkMeshSection::PrimitiveType srcPrimitiveType;
    Triangle src;
    int cursor;
    int readPrimitives;
    int next() {
        if (!data) return cursor++;
        if (format == hkMeshSection::INDEX16) return static_cast<const unsigned short*>(data)[cursor++];
        return static_cast<const int*>(data)[cursor++];
    }
};

struct IndexWriter {
    void* data;
    hkMeshSection::MeshSectionIndexType format;
    hkMeshSection::PrimitiveType dstPrimitiveType;
    Triangle previous;
    int cursor;
    int writtenPrimitives;
    void append(int value) {
        if (data) {
            if (format == hkMeshSection::INDEX16)
                static_cast<unsigned short*>(data)[cursor++] = static_cast<unsigned short>(value);
            else
                static_cast<int*>(data)[cursor++] = value;
        }
    }
};

struct hkMeshPrimitiveUtil {
    static void copyPrimitives(const void*, hkMeshSection::PrimitiveType, hkMeshSection::MeshSectionIndexType, int, void*, hkMeshSection::PrimitiveType, hkMeshSection::MeshSectionIndexType, int);
};

// src: PC_PDB_2019 0x141fff390
void hkMeshPrimitiveUtil::copyPrimitives(const void* srcIndexPtr, hkMeshSection::PrimitiveType srcPrimitiveType,
    hkMeshSection::MeshSectionIndexType srcIndexType, int numPrimitives, void* dstIndexPtr,
    hkMeshSection::PrimitiveType dstPrimitiveType, hkMeshSection::MeshSectionIndexType dstIndexType, int baseIndexOffset)
{
    IndexReader reader = {srcIndexPtr, srcIndexType, srcPrimitiveType, {-1,-1,-1}, 0, 0};
    IndexWriter writer = {dstIndexPtr, dstIndexType, dstPrimitiveType, {-1,-1,-1}, 0, 0};
    for (int i = 0; i < numPrimitives; ++i) {
        switch (reader.srcPrimitiveType) {
        case hkMeshSection::TRIANGLES:
            reader.src.a = reader.next();
            reader.src.b = reader.next();
            reader.src.c = reader.next();
            break;
        case hkMeshSection::STRIP:
            if (reader.src.a < 0) {
                reader.src.a = reader.next();
                reader.src.b = reader.next();
                reader.src.c = reader.next();
            } else {
                reader.src.a = reader.src.b;
                reader.src.b = reader.src.c;
                reader.src.c = reader.next();
                if (reader.readPrimitives & 1) {
                    int swap = reader.src.b;
                    reader.src.b = reader.src.c;
                    reader.src.c = swap;
                }
            }
            break;
        case hkMeshSection::LINES:
            reader.src.a = reader.next();
            reader.src.b = reader.next();
            reader.src.c = reader.src.b;
            break;
        case hkMeshSection::POINTS:
            reader.src.a = reader.next();
            reader.src.b = reader.src.a;
            reader.src.c = reader.src.a;
            break;
        }
        ++reader.readPrimitives;
        const int third = reader.src.c + baseIndexOffset;
        const int second = reader.src.b + baseIndexOffset;
        const int first = reader.src.a + baseIndexOffset;
        switch (writer.dstPrimitiveType) {
        case hkMeshSection::STRIP:
            if (writer.previous.a < 0) {
                writer.append(first);
                writer.append(second);
                writer.append(third);
            } else {
                if (!writer.previous.contains(first)) writer.append(first);
                else if (!writer.previous.contains(second)) writer.append(second);
                else writer.append(third);
            }
            break;
        case hkMeshSection::TRIANGLES:
            writer.append(first);
            writer.append(second);
            writer.append(third);
            break;
        case hkMeshSection::LINES:
            writer.append(first);
            writer.append(second);
            break;
        case hkMeshSection::POINTS:
            writer.append(first);
            break;
        }
        writer.previous.a = first;
        writer.previous.b = second;
        writer.previous.c = third;
        ++writer.writtenPrimitives;
    }
}
}   // namespace f4m_141fff390

// @f4 0x141fff6e0
namespace f4m_141fff6e0 {
struct hkMeshSection {
  enum PrimitiveType {
    Unknown,
    PointList,
    LineList,
    TriangleList,
    TriangleStrip
  };
  enum MeshSectionIndexType { Unindexed, Index16, Index32 };
};
class hkMeshPrimitiveUtil {
public:
  static void copyAndRemapPrimitives(const void *, hkMeshSection::PrimitiveType,
                                     hkMeshSection::MeshSectionIndexType, int,
                                     void *, hkMeshSection::PrimitiveType,
                                     hkMeshSection::MeshSectionIndexType,
                                     const int *);
  struct PrimitiveProvider {
    int m_a, m_b, m_c;
    const hkMeshSection::PrimitiveType m_primitiveType;
    const hkMeshSection::MeshSectionIndexType m_indexType;
    int m_bufferIdx, m_primitiveIdx;
    unsigned char *m_ptr;
    PrimitiveProvider(const void *indices, hkMeshSection::PrimitiveType type,
                      hkMeshSection::MeshSectionIndexType width)
        : m_a(-1), m_b(-1), m_c(-1), m_primitiveType(type), m_indexType(width),
          m_bufferIdx(0), m_primitiveIdx(0), m_ptr((unsigned char *)indices) {}

    __forceinline int readIndex() {
      if (!m_ptr)
        return m_bufferIdx++;
      if (m_indexType == hkMeshSection::Index16)
        return reinterpret_cast<unsigned short *>(m_ptr)[m_bufferIdx++];
      return reinterpret_cast<int *>(m_ptr)[m_bufferIdx++];
    }
    __forceinline void writeIndex(int value) {
      if (!m_ptr)
        return;
      if (m_indexType == hkMeshSection::Index16)
        reinterpret_cast<unsigned short *>(m_ptr)[m_bufferIdx++] =
            static_cast<unsigned short>(value);
      else
        reinterpret_cast<int *>(m_ptr)[m_bufferIdx++] = value;
    }
    __forceinline void readPrimitive() {
      switch (m_primitiveType) {
      case hkMeshSection::PointList:
        m_a = readIndex();
        m_b = m_a;
        m_c = m_a;
        break;
      case hkMeshSection::LineList:
        m_a = readIndex();
        m_b = readIndex();
        m_c = m_b;
        break;
      case hkMeshSection::TriangleStrip:
        if (m_a < 0) {
          m_a = readIndex();
          m_b = readIndex();
          m_c = readIndex();
        } else {
          m_a = m_b;
          m_b = m_c;
          m_c = readIndex();
          if (m_primitiveIdx & 1) {
            int swap = m_b;
            m_b = m_c;
            m_c = swap;
          }
        }
        break;
      case hkMeshSection::TriangleList:
        m_a = readIndex();
        m_b = readIndex();
        m_c = readIndex();
        break;
      }
      ++m_primitiveIdx;
    }
    __forceinline void writePrimitive(int x, int y, int z) {
      switch (m_primitiveType) {
      case hkMeshSection::PointList:
        writeIndex(x);
        break;
      case hkMeshSection::LineList:
        writeIndex(x);
        writeIndex(y);
        break;
      case hkMeshSection::TriangleStrip:
        if (m_a < 0) {
          writeIndex(x);
          writeIndex(y);
          writeIndex(z);
        } else {
          if (x != m_a && x != m_b && x != m_c)
            writeIndex(x);
          else if (y != m_a && y != m_b && y != m_c)
            writeIndex(y);
          else
            writeIndex(z);
        }
        break;
      case hkMeshSection::TriangleList:
        writeIndex(x);
        writeIndex(y);
        writeIndex(z);
        break;
      }
      m_a = x;
      m_b = y;
      m_c = z;
      ++m_primitiveIdx;
    }
  };
};

// src: PC_PDB_2019 0x141fff6e0
void hkMeshPrimitiveUtil::copyAndRemapPrimitives(
    const void *srcIndexPtr, hkMeshSection::PrimitiveType srcPrimitiveType,
    hkMeshSection::MeshSectionIndexType srcIndexType, int numPrimitives,
    void *dstIndexPtr, hkMeshSection::PrimitiveType dstPrimitiveType,
    hkMeshSection::MeshSectionIndexType dstIndexType,
    const int *dstFromSrcIndexRemapTable) {
  PrimitiveProvider src(srcIndexPtr, srcPrimitiveType, srcIndexType);
  PrimitiveProvider dst(dstIndexPtr, dstPrimitiveType, dstIndexType);
  for (int pi = 0; pi < numPrimitives; ++pi) {
    src.readPrimitive();
    int vidxA = dstFromSrcIndexRemapTable[src.m_a];
    int vidxB = dstFromSrcIndexRemapTable[src.m_b];
    int vidxC = dstFromSrcIndexRemapTable[src.m_c];
    dst.writePrimitive(vidxA, vidxB, vidxC);
  }
}
}   // namespace f4m_141fff6e0

// @f4 0x141ffff20
namespace f4m_141ffff20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142eac360[];

Object* FUN_141ffff20(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142eac360;
    return apArg1;
}
}   // namespace f4m_141ffff20

// @f4 0x141ffff40
namespace f4m_141ffff40 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void blockFree(void* p, int numBytes);  // 10
};

struct hkMemoryRouter
{
	uint64_t unk00[11];
	hkMemoryAllocator* heap;  // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long DAT_145b02960;

class hkReferencedObject
{
public:
	virtual void Unk00();
	uint16_t m_referenceCount;   // 08
	uint16_t m_memSizeAndFlags;  // 0A
};

class hkMeshTexture
{
public:
	class Sampler : public hkReferencedObject
	{
	public:
		static void operator delete(void* p, size_t nbytes);
	};
};

// src: PC_PDB_2019 0x141ffff40
void hkMeshTexture::Sampler::operator delete(void* p, size_t nbytes)
{
	hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
	const int numBytes = (b->m_memSizeAndFlags == 0xFFFF) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags;
	hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
	router->heap->blockFree(p, numBytes);
}
}   // namespace f4m_141ffff40

// @f4 0x141ffff90
namespace f4m_141ffff90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ffff90(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ffff90

// @f4 0x141fffff0
namespace f4m_141fffff0 {
struct Inner_141fffff0 {
    void* item;        
    uint32_t unk08;    
    int32_t index;     
};

struct Context_141fffff0 {
    uint64_t unk00;            
    uint64_t unk08;            
    uint64_t unk10;            
    uint64_t unk18;            
    Inner_141fffff0 inner;     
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
    uint64_t unka0;            
    uint64_t unka8;            
};

struct Token_141fffff0 {
    uint8_t present;    
};

struct Output_141fffff0 {
    uint64_t unk00;     
};

struct DispatchTable_141fffff0 {
    void* unk00;                                             
    void* unk08;                                             
    void* unk10;                                             
    void* unk18;                                             
    void (*unk20)(void* self, void* item, int32_t index); 
};

struct Global_141fffff0 {
    DispatchTable_141fffff0* table;    
};

extern uint8_t DAT_142eac390;
extern Global_141fffff0 DAT_14382a4c8;

extern "C" void FUN_1417c9470(Context_141fffff0* context, void* input);
extern "C" Token_141fffff0* FUN_1417c9720(Context_141fffff0* context, Output_141fffff0* output);
extern "C" void FUN_14175b850(Inner_141fffff0* inner, void* input);
extern "C" void FUN_14175d180(Inner_141fffff0* inner);
extern "C" int FUN_14175bf20(Inner_141fffff0* inner, void* data);
extern "C" void* FUN_142037d60(Context_141fffff0* context);
extern "C" void FUN_1417c96a0(Context_141fffff0* context);

void* FUN_141fffff0(void* input)
{
    Context_141fffff0 context;
    Output_141fffff0 output;
    void* result;

    FUN_1417c9470(&context, input);
    Token_141fffff0* token = FUN_1417c9720(&context, &output);
    result = 0;
    if (token->present != 0) {
        FUN_14175b850(&context.inner, input);
        FUN_14175d180(&context.inner);
        if (FUN_14175bf20(&context.inner, &DAT_142eac390))
            result = FUN_142037d60(&context);

        int32_t index = context.inner.index;
        context.inner.unk08 = 0;
        if (index >= 0)
            DAT_14382a4c8.table->unk20(&DAT_14382a4c8, context.inner.item, index & 0x3fffffff);
        context.inner.item = 0;
        context.inner.index = 0x80000000;
    }
    FUN_1417c96a0(&context);
    return result;
}
}   // namespace f4m_141fffff0
