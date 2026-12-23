// src/f4staging/f4blk_141a90000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x141a9a040
namespace f4m_141a9a040 {
// src: PC_PDB_2019 0x141a9a040
// hkArrayBase<hkxAttribute>::_insertAt
// Inserts count elements at the given index through the splice path.

class hkMemoryAllocator
{
};

struct hkxAttribute
{
};

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
	void _spliceInto(hkMemoryAllocator& alloc, int i, int front, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count)
{
	_spliceInto(alloc, i, 0, t, count);
}

template void hkArrayBase<hkxAttribute>::_insertAt(hkMemoryAllocator& alloc, int i, hkxAttribute const* t, int count);
}   // namespace f4m_141a9a040

// @f4 0x141a9a060
namespace f4m_141a9a060 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141a9a060 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a9a060
template <>
hkResult hkArrayBase<Elem_141a9a060>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141a9a060)));
    }
    return hkResult(0);
}
}   // namespace f4m_141a9a060

// @f4 0x141a9a390
namespace f4m_141a9a390 {
// src: PC_PDB_2019 0x141a9a390
// hkArray<hkxAttribute, hkContainerHeapAllocator>::insertAt
// Inserts count elements at the given index through the array base's splice path.

class hkMemoryAllocator
{
};

struct hkContainerHeapAllocator
{
};

struct hkxAttribute
{
};

// The engine's allocator instances.
extern hkMemoryAllocator DAT_14382a4d0;
extern hkMemoryAllocator DAT_14382a4d0;

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T, class ALLOC>
class hkArray : public hkArrayBase<T>
{
public:
	void insertAt(int i, T const* t, int count);
};

template <class T, class ALLOC>
void hkArray<T, ALLOC>::insertAt(int i, T const* t, int count)
{
	_insertAt(DAT_14382a4d0, i, t, count);
}

template void hkArray<hkxAttribute, hkContainerHeapAllocator>::insertAt(int i, hkxAttribute const* t, int count);
}   // namespace f4m_141a9a390

// @f4 0x141a9a8e0
namespace f4m_141a9a8e0 {
int FUN_141ab9a50(void* item);

struct ItemList_141a9a8e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void** items;
    uint32_t unk20;
};

int FUN_141a9a8e0(ItemList_141a9a8e0* list)
{
    int total = 0;
    for (int i = 0; i < (int)list->unk20; ++i) {
        void** items = list->items;
        void* item = items[i];
        total += FUN_141ab9a50(item);
    }
    return total;
}
}   // namespace f4m_141a9a8e0

// @f4 0x141a9a940
namespace f4m_141a9a940 {
// src: PC_PDB_2019 (class names from callee symbols)
class hkxIndexBuffer
{
public:
    int getNumTriangles() const;
    bool getTriangleIndices(unsigned int triIndex, unsigned int& indexAOut, unsigned int& indexBOut, unsigned int& indexCOut);
};

class hkxMeshSection
{
public:
    void getTriangleIndices(unsigned int triIndex, unsigned int& indexAOut, unsigned int& indexBOut, unsigned int& indexCOut) const;

    void* vtable;                    // 00 hkReferencedObject
    uint32_t memSizeAndFlags;        // 08 // src: modding community
    uint32_t referenceCount;         // 0C // src: modding community
    void* vertexBuffer;              // 10 // src: modding community
    hkxIndexBuffer** indexBuffers;   // 18 // src: modding community
    int numIndexBuffers;             // 20 // src: modding community
    int indexBuffersCapacityAndFlags; // 24 // src: modding community
};

// src: PC_PDB_2019 0x141a9a940
void hkxMeshSection::getTriangleIndices(unsigned int triIndex, unsigned int& indexAOut, unsigned int& indexBOut, unsigned int& indexCOut) const
{
    unsigned int curBase = 0;
    for (int i = 0; i < numIndexBuffers; i++)
    {
        hkxIndexBuffer* indexBuffer = indexBuffers[i];
        unsigned int numTriangles = indexBuffer->getNumTriangles();
        if (triIndex < curBase + numTriangles)
        {
            indexBuffer->getTriangleIndices(triIndex - curBase, indexAOut, indexBOut, indexCOut);
            return;
        }
        curBase += numTriangles;
    }
}
}   // namespace f4m_141a9a940

