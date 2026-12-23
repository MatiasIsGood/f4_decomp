// src/f4staging/f4blk_141e30000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e36a60
namespace f4m_141e36a60 {
// src: PC_PDB_2019 0x141e36a60 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142e858f8[];
extern uint8_t DAT_142e8c9d8[];
extern uint8_t DAT_142e9bed0[];
uint8_t* FUN_1414b0120(uint8_t*, uint8_t*);
uint8_t* FUN_1414b01e0(uint8_t*, uint8_t*);

uint64_t FUN_141e36a60(uint8_t* a0)
{
    *(uint32_t*)(a0 + 0x8) = 0xffff0001u;
    *(uint64_t*)(a0) = (uint64_t)DAT_142e858f8;
    FUN_1414b0120((a0 + 0x10), 0);
    *(uint32_t*)(a0 + 0x18) = 8;
    *(uint64_t*)(a0) = (uint64_t)DAT_142e8c9d8;
    ((uint16_t*)((uint8_t*)(a0 + 0x2c) + 2))[0] = (uint16_t)0x8000; ((uint16_t*)(a0 + 0x2c))[0] = (uint16_t)0x0;
    *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x28) = 0;
    *(uint64_t*)(a0 + 0x30) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x38) = 0;
    ((uint16_t*)((uint8_t*)(a0 + 0x3c) + 2))[0] = (uint16_t)0x8000; ((uint16_t*)(a0 + 0x3c))[0] = (uint16_t)0x0;
    *(uint64_t*)(a0 + 0x40) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x48) = 0;
    *(uint32_t*)(a0 + 0x4c) = 0x80000000u;
    *(uint64_t*)(a0 + 0x50) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x58) = 0;
    ((uint16_t*)(a0 + 0x5c))[0] = (uint16_t)0x0; ((uint16_t*)((uint8_t*)(a0 + 0x5c) + 2))[0] = (uint16_t)0x8000;
    *(uint64_t*)(a0 + 0x64) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x6c) = 0;
    FUN_1414b01e0((a0 + 0x10), DAT_142e9bed0);
    *(uint32_t*)(a0 + 0x60) = 0x1010101;
    return (uint64_t)a0;
}
}   // namespace f4m_141e36a60

// @f4 0x141e36c30
namespace f4m_141e36c30 {
class hclSkinOperator;

unsigned int FUN_141e36c30(const hclSkinOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141e36c30

// @f4 0x141e36c40
namespace f4m_141e36c40 {
unsigned char* FUN_141e36c40(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141e36c40

// @f4 0x141e36c50
namespace f4m_141e36c50 {
struct hclBufferUsage {
    enum Component : int { POSITION, NORMAL, TANGENT, BITANGENT };
};

class hclBufferUsageTracker {
public:
    void flagVertexRead(unsigned int buffer, unsigned int vertex, hclBufferUsage::Component component);
    void flagVertexWritten(unsigned int buffer, unsigned int vertex, hclBufferUsage::Component component);
};

class hclOperator : public hkReferencedObject {
public:
    virtual void getBufferUsage(hclBufferUsageTracker&) const = 0;

private:
    hkStringPtr m_name;
    unsigned int m_type;
    unsigned int m_operatorID;
};

class hclSkinOperator : public hclOperator {
public:
    virtual void getBufferUsage(hclBufferUsageTracker&) const;

private:
    struct BoneInfluence {
        hkUint16 m_boneIndex;
        hkUint16 m_weight;
    };

    hkArray<BoneInfluence> m_boneInfluences;
    hkArray<hkUint16> m_boneInfluenceStartPerVertex;
    hkArray<hkUint16> m_transformSubset;
    hkArray<hkMatrix4f> m_inverseBindPose;
    hkBool m_skinPositions;
    hkBool m_skinNormals;
    hkBool m_skinTangents;
    hkBool m_skinBitangents;
    unsigned int m_inputBufferIdx;
    unsigned int m_outputBufferIdx;
    unsigned int m_transformSetIndex;
    hkUint16 m_startVertex;
    hkUint16 m_endVertex;
};

// src: PC_PDB_2019 0x141e36c50
void hclSkinOperator::getBufferUsage(hclBufferUsageTracker& tracker) const
{
    for (hkUint16 vertex = m_startVertex; vertex < m_endVertex + 1; ++vertex) {
        const hkLong offset = static_cast<hkLong>(vertex) - m_startVertex;
        const hkUint16* influenceStarts = m_boneInfluenceStartPerVertex.begin();
        const int influenceCount = influenceStarts[offset + 1] - influenceStarts[offset];
        if (influenceCount == 0)
            continue;
        if (m_skinPositions) {
            tracker.flagVertexRead(m_inputBufferIdx, vertex, hclBufferUsage::POSITION);
            tracker.flagVertexWritten(m_outputBufferIdx, vertex, hclBufferUsage::POSITION);
        }
        if (m_skinNormals) {
            tracker.flagVertexRead(m_inputBufferIdx, vertex, hclBufferUsage::NORMAL);
            tracker.flagVertexWritten(m_outputBufferIdx, vertex, hclBufferUsage::NORMAL);
        }
        if (m_skinTangents) {
            tracker.flagVertexRead(m_inputBufferIdx, vertex, hclBufferUsage::TANGENT);
            tracker.flagVertexWritten(m_outputBufferIdx, vertex, hclBufferUsage::TANGENT);
        }
        if (m_skinBitangents) {
            tracker.flagVertexRead(m_inputBufferIdx, vertex, hclBufferUsage::BITANGENT);
            tracker.flagVertexWritten(m_outputBufferIdx, vertex, hclBufferUsage::BITANGENT);
        }
    }
}
}   // namespace f4m_141e36c50

// @f4 0x141e36d80
namespace f4m_141e36d80 {
struct Owner_141e36d80
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint8_t* codes;                 
    int count;                      
    uint32_t unk2c;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
    uint64_t unk40;                 
    uint64_t unk48;                 
    uint64_t unk50;                 
    uint64_t unk58;                 
    uint64_t unk60;                 
    uint32_t unk68;                 
    uint32_t unk6c;                 
};

void FUN_141fb1620(void* context, uint32_t value, uint32_t code, uint8_t flag);

void FUN_141e36d80(Owner_141e36d80* owner, void* context)
{
    for (int index = 0; index < owner->count; ++index)
    {
        uint8_t code = owner->codes[index * 2];
        FUN_141fb1620(context, owner->unk6c, code, 0);
    }
}
}   // namespace f4m_141e36d80
