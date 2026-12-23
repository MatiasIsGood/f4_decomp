// src/f4staging/f4blk_141860000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x14186f030
namespace f4m_14186f030 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
    uint8_t pad401[0x3ff];
    Object3* m800; // +0x800
    int m808; // +0x808
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(void*, void*, int);
};


void FUN_14186f030(Object* apArg1)
{
    void* value2 = apArg1->m10;
    if (apArg1->m10->m808 >= 0xc0)
    {
        Object2* value = apArg1->m10;
        apArg1->m10->m800->vf1(apArg1->m10, &apArg1->m10->m400, apArg1->m10->m808);
        value->m808 = 0;
        value2 = value;
    }
}
}   // namespace f4m_14186f030

// @f4 0x14186f080
namespace f4m_14186f080 {
struct BufferOwner_14186f080
{
    uint8_t unk00[0x400];
    uint8_t buffer[0x400];
    void* iface;
    int32_t count;
};

struct BufferInterface_14186f080
{
    virtual void unk00();
    virtual void unk08(BufferOwner_14186f080* owner, uint8_t* buffer, int32_t count);
};

void FUN_14186f080(BufferOwner_14186f080* owner)
{
    int32_t count = owner->count;
    if (count >= 0xc0)
    {
        BufferInterface_14186f080* iface = (BufferInterface_14186f080*)owner->iface;
        iface->unk08(owner, owner->buffer, count);
        owner->count = 0;
    }
}
}   // namespace f4m_14186f080

// @f4 0x14186f230
namespace f4m_14186f230 {
struct Allocator {
    virtual void f0() {}
    virtual void f1() {}
    virtual void f2() {}
    virtual void f3() {}
    virtual void Free(void* ptr, int size) {}
};

extern "C" void* DAT_14382a4d0;

template <typename T>
struct hkArray {
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    void clear()
    {
        size = 0;
        if (capacityAndFlags >= 0) {
            ((Allocator*)&DAT_14382a4d0)->Free(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        data = 0;
        capacityAndFlags = (int32_t)0x80000000;
    }
};

struct Object {
    hkArray<uint64_t> a;
    hkArray<uint8_t> b;
    hkArray<uint32_t> c;

    void FUN_14186f230();
};

void Object::FUN_14186f230()
{
    a.clear();
    b.clear();
    c.clear();
}
}   // namespace f4m_14186f230

// @f4 0x14186f310
namespace f4m_14186f310 {
template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    const T& operator[](int i) const { return m_data[i]; }
};

class hkcdStaticMeshTreeBase {
public:
    struct Edge {
        uint32_t m_key : 30;
        uint32_t m_idx : 2;

        Edge() {}
        Edge(uint32_t key, uint32_t idx) : m_key(key), m_idx(idx) {}
        static Edge invalid() {
            Edge e;
            e.m_key = 0x3fffffffu;
            e.m_idx = 3u;
            return e;
        }
        bool isValid() const { return m_idx != 3; }
    };

    struct Connectivity {
        struct SectionHeader {
            uint32_t m_baseLocal;
            uint32_t m_baseGlobal;
        };

        hkArray<SectionHeader> m_headers;
        hkArray<uint8_t> m_localLinks;
        hkArray<uint32_t> m_globalLinks;

        bool isQuad(uint32_t key) const {
            uint32_t section = key >> 8;
            uint32_t primitive = (key >> 1) & 0x7f;
            const uint8_t* p = &m_localLinks.m_data[m_headers[static_cast<int>(section)].m_baseLocal + primitive * 5];
            return p[3] != 0xff;
        }