// @f4 0x141a9a9f0
namespace f4m_141a9a9f0 {
// Havok scene-data types not supplied by the shared headers.
struct hkxVertexDescription
{
    struct ElementDecl
    {
        unsigned int m_byteOffset;
        unsigned short m_type;
        unsigned short m_usage;
        unsigned int m_byteStride;
        unsigned char m_numElements;
        unsigned char m_reserved[3];
        void* m_channelID;
    };

    hkArrayBase<ElementDecl> m_decls;

    const ElementDecl* getElementDecl(unsigned short usage, int index) const
    {
        int numDecl = 0;
        for (int di = 0; di < m_decls.getSize(); ++di)
        {
            if (m_decls[di].m_usage == usage)
            {
                if (numDecl == index)
                    return &m_decls[di];
                ++numDecl;
            }
        }
        return 0;
    }
};

class hkxVertexBuffer
{
public:
    void* getVertexDataPtr(const hkxVertexDescription::ElementDecl& elem);
    const hkxVertexDescription& getVertexDesc() const { return m_desc; }
    int getNumVertices() const { return static_cast<int>(m_numVerts); }

    unsigned char m_padding[0x60];
    unsigned int m_numVerts;
    unsigned char m_padding2[0x14];
    hkxVertexDescription m_desc;
};

struct hkxMeshSection
{
    void collectVertexPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& verticesInOut) const;

    unsigned char m_padding[0x10];
    hkxVertexBuffer* m_vertexBuffer;
};

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

// src: PC_PDB_2019 0x141a9a9f0
void hkxMeshSection::collectVertexPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& verticesInOut) const
{
    hkxVertexBuffer* buffer = m_vertexBuffer;
    if (!buffer)
        return;

    const hkxVertexDescription::ElementDecl* positionDecl = buffer->getVertexDesc().getElementDecl(1, 0);
    int numVerts = buffer->getNumVertices();
    if (!positionDecl || numVerts <= 0)
        return;

    hkVector4f* vertexData = static_cast<hkVector4f*>(buffer->getVertexDataPtr(*positionDecl));
    int oldSize = verticesInOut.getSize();
    unsigned int byteStride = positionDecl->m_byteStride;
    int newSize = oldSize + numVerts;
    int capacity = verticesInOut.getCapacity();
    if (capacity < newSize)
    {
        int doubled = capacity + capacity;
        int reserveSize = (newSize < doubled) ? doubled : newSize;
        hkResult result;
        hkArrayUtil::_reserve(DAT_14382a4d0, &verticesInOut, reserveSize, sizeof(hkVector4f));
        (void)result;
    }

    verticesInOut.setSizeUnchecked(newSize);
    for (int i = 0; i < numVerts; ++i)
    {
        verticesInOut[oldSize + i].load4(reinterpret_cast<const float*>(vertexData));
        vertexData = reinterpret_cast<hkVector4f*>(reinterpret_cast<char*>(vertexData) + byteStride);
    }
}
}   // namespace f4m_141a9a9f0

// @f4 0x141a9af70
namespace f4m_141a9af70 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141a9af70)

struct hkRefObj_141a9af70 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_141a9af70*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_141a9af70 {
    const hkRefObj_141a9af70* m_pntr;

    void FUN_141a9af70(const hkRefPtr_141a9af70& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_141a9af70(hkRefPtr_141a9af70* a, const hkRefPtr_141a9af70& b) {
    a->FUN_141a9af70(b);
}
}   // namespace f4m_141a9af70
