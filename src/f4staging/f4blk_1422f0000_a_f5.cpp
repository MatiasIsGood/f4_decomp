// src/f4staging/f4blk_1422f0000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422fa590
namespace f4m_1422fa590 {
struct StreamSource_1422fa590
{
    virtual int32_t unk00() = 0;
    virtual int32_t unk08() = 0;
    virtual int32_t unk10() = 0;
    virtual int32_t unk18() = 0;
    virtual int32_t unk20() = 0;
    virtual int32_t unk28() = 0;
    virtual int32_t unk30() = 0;
    virtual int32_t unk38() = 0;
    virtual int32_t unk40() = 0;
    virtual int32_t unk48() = 0;
    virtual int32_t read(void* dest, int32_t count) = 0;
};

struct BufferedStream_1422fa590
{
    uint8_t unk00[0x20];                    
    StreamSource_1422fa590* source;         
    uint8_t unk28[0x24];                    
    uint32_t begin;                         
    uint32_t end;                           
    uint32_t offset;                        
    bool flag;                              
    uint8_t unk59[7];                       
    uint8_t* buffer;                        
    uint32_t capacity;                      
    uint8_t inlineBuffer[0x200];            
};

bool FUN_1422fa590(BufferedStream_1422fa590* self, int32_t requested)
{
    BufferedStream_1422fa590* stream = self;

    if (self->end == 0)
    {
        StreamSource_1422fa590* initialSource = stream->source;
        if (initialSource != nullptr)
        {
            int32_t value = initialSource->unk20();
            stream->flag = false;
            stream->offset = value;
        }
    }

    if (stream->begin < stream->end)
    {
        memmove(stream->buffer, stream->buffer + stream->begin, stream->end - stream->begin);
        stream->end -= stream->begin;
        stream->begin = 0;
    }
    else
    {
        stream->begin = 0;
        stream->end = 0;
    }

    StreamSource_1422fa590* source = stream->source;
    if (source != nullptr)
    {
        int32_t space = (int32_t)(stream->capacity - stream->end);
        int32_t read = source->read(stream->buffer + stream->end, space);
        if (read < space)
        {
            if (read > 0)
            {
                stream->end += read;
                stream->offset += read;
            }
            memset(stream->buffer + stream->end, 0, stream->capacity - stream->end);
            int32_t available = (int32_t)(stream->end - stream->begin);
            bool enough = requested <= available;
            if (available < requested)
                stream->end = stream->begin + requested;
            return enough;
        }
        stream->end += read;
        stream->offset += read;
        return true;
    }
    else
    {
        stream->buffer = stream->inlineBuffer;
        stream->capacity = 0x200;
        memset(stream->inlineBuffer, 0, 0x200);
        stream->begin = 0;
        stream->end = stream->capacity;
        stream->offset += stream->capacity;
        return false;
    }
}
}   // namespace f4m_1422fa590