        Edge link(const Edge& e) const;
    };
};

// src: PC_PDB_2019 0x14186f310
hkcdStaticMeshTreeBase::Edge hkcdStaticMeshTreeBase::Connectivity::link(const Edge& e) const {
    if (e.isValid()) {
        const int section = static_cast<int>((e.m_key >> 8) & 0x3fffff);
        const uint32_t primitive = (e.m_key >> 1) & 0x7f;
        const int side = static_cast<int>(e.m_key & 1);
        const SectionHeader& header = m_headers[section];
        const uint8_t* locals = &m_localLinks.m_data[header.m_baseLocal + primitive * 5];
        const uint32_t* globals = &m_globalLinks.m_data[header.m_baseGlobal >> 1];

        if ((header.m_baseGlobal & 1) != 0) {
            const uint32_t* links = &globals[primitive * 4];
            uint32_t edgeData;
            if (isQuad(e.m_key)) {
                if (side == 0 && e.m_idx == 2) {
                    return Edge(e.m_key + 1, 0);
                }
                if (side == 1 && e.m_idx == 0) {
                    return Edge(e.m_key - 1, 2);
                }
                edgeData = links[e.m_idx + side];
            } else {
                edgeData = links[e.m_idx];
            }
            if (edgeData != 0xffffffffu) {
                return Edge(edgeData >> 2, edgeData & 3);
            }
        } else {
            int keyIdx = static_cast<int>(e.m_idx);
            if (isQuad(e.m_key)) {
                if (side == 0 && e.m_idx == 2) {
                    return Edge(e.m_key + 1, 0);
                }
                if (side == 1 && e.m_idx == 0) {
                    return Edge(e.m_key - 1, 2);
                }
                keyIdx += side;
            }
            const uint8_t lnk = locals[keyIdx];
            const uint32_t lnkKey = (lnk & 0x80)
                ? globals[lnk & 0x7f]
                : (static_cast<uint32_t>(section << 8) | (static_cast<uint32_t>(lnk) << 1));
            if (lnkKey != 0xffffffffu) {
                const uint8_t edgeData = static_cast<uint8_t>((locals[4] >> (keyIdx * 2)) & 3);
                if (isQuad(lnkKey)) {
                    const uint32_t lnkSide = edgeData >> 1;
                    const uint32_t lnkIdx = (edgeData & 1) + lnkSide;
                    return Edge(lnkKey | lnkSide, lnkIdx);
                }
                return Edge(lnkKey, edgeData);
            }
        }
    }
    return Edge::invalid();
}
}   // namespace f4m_14186f310

// @f4 0x14186f520
namespace f4m_14186f520 {
// src: PC_PDB_2019 0x14186f520  hkcdStaticMeshTreeBase::hkcdStaticMeshTreeBase(hkFinishLoadedObjectFlag f)
struct FUN_14186f520
{
    FUN_14186f520();
};

FUN_14186f520::FUN_14186f520()
{
}
}   // namespace f4m_14186f520

// @f4 0x14186f530
namespace f4m_14186f530 {
namespace hkcdStaticTree
{
// src: PC_PDB_2019
struct Codec3Axis4;
struct Codec3Axis5;

// src: PC_PDB_2019 storage type, fields inferred from layout
template <class Codec>
struct DynamicStorage
{
    hkArray<Codec> m_nodes;
    hkAabb m_domain;
};

// src: PC_PDB_2019
class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
{};

class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
{};

template <class Storage>
struct Tree : Storage
{};
}

// src: PC_PDB_2019
struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    // src: PC_PDB_2019 section and packed range type names, field names reasoned
    struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        struct SharedVertices
        {
            unsigned int m_data;
        };

        struct Primitives
        {
            unsigned int m_data;

            int getCount() const { return m_data & 0xff; }
        };

        struct DataRuns
        {
            unsigned int m_data;
        };

        float m_codecParms[6];
        unsigned int m_firstPackedVertex;
        SharedVertices m_sharedVertices;
        Primitives m_primitives;
        DataRuns m_dataRuns;
        unsigned char m_numPackedVertices;
        unsigned char m_numSharedIndices;
        unsigned char m_leafIndex;
        unsigned char m_page;
    };

    struct Primitive;

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    unsigned int m_maxKeyValue;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<unsigned short> m_sharedVerticesIndex;

    void initializeFilter(hkArray<unsigned int, hkContainerHeapAllocator>& filter) const;
    bool commitFilterChanges(hkArray<unsigned int, hkContainerHeapAllocator>& filter) const;
};

// src: PC_PDB_2019 0x14186f530
void hkcdStaticMeshTreeBase::initializeFilter(hkArray<unsigned int, hkContainerHeapAllocator>& filter) const
{
    const int bitsPerWord = 32;
    const int sectionWordShift = 3;
    const int wordsPerSection = 1 << sectionWordShift;
    const int bitsPerPrimitive = 2;
    const unsigned int enabled = 3;

    const int sectionsSize = m_sections.getSize();
    const int nodeWords = (m_nodes.getSize() + bitsPerWord - 1) / bitsPerWord;

    filter.clearAndDeallocate();
    filter.setSize(sectionsSize * wordsPerSection + nodeWords, 0);

    for (int i = 0; i < m_sections.getSize(); ++i) {
        const int offset = i << sectionWordShift;
        unsigned int* data = filter.begin() + offset;
        for (int j = 0; j < m_sections[i].m_primitives.getCount(); ++j) {
            const int bit = j * bitsPerPrimitive;
            const int cluster = bit / bitsPerWord;
            const int shift = bit % bitsPerWord;
            data[cluster] = (data[cluster] & ~(enabled << shift)) | (enabled << shift);
        }
    }

    commitFilterChanges(filter);
}
}   // namespace f4m_14186f530

