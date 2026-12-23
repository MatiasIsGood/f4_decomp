// src/f4staging/f4blk_142470000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <setjmp.h>

// @f4 0x14247b570
namespace f4m_14247b570 {
// png_handle_IEND: validate and process the IEND chunk // src: PDB 1.10.155

typedef struct png_struct png_struct;

__declspec(noreturn) void FUN_14245fc40(png_struct *png_ptr, const char *message);  // png_error
extern void FUN_14245f8e0(png_struct *png_ptr, const char *message);  // png_warning
extern int FUN_14247b070(png_struct *png_ptr, unsigned int length);
extern const char DAT_14302bac0[];  // "No image in file"
extern const char DAT_14302bad8[];  // "Incorrect IEND chunk length"

int FUN_14247b570(png_struct *png_ptr, __int64 a2, unsigned int length)
{
    int flag_field = *(__int32 *)((__int64)png_ptr + 0x154);
    if ((flag_field & 1) && (flag_field & 4)) {
        *(__int32 *)((__int64)png_ptr + 0x154) = flag_field | 0x18;
        if (length != 0) {
            FUN_14245f8e0(png_ptr, DAT_14302bad8);
        }
        return FUN_14247b070(png_ptr, length);
    }
    FUN_14245fc40(png_ptr, DAT_14302bac0);
}
}   // namespace f4m_14247b570

// @f4 0x14247b790
namespace f4m_14247b790 {
// src: PNG specification significant-bits channel names
struct PngSignificantBits
{
    uint8_t red;
    uint8_t green;
    uint8_t blue;
    uint8_t gray;
    uint8_t alpha;
};

// src: reasoned from the decoder state used by the chunk handler
struct PngReadState
{
    jmp_buf jumpBuffer;
    void (*longJump)(jmp_buf, int);
    void (*error)(PngReadState*, const char*);
    void (*warning)(PngReadState*, const char*);
    void* errorContext;
    void (*writeData)(PngReadState*, uint8_t*, size_t);
    void (*readData)(PngReadState*, uint8_t*, size_t);
    void* ioContext;
    void (*readTransform)(PngReadState*, void*, uint8_t*);
    void (*writeTransform)(PngReadState*, void*, uint8_t*);
    void* transformContext;
    uint8_t transformDepth;
    uint8_t transformChannels;
    uint32_t mode;

    uint32_t flags;
    uint32_t transformations;
    struct
    {
        const uint8_t* nextInput;
        uint32_t availableInput;
        uint32_t totalInput;
        uint8_t* nextOutput;
        uint32_t availableOutput;
        uint32_t totalOutput;
        const char* message;
        void* state;
        void* (*allocate)(void*, unsigned int, unsigned int);
        void (*free)(void*, void*);
        void* allocatorContext;
        int dataType;
        uint32_t checksum;
        uint32_t reserved;
    } zstream;
    uint8_t* compressionBuffer;
    size_t compressionBufferSize;
    int compressionLevel;
    int compressionMethod;
    int compressionWindowBits;
    int compressionMemoryLevel;
    int compressionStrategy;
    int activeCompressionLevel;
    int activeCompressionMethod;
    int activeCompressionWindowBits;
    int activeCompressionMemoryLevel;
    int activeCompressionStrategy;
    int textCompressionLevel;
    int textCompressionMethod;
    int textCompressionWindowBits;
    int textCompressionMemoryLevel;
    int textCompressionStrategy;
    uint32_t width;
    uint32_t height;
    uint32_t rowCount;
    uint32_t userWidth;
    size_t rowBytes;
    uint32_t interlacedWidth;
    uint32_t rowNumber;
    uint8_t* previousRow;
    uint8_t* row;
    uint8_t* subFilterRow;
    uint8_t* upFilterRow;
    uint8_t* averageFilterRow;
    uint8_t* paethFilterRow;
    uint32_t idatSize;
    uint32_t crc;
    uint8_t* palette;
    uint16_t paletteSize;
    uint16_t transparencyCount;
    uint8_t compressionType;
    uint8_t filterType;
    uint8_t interlaceType;
    uint8_t colorType;
    uint8_t bitDepth;
    uint8_t userBitDepth;
    uint8_t pixelDepth;
    uint8_t channels;

    // Other decoder state precedes the significant-bits record.
    uint32_t : 32;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    PngSignificantBits significantBits;
};

// src: reasoned from the image metadata validity check
struct PngImageInfo
{
    uint32_t width;
    uint32_t height;
    uint32_t valid;
};

static_assert(offsetof(PngReadState, mode) == 0x154, "PNG decoder mode");
static_assert(offsetof(PngReadState, colorType) == 0x26F, "PNG decoder color type");
static_assert(offsetof(PngReadState, channels) == 0x273, "PNG decoder channel count");
static_assert(offsetof(PngReadState, significantBits) == 0x2F0, "PNG decoder significant bits");

void FUN_14245f8e0(PngReadState* png, const char* message);
void FUN_14245fc40(PngReadState* png, const char* message);
void FUN_1424655e0(PngReadState* png, uint8_t* data, size_t length);
void FUN_142458ba0(PngReadState* png, const uint8_t* data, size_t length);
int FUN_14247b070(PngReadState* png, uint32_t skip);
void png_set_sBIT(void* png, void* info, const void* significantBits);

// src: reasoned from the sBIT chunk diagnostics and decoder behavior
void png_handle_sBIT(PngReadState* png, PngImageInfo* info, uint32_t length)
{
    // src: reasoned from the chunk ordering and metadata checks
    const uint32_t haveIHDR = 1;
    const uint32_t havePLTE = 2;
    const uint32_t haveIDAT = 4;
    const uint32_t validSBIT = 2;
    // src: PNG specification color types
    const uint8_t paletteColor = 3;
    const uint8_t colorMask = 2;
    const uint32_t mode = png->mode;
    uint8_t samples[4] = {0, 0, 0, 0};

    if (!(mode & haveIHDR))
    {
        FUN_14245fc40(png, "Missing IHDR before sBIT");
        __assume(0);
    }
    if (mode & haveIDAT)
    {
        FUN_14245f8e0(png, "Invalid sBIT after IDAT");
        FUN_14247b070(png, length);
        return;
    }
    if (mode & havePLTE)
        FUN_14245f8e0(png, "Out of place sBIT chunk");

    if (info != NULL && (info->valid & validSBIT))
    {
        FUN_14245f8e0(png, "Duplicate sBIT chunk");
        FUN_14247b070(png, length);
        return;
    }

    size_t sampleCount;
    if (png->colorType == paletteColor)
        sampleCount = 3;
    else
        sampleCount = png->channels;
    if (length != sampleCount || length > sizeof(samples))
    {
        FUN_14245f8e0(png, "Incorrect sBIT chunk length");
        FUN_14247b070(png, length);
    }
    else
    {
        FUN_1424655e0(png, samples, sampleCount);
        FUN_142458ba0(png, samples, sampleCount);
        if (FUN_14247b070(png, 0))
            return;

        png->significantBits.red = samples[0];
        if (png->colorType & colorMask)
        {
            png->significantBits.green = samples[1];
            png->significantBits.blue = samples[2];
            png->significantBits.alpha = samples[3];
        }
        else
        {
            png->significantBits.gray = samples[0];
            png->significantBits.green = samples[0];
            png->significantBits.blue = samples[0];
            png->significantBits.alpha = samples[1];
        }
        png_set_sBIT(png, info, &png->significantBits);
    }
}
}   // namespace f4m_14247b790
