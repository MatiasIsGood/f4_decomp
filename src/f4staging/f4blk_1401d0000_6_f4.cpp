// src/f4staging/f4blk_1401d0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1401d6300
namespace f4m_1401d6300 {
struct StreamCore_1401d6300 {
    uint64_t unk00;                      
};

struct Stream_1401d6300 {
    uint8_t unk00[8];                    
    StreamCore_1401d6300 core;           
};

struct ScratchBuffer_1401d6300 {
    char* data;                          
};

void FUN_141b0ecc0(ScratchBuffer_1401d6300* buffer, uint64_t size, uint64_t alignment);
void FUN_141b0ed40(ScratchBuffer_1401d6300* buffer);

struct ScratchGuard_1401d6300 {
    ScratchBuffer_1401d6300 buffer;      

    explicit ScratchGuard_1401d6300(uint64_t size, uint64_t alignment)
    {
        FUN_141b0ecc0(&buffer, size, alignment);
    }

    ~ScratchGuard_1401d6300()
    {
        FUN_141b0ed40(&buffer);
    }
};

struct Header_1401d6300 {
    uint32_t magic;                      
    uint32_t dataSize;                   
    uint32_t flags;                      
};

struct Anim_1401d6300 {
    uint32_t value;
};

bool FUN_1401d66f0(const Anim_1401d6300* anim, char* buffer, uint32_t size, bool compress);
bool FUN_1401d68e0(const Anim_1401d6300* anim, char* buffer, uint32_t& compressedSize);
uint32_t FUN_141cc5a80(StreamCore_1401d6300* stream, const void* data, uint32_t size);

bool FUN_1401d6300(const Anim_1401d6300* anim, Stream_1401d6300* stream, bool compress,
                   uint32_t extra, bool adjust)
{
    bool result = false;
    if (stream != 0)
    {
        uint32_t scale = extra;
        if (adjust)
            scale += 0x11;
        uint32_t factor = anim->value;
        uint32_t total = 0;
        Header_1401d6300 header;
        (&header.magic)[0] = 1;
        uint32_t bufferSize = factor * scale * 4 + 13;
        uint32_t flags = compress != 0;
        uint32_t compressedSize = bufferSize;
        header.dataSize = bufferSize;
        if (adjust)
            flags |= 4;
        flags |= 8;
        header.flags = flags;
        uint32_t writtenSize = bufferSize;

        ScratchGuard_1401d6300 scratch(bufferSize, 8);
        char* buffer = scratch.buffer.data;
        memset(buffer, 0, bufferSize);

        if (FUN_1401d66f0(anim, buffer, bufferSize, compress))
        {
            if (compress)
            {
                if (!FUN_1401d68e0(anim, buffer, compressedSize))
                {
                    header.flags &= ~1u;
                    writtenSize = header.dataSize;
                }
                else
                {
                    writtenSize = compressedSize;
                    char* end = buffer + compressedSize;
                    for (uint32_t i = 0; buffer + i < end; )
                    {
                        if (buffer[i] != 0)
                        {
                            ++total;
                            ++i;
                        }
                        else
                        {
                            ++i;
                            total += static_cast<uint16_t>(*(const uint16_t*)(buffer + i));
                            i += 2;
                        }
                    }
                    header.dataSize = total + 16;
                }
            }

            FUN_141cc5a80(&stream->core, &header, 12);
            result = FUN_141cc5a80(&stream->core, buffer, writtenSize) == writtenSize;
        }
    }
    return result;
}
}   // namespace f4m_1401d6300

// @f4 0x1401d6af0
namespace f4m_1401d6af0 {
// LipSynchAnimDB::InitSDM, ported from the InitSDM twins 0x1427b6750 and 0x1407cbd30 (registers two extensions)

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct Scope1401d6af0 {
    Scope1401d6af0(uint32_t a_type) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_type; }
    ~Scope1401d6af0() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct EntryDB1401d6af0 {
    void* vtbl;
    uint8_t pad8[0xf8];
    void* root;
};

extern EntryDB1401d6af0* DAT_1458d0790;
extern uint32_t DAT_1458dbb84;
extern uint32_t DAT_1458dbba4;
extern char DAT_1458dbbb0[];
EntryDB1401d6af0* FUN_1401d8720(void*);
void FUN_141b7d160(void** out, bool flag);
void FUN_141b7d350(uint32_t id, EntryDB1401d6af0* db);

static inline void Help_1()
{
    if (!DAT_1458d0790)
        DAT_1458d0790 = FUN_1401d8720(DAT_1458dbbb0);
}

void FUN_1401d6af0()
{
    Scope1401d6af0 scope(0x56);
    void* root = 0;
    Help_1();
    FUN_141b7d160(&root, false);
    DAT_1458d0790->root = root;
    FUN_141b7d350(DAT_1458dbb84, DAT_1458d0790);
    FUN_141b7d350(DAT_1458dbba4, DAT_1458d0790);
}
}   // namespace f4m_1401d6af0
