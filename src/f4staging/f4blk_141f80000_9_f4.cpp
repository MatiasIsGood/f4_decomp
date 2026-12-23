// src/f4staging/f4blk_141f80000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f89770
namespace f4m_141f89770 {
// Reference: FNV array cleanup template and local task-0826 matched helper. Target RTTI and member teardown sequence independently verified.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void ReturnMemory(void*,int);};extern Allocator DAT_14382a4d0;
struct hkBaseObject {virtual ~hkBaseObject(){};};
template<class T>struct Array {T* data;int count,capacity;void Clear(Allocator& allocator){count=0;if((capacity&0x80000000)==0)allocator.ReturnMemory(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000;}};
// src: target vtable sequence hclObjectSpaceSkinOperator -> hclOperator -> hkBaseObject.
struct BaseMember {void* field0;void FUN_1414b01c0();};
struct hclOperator:hkBaseObject {void* field8;BaseMember member;void* field18;virtual ~hclOperator(){member.FUN_1414b01c0();}};
struct Entry {unsigned __int64 field0,field8,field10,field18,field20,field28,field30,field38;};
struct Member {void* field0;void FUN_141dfd3a0();};
struct hclObjectSpaceSkinOperator:hclOperator {Array<Entry> entries;Array<unsigned short> indices;void* field40;Member member48;virtual ~hclObjectSpaceSkinOperator();};
hclObjectSpaceSkinOperator::~hclObjectSpaceSkinOperator(){member48.FUN_141dfd3a0();indices.Clear(DAT_14382a4d0);entries.Clear(DAT_14382a4d0);}
}   // namespace f4m_141f89770

// @f4 0x141f89930
namespace f4m_141f89930 {
struct hclVectorBuffer {
    void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    unsigned m_flags;
};
struct hclTriangleBuffer {
    const void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
  public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
};
class hclBufferDefinition : public hkReferencedObject {
  public:
    hkStringPtr m_name;
    int m_type;
    int m_subType;
    unsigned m_numVertices;
    unsigned m_numTriangles;
    unsigned m_layoutSlots[4];
    unsigned m_layoutFlags[4];
    virtual hkBool checkBufferValidity(const hclBuffer *buffer) const;
};
class hclScratchBufferDefinition : public hclBufferDefinition {
  public:
    hkArray<unsigned short> m_triangleIndices;
    hkBool m_storeNormals;
    hkBool m_storeTangentsAndBiTangents;
    virtual hkBool checkBufferValidity(const hclBuffer *buffer) const;
};

extern int FUN_1416ddfb0(int, const char *, const char *, int);

// src: PC_PDB_2019 0x141f89930
hkBool hclScratchBufferDefinition::checkBufferValidity(const hclBuffer *buffer) const {
    hkBool result = hclBufferDefinition::checkBufferValidity(buffer);
    if (!result) {
        return false;
    }
    if (m_numTriangles != static_cast<unsigned>(m_triangleIndices.getSize() / 3)) {
        char assertBuf[512];
        {
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Badly setup scratch buffer definition - inconsistent number of triangles.";
            FUN_1416ddfb0(0xabba7aaa, assertBuf, "Buffer\\ScratchBuffer\\hclScratchBufferDefinition.cpp", 29);
        }
        return false;
    }
    if (buffer->m_triangles.m_bufferStart) {
        if (buffer->m_triangles.m_bufferStart != m_triangleIndices.begin()) {
            char assertBuf[512];
            {
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Unexpected triangle indices used in scratch buffer.";
                FUN_1416ddfb0(0xabba7aaa, assertBuf, "Buffer\\ScratchBuffer\\hclScratchBufferDefinition.cpp", 38);
            }
            return false;
        }
        if (buffer->m_triangles.m_use16BitsIndices) {
            char assertBuf[512];
            {
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Scratch buffer triangles expected to use 32 bit indices.";
                FUN_1416ddfb0(0xabba7aaa, assertBuf, "Buffer\\ScratchBuffer\\hclScratchBufferDefinition.cpp", 43);
            }
            return false;
        }
    }
    unsigned numVertices = buffer->m_positions.m_numElements;
    if (numVertices != m_numVertices) {
        char assertBuf[512];
        {
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Invalid number of vertices (" << numVertices << "). Expected " << m_numVertices << " vertices";
            FUN_1416ddfb0(0xabba7aaa, assertBuf, "Buffer\\ScratchBuffer\\hclScratchBufferDefinition.cpp", 52);
        }
        result = false;
    }
    if (m_numTriangles && buffer->m_triangles.m_numElements != m_numTriangles) {
        unsigned numTriangles = buffer->m_triangles.m_numElements;
        char assertBuf[512];
        {
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Invalid number of triangles (" << numTriangles << "). Expected " << m_numTriangles << " triangles";
            FUN_1416ddfb0(0xabba7aaa, assertBuf, "Buffer\\ScratchBuffer\\hclScratchBufferDefinition.cpp", 62);
        }
        result = false;
    }
    return result;
}
}   // namespace f4m_141f89930
