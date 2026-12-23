// src/f4staging/f4blk_141ce0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x141ce3060
namespace f4m_141ce3060 {
// Adds the wireframe of a shape, placed at a position with a rotation, in one colour.

// src: PC_PDB_2019 (class name)
class NiColorA {
public:
    float r;
    float g;
    float b;
    float a;
};

// src: PC_PDB_2019 (class name)
class NiMatrix3;

// src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : allocator(0), data(0), capacity(0) {}

    // src: PC_PDB_2019 0x141b114b0
    void Deallocate();

    void* allocator;  // src: reasoned name
    void* data;
    uint32_t capacity;
};

// The out-of-line constructor and destructor of the array base (see BSTArray.h).
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        FUN_141b10d00(this);
    }

    ~BSTArray()
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            if (size) {
                uint64_t remaining = size;
                do {
                    items->~T();
                    ++items;
                } while (--remaining);
            }
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    // src: PC_PDB_2019
    bool SetSize(uint32_t newSize);

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

// Builds the geometry of one kind of shape.  src: PC_PDB_2019 (class name)
class BSShapeConstructor {
public:
    // src: PC_PDB_2019 0x141d03be0
    virtual ~BSShapeConstructor();
    // src: reasoned name
    virtual void BuildTriangles(BSScrapArray<NiPoint3>& vertices, BSScrapArray<NiColorA>& colors, BSScrapArray<unsigned short>& indices);
    // src: reasoned name
    virtual void BuildLines(BSScrapArray<NiPoint3>& vertices, BSScrapArray<NiColorA>& colors, BSScrapArray<unsigned char>& flags);
};

// src: PC_PDB_2019 (class name)
class BSNiLinesConstructor {
public:
    // src: PC_PDB_2019 0x141d038b0
    void AddLines(const BSScrapArray<NiPoint3>& vertices, const BSScrapArray<NiColorA>& colors, const BSScrapArray<unsigned char>& flags);
};

// src: PC_PDB_2019 (class name)
class BSGeometryConstructor {
public:
    void AddWireShape(BSShapeConstructor& shape, const NiPoint3& position, const NiColorA& color, const NiMatrix3& rotation);

protected:
    // src: PC_PDB_2019 0x141ce43b0
    void TransformVertices(BSScrapArray<NiPoint3>& vertices, const NiPoint3& position, const NiMatrix3& rotation);

public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    BSNiLinesConstructor lines;  // src: reasoned name
};

// src: PC_PDB_2019 0x141ce3060
void BSGeometryConstructor::AddWireShape(BSShapeConstructor& shape, const NiPoint3& position, const NiColorA& color, const NiMatrix3& rotation)
{
    BSScrapArray<NiPoint3> vertices;
    BSScrapArray<NiColorA> colors;
    BSScrapArray<unsigned char> flags;
    shape.BuildLines(vertices, colors, flags);
    if (vertices.size) {
        TransformVertices(vertices, position, rotation);
        uint32_t count = vertices.size;
        if (colors.size != count) {
            colors.SetSize(count);
            for (uint32_t i = 0; i < count; ++i) {
                colors[i] = color;
            }
        }
        lines.AddLines(vertices, colors, flags);
    }
}
}   // namespace f4m_141ce3060
