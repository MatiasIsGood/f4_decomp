// src/f4staging/f4blk_142910000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429121e0
namespace f4m_1429121e0 {
extern "C" bool FUN_142915a90(void* culler, bool second, bool first, void* extra, int32_t value);
extern "C" void FUN_142917340(void* culler);

namespace Umbra
{

struct QueryContext_1429121e0
{
    uint8_t unk00[0x34];
    uint32_t result;
};

struct ImpOcclusionBuffer_1429121e0
{
    uint8_t unk000[0x590];
    uint8_t* buffer;
};

struct QueryOutput_1429121e0
{
    uint8_t unk00[0x30];
    ImpOcclusionBuffer_1429121e0* occlusionBuffer;
    uint8_t* secondaryBuffer;
    float secondaryDepth;
};

struct DepthBufferState_1429121e0
{
    QueryContext_1429121e0* context;
    uint8_t* buffer;
    float maxDepth;
    bool readOnly;
    uint8_t unk18[0x30];

    inline void clear()
    {
        uint8_t* end = buffer + 0x4000;
        for (uint8_t* p = buffer; p < end; p += 0x400)
            memset(p, 0, 0x400);
        maxDepth = 0.0f;
    }

    inline void setBuffer(uint8_t* ptr, bool isReadOnly)
    {
        readOnly = isReadOnly;
        buffer = ptr;
    }

    inline void setMaxDepth(float depth)
    {
        maxDepth = depth;
    }
};

class PortalCuller
{
public:
    uint32_t execute(QueryOutput_1429121e0* output, bool first, bool second, void* extra, int32_t value);

    QueryContext_1429121e0* m_context;
    void* m_stackAlloc;
    QueryOutput_1429121e0* m_output;
    uint8_t m_unk18[0x178];
    DepthBufferState_1429121e0 m_writeBuffer;
    DepthBufferState_1429121e0 m_readBuffer;
};

// src: reasoned (Umbra::PortalCuller entry point invoked at 0x1428b56eb after constructing PortalCuller; sibling of Umbra::PortalCuller::freeCellBuffer at 0x142914b90)
uint32_t PortalCuller::execute(QueryOutput_1429121e0* output, bool first, bool second, void* extra, int32_t value)
{
    m_output = output;
    if (output->occlusionBuffer)
    {
        uint8_t* buffer = output->occlusionBuffer->buffer;
        m_writeBuffer.readOnly = false;
        m_writeBuffer.buffer = buffer;
        m_writeBuffer.clear();
    }

    m_readBuffer.setBuffer(m_output->secondaryBuffer, true);
    m_readBuffer.setMaxDepth(m_output->secondaryDepth);

    if (FUN_142915a90(this, second, first, extra, value))
        FUN_142917340(this);

    return m_context->result;
}

}
}   // namespace f4m_1429121e0

// @f4 0x1429122c0
namespace f4m_1429122c0 {
struct StringTable_1429122c0
{
    uint8_t unk00[0x50];
    uint16_t* data;      
    int32_t unk58;       
    int32_t length;      
};

int32_t FUN_1429122c0(StringTable_1429122c0* table, int32_t index)
{
    uint16_t* data = table->data;
    int32_t first = table->length++;
    data[first] = 0;

    data = table->data;
    int32_t second = table->length++;
    data[second] = 0;

    data = table->data;
    data[index] = (uint16_t)((uint16_t)first | 0x8000);
    return first;
}
}   // namespace f4m_1429122c0