// @f4 0x14186f6a0
namespace f4m_14186f6a0 {
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts and template
// arguments of the stand-in types; template parameter names are ours)
namespace hkcdStaticTree
{
    struct Codec3Axis4;
    struct Codec3Axis5;

    // src: PDB 1.10.155 (the class template, from its instances, the constructors, members at their offsets, the size, 0x10)
    template <class T0>
    struct DynamicStorage
    {
        DynamicStorage(hkFinishLoadedObjectFlag f);
        DynamicStorage();
        ~DynamicStorage();

        static const hkInternalClassMember Members[0];

        hkArray<T0, hkContainerHeapAllocator> m_nodes;
    };

    // src: PDB 1.10.155 (base, the constructors, static members, the size, 0x10)
    class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
    {
    public:
        DynamicStorage5(hkFinishLoadedObjectFlag flag);
        DynamicStorage5();

        static const hkInternalClassMember Members[0];
    };

    // src: PDB 1.10.155 (base, the constructors, static members, the size, 0x10)
    class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
    {
    public:
        DynamicStorage4(hkFinishLoadedObjectFlag flag);
        DynamicStorage4();

        static const hkInternalClassMember Members[0];
    };

    // src: PDB 1.10.155 (the class template, from its instances, base, members at their offsets, static members, the size, 0x30)
    template <class T0>
    class Tree : public T0
    {
    public:
        Tree(hkFinishLoadedObjectFlag flag);
        Tree();
        ~Tree();

        static const hkInternalClassMember Members[0];

        unsigned char unknown010[0x20];
    };

    // src: PDB 1.10.155 (the class template and its static members; parameter names are the PDB's)
    template <int I0>
    struct Filtering
    {
        static int get(const unsigned int* clusters, int node)
        {
            return (clusters[(node * I0) / 32] >> ((node * I0) % 32)) & ((1 << I0) - 1);
        }

        static void set(unsigned int* clusters, int node, int value)
        {
            const int c_index = (node * I0) / 32;
            const int b_index = (node * I0) % 32;
            clusters[c_index] = (clusters[c_index] & ~(((1 << I0) - 1) << b_index)) | (value << b_index);
        }

        static int computeSizeInClusters(int numNodes);
    };
}

// src: PDB 1.10.155 (class, members at their offsets, nested types, static members, the size, 0x70)
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    // src: PDB 1.10.155 (the enumeration, its enumerators and the size, 0x4)
    struct Primitive
    {
        enum Type
        {
            INVALID = 0,
            TRIANGLE = 1,
            QUAD = 2,
            CUSTOM = 3,
            NUM_TYPES = 4
        };

        static Type getType(int a, int b, int c, int d)
        {
            if (d == c)
            {
                if (c == b)
                {
                    return CUSTOM;
                }
                return TRIANGLE;
            }
            if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
            {
                return INVALID;
            }
            return QUAD;
        }

        Type getType() const
        {
            return getType(m_indices[0], m_indices[1], m_indices[2], m_indices[3]);
        }

        static const hkInternalClassMember Members[0];
        static const int g_typeToNumTriangles[4];

        unsigned char m_indices[4];
    };

    // src: PDB 1.10.155 (class, members at their offsets, nested types, the size, 0x60)
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        // src: PDB 1.10.155 (members at their offsets, static members, the size, 0x4)
        struct SharedVertices
        {
            unsigned int getFirstShared() const;
            void setFirstShared(unsigned int first);
            unsigned int getFirstLocal() const;
            void setFirstLocal(unsigned int first);

            static const hkInternalClassMember Members[0];

            unsigned int m_data;
        };

        // src: PDB 1.10.155 (members at their offsets, static members, the size, 0x4)
        struct Primitives
        {
            unsigned int getFirst() const { return m_data >> 8; }
            void setFirst(unsigned int first);
            unsigned int getCount() const;
            void setCount(unsigned int count);

            static const hkInternalClassMember Members[0];

            unsigned int m_data;
        };

