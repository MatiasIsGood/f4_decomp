// src/f4staging/f4blk_141fb0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fb20d0
namespace f4m_141fb20d0 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult FUN_1414d7140(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// class key unknown (no RTTI)
class hclTransformSetUsageTracker {
public:
    // class key unknown (no RTTI)
    struct ComponentTransformTrackers {
        uint8_t data[0x90];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Grows the block to room for at least n items (doubling).  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArrayBase<hclTransformSetUsageTracker::ComponentTransformTrackers>::_reserve(hkMemoryAllocator& allocator, int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        return hkArrayUtil::FUN_1414d7140(allocator, this, newCapacity, sizeof(hclTransformSetUsageTracker::ComponentTransformTrackers));
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141fb20d0

// @f4 0x141fb23d0
namespace f4m_141fb23d0 {
void FUN_140fa0db0(void* array, int value, int count, int flags);

// Sets up the object's three 0x18-byte arrays (FUN_140fa0db0) for `count` entries each.
void FUN_141fb23d0(char* object, int count)
{
    FUN_140fa0db0(object, 0, count, 0);
    FUN_140fa0db0(object + 0x18, 0, count, 0);
    FUN_140fa0db0(object + 0x30, 0, count, 0);
}
}   // namespace f4m_141fb23d0

// @f4 0x141fb2580
namespace f4m_141fb2580 {
// src: PC_PDB_2019 0x141fb2580
namespace hclBufferUsage {
    enum Component {
        COMPONENT_POSITION = 0
    };
}

class hclBufferUsageTracker {
public:
    void flagVertexWritten(unsigned int bufferIndex, unsigned int vertexIndex, hclBufferUsage::Component component);
};

struct Entry4 {
    unsigned short m_vertexIndices[4];
    char m_rest[0x30 - 8];
};

struct Entry5 {
    unsigned short m_vertexIndices[5];
    char m_rest[0x30 - 10];
};

struct Entry8 {
    unsigned short m_vertexIndices[8];
    char m_rest[0x30 - 16];
};

struct Entry16 {
    unsigned short m_vertexIndices[16];
    char m_rest[0x40 - 32];
};

class hclBoneSpaceDeformer {
public:
    void flagVerticesWritten(hclBufferUsageTracker& tracker, unsigned int bufferIndex, hclBufferUsage::Component component) const;

    Entry4* m_entries4Data;
    int m_entries4Size;
    int m_entries4Cap;
    Entry5* m_entries5Data;
    int m_entries5Size;
    int m_entries5Cap;
    Entry8* m_entries8Data;
    int m_entries8Size;
    int m_entries8Cap;
    Entry16* m_entries16Data;
    int m_entries16Size;
    int m_entries16Cap;
};

void hclBoneSpaceDeformer::flagVerticesWritten(hclBufferUsageTracker& tracker, unsigned int bufferIndex, hclBufferUsage::Component component) const {
    for (int i = 0; i < m_entries4Size; ++i) {
        for (int j = 0; j < 4; ++j) {
            tracker.flagVertexWritten(bufferIndex, m_entries4Data[i].m_vertexIndices[j], component);
        }
    }
    for (int i = 0; i < m_entries5Size; ++i) {
        for (int j = 0; j < 5; ++j) {
            tracker.flagVertexWritten(bufferIndex, m_entries5Data[i].m_vertexIndices[j], component);
        }
    }
    for (int i = 0; i < m_entries8Size; ++i) {
        for (int j = 0; j < 8; ++j) {
            tracker.flagVertexWritten(bufferIndex, m_entries8Data[i].m_vertexIndices[j], component);
        }
    }
    for (int i = 0; i < m_entries16Size; ++i) {
        for (int j = 0; j < 16; ++j) {
            tracker.flagVertexWritten(bufferIndex, m_entries16Data[i].m_vertexIndices[j], component);
        }
    }
}
}   // namespace f4m_141fb2580

// @f4 0x141fb2710
namespace f4m_141fb2710 {
// src: PC_PDB_2019 0x141fb2710
namespace hclTransformSetUsage {
    enum Component {
        COMPONENT_TRANSFORM = 0
    };
}

class hclTransformSetUsageTracker {
public:
    void flagTransformRead(unsigned int transformSetIndex, unsigned int transformIndex, hclTransformSetUsage::Component component);
};

struct Entry4 {
    unsigned short m_vertexIndices[4];
    unsigned short m_transformIndices[16];
    char m_rest[0x30 - 40];
};

struct Entry5 {
    unsigned short m_vertexIndices[5];
    unsigned short m_transformIndices[15];
    char m_rest[0x30 - 40];
};

struct Entry8 {
    unsigned short m_vertexIndices[8];
    unsigned short m_transformIndices[16];
};

struct Entry16 {
    unsigned short m_vertexIndices[16];
    unsigned short m_transformIndices[16];
};

class hclBoneSpaceDeformer {
public:
    void flagTransformsRead(hclTransformSetUsageTracker& tracker, unsigned int transformSetIndex) const;

    Entry4* m_entries4Data;
    int m_entries4Size;
    int m_entries4Cap;
    Entry5* m_entries5Data;
    int m_entries5Size;
    int m_entries5Cap;
    Entry8* m_entries8Data;
    int m_entries8Size;
    int m_entries8Cap;
    Entry16* m_entries16Data;
    int m_entries16Size;
    int m_entries16Cap;
};

void hclBoneSpaceDeformer::flagTransformsRead(hclTransformSetUsageTracker& tracker, unsigned int transformSetIndex) const {
    for (int i = 0; i < m_entries4Size; ++i) {
        for (int j = 0; j < 16; ++j) {
            tracker.flagTransformRead(transformSetIndex, m_entries4Data[i].m_transformIndices[j], hclTransformSetUsage::COMPONENT_TRANSFORM);
        }
    }
    for (int i = 0; i < m_entries5Size; ++i) {
        for (int j = 0; j < 15; ++j) {
            tracker.flagTransformRead(transformSetIndex, m_entries5Data[i].m_transformIndices[j], hclTransformSetUsage::COMPONENT_TRANSFORM);
        }
    }
    for (int i = 0; i < m_entries8Size; ++i) {
        for (int j = 0; j < 16; ++j) {
            tracker.flagTransformRead(transformSetIndex, m_entries8Data[i].m_transformIndices[j], hclTransformSetUsage::COMPONENT_TRANSFORM);
        }
    }
    for (int i = 0; i < m_entries16Size; ++i) {
        for (int j = 0; j < 16; ++j) {
            tracker.flagTransformRead(transformSetIndex, m_entries16Data[i].m_transformIndices[j], hclTransformSetUsage::COMPONENT_TRANSFORM);
        }
    }
}
}   // namespace f4m_141fb2710

// @f4 0x141fb2930
namespace f4m_141fb2930 {
// src: PC_PDB_2019 0x141fb2930
namespace hclBufferUsage {
    enum Component {
        COMPONENT_POSITION = 0
    };
}

class hclBufferUsageTracker {
public:
    void flagVertexWritten(unsigned int bufferIndex, unsigned int vertexIndex, hclBufferUsage::Component component);
};

struct Entry4 {
    unsigned short m_vertexIndices[16];
    char m_rest[0xe0 - 32];
};

struct Entry5 {
    unsigned short m_vertexIndices[16];
    char m_rest[0xb0 - 32];
};

struct Entry8 {
    unsigned short m_vertexIndices[16];
    char m_rest[0x80 - 32];
};

struct Entry16 {
    unsigned short m_vertexIndices[16];
    char m_rest[0x40 - 32];
};

class hclObjectSpaceDeformer {
public:
    void flagVerticesWritten(hclBufferUsageTracker& tracker, unsigned int bufferIndex, hclBufferUsage::Component component) const;

    Entry4* m_entries4Data;
    int m_entries4Size;
    int m_entries4Cap;
    Entry5* m_entries5Data;
    int m_entries5Size;
    int m_entries5Cap;
    Entry8* m_entries8Data;
    int m_entries8Size;
    int m_entries8Cap;
    Entry16* m_entries16Data;
    int m_entries16Size;
    int m_entries16Cap;
};

void hclObjectSpaceDeformer::flagVerticesWritten(hclBufferUsageTracker& tracker, unsigned int bufferIndex, hclBufferUsage::Component component) const {
    for (int i = 0; i < m_entries4Size; ++i) {
        for (int j = 0; j < 16; ++j) {
            tracker.flagVertexWritten(bufferIndex, m_entries4Data[i].m_vertexIndices[j], component);
        }
    }
    for (int i = 0; i < m_entries5Size; ++i) {
        for (int j = 0; j < 16; ++j) {
            tracker.flagVertexWritten(bufferIndex, m_entries5Data[i].m_vertexIndices[j], component);
        }
    }
    for (int i = 0; i < m_entries8Size; ++i) {
        for (int j = 0; j < 16; ++j) {
            tracker.flagVertexWritten(bufferIndex, m_entries8Data[i].m_vertexIndices[j], component);
        }
    }
    for (int i = 0; i < m_entries16Size; ++i) {
        for (int j = 0; j < 16; ++j) {
            tracker.flagVertexWritten(bufferIndex, m_entries16Data[i].m_vertexIndices[j], component);
        }
    }
}
}   // namespace f4m_141fb2930

// @f4 0x141fb2ac0
namespace f4m_141fb2ac0 {
// src: PC_PDB_2019 0x141fb2ac0
namespace hclTransformSetUsage {
    enum Component {
        COMPONENT_TRANSFORM = 0
    };
}

class hclTransformSetUsageTracker {
public:
    void flagTransformRead(unsigned int transformSetIndex, unsigned int transformIndex, hclTransformSetUsage::Component component);
};

struct Entry4 {
    unsigned short m_vertexIndices[16];
    unsigned short m_transformIndices[64];
    char m_rest[0xe0 - 32 - 128];
};

struct Entry3 {
    unsigned short m_vertexIndices[16];
    unsigned short m_transformIndices[48];
    char m_rest[0xb0 - 32 - 96];
};

struct Entry2 {
    unsigned short m_vertexIndices[16];
    unsigned short m_transformIndices[32];
    char m_rest[0x80 - 32 - 64];
};

struct Entry1 {
    unsigned short m_vertexIndices[16];
    unsigned short m_transformIndices[16];
};

class hclObjectSpaceDeformer {
public:
    void flagTransformsRead(hclTransformSetUsageTracker& tracker, unsigned int transformSetIndex) const;

    Entry4* m_entries4Data;
    int m_entries4Size;
    int m_entries4Cap;
    Entry3* m_entries3Data;
    int m_entries3Size;
    int m_entries3Cap;
    Entry2* m_entries2Data;
    int m_entries2Size;
    int m_entries2Cap;
    Entry1* m_entries1Data;
    int m_entries1Size;
    int m_entries1Cap;
};

void hclObjectSpaceDeformer::flagTransformsRead(hclTransformSetUsageTracker& tracker, unsigned int transformSetIndex) const {
    for (int i = 0; i < m_entries4Size; ++i) {
        for (int j = 0; j < 64; ++j) {
            tracker.flagTransformRead(transformSetIndex, m_entries4Data[i].m_transformIndices[j], hclTransformSetUsage::COMPONENT_TRANSFORM);
        }
    }
    for (int i = 0; i < m_entries3Size; ++i) {
        for (int j = 0; j < 48; ++j) {
            tracker.flagTransformRead(transformSetIndex, m_entries3Data[i].m_transformIndices[j], hclTransformSetUsage::COMPONENT_TRANSFORM);
        }
    }
    for (int i = 0; i < m_entries2Size; ++i) {
        for (int j = 0; j < 32; ++j) {
            tracker.flagTransformRead(transformSetIndex, m_entries2Data[i].m_transformIndices[j], hclTransformSetUsage::COMPONENT_TRANSFORM);
        }
    }
    for (int i = 0; i < m_entries1Size; ++i) {
        for (int j = 0; j < 16; ++j) {
            tracker.flagTransformRead(transformSetIndex, m_entries1Data[i].m_transformIndices[j], hclTransformSetUsage::COMPONENT_TRANSFORM);
        }
    }
}
}   // namespace f4m_141fb2ac0

// @f4 0x141fb2c50
namespace f4m_141fb2c50 {
// src: PC_PDB_2019 0x141fb2c50

class hclObjectSpaceDeformer {
public:
    static void __cdecl _buildCompositeMatricesCpu(
        const hkMatrix4f& meshFromWorld,
        const hkMatrix4f* __restrict transforms,
        const hkMatrix4f* __restrict bindPoseInverseTransforms,
        hkUint32 numInputTransforms,
        hkMatrix4f* __restrict compositeOut);
};

void __cdecl hclObjectSpaceDeformer::_buildCompositeMatricesCpu(
    const hkMatrix4f& meshFromWorld,
    const hkMatrix4f* __restrict transforms,
    const hkMatrix4f* __restrict bindPoseInverseTransforms,
    hkUint32 numInputTransforms,
    hkMatrix4f* __restrict compositeOut)
{
    const int numBlocks = static_cast<hkUint16>(numInputTransforms >> 4);
    for (hkUint16 i = 0; i < numBlocks; ++i) {
        hkMath::prefetch128(transforms + 16);
        hkMath::prefetch128(transforms + 18);
        hkMath::prefetch128(transforms + 20);
        hkMath::prefetch128(transforms + 22);
        hkMath::prefetch128(transforms + 24);
        hkMath::prefetch128(transforms + 26);
        hkMath::prefetch128(transforms + 28);
        hkMath::prefetch128(transforms + 30);
        hkMath::prefetch128(bindPoseInverseTransforms + 16);
        hkMath::prefetch128(bindPoseInverseTransforms + 18);
        hkMath::prefetch128(bindPoseInverseTransforms + 20);
        hkMath::prefetch128(bindPoseInverseTransforms + 22);
        hkMath::prefetch128(bindPoseInverseTransforms + 24);
        hkMath::prefetch128(bindPoseInverseTransforms + 26);
        hkMath::prefetch128(bindPoseInverseTransforms + 28);
        hkMath::prefetch128(bindPoseInverseTransforms + 30);
        hkMath::prefetch128(compositeOut + 16);
        hkMath::prefetch128(compositeOut + 18);
        hkMath::prefetch128(compositeOut + 20);
        hkMath::prefetch128(compositeOut + 22);
        hkMath::prefetch128(compositeOut + 24);
        hkMath::prefetch128(compositeOut + 26);
        hkMath::prefetch128(compositeOut + 28);
        hkMath::prefetch128(compositeOut + 30);

        hkMatrix4f temp1, temp2, temp3, temp4, temp5, temp6, temp7, temp8, temp9, temp10, temp11, temp12, temp13, temp14, temp15, temp16;
        temp1.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp2.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp3.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp4.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp5.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp6.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp7.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp8.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp9.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp10.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp11.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp12.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp13.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp14.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp15.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp16.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        

        (compositeOut++)->setMulAffine(meshFromWorld, temp1);
        (compositeOut++)->setMulAffine(meshFromWorld, temp2);
        (compositeOut++)->setMulAffine(meshFromWorld, temp3);
        (compositeOut++)->setMulAffine(meshFromWorld, temp4);
        (compositeOut++)->setMulAffine(meshFromWorld, temp5);
        (compositeOut++)->setMulAffine(meshFromWorld, temp6);
        (compositeOut++)->setMulAffine(meshFromWorld, temp7);
        (compositeOut++)->setMulAffine(meshFromWorld, temp8);
        (compositeOut++)->setMulAffine(meshFromWorld, temp9);
        (compositeOut++)->setMulAffine(meshFromWorld, temp10);
        (compositeOut++)->setMulAffine(meshFromWorld, temp11);
        (compositeOut++)->setMulAffine(meshFromWorld, temp12);
        (compositeOut++)->setMulAffine(meshFromWorld, temp13);
        (compositeOut++)->setMulAffine(meshFromWorld, temp14);
        (compositeOut++)->setMulAffine(meshFromWorld, temp15);
        (compositeOut++)->setMulAffine(meshFromWorld, temp16);
        
    }

    const int rem = static_cast<int>(numInputTransforms & 0xf);
    for (int i = 0; i < rem; ++i) {
        hkMath::prefetch128(transforms + 1);
        hkMath::prefetch128(bindPoseInverseTransforms + 1);
        hkMatrix4f temp;
        temp.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        (compositeOut++)->setMulAffine(meshFromWorld, temp);
    }
}
}   // namespace f4m_141fb2c50
