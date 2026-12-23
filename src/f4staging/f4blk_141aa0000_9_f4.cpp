// src/f4staging/f4blk_141aa0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aa93e0
namespace f4m_141aa93e0 {
struct StringElem16 {
    hkStringPtr m_str;
    void* m_val;
};

class __declspec(novtable) DerivedWithStringArray : public hkReferencedObject {
public:
    hkArray<StringElem16> m_arr;
    ~DerivedWithStringArray();
};

DerivedWithStringArray::~DerivedWithStringArray() {
}
}   // namespace f4m_141aa93e0

// @f4 0x141aa9b10
namespace f4m_141aa9b10 {
class hkDisplayCone {
public:
    char pad_00[0x70];
    hkVector4f m_position;
    char pad_80[0x10];
    int m_numSegments;

protected:
    void generateConeVertices(hkArray<hkVector4f, hkContainerHeapAllocator>& verts);

public:
    void getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a);
};

void hkDisplayCone::getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a) {
    hkArray<hkVector4f, hkContainerHeapAllocator> verts;
    verts.reserve(256);
    generateConeVertices(verts);

    lines._setSize(a, m_numSegments * 4);
    for (int i = 0; i < m_numSegments; ++i) {
        lines[i * 4 + 0] = m_position;
        lines[i * 4 + 1] = verts[i];
        lines[i * 4 + 2] = verts[i];
        lines[i * 4 + 3] = verts[(i + 1) % m_numSegments];
    }
}
}   // namespace f4m_141aa9b10
