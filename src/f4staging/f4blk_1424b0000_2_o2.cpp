// src/f4staging/f4blk_1424b0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1424b2010
namespace f4m_1424b2010 {
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    float x;
    float y;
    float z;
};

struct BSNavmeshVertex {
    NiPoint3 location;
};

struct BSNavmeshTriangle {
    uint16_t vertexIndices[3];
    uint8_t remainingFields[18];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    void GetCircumCenter2D(unsigned short triangleIndex, NiPoint3& center) const;

private:
    uint32_t refCount;
    BSTArray<BSNavmeshVertex> vertices;
    BSTArray<BSNavmeshTriangle> triangles;
};

// src: PC_PDB_2019 0x1424b2010
void BSNavmesh::GetCircumCenter2D(unsigned short triangleIndex, NiPoint3& center) const {
    const BSNavmeshTriangle& triangle = triangles[triangleIndex];
    const NiPoint3 first = vertices[triangle.vertexIndices[0]].location;
    const NiPoint3 second = vertices[triangle.vertexIndices[1]].location;
    const NiPoint3 third = vertices[triangle.vertexIndices[2]].location;

    const float dx1 = second.x - first.x;
    const float dy1 = second.y - first.y;
    const float dx2 = third.x - first.x;
    const float dy2 = third.y - first.y;
    const float length1Squared = dy1 * dy1 + dx1 * dx1;
    const float length2Squared = dy2 * dy2 + dx2 * dx2;

    center.z = 0.0f;
    const float determinant = dy2 * dx1 - dx2 * dy1;
    const float scale = 0.5f / determinant;
    const float xNumerator = length2Squared * dy1 - length1Squared * dy2;
    const float yNumerator = length2Squared * dx1 - length1Squared * dx2;
    center.x = first.x - xNumerator * scale;
    center.y = yNumerator * scale + first.y;
}
}   // namespace f4m_1424b2010

// @f4 0x1424b26b0
namespace f4m_1424b26b0 {
struct Holder1424b26b0 {
    uint64_t pad00;
    uint8_t member[8];   // 08
};
extern Holder1424b26b0* DAT_1458ceb18;
uint16_t FUN_1424b2700(void* a, void* b, void* c, void* out);

uint16_t FUN_1424b26b0(void* a, void* b)
{
    uint64_t out;
    return FUN_1424b2700(a, b, DAT_1458ceb18->member, &out);
}
}   // namespace f4m_1424b26b0

// @f4 0x1424b26e0
namespace f4m_1424b26e0 {
void FUN_1424b2700(void* apA, void* apB, void* apC, void* apOut);

void FUN_1424b26e0(void* apA, void* apB, void* apC)
{
	char acBuffer[8];
	FUN_1424b2700(apA, apB, apC, acBuffer);
}
}   // namespace f4m_1424b26e0

// @f4 0x1424b2890
namespace f4m_1424b2890 {
extern unsigned __int64 DAT_1458ceb18;
void FUN_1424b28d0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_1424b2890(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	FUN_1424b28d0(auiArg0, auiArg1, DAT_1458ceb18 + 8, auiArg2, auiArg3, auiArg4);
}
}   // namespace f4m_1424b2890
