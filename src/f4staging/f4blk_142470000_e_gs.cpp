// src/f4staging/f4blk_142470000_e_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14247ecd0
namespace f4m_14247ecd0 {
struct Stream_14247ecd0
{
    void FUN_142458b70() throw();
    void FUN_142458ba0(const void* data, uint32_t size) throw();
    void FUN_1424654c0(const void* data, uint32_t size) throw();
    void Write(uint32_t a, uint32_t b);

    char pad00[0x210];
    uint32_t value;             // 0x210
    char pad214[0x4b0 - 0x214];
    uint32_t state;             // 0x4b0
};

void FUN_14247ecd0(Stream_14247ecd0* s, uint32_t a, uint32_t b)
{
    if (!s)
        return;
    uint8_t buf[8];
    buf[0] = (uint8_t)(b >> 24);
    buf[1] = (uint8_t)(b >> 16);
    buf[2] = (uint8_t)(b >> 8);
    buf[3] = (uint8_t)b;
    buf[4] = (uint8_t)(a >> 24);
    buf[5] = (uint8_t)(a >> 16);
    buf[6] = (uint8_t)(a >> 8);
    buf[7] = (uint8_t)a;
    s->state = 0x22;
    s->FUN_1424654c0(buf, 8);
    s->value = a;
    s->FUN_142458b70();
    s->FUN_142458ba0(buf + 4, 4);
    s->state = 0x42;
}
}   // namespace f4m_14247ecd0

// @f4 0x14247ef60
namespace f4m_14247ef60 {
// The deflate stream the game passes to zlib's deflateInit2_/deflateEnd.  The
// stream size the game records is 0x58 (z_stream on Win64).
struct ZStream {
    void* nextIn;
    uint32_t availIn;
    uint32_t totalIn;
    void* nextOut;
    uint32_t availOut;
    uint32_t totalOut;
    char* msg;
    void* state;
    void* (*zalloc)(void*, uint32_t, uint32_t);
    void (*zfree)(void*, void*);
    void* opaque;
    int32_t dataType;
    uint32_t adler;
    uint32_t reserved;
};

// The compressor object: a deflate stream followed by its configuration.
struct DeflateCompressor {
    char before[0x160];
    ZStream stream;
    char gap[0xc];
    uint32_t state;
    int32_t idatLevel;
    int32_t idatMethod;
    int32_t idatWindowBits;
    int32_t idatMemLevel;
    int32_t idatStrategy;
    int32_t textLevel;
    int32_t textMethod;
    int32_t textWindowBits;
    int32_t textMemLevel;
    int32_t textStrategy;
};

int FUN_141b657d0(ZStream* stream);
int FUN_141b658b0(ZStream* stream, int level, int method, int windowBits, int memLevel, int strategy, const char* version, int streamSize);
char* FUN_14245f420(char* buffer, size_t capacity, char* end, const char* text);
void __declspec(noreturn) FUN_14245fc40(DeflateCompressor* compressor, const char* message);
extern const char DAT_142d8f0bc[];
namespace alt {
void FUN_14245fc40(DeflateCompressor*, const char*);
}

void FUN_14247ef60(DeflateCompressor* compressor, int mode) {
    const uint32_t state = compressor->state;
    if (state & 4)
        FUN_14245fc40(compressor, "zstream already in use (internal error)");

    int result = 0;
    const char* context;
    if (state != static_cast<uint32_t>(mode)) {
        if (state != 0) {
            result = FUN_141b657d0(&compressor->stream);
            context = DAT_142d8f0bc;
            compressor->state = 0;
        }
        if (result == 0) {
            switch ((unsigned)mode) {
            case 1:
                result = FUN_141b658b0(&compressor->stream, compressor->idatLevel, compressor->idatMethod, compressor->idatWindowBits,
                                       compressor->idatMemLevel, compressor->idatStrategy, "1.2.7", 0x58);
                context = "IDAT";
                break;
            case 2:
                result = FUN_141b658b0(&compressor->stream, compressor->textLevel, compressor->textMethod, compressor->textWindowBits,
                                       compressor->textMemLevel, compressor->textStrategy, "1.2.7", 0x58);
                context = "text";
                break;
            default:
                alt::FUN_14245fc40(compressor, "invalid zlib state");
                __assume(0);
            }
        }
        if (result == 0) {
            compressor->state = mode;
        } else {
        char message[0x40];
        char* end = FUN_14245f420(message, sizeof(message), 0, "zlib failed to initialize compressor (");
        end = FUN_14245f420(message, sizeof(message), end, context);
        switch (result) {
        case -6:
            end = FUN_14245f420(message, sizeof(message), end, ") version error");
            break;
        case -4:
            end = FUN_14245f420(message, sizeof(message), end, ") memory error");
            break;
        case -2:
            end = FUN_14245f420(message, sizeof(message), end, ") stream error");
            break;
        default:
            end = FUN_14245f420(message, sizeof(message), end, ") unknown error");
            break;
        }
        alt::FUN_14245fc40(compressor, message);
        __assume(0);
        }
    }
    compressor->state |= 4;
}
}   // namespace f4m_14247ef60
