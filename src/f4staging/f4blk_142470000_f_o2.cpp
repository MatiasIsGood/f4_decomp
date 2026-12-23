// src/f4staging/f4blk_142470000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14247fd40
namespace f4m_14247fd40 {

// src: reasoned (libpng png_write_IDAT, unnamed in the pack)
struct png_struct_def {
    char pad0[0x154];
    unsigned int mode;
    char pad1[0x170 - 0x158];
    unsigned char* next_out;
    unsigned int avail_out;
    char pad3[0x1b8 - 0x17c];
    unsigned char* zbuf;
    unsigned int zbuf_size;
    char pad4[0x1f0 - 0x1c4];
    unsigned int width;
    unsigned int height;
    char pad5[0x26c - 0x1f8];
    unsigned char interlaced;
    char pad6[3];
    unsigned char bit_depth;
    char pad7[2];
    unsigned char channels;
    char pad8[0x468 - 0x274];
    unsigned char compression_type;
};
extern "C" {
void FUN_14247ee70(png_struct_def* png_ptr, unsigned int name, unsigned char* data, unsigned __int64 length);
__declspec(noreturn) void FUN_14245fc40(png_struct_def* png_ptr, const char* message);

void FUN_14247fd40(png_struct_def* png_ptr, unsigned char* data, unsigned __int64 length)
{
    if (!(png_ptr->mode & 4) && png_ptr->compression_type == 0) {
        unsigned int z_cmf = data[0];
        unsigned int first = z_cmf;
        if ((z_cmf & 0x0f) == 8 && (z_cmf & 0xf0) <= 0x70) {
            if (length >= 2 && png_ptr->height < 16384 && png_ptr->width < 16384) {
                unsigned int size = png_ptr->height * ((png_ptr->width * png_ptr->channels * png_ptr->bit_depth + 15) >> 3);
                if (png_ptr->interlaced)
                    size += ((png_ptr->bit_depth < 8) ? 12 : 6) * ((png_ptr->height + 7) >> 3);
                unsigned int z_cinfo = z_cmf >> 4;
                unsigned int half = 1 << (z_cinfo + 7);
                while (size <= half && half >= 256) {
                    z_cinfo--;
                    half >>= 1;
                }
                z_cmf = (z_cinfo << 4) | 8;
                if (first != z_cmf) {
                    data[0] = (unsigned char)z_cmf;
                    unsigned int tmp = data[1] & 0xe0;
                    tmp += 0x1f - ((z_cmf << 8) + tmp) % 0x1f;
                    data[1] = (unsigned char)tmp;
                }
            }
        } else {
            FUN_14245fc40(png_ptr, "Invalid zlib compression method or flags in IDAT");
            __assume(0);
        }
    }
    FUN_14247ee70(png_ptr, 0x49444154, data, length);
    png_ptr->mode |= 4;
    png_ptr->next_out = png_ptr->zbuf;
    png_ptr->avail_out = png_ptr->zbuf_size;
}
}
}   // namespace f4m_14247fd40

// @f4 0x14247fec0
namespace f4m_14247fec0 {
// Writes an 8-byte PNG chunk header: the big-endian length then the type.  src: reasoned name
extern "C" void FUN_14247ecd0(void* writer, uint32_t type, uint32_t length);

// Writes a block of bytes through the writer's callback.  src: reasoned name
extern "C" void FUN_1424654c0(void* writer, const void* data, uint32_t size);

// The PNG chunk writer: the output callback and the stream state.  src: reasoned name
struct PngWriter {
    char pad120[0x120];
    void* writeFunction;  // +0x120
    char pad128[0x154 - 0x128];
    uint32_t flags;       // +0x154
    char pad158[0x254 - 0x158];
    uint32_t crc;         // +0x254
    char pad258[0x4b0 - 0x258];
    uint32_t state;       // +0x4b0
};

// Ends the PNG stream: the IEND chunk header, then the CRC, then the finished state.
void FUN_14247fec0(PngWriter* self)
{
    if (self) {
        FUN_14247ecd0(self, 0x49454e44, 0);

        uint32_t crc = self->crc;
        uint8_t bytes[4];
        bytes[0] = (uint8_t)(crc >> 24);
        bytes[1] = (uint8_t)(crc >> 16);
        bytes[2] = (uint8_t)(crc >> 8);
        bytes[3] = (uint8_t)crc;

        self->state = 0x82;
        FUN_1424654c0(self, bytes, 4);
    }
    self->flags |= 0x10;
}
}   // namespace f4m_14247fec0

