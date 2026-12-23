// src/f4staging/f4blk_141710000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14171c4e0
namespace f4m_14171c4e0 {
// src: PDB 1.10.155
enum hkbNodeType {
    HKB_NODE_TYPE_STATE_TAG = 0x14
};

// src: RTTI
class hkbNode {
public:
    virtual ~hkbNode();
    hkbNode(hkbNodeType type);

    unsigned char reserved[0x28];   // 0x08
    uint64_t flags;                 // 0x30
    unsigned char reserved2[0x18];  // 0x38
};

// src: RTTI
class hkbGeneratorPartitionInfo {
public:
    hkbGeneratorPartitionInfo();

    unsigned char data[0x28];
};

// src: RTTI
class hkbGenerator : public hkbNode {
public:
    hkbGenerator(hkbNodeType type) : hkbNode(type) {
        taggedSlot = 0;
        flags |= 1;
    }

    hkbGeneratorPartitionInfo partitionInfo;  // 0x50
    void* taggedSlot;                          // 0x78
};

// src: PDB 1.10.155
class BSiStateTaggingGenerator : public hkbGenerator {
public:
    BSiStateTaggingGenerator();

    unsigned char reserved[0x10];  // 0x80
    void* stateA;                  // 0x90
    void* stateB;                  // 0x98
};

BSiStateTaggingGenerator::BSiStateTaggingGenerator()
    : hkbGenerator(HKB_NODE_TYPE_STATE_TAG) {
    stateA = 0;
    stateB = 0;
}
}   // namespace f4m_14171c4e0
