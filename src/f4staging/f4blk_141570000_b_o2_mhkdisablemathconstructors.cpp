// src/f4staging/f4blk_141570000_b_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stddef.h>

// @f4 0x14157b2c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14157b2c0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" const unsigned int DAT_142dbe8c0[];   // src: reasoned parent key prefix masks

// src: reasoned compressed tree storage layout
namespace hkcdStaticTree
{
    struct Codec3Axis
    {
        unsigned char m_x;
        unsigned char m_y;
        unsigned char m_z;
    };

    struct Codec3Axis4 : public Codec3Axis
    {
        unsigned char m_data;
    };

    struct Codec3Axis5 : public Codec3Axis
    {
        unsigned char m_hiData;
        unsigned char m_loData;
    };

    template <typename CodecType>
    class DynamicStorage
    {
    public:
        typedef CodecType Node;
        hkArray<CodecType, hkContainerHeapAllocator> m_nodes;
    };

    typedef DynamicStorage<Codec3Axis4> DynamicStorage4;
    typedef DynamicStorage<Codec3Axis5> DynamicStorage5;

    template <typename StorageType>
    class Tree : public StorageType
    {
    public:
        hkAabb m_domain;
    };
}

// src: PC_PDB_2019 mesh tree symbols and reasoned primitive layout
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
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

        Type getType() const
        {
            const int d = m_indices[3];
            const int c = m_indices[2];
            const int b = m_indices[1];
            const int a = m_indices[0];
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

        unsigned char m_indices[4];
    };

    struct ExpandedPrimitiveKey
    {
        ExpandedPrimitiveKey(unsigned int primitiveKey)
        {
            m_section = primitiveKey >> 8;
            m_primitive = (primitiveKey >> 1) & 0x7f;
            m_triangle = primitiveKey & 1;
        }

        int m_section;
        int m_primitive;
        int m_triangle;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        struct SharedVertices
        {
            unsigned int m_data;
        };

        struct Primitives
        {
            unsigned __int64 getFirst() const { return static_cast<unsigned __int64>(m_data) >> 8; }
            const Primitive* begin(const Primitive* base) const { return base + getFirst(); }
            unsigned int m_data;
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
        unsigned short m_leafIndex;
        unsigned char m_page;
        unsigned char m_flags;
        unsigned char m_layerData;
        unsigned char m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    unsigned int m_maxKeyValue;
    hkArray<Section, hkContainerHeapAllocator> m_sections;
    hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
    hkArray<unsigned short, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

// src: PC_PDB_2019 mesh tree specialization
struct hknpCompressedMeshShapeTreeDataRun;

template <typename KeyType, typename PlayerType, int NumBits0, int NumBits1>
struct hkcdStaticMeshTreeCommonConfig
{
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
    unsigned int getFirstKey() const
    {
        return m_sections.getSize() ? 0 : 0xffffffff;
    }

    // src: PC_PDB_2019 0x1415e6310
    unsigned int getNextKey(unsigned int primitiveKey) const;

    hkcdStaticMeshTreeBase::Primitive::Type getPrimitiveType(unsigned int primitiveKey) const
    {
        hkcdStaticMeshTreeBase::ExpandedPrimitiveKey expKey(primitiveKey);
        const hkcdStaticMeshTreeBase::Primitive* primitives = 0;
        const Section* section = expKey.m_section != -1 ? &m_sections[expKey.m_section] : 0;
        if (expKey.m_section != -1)
        {
            primitives = m_primitives.begin() + section->m_primitives.getFirst();
        }
        return primitives[expKey.m_primitive].getType();
    }


};


typedef hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21> MeshConfig;
typedef hkcdStaticMeshTree<MeshConfig, hknpCompressedMeshShapeTreeDataRun> MeshTree;

struct hknpCompressedMeshShapeTree : public MeshTree
{
};

// src: PC_PDB_2019 shape key path type and reasoned prefix encoding
struct hknpShapeKeyPath
{
    unsigned int makeKey(unsigned int subKey, int numSubKeyBits) const
    {
        const int size = m_size;
        const unsigned int numBits = size + numSubKeyBits;
        const unsigned __int64 shift = 32ull - numBits;
        return (((subKey + 1) << shift) - 1) | (DAT_142dbe8c0[size] & m_key);
    }

    unsigned int m_key;
    int m_size;
};

// src: RTTI and PC_PDB_2019 mask implementations
struct hknpShapeKeyMask : public hkBaseObject
{
public:
    virtual void setShapeKeyEnabled(unsigned int key, bool enabled) = 0;
    virtual bool commitChanges() = 0;
    virtual bool isShapeKeyEnabled(unsigned int key) const = 0;
    virtual int calcSize() const = 0;
};

template <typename ElementType>
struct hknpSparseCompactMap
{
    // src: reasoned compact-map layout for the edge welding data
    const unsigned int* m_primaryKeyTable;
    const unsigned short* m_secondaryKeyTable;
    const ElementType* m_values;
    int m_primaryKeyCount;
    int m_secondaryKeyCount;
    int m_valueCount;
};

// src: PC_PDB_2019 shape hierarchy and GetShapeKeysConfig layout
class hknpShape : public hkReferencedObject
{
public:
    struct GetShapeKeysConfig
    {
        hknpShapeKeyPath m_parentShapeKeyPath;
        const hknpShapeKeyMask* m_mask;
        int m_levelOfDetail;
    };

    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    void* m_properties;
    unsigned int m_shapeInfo;
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned int m_shapeTagCodecInfo;

};

class hknpCompressedMeshShapeData : public hkReferencedObject
{
public:
    hknpCompressedMeshShapeTree m_meshTree;
};

class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
    virtual int getShapeKeys(unsigned int* shapeKeysOut, int capacity, unsigned int previousKey, const hknpShape::GetShapeKeysConfig& config) const;

    unsigned int getPrimitiveKey(unsigned int shapeKey) const
    {
        return shapeKey >> (unsigned char)(32 - m_numShapeKeyBits);
    }

    hknpCompressedMeshShapeData* m_data;
};

// src: PC_PDB_2019 0x14157b2c0
int hknpCompressedMeshShape::getShapeKeys(unsigned int* shapeKeysOut, int capacity, unsigned int previousKey, const hknpShape::GetShapeKeysConfig& config) const
{
    const hknpCompressedMeshShapeData* data = m_data;
    int numKeysInBuffer = 0;
    unsigned int primitiveKey = previousKey == 0xffffffff
        ? data->m_meshTree.getFirstKey()
        : data->m_meshTree.getNextKey(getPrimitiveKey(previousKey));

    for (;;)
    {
        while (primitiveKey != 0xffffffff)
        {
            if (data->m_meshTree.getPrimitiveType(primitiveKey) != hkcdStaticMeshTreeBase::Primitive::INVALID)
            {
                break;
            }
            primitiveKey = data->m_meshTree.getNextKey(primitiveKey);
        }
        if (primitiveKey == 0xffffffff)
        {
            return numKeysInBuffer;
        }

        if (!config.m_mask ||
            config.m_mask->isShapeKeyEnabled(((primitiveKey + 1) << static_cast<unsigned char>(32 - m_numShapeKeyBits)) - 1))
        {
            *shapeKeysOut = config.m_parentShapeKeyPath.makeKey(primitiveKey, m_numShapeKeyBits);
            ++numKeysInBuffer;
            if (numKeysInBuffer == capacity)
            {
                return capacity;
            }
            ++shapeKeysOut;

            data = m_data;
            primitiveKey = m_data->m_meshTree.getNextKey(primitiveKey);
        }
        else
        {
            data = m_data;
            primitiveKey = data->m_meshTree.getNextKey(primitiveKey);
        }
    }
}


static_assert(offsetof(hknpCompressedMeshShape, m_data) == 0x60, "mesh data");
static_assert(offsetof(hknpShape, m_numShapeKeyBits) == 0x12, "key bits");
static_assert(offsetof(hknpCompressedMeshShapeData, m_meshTree) == 0x10, "tree");
static_assert(offsetof(MeshTree, m_sections) == 0x40, "sections");
static_assert(offsetof(MeshTree, m_primitives) == 0x50, "primitives");
static_assert(offsetof(hkcdStaticMeshTreeBase::Section, m_primitives) == 0x50, "section primitives");
static_assert(sizeof(hkcdStaticMeshTreeBase::Primitive) == 4, "primitive stride");
static_assert(offsetof(hknpShape::GetShapeKeysConfig, m_mask) == 8, "mask");
static_assert(offsetof(hknpShapeKeyPath, m_size) == 4, "key size");
static_assert(sizeof(hkcdStaticMeshTreeBase::Section) == 0x60, "section stride");
static_assert(offsetof(hknpShapeKeyPath, m_key) == 0, "path prefix");
static_assert(offsetof(hknpShape::GetShapeKeysConfig, m_parentShapeKeyPath) == 0, "parent path");
static_assert(sizeof(hknpShapeKeyPath) == 8, "path size");
}   // namespace f4m_14157b2c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
