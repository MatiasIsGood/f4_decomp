// src/f4staging/f4blk_141f50000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f5c0f0
namespace f4m_141f5c0f0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    __forceinline ~hkArray() {
        clear();
        releaseMemory();
    }
    static void destruct(T* p, int n) {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    void clear() {
        destruct(m_data, m_size);
        m_size = 0;
    }
    void releaseMemory() {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    uint16_t m_memSizeAndFlags;   // 08
    int16_t m_referenceCount;     // 0a
};

class hkMeshShape : public hkReferencedObject {
public:
    virtual ~hkMeshShape() {}
};

class hkStringPtr {
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

class hkMemoryMeshShape : public hkMeshShape {
public:
    struct Section {
        ~Section();
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
    };
    virtual ~hkMemoryMeshShape();
    hkArray<Section, hkContainerHeapAllocator> m_sections;          // 10
    hkArray<uint16_t, hkContainerHeapAllocator> m_indices16;        // 20
    hkArray<uint32_t, hkContainerHeapAllocator> m_indices32;        // 30
    hkStringPtr m_name;                                             // 40
};

// src: PC_PDB_2019 0x141f5c0f0
hkMemoryMeshShape::~hkMemoryMeshShape() {
}
}   // namespace f4m_141f5c0f0

// @f4 0x141f5c220
namespace f4m_141f5c220 {
// src: PC_PDB_2019 0x141f5c220
// Havok/Common/GeometryUtilities/Mesh/Memory/hkMemoryMeshShape.cpp

class hkMeshVertexBuffer : public hkReferencedObject
{
};

class hkMeshMaterial : public hkReferencedObject
{
};
struct hkMeshBoneIndexMapping
{
    hkArray<hkInt16> m_mapping;
};

struct hkMeshSection
{
    enum PrimitiveType
    {
        PRIMITIVE_TYPE_UNKNOWN,
        PRIMITIVE_TYPE_POINT_LIST,
        PRIMITIVE_TYPE_LINE_LIST,
        PRIMITIVE_TYPE_TRIANGLE_LIST,
        PRIMITIVE_TYPE_TRIANGLE_STRIP
    };

    enum MeshSectionIndexType
    {
        INDEX_TYPE_NONE,
        INDEX_TYPE_UINT16,
        INDEX_TYPE_UINT32
    };

    hkEnum<PrimitiveType, hkUint8> m_primitiveType;
    int m_numPrimitives;
    int m_numIndices;
    int m_vertexStartIndex;
    int m_transformIndex;
    hkEnum<MeshSectionIndexType, hkUint8> m_indexType;
    const void* m_indices;
    hkMeshVertexBuffer* m_vertexBuffer;
    hkMeshMaterial* m_material;
    const hkMeshBoneIndexMapping* m_boneMatrixMap;
    int m_sectionIndex;
};

class hkMeshPrimitiveUtil
{
public:
    static int calculateNumIndices(hkMeshSection::PrimitiveType type, int numPrimitives);
};

class hkMeshShape : public hkReferencedObject
{
public:
    enum AccessFlags
    {
        ACCESS_INDICES = 1,
        ACCESS_VERTEX_BUFFER = 2
    };

    virtual void lockSection(int sectionIndex, hkUint8 accessFlags, hkMeshSection& sectionOut) const = 0;
};

class hkMemoryMeshShape : public hkMeshShape
{
public:
    struct Section
    {
        hkRefPtr<hkMeshVertexBuffer> m_vertexBuffer;
        hkRefPtr<hkMeshMaterial> m_material;
        hkMeshBoneIndexMapping m_boneMatrixMap;
        hkEnum<hkMeshSection::PrimitiveType, hkUint8> m_primitiveType;
        int m_numPrimitives;
        hkEnum<hkMeshSection::MeshSectionIndexType, hkUint8> m_indexType;
        int m_vertexStartIndex;
        int m_transformIndex;
        int m_indexBufferOffset;
    };

    virtual void lockSection(int sectionIndex, hkUint8 accessFlags, hkMeshSection& sectionOut) const;

    hkArray<Section> m_sections;
    hkArray<hkUint16> m_indices16;
    hkArray<hkUint32> m_indices32;
    hkStringPtr m_name;
};

void hkMemoryMeshShape::lockSection(int sectionIndex, hkUint8 accessFlags, hkMeshSection& sectionOut) const
{
    const Section& section = m_sections[sectionIndex];

    sectionOut.m_primitiveType = section.m_primitiveType;
    sectionOut.m_numPrimitives = section.m_numPrimitives;
    sectionOut.m_numIndices = hkMeshPrimitiveUtil::calculateNumIndices(section.m_primitiveType, section.m_numPrimitives);
    sectionOut.m_vertexStartIndex = section.m_vertexStartIndex;
    sectionOut.m_indexType = section.m_indexType;
    sectionOut.m_transformIndex = section.m_transformIndex;
    sectionOut.m_boneMatrixMap = &section.m_boneMatrixMap;
    sectionOut.m_material = section.m_material;
    sectionOut.m_vertexBuffer = (accessFlags & ACCESS_VERTEX_BUFFER) ? section.m_vertexBuffer : hkRefPtr<hkMeshVertexBuffer>();

    sectionOut.m_indices = 0;
    if ((accessFlags & ACCESS_INDICES) && section.m_indexType != hkMeshSection::INDEX_TYPE_NONE)
    {
        const void* indices;
        if (section.m_indexType == hkMeshSection::INDEX_TYPE_UINT16)
            indices = m_indices16.begin() + section.m_indexBufferOffset;
        else
            indices = m_indices32.begin() + section.m_indexBufferOffset;
        sectionOut.m_indices = indices;
    }

    sectionOut.m_sectionIndex = sectionIndex;
}
}   // namespace f4m_141f5c220