        // src: PDB 1.10.155 (members at their offsets, static members, the size, 0x4)
        struct DataRuns
        {
            unsigned int getFirst() const;
            void setFirst(unsigned int first);
            unsigned int getCount() const;
            void setCount(unsigned int count);

            static const hkInternalClassMember Members[0];

            unsigned int m_data;
        };

        static const hkInternalClassMember Members[0];

        float m_codecParms[6];
        unsigned int m_firstPackedVertex;
        SharedVertices m_sharedVertices;
        Primitives m_primitives;
        DataRuns m_dataRuns;
        unsigned char m_numPackedVertices;
        unsigned char m_numSharedIndices;
        unsigned short m_leafIndex;
        unsigned char m_page;
        unsigned char m_flags;
        unsigned char m_layerData;
        unsigned char m_unusedData;
    };

    // src: PDB 1.10.155 (the constructors, members at their offsets, the size, 0xc)
    struct ExpandedPrimitiveKey
    {
        ExpandedPrimitiveKey(unsigned int primitiveKey) { setPrimitiveKey(primitiveKey); }
        ExpandedPrimitiveKey();

        void setPrimitiveKey(unsigned int primitiveKey)
        {
            m_section = primitiveKey >> 8;
            m_primitive = (primitiveKey >> 1) & 0x7f;
            m_triangle = primitiveKey & 1;
        }
        unsigned int getPrimitiveKey() const;
        bool isValid() const;

        int m_section;
        int m_primitive;
        int m_triangle;
    };

    hkcdStaticMeshTreeBase();
    hkcdStaticMeshTreeBase(hkFinishLoadedObjectFlag f);

    static const hkInternalClassMember Members[0];
    static unsigned char s_aabbShaftsTable[32][17];
    static const hkSimdFloat32 s_zeroDistance;

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    unsigned int m_maxKeyValue;
    hkArray<Section, hkContainerHeapAllocator> m_sections;
    hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
    hkArray<unsigned short, hkContainerHeapAllocator> m_sharedVerticesIndex;

    bool getKeyFilter(const hkArray<unsigned int, hkContainerHeapAllocator>& filter, unsigned int key) const;
    void setKeyFilter(hkArray<unsigned int, hkContainerHeapAllocator>& filter, unsigned int key, bool enable) const;
};

// src: PC_PDB_2019 0x14186f6a0
void hkcdStaticMeshTreeBase::setKeyFilter(hkArray<unsigned int, hkContainerHeapAllocator>& filter, unsigned int key, bool enable) const
{
    ExpandedPrimitiveKey infos(key);
    unsigned int* clusterBase = &filter[infos.m_section * 8];
    const Primitive& primitive = m_primitives[m_sections[infos.m_section].m_primitives.getFirst() + infos.m_primitive];
    const int masks[4] = { 0, 3, 1 << infos.m_triangle, 3 };
    const int value = hkcdStaticTree::Filtering<2>::get(clusterBase, infos.m_primitive);
    const int mask = masks[primitive.getType()];
    hkcdStaticTree::Filtering<2>::set(clusterBase, infos.m_primitive, ((enable ? 3 : 0) & mask) | (value & ~mask));
}
}   // namespace f4m_14186f6a0

// @f4 0x14186f7e0
namespace f4m_14186f7e0 {
// src: PC_PDB_2019 0x14186f7e0

class hkcdStaticMeshTreeBase {
public:
    struct Section {
        hkArray<hkUint8, hkContainerHeapAllocator> m_nodes;
        hkVector4f m_domainMin;
        hkVector4f m_domainMax;
        float m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    struct Primitive {
        enum Type {
            INVALID,
            TRIANGLE,
            QUAD,
            CUSTOM
        };

        hkUint8 m_indices[4];

        inline Type getType() const {
            // Q14: widening indices[1..3] to int preserves 32-bit comparisons and register allocation.
            const int i1 = m_indices[1];
            const int i2 = m_indices[2];
            const int i3 = m_indices[3];
            if (i3 == i2) {
                return i2 == i1 ? CUSTOM : TRIANGLE;
            }
            if (m_indices[0] == 0xde && i1 == 0xad && i2 == 0xde && i3 == 0xad) {
                return INVALID;
            }
            return QUAD;
        }
    };

    struct KeyInfos {
        inline KeyInfos(unsigned int key) {
            m_sectionIndex = key >> 8;
            m_primitiveIndex = (key >> 1) & 0x7f;
            m_triangleIndex = key & 1;
        }