// @f4 0x14247ff40
namespace f4m_14247ff40 {
struct png_struct_14247ff40
{
    char pad[0x254];
    uint32_t crc;           // 0x254
    char pad2[0x4b0 - 0x258];
    uint32_t mode;          // 0x4b0
};

void FUN_14247ecd0(png_struct_14247ff40* png, uint32_t name, uint32_t length);
void FUN_1424654c0(png_struct_14247ff40* png, const uint8_t* data, uint32_t length);
void FUN_142458ba0(png_struct_14247ff40* png, const uint8_t* data, uint32_t length);

static void save_uint_32(uint8_t* buf, uint32_t i)
{
    buf[0] = (uint8_t)(i >> 24);
    buf[1] = (uint8_t)(i >> 16);
    buf[2] = (uint8_t)(i >> 8);
    buf[3] = (uint8_t)i;
}

void FUN_14247ff40(png_struct_14247ff40* png, uint32_t gamma)
{
    uint8_t buf[4];
    save_uint_32(buf, gamma);
    if (png == 0)
        return;
    FUN_14247ecd0(png, 0x67414d41, 4);
    FUN_1424654c0(png, buf, 4);
    FUN_142458ba0(png, buf, 4);
    uint8_t crcBuf[4];
    save_uint_32(crcBuf, png->crc);
    png->mode = 0x82;
    FUN_1424654c0(png, crcBuf, 4);
}
}   // namespace f4m_14247ff40

// @f4 0x14247fff0
namespace f4m_14247fff0 {
struct ImageEntry;

// The chunk helpers and the error logger; they live in other units.
void FUN_14247ecd0(ImageEntry* self, uint32_t chunkType, uint32_t size);
void FUN_1424654c0(ImageEntry* self, void* data, uint32_t size);
void FUN_142458ba0(ImageEntry* self, void* data, uint32_t size);
void FUN_14245f8e0(ImageEntry* self, const char* message);

// An image entry holding the background color and a running CRC field.
struct ImageEntry {
    uint8_t pad00[0x254];  // +0x00
    uint32_t backgroundColor;  // +0x254
    uint8_t pad258[0x258]; // +0x258
    uint32_t crc;          // +0x4b0

    void LogError(const char* message)
    {
        FUN_14245f8e0(this, message);
    }
};

// Writes the sRGB chunk: validates the rendering intent, writes the chunk header and the intent
// byte, updates the CRC, writes the background color in big-endian order, and records the CRC.
void FUN_14247fff0(ImageEntry* entry, int intent)
{
    if (intent >= 4) {
        entry->LogError("Invalid sRGB rendering intent specified");
    }
    uint8_t intentByte = (uint8_t)intent;
    if (entry) {
        FUN_14247ecd0(entry, 0x73524742, 1);
        FUN_1424654c0(entry, &intentByte, 1);
        FUN_142458ba0(entry, &intentByte, 1);
        uint32_t color = entry->backgroundColor;
        uint8_t colorBytes[4];
        entry->crc = 0x82;
        colorBytes[0] = (uint8_t)(color >> 24);
        colorBytes[1] = (uint8_t)(color >> 16);
        colorBytes[2] = (uint8_t)(color >> 8);
        colorBytes[3] = (uint8_t)color;
        FUN_1424654c0(entry, colorBytes, 4);
    }
}
}   // namespace f4m_14247fff0
