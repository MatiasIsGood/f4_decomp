// src/f4staging/f4blk_1414d0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1414d88a0
namespace f4m_1414d88a0 {
class hkcdVertex;
class hkRefCountedProperties;

class hkError {
public:
    static int messageError(int id, const char* msg, const char* file, int line);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    int32_t memSizeAndFlags;
    int32_t referenceCount;
};

class hknpShape : public hkReferencedObject {
public:
    virtual void convertVertexIdsToVertices(unsigned char const* ids, int numIds, hkcdVertex* verticesOut) const;

    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    hkRefCountedProperties* m_properties;
};

class hkOstream {
public:
    virtual ~hkOstream();
    hkOstream& operator<<(const char* text);

    void* m_writer;
    char* m_buffer;
    int32_t m_bufferSize;
    int32_t m_length;
};

class hkErrStream : public hkOstream {
public:
    hkErrStream(void* buffer, int size);
    virtual ~hkErrStream();
};

// src: PC_PDB_2019 0x1414d88a0
void hknpShape::convertVertexIdsToVertices(unsigned char const* ids, int numIds, hkcdVertex* verticesOut) const
{
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Not implemented";
    if (hkError::messageError(0x43342a57, assertBuf, "Collide\\Shape\\hknpShape.cpp", 0x42)) {
        __debugbreak();
    }
}
}   // namespace f4m_1414d88a0

// @f4 0x1414d8a60
namespace f4m_1414d8a60 {
class hkOstream
{
public:
    virtual ~hkOstream();
    hkOstream& operator<<(const char* text);

    char reserved[0x18];
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

class hkError
{
public:
    static int messageError(int id, const char* description, const char* file, int line);
};

class hkVector4f
{
public:
    __m128 m_quad;
};

namespace hkcdGsk {
struct Cache
{
    uint8_t m_vertexIds[4];
    uint8_t m_dimAb;
};
}

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual int getSupportingFace(const hkVector4f& direction, const hkVector4f& surfacePoint, const hkcdGsk::Cache* gskCache, bool useB, unsigned int prevFaceId, hkVector4f& planeOut, int& minAngleOut) const;
};

// src: PC_PDB_2019 0x1414d8a60
int hknpShape::getSupportingFace(const hkVector4f& direction, const hkVector4f& surfacePoint, const hkcdGsk::Cache* gskCache, bool useB, unsigned int prevFaceId, hkVector4f& planeOut, int& minAngleOut) const
{
    char assertBuf[0x200];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Not implemented";
    if (hkError::messageError(0xa03840a, assertBuf, "Collide\\Shape\\hknpShape.cpp", 0x5a))
        __debugbreak();
    return 0;
}
}   // namespace f4m_1414d8a60