        inline int get(const hkArray<unsigned int, hkContainerHeapAllocator>& filter) const {
            const unsigned int* words = &filter[m_sectionIndex * 8];
            const int bit = m_primitiveIndex * 2;
            return (words[bit / 32] >> (bit % 32)) & 3;
        }

        hkUint32 m_sectionIndex;
        int m_primitiveIndex;
        int m_triangleIndex;
    };

    bool getKeyFilter(const hkArray<unsigned int, hkContainerHeapAllocator>& filter, unsigned int key) const;

    hkArray<hkUint8, hkContainerHeapAllocator> m_nodes;
    hkVector4f m_domainMin;
    hkVector4f m_domainMax;
    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    unsigned int m_maxKeyValue;
    hkArray<Section, hkContainerHeapAllocator> m_sections;
    hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
    hkArray<unsigned short, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

bool hkcdStaticMeshTreeBase::getKeyFilter(const hkArray<unsigned int, hkContainerHeapAllocator>& filter, unsigned int key) const
{
    KeyInfos infos(key);
    const Primitive& primitive = m_primitives[(m_sections[infos.m_sectionIndex].m_primitives >> 8) + infos.m_primitiveIndex];
    const int masks[4] = { 0, 3, 1 << infos.m_triangleIndex, 3 };
    const int value = infos.get(filter);
    // Q14: ternary avoids a third zero immediate that otherwise hoists 0 into a callee-saved register.
    return (masks[primitive.getType()] & value) ? true : false;
}
}   // namespace f4m_14186f7e0

// @f4 0x14186f8f0
namespace f4m_14186f8f0 {
template<class T, class A>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacity;
};

class hkContainerHeapAllocator;

class hkcdStaticMeshTreeBase
{
public:
    void setSectionFilter(hkArray<unsigned int, hkContainerHeapAllocator>& filter, int section, bool enable) const;

private:
    uint8_t pad00[0x40];
    hkArray<int, hkContainerHeapAllocator> m_sections;
    uint8_t pad50[0x50];
};

// src: PC_PDB_2019 0x14186f8f0
void hkcdStaticMeshTreeBase::setSectionFilter(hkArray<unsigned int, hkContainerHeapAllocator>& filter, int section, bool enable) const
{
    int off = section * 8;
    unsigned int* data = filter.m_data + (long long)off;
    int n = *(uint8_t*)((uint8_t*)m_sections.m_data + (uint64_t)section * 96 + 0x50);
    unsigned int value = enable ? 3u : 0u;
    for (int i = 0; i < n; i++)
    {
        int bit = i * 2;
        int word = bit / 32;
        unsigned int offset = (unsigned int)(bit % 32);
        unsigned int mask = ~(3u << offset);
        unsigned int shifted = value << offset;
        data[word] = (data[word] & mask) | shifted;
    }
}
}   // namespace f4m_14186f8f0

// @f4 0x14186f980
namespace f4m_14186f980 {
class hkArray
{
public:
    unsigned int* m_data;
    int m_size;
    int m_capacity;
};

class hkcdStaticMeshTreeBase
{
public:
    bool getSectionFilter(const hkArray& filter, int section) const;
};

// src: PC_PDB_2019 0x14186f980
bool hkcdStaticMeshTreeBase::getSectionFilter(const hkArray& filter, int section) const
{
    const unsigned int* bits = filter.m_data + section * 8;
    unsigned int value = bits[7];
    value |= bits[6];
    value |= bits[5];
    value |= bits[4];
    value |= bits[3];
    value |= bits[2];
    value |= bits[1];
    value |= bits[0];
    return value != 0;
}
}   // namespace f4m_14186f980

// @f4 0x14186faa0
namespace f4m_14186faa0 {
// hkcdStaticTree::Filtering<1>::computeFilter<hkcdStaticMeshTreeBase>(const hkcdStaticMeshTreeBase&, const NodeContext&, unsigned int*)
// src: PC_PDB_2019 0x14186faa0 (function and parameter names)
// src: PDB 1.10.155 (hkcdStaticTree::Tree, DynamicStorage5, Codec3Axis, Codec3Axis5, Slot, NodeContext, Filtering and hkcdStaticMeshTreeBase: their members and
//      layouts; the unpack and getDelta bodies are read from the game's code, no header of them is shipped)

// v_mask (Codec3Axis::v_mask, the 4-bit mask) has no name in the symbol map: its address is the placeholder below.
extern const hkIntVector DAT_143830df0;

namespace hkcdStaticTree
{
    // src: PDB 1.10.155 (Codec3Axis: m_xyz, the static unpack)
    struct Codec3Axis
    {
        hkUint8 m_xyz[3];

