// src/f4staging/f4blk_141ee0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141eef660
namespace f4m_141eef660 {
enum hkbNodeType { HKB_NODE_TYPE_MODIFIER_GENERATOR = 6 };
class hkbNode {
public:
    hkbNode(hkbNodeType nodeType);
    virtual ~hkbNode();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;   // 30
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};
class hkbGeneratorPartitionInfo { public: hkbGeneratorPartitionInfo(); uint64_t m_a, m_b, m_c, m_d, m_e; };
class hkbGenerator : public hkbNode {
public:
    hkbGenerator(hkbNodeType nodeType) : hkbNode(nodeType), m_syncInfo(0) {}
    virtual ~hkbGenerator();
    hkbGeneratorPartitionInfo m_partitionInfo;   // 50
    void* m_syncInfo;                            // 78
    uint64_t m_pad80;
};
class hkbModifier;
template <class T> struct hkRefPtrLite { hkRefPtrLite() : m_pntr(0) {} T* m_pntr; };
class hkbModifierGenerator : public hkbGenerator {
public:
    hkbModifierGenerator();
    virtual ~hkbModifierGenerator();
    hkRefPtrLite<hkbModifier> m_modifier;    // 88
    hkRefPtrLite<hkbGenerator> m_generator;  // 90
};

// src: PC_PDB_2019 0x141eef660
hkbModifierGenerator::hkbModifierGenerator() : hkbGenerator(HKB_NODE_TYPE_MODIFIER_GENERATOR) {
    m_userData |= 1;
}
}   // namespace f4m_141eef660
