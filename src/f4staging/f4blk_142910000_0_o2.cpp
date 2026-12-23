// src/f4staging/f4blk_142910000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429106a0
namespace f4m_1429106a0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct State_142902270
{
    float unk00[3];              
    uint32_t key;                
    float unk10[3];              
    union {
        uint32_t packed;         
        struct {
            uint8_t countByte;   
            uint8_t direction;   
            uint8_t flags;       
            uint8_t unk1f;       
        } bytes;
    };
};

struct Node_142902270
{
    State_142902270 state;       
    uint32_t type;               
    uint32_t value;              
};

struct Data_142902270
{
    uint8_t unk00[8];            
    uint32_t* bitArray;          
    uint8_t unk10[0x20];         
    int32_t count;               
    Node_142902270 nodes[1];     
};

int32_t FUN_1428e3630(Data_142902270* data, int32_t key);

inline uint8_t GetDirection(const Data_142902270* data, int32_t key)
{
    return (uint8_t)((data->bitArray[(key * 2) >> 5] >> ((key & 0xf) * 2)) & 3);
}

void FUN_1429106a0(Data_142902270* data, int32_t mode, float newValue, uint8_t flag,
                   uint32_t valueA, uint32_t valueB)
{
    int32_t extra = 0;
    int32_t isThree = (mode == 3);

    if (isThree)
    {
        int32_t index = data->count;
        data->nodes[index + 1].state = data->nodes[index].state;
    }

    extra = (flag != 0) & isThree;

    int32_t index = data->count;
    int32_t key = (int32_t)data->nodes[index].state.key;
    int32_t result = FUN_1428e3630(data, key);
    int32_t slot = result + result;
    int32_t direction = data->nodes[data->count].state.bytes.direction;

    if (mode & 2)
    {
        Node_142902270& node = data->nodes[data->count + ((extra ^ 1) & isThree)];
        node.state.key = (uint32_t)slot;
        node.state.bytes.direction = GetDirection(data, slot);
        node.value = valueB;
        node.type = 2;
        node.state.unk00[direction] = newValue;
        ++node.state.bytes.countByte;
        uint8_t mask = (uint8_t)(1 << (2 * direction));
        node.state.bytes.flags &= (uint8_t)~mask;
    }

    if (mode & 1)
    {
        Node_142902270& node = data->nodes[data->count + extra];
        int32_t oddSlot = slot - 1;
        node.state.key = (uint32_t)oddSlot;
        node.state.bytes.direction = GetDirection(data, oddSlot);
        node.type = 1;
        node.value = valueA;
        node.state.unk10[direction] = newValue;
        ++node.state.bytes.countByte;
        uint8_t mask = (uint8_t)(2 << (2 * direction));
        node.state.bytes.flags &= (uint8_t)~mask;
    }

    data->count += isThree;
}
}   // namespace f4m_1429106a0