        /// the children's boxes: A takes the high nibbles of its three bytes, B the same of its own; the squared nibble
        /// scales the parent's extent
        static void unpack(const hkAabb& parent, const Codec3Axis& a, const Codec3Axis& b, hkAabb& aabbA, hkAabb& aabbB)
        {
            hkVector4 extent;
            extent.setSub(parent.m_max, parent.m_min);
            extent.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());

            hkIntVector bitsA;
            hkIntVector bitsB;
            {
                hkIntVector bytes;
                bytes.load<1>((const hkUint32*)&a);
                bitsA.setSplit8To32(bytes);
                bytes.load<1>((const hkUint32*)&b);
                bitsB.setSplit8To32(bytes);
            }

            hkIntVector iminA, imaxA, iminB, imaxB;
            iminA.setShiftRight32<4>(bitsA);
            imaxA.setAnd(bitsA, DAT_143830df0);
            iminB.setShiftRight32<4>(bitsB);
            imaxB.setAnd(bitsB, DAT_143830df0);

            hkVector4 minA, maxA, minB, maxB;
            iminA.convertS32ToF32(minA);
            imaxA.convertS32ToF32(maxA);
            iminB.convertS32ToF32(minB);
            imaxB.convertS32ToF32(maxB);
            minA.mul(minA);
            maxA.mul(maxA);
            minB.mul(minB);
            maxB.mul(maxB);

            aabbA.m_min.setAddMul(parent.m_min, minA, extent);
            aabbA.m_max.setSubMul(parent.m_max, maxA, extent);
            aabbB.m_min.setAddMul(parent.m_min, minB, extent);
            aabbB.m_max.setSubMul(parent.m_max, maxB, extent);
        }
    };

    struct Codec3Axis5 : public Codec3Axis
    {
        hkUint8 m_hiData;
        hkUint8 m_loData;

        int getDelta() const { return ((m_hiData & 0x7f) << 8) | m_loData; }
        bool isInternal() const { return (m_hiData & 0x80) != 0; }
    };

    struct DynamicStorage5Base
    {
        const Codec3Axis5* getNode(int index, bool) const { return &m_nodes[index]; }

        hkArray<Codec3Axis5, hkContainerHeapAllocator> m_nodes;
    };

    class DynamicStorage5 : public DynamicStorage5Base
    {
    };

    template <typename StorageType>
    class Tree : public StorageType
    {
    public:
        struct Slot
        {
            hkAabb m_aabb;
            hkPadSpu<int> m_index;
        };

        struct NodeContext : public Slot
        {
            const Codec3Axis5* m_node;
        };

        __forceinline void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const
        {
            children[0].m_index = context.m_index + 1;
            children[1].m_index = context.m_index + 2 * context.m_node->getDelta();
            children[0].m_node = this->getNode(children[0].m_index, useCache);
            children[1].m_node = this->getNode(children[1].m_index, useCache);
            Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
        }

        hkAabb m_domain;
    };
}


struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
};

namespace hkcdStaticTree
{
    template <int FilterMode>
    struct Filtering
    {
        typedef Tree<DynamicStorage5>::NodeContext NodeContext;

        static void set(hkUint32* bits, int index, hkBool value)
        {
            const int shift = index % 32;
            bits[index / 32] = (bits[index / 32] & ~(1u << shift)) | ((hkUint32)value << shift);
        }

        static bool get(const hkUint32* bits, int index) { return ((bits[index / 32] >> (index % 32)) & 1) != 0; }

        template <typename TreeT>
        static bool computeFilter(const TreeT& tree, const NodeContext& node, hkUint32* clusters);
    };
}

template <>
template <>
bool hkcdStaticTree::Filtering<1>::computeFilter<hkcdStaticMeshTreeBase>(const hkcdStaticMeshTreeBase& tree, const NodeContext& node, hkUint32* clusters)
{
    if (node.m_node->isInternal())
    {
        NodeContext children[2];
        tree.fetchChildren(node, children, false);
        const bool valid = computeFilter(tree, children[0], clusters) | computeFilter(tree, children[1], clusters);
        set(clusters, node.m_index, valid);
        return valid;
    }
    return get(clusters, node.m_index);
}
}   // namespace f4m_14186faa0
