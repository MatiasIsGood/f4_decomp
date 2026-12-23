// src/f4staging/f4blk_141d30000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <dxgiformat.h>
#include <new>
#include <intrin.h>

// @f4 0x141d36060
namespace f4m_141d36060 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

struct Source_141d36060;

void FUN_141caf110(Source_141d36060* source, uint32_t* first, uint32_t* last);
void FUN_141caf0f0(Source_141d36060* source, uint32_t** sizes, uint32_t* count);
void FUN_141caf140(Source_141d36060* source, void* buffer);

struct Target_141d36060
{
    char pad00[0x2c];
    uint8_t levelCount;         // 0x2c
};

void FUN_141d37520(Target_141d36060* target, void* data, uint32_t size, uint32_t flags);

struct Loader_141d36060
{
    bool FUN_141d36060(Target_141d36060* target, Source_141d36060* source, uint32_t flags);
};

bool Loader_141d36060::FUN_141d36060(Target_141d36060* target, Source_141d36060* source, uint32_t flags)
{
    uint32_t first = 0;
    uint32_t last = 0;
    FUN_141caf110(source, &first, &last);
    if (first != 0 || last != target->levelCount - 1)
        return false;
    uint32_t* sizes = 0;
    uint32_t count = 0;
    FUN_141caf0f0(source, &sizes, &count);
    uint32_t total = 0;
    for (uint32_t i = 0; i < count; ++i)
        total += sizes[i];
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* buffer = ((MemoryManager*)&DAT_1438cc980)->Allocate(total, 0, false);
    FUN_141caf140(source, buffer);
    FUN_141d37520(target, buffer, total, flags);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(buffer, false);
    return true;
}
}   // namespace f4m_141d36060

// @f4 0x141d36190
namespace f4m_141d36190 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// What a stream reports about itself; only the size is used here.
struct StreamInfo
{
    uint64_t unk00;
    uint64_t size;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;

    StreamInfo() : unk00(0), size(0), unk10(0), unk18(0), unk20(0), unk28(0)
    {
    }
};

struct Stream
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void GetInfo(StreamInfo* info);
    virtual uint64_t ReadBytes(void* buffer, uint64_t size);

    uint64_t position;
};

// DDS pixel format block.
struct DDSPixelFormat
{
    uint32_t size;
    uint32_t flags;
    uint32_t fourCC;
    uint32_t bitCount;
    uint32_t redMask;
    uint32_t greenMask;
    uint32_t blueMask;
    uint32_t alphaMask;
};

// A DDS file as it sits in memory: the magic number followed by the header.
struct DDSFile
{
    uint32_t magic;
    uint32_t headerSize;
    uint32_t headerFlags;
    uint32_t height;
    uint32_t width;
    uint32_t pitch;
    uint32_t depth;
    uint32_t mipMapCount;
    uint32_t reserved1[11];
    DDSPixelFormat pixelFormat;
    uint32_t caps;
    uint32_t caps2;
};

// Compact texture description.
struct TextureDesc
{
    uint16_t height;
    uint16_t width;
    uint8_t mipCount;
    uint8_t format;
    uint8_t isCubemap;
    uint8_t unk07;
};

struct TextureTarget
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    TextureDesc desc;
};

uint8_t FUN_141d36930(const DDSPixelFormat* pixelFormat);
uint8_t FUN_141d37ee0(uint8_t format);
void FUN_141d14d00(TextureDesc* desc, uint8_t format);
bool FUN_141d37520(TextureTarget* target, const uint8_t* data, uint32_t size, uint32_t flags);

// Reads a whole DDS stream, checks it against the target's description and loads its pixel data.
bool FUN_141d36190(void* context, Stream* stream, TextureTarget* target, uint32_t flags, TextureDesc* fileDesc)
{
    StreamInfo info;
    stream->GetInfo(&info);
    const uint32_t size = (uint32_t)info.size;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    uint8_t* buffer = (uint8_t*)FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    stream->position += stream->ReadBytes(buffer, size);

    const DDSFile* file = (const DDSFile*)buffer;
    const bool isDX10 = (file->pixelFormat.flags & 4) && file->pixelFormat.fourCC == 0x30315844;
    const uint32_t dataOffset = 0x80 + (isDX10 ? 0x14 : 0);
    const uint8_t* data = buffer + dataOffset;
    const uint32_t isCubemap = (file->caps2 >> 9) & 1;
    const uint32_t mipMapCount = file->mipMapCount;
    const uint8_t format = FUN_141d36930(&file->pixelFormat);

    const uint32_t height = file->height;
    TextureDesc desc;
    desc.width = (uint16_t)file->width;
    desc.format = format;
    desc.height = (uint16_t)height;
    desc.mipCount = mipMapCount < 1 ? 1 : (uint8_t)mipMapCount;
    desc.isCubemap = (uint8_t)isCubemap;
    desc.unk07 = 0;
    FUN_141d14d00(&desc, FUN_141d37ee0(target->desc.format));

    bool result = desc.height == target->desc.height
        && desc.width == target->desc.width
        && desc.format == target->desc.format
        && desc.isCubemap == target->desc.isCubemap
        && desc.mipCount >= target->desc.mipCount;
    if (fileDesc)
    {
        *fileDesc = desc;
        fileDesc->unk07 = 0;
    }
    if (result)
        result = FUN_141d37520(target, data, size - dataOffset, flags);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, buffer, false);
    return result;
}
}   // namespace f4m_141d36190

// @f4 0x141d363a0
namespace f4m_141d363a0 {
extern uint8_t DAT_143850d18;

bool FUN_141d363a0(const void *unused, const void *object) {
  const char *bytes = static_cast<const char *>(object);
  uint32_t enabled = *reinterpret_cast<const uint8_t *>(bytes + 0x3f) & 1;
  if (enabled <= 0 || !DAT_143850d18) {
    return false;
  }
  uint16_t first = *reinterpret_cast<const uint16_t *>(bytes + 0x28);
  uint16_t second = *reinterpret_cast<const uint16_t *>(bytes + 0x2a);
  if (first < 0x200 && second < 0x200) {
    return false;
  }
  if (*reinterpret_cast<const uint8_t *>(bytes + 0x2c) == 1 ||
      (*reinterpret_cast<const uint8_t *>(bytes + 0x2e) & 1)) {
    return false;
  }
  return true;
}
}   // namespace f4m_141d363a0

// @f4 0x141d363e0
namespace f4m_141d363e0 {
extern uint8_t DAT_143850d18;

struct Object_141d363e0
{
    void FUN_141d363e0(uint8_t value);
};

// Sets the global value.
void Object_141d363e0::FUN_141d363e0(uint8_t value)
{
    DAT_143850d18 = value;
}
}   // namespace f4m_141d363e0

// @f4 0x141d363f0
namespace f4m_141d363f0 {
// An object with a byte flag at +0x3e.
struct FlaggedObject_141d363f0
{
	void* m_unk00;           // 00
	void* m_unk08;           // 08
	void* m_unk10;           // 10
	void* m_unk18;           // 18
	void* m_unk20;           // 20
	void* m_unk28;           // 28
	void* m_unk30;           // 30
	unsigned int m_unk38;    // 38
	unsigned short m_unk3C;  // 3c
	bool m_flag;             // 3e
};

// Callback: hands the object back through the fifth argument, sets its flag from the third, and reports success.
bool FUN_141d363f0(void* a_context, FlaggedObject_141d363f0* a_object, bool a_flag, void* a_unused,
	FlaggedObject_141d363f0** a_result)
{
	*a_result = a_object;
	a_object->m_flag = a_flag;
	return true;
}
}   // namespace f4m_141d363f0

// @f4 0x141d36410
namespace f4m_141d36410 {
namespace BSResource {
struct ID {
  unsigned file, ext, dir;
};
} // namespace BSResource
namespace BSTextureStreamer {
struct ChunkDesc {
  unsigned __int64 offset;
  unsigned packedSize, size;
  unsigned short first, last;
  unsigned align;
};
struct ChunkReadDesc {
  unsigned *pSizes;
  void *pBuffer;
  unsigned short chunkCount, dataFileIndex;
  unsigned short firstChunk, lastChunk;
};
struct StreamingDesc {
  unsigned pad00;
  unsigned char dataFileIndex, chunkCount;
  unsigned short pad06;
  ChunkDesc chunks[1];
};
} // namespace BSTextureStreamer
namespace BSGraphics {
class Texture {
public:
  char pad00[0x18];
  BSTextureStreamer::StreamingDesc *pStreamDesc;
  char pad20[0x3d - 0x20];
  unsigned char mipCount;
  char pad3e;
  unsigned char flags;
};
class Renderer {
public:
  bool StreamingTextureUpgrade(Texture *apTexture, unsigned auiDegradeLevel, bool abForce, Texture *&apNewTexture,
                               BSTextureStreamer::ChunkDesc *apChunkOutA,
                               BSTextureStreamer::ChunkReadDesc &arOutDesc);
};
} // namespace BSGraphics
extern unsigned __int64 DAT_146542b18;
extern unsigned __int64 DAT_143850d10;

// src: PC_PDB_2019 0x141d36410
bool BSGraphics::Renderer::StreamingTextureUpgrade(Texture *apTexture, unsigned auiDegradeLevel, bool abForce,
                                                   Texture *&apNewTexture, BSTextureStreamer::ChunkDesc *apChunkOutA,
                                                   BSTextureStreamer::ChunkReadDesc &arOutDesc) {
  bool bUpgraded = false;
  BSTextureStreamer::StreamingDesc *pDesc = apTexture->pStreamDesc;
  if (pDesc && (apTexture->flags & 1) && !(apTexture->flags & 2) && apTexture->mipCount > auiDegradeLevel &&
      DAT_146542b18 < DAT_143850d10) {
    const BSTextureStreamer::ChunkDesc *pChunks = pDesc->chunks;
    unsigned *pSizes = reinterpret_cast<unsigned *>(&apTexture->pStreamDesc->chunks[apTexture->pStreamDesc->chunkCount]);
    unsigned chunkCount = pDesc->chunkCount;
    unsigned first = 0;
    while (pChunks[first].last < auiDegradeLevel && first < chunkCount)
      ++first;
    if (first < chunkCount) {
      unsigned last = chunkCount - 1;
      bUpgraded = true;
      while (pChunks[last].first >= static_cast<unsigned>(apTexture->mipCount) && last > first)
        --last;
      memcpy_s(apChunkOutA, chunkCount * sizeof(BSTextureStreamer::ChunkDesc), pChunks,
               chunkCount * sizeof(BSTextureStreamer::ChunkDesc));
      memcpy_s(arOutDesc.pSizes, chunkCount * sizeof(unsigned), pSizes, chunkCount * sizeof(unsigned));
      arOutDesc.pBuffer = 0;
      arOutDesc.chunkCount = chunkCount;
      arOutDesc.dataFileIndex = apTexture->pStreamDesc->dataFileIndex;
      arOutDesc.firstChunk = first;
      arOutDesc.lastChunk = last;
    }
  }
  apNewTexture = apTexture;
  return bUpgraded;
}
}   // namespace f4m_141d36410

// @f4 0x141d36580
namespace f4m_141d36580 {
// Does nothing (an empty override or callback).
void FUN_141d36580()
{
}
}   // namespace f4m_141d36580

// @f4 0x141d36590
namespace f4m_141d36590 {
extern "C" void* DAT_14609bf80;
extern "C" void FUN_141d495a0(void* self, void* a, uint32_t b, uint32_t c);

struct Obj_141d36590 {
    uint8_t unk00[0x3D];
    uint8_t unk3D;
    uint8_t unk3E;
    uint8_t unk3F;
};

extern "C" Obj_141d36590* FUN_141d36590(Obj_141d36590* self, Obj_141d36590* obj, uint32_t value)
{
    if (obj->unk3D < value && (obj->unk3F & 1) && !(obj->unk3F & 2)) {
        void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(DAT_14609bf80) + 8);
        FUN_141d495a0(p, obj, value, 0);
        obj->unk3F &= 2;
    }
    return obj;
}
}   // namespace f4m_141d36590

// @f4 0x141d365e0
namespace f4m_141d365e0 {
// Returns the number of bits per pixel of a DXGI format, or 0 for an unknown one.
size_t FUN_141d365e0(int format)
{
    switch (format) {
    case 1:
    case 2:
    case 3:
    case 4:
        return 128;

    case 5:
    case 6:
    case 7:
    case 8:
        return 96;

    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
        return 64;

    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 67:
    case 68:
    case 69:
    case 87:
    case 88:
    case 89:
    case 90:
    case 91:
    case 92:
    case 93:
        return 32;

    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 58:
    case 59:
    case 85:
    case 86:
        return 16;

    case 60:
    case 61:
    case 62:
    case 63:
    case 64:
    case 65:
    case 73:
    case 74:
    case 75:
    case 76:
    case 77:
    case 78:
    case 82:
    case 83:
    case 84:
    case 94:
    case 95:
    case 96:
    case 97:
    case 98:
    case 99:
        return 8;

    case 66:
        return 1;

    case 70:
    case 71:
    case 72:
    case 79:
    case 80:
    case 81:
        return 4;
    default:
        return 0;
    }
}
}   // namespace f4m_141d365e0

// @f4 0x141d366d0
namespace f4m_141d366d0 {
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

namespace BSGraphics {
struct TextureHeader {
    unsigned short uiHeight;
    unsigned short uiWidth;
    unsigned char uiMipCount;
    unsigned char uiFormat;
    unsigned char uiFlags;
    unsigned char uiTilemode;
};
unsigned int BitsPerPixel(DXGI_FORMAT);

// src: PC_PDB_2019 0x141d366d0
void GetMipSizes(unsigned int* apOutSizes, TextureHeader const& aHeader)
{
    unsigned char compressed = 0;
    unsigned int blockSize = 0;
    switch (aHeader.uiFormat) {
    case 0x46: case 0x47: case 0x48:
    case 0x4f: case 0x50: case 0x51:
        blockSize = 8; compressed = 1; break;
    case 0x49: case 0x4a: case 0x4b:
    case 0x4c: case 0x4d: case 0x4e:
    case 0x52: case 0x53: case 0x54:
    case 0x5e: case 0x5f: case 0x60: case 0x61: case 0x62: case 0x63:
        blockSize = 16; compressed = 1; break;
    case 0x55: case 0x56: case 0x57:
    case 0x58: case 0x59: case 0x5a:
    case 0x5b: case 0x5c: case 0x5d:
        break;
    }
    unsigned int width = aHeader.uiWidth;
    unsigned int height = aHeader.uiHeight;
    unsigned int i = 0;
    unsigned int minimum = i + 1;
    while (i < aHeader.uiMipCount) {
        unsigned int rowSize, numRows;
        if (compressed) {
            unsigned int w = 0;
            if (width) { w = (width + 3) >> 2; if (w < minimum) w = minimum; }
            unsigned int h = 0;
            if (height) { h = (height + 3) >> 2; if (h < minimum) h = minimum; }
            rowSize = w * blockSize;
            numRows = h;
        } else {
            rowSize = (BitsPerPixel((DXGI_FORMAT)aHeader.uiFormat) * width + 7) >> 3;
            numRows = height;
        }
        unsigned int size = numRows * rowSize;
        width >>= 1; if (width < minimum) width = minimum;
        height >>= 1;
        apOutSizes[i] = size;
        if (height < minimum) height = minimum;
        ++i;
    }
}
}
}   // namespace f4m_141d366d0

// @f4 0x141d36800
namespace f4m_141d36800 {
struct FUN_141d36800_Entry
{
    uint8_t  unk00[0xc];
    uint32_t value; // 0x0c
    uint8_t  unk10[8];
};

// Reasoned: gathers the value of each entry.
void FUN_141d36800(uint32_t* out, const FUN_141d36800_Entry* entries, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i)
        out[i] = entries[i].value;
}
}   // namespace f4m_141d36800

// @f4 0x141d36830
namespace f4m_141d36830 {
extern bool DAT_143850d18;

bool FUN_141d36830(uint32_t width, uint32_t height, uint32_t mode, uint32_t format)
{
    if (!DAT_143850d18)
        return false;
    if (height < 0x200 && width < 0x200)
        return false;
    if (mode == 1)
        return false;
    if (format != 6)
        return true;
    return false;
}
}   // namespace f4m_141d36830

// @f4 0x141d36860
namespace f4m_141d36860 {
namespace BSGraphics
{
    // src: PC_PDB_2019 0x141d36860
    DXGI_FORMAT MakeSRGB(DXGI_FORMAT aeFormat)
    {
        switch (aeFormat)
        {
        case 0x57:
            return static_cast<DXGI_FORMAT>(91);
        case 0x1B:
            return static_cast<DXGI_FORMAT>(29);
        case 0x1C:
            return static_cast<DXGI_FORMAT>(29);
        case 0x1E:
            return static_cast<DXGI_FORMAT>(29);
        case 0x1F:
            return static_cast<DXGI_FORMAT>(29);
        case 0x20:
            return static_cast<DXGI_FORMAT>(29);
        case 0x58:
            return static_cast<DXGI_FORMAT>(93);
        case 0x46:
            return static_cast<DXGI_FORMAT>(72);
        case 0x47:
            return static_cast<DXGI_FORMAT>(72);
        case 0x49:
            return static_cast<DXGI_FORMAT>(75);
        case 0x4A:
            return static_cast<DXGI_FORMAT>(75);
        case 0x4C:
            return static_cast<DXGI_FORMAT>(78);
        case 0x4D:
            return static_cast<DXGI_FORMAT>(78);
        case 0x61:
            return static_cast<DXGI_FORMAT>(99);
        case 0x62:
            return static_cast<DXGI_FORMAT>(99);
        default:
            return aeFormat;
        }
    }
}
}   // namespace f4m_141d36860

// @f4 0x141d36930
#pragma push_macro("FOUR_CC")
namespace f4m_141d36930 {
enum DXGI_FORMAT {
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_R32G32B32A32_FLOAT = 2,
    DXGI_FORMAT_R16G16B16A16_FLOAT = 10,
    DXGI_FORMAT_R16G16B16A16_UNORM = 11,
    DXGI_FORMAT_R16G16B16A16_SNORM = 13,
    DXGI_FORMAT_R32G32_FLOAT = 16,
    DXGI_FORMAT_R10G10B10A2_UNORM = 24,
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_R16G16_FLOAT = 34,
    DXGI_FORMAT_R16G16_UNORM = 35,
    DXGI_FORMAT_R32_FLOAT = 41,
    DXGI_FORMAT_R16_FLOAT = 54,
    DXGI_FORMAT_R8_UNORM = 61,
    DXGI_FORMAT_R8G8_B8G8_UNORM = 68,
    DXGI_FORMAT_G8R8_G8B8_UNORM = 69,
    DXGI_FORMAT_BC1_UNORM = 71,
    DXGI_FORMAT_BC2_UNORM = 74,
    DXGI_FORMAT_BC3_UNORM = 77,
    DXGI_FORMAT_BC4_UNORM = 80,
    DXGI_FORMAT_BC4_SNORM = 81,
    DXGI_FORMAT_BC5_UNORM = 83,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_B5G6R5_UNORM = 85,
    DXGI_FORMAT_B5G5R5A1_UNORM = 86,
    DXGI_FORMAT_B8G8R8A8_UNORM = 87,
    DXGI_FORMAT_B8G8R8X8_UNORM = 88,
};

struct DdsPixelFormat {
    unsigned size, flags, fourCC, rgbBitCount;
    unsigned redMask, greenMask, blueMask, alphaMask;

    bool masks(unsigned red, unsigned green, unsigned blue, unsigned alpha) const {
        return redMask == red && greenMask == green && blueMask == blue && alphaMask == alpha;
    }
};

#define FOUR_CC(a,b,c,d) (unsigned(a) | (unsigned(b) << 8) | (unsigned(c) << 16) | (unsigned(d) << 24))

// src: REASONED from the DDS pixel masks and the returned DXGI formats
DXGI_FORMAT GetDdsDxgiFormat(const DdsPixelFormat& pixel) {
    if (pixel.flags & 0x40) {
        switch (pixel.rgbBitCount) {
        case 32:
            if (pixel.masks(0xff, 0xff00, 0xff0000, 0xff000000))
                return DXGI_FORMAT_R8G8B8A8_UNORM;
            if (pixel.masks(0xff0000, 0xff00, 0xff, 0xff000000))
                return DXGI_FORMAT_B8G8R8A8_UNORM;
            if (pixel.masks(0xff0000, 0xff00, 0xff, 0))
                return DXGI_FORMAT_B8G8R8X8_UNORM;
            if (pixel.masks(0x3ff00000, 0xffc00, 0x3ff, 0xc0000000))
                return DXGI_FORMAT_R10G10B10A2_UNORM;
            if (pixel.masks(0xffff, 0xffff0000, 0, 0))
                return DXGI_FORMAT_R16G16_UNORM;
            if (pixel.masks(0xffffffff, 0, 0, 0))
                return DXGI_FORMAT_R32_FLOAT;
            break;
        case 16:
            if (pixel.masks(0x7c00, 0x3e0, 0x1f, 0x8000))
                return DXGI_FORMAT_B5G5R5A1_UNORM;
            if (pixel.masks(0xf800, 0x7e0, 0x1f, 0))
                return DXGI_FORMAT_B5G6R5_UNORM;
            break;
        }
    } else if (pixel.flags & 4) {
        if (pixel.fourCC == FOUR_CC('D','X','T','1')) return DXGI_FORMAT_BC1_UNORM;
        if (pixel.fourCC == FOUR_CC('D','X','T','3')) return DXGI_FORMAT_BC2_UNORM;
        if (pixel.fourCC == FOUR_CC('D','X','T','5')) return DXGI_FORMAT_BC3_UNORM;
        if (pixel.fourCC == FOUR_CC('D','X','T','2')) return DXGI_FORMAT_BC2_UNORM;
        if (pixel.fourCC == FOUR_CC('D','X','T','4')) return DXGI_FORMAT_BC3_UNORM;
        if (pixel.fourCC == FOUR_CC('A','T','I','1')) return DXGI_FORMAT_BC4_UNORM;
        if (pixel.fourCC == FOUR_CC('B','C','4','U')) return DXGI_FORMAT_BC4_UNORM;
        if (pixel.fourCC == FOUR_CC('B','C','4','S')) return DXGI_FORMAT_BC4_SNORM;
        if (pixel.fourCC == FOUR_CC('A','T','I','2')) return DXGI_FORMAT_BC5_UNORM;
        if (pixel.fourCC == FOUR_CC('B','C','5','U')) return DXGI_FORMAT_BC5_UNORM;
        if (pixel.fourCC == FOUR_CC('B','C','5','S')) return DXGI_FORMAT_BC5_SNORM;
        if (pixel.fourCC == FOUR_CC('R','G','B','G')) return DXGI_FORMAT_R8G8_B8G8_UNORM;
        if (pixel.fourCC == FOUR_CC('G','R','G','B')) return DXGI_FORMAT_G8R8_G8B8_UNORM;
        switch (pixel.fourCC) {
        case 36: return DXGI_FORMAT_R16G16B16A16_UNORM;
        case 110: return DXGI_FORMAT_R16G16B16A16_SNORM;
        case 111: return DXGI_FORMAT_R16_FLOAT;
        case 112: return DXGI_FORMAT_R16G16_FLOAT;
        case 113: return DXGI_FORMAT_R16G16B16A16_FLOAT;
        case 114: return DXGI_FORMAT_R32_FLOAT;
        case 115: return DXGI_FORMAT_R32G32_FLOAT;
        case 116: return DXGI_FORMAT_R32G32B32A32_FLOAT;
        }
    } else if (pixel.flags & 0x20000) {
        return DXGI_FORMAT_R8_UNORM;
    }
    return DXGI_FORMAT_UNKNOWN;
}
}   // namespace f4m_141d36930
#pragma pop_macro("FOUR_CC")

// @f4 0x141d36c10
namespace f4m_141d36c10 {
namespace BSGraphics
{
unsigned int BitsPerPixel(DXGI_FORMAT aeFormat);

// src: PC_PDB_2019 0x141d36c10
void GetSurfaceInfo(unsigned int auiWidth, unsigned int auiHeight, DXGI_FORMAT aeFormat, unsigned int* apNumBytesOut, unsigned int* apRowBytesOut)
{
    unsigned int numBytes = 0;
    unsigned int rowBytes = 0;
    unsigned int numRows = 0;

    bool bc = false;
    bool packed = false;
    unsigned int bcnumBytesPerBlock;
    switch (aeFormat)
    {
    case DXGI_FORMAT_BC1_TYPELESS:
    case DXGI_FORMAT_BC1_UNORM:
    case DXGI_FORMAT_BC1_UNORM_SRGB:
    case DXGI_FORMAT_BC4_TYPELESS:
    case DXGI_FORMAT_BC4_UNORM:
    case DXGI_FORMAT_BC4_SNORM:
        bc = true;
        bcnumBytesPerBlock = 8;
        break;
    case DXGI_FORMAT_BC2_TYPELESS:
    case DXGI_FORMAT_BC2_UNORM:
    case DXGI_FORMAT_BC2_UNORM_SRGB:
    case DXGI_FORMAT_BC3_TYPELESS:
    case DXGI_FORMAT_BC3_UNORM:
    case DXGI_FORMAT_BC3_UNORM_SRGB:
    case DXGI_FORMAT_BC5_TYPELESS:
    case DXGI_FORMAT_BC5_UNORM:
    case DXGI_FORMAT_BC5_SNORM:
    case DXGI_FORMAT_BC6H_TYPELESS:
    case DXGI_FORMAT_BC6H_UF16:
    case DXGI_FORMAT_BC6H_SF16:
    case DXGI_FORMAT_BC7_TYPELESS:
    case DXGI_FORMAT_BC7_UNORM:
    case DXGI_FORMAT_BC7_UNORM_SRGB:
        bc = true;
        bcnumBytesPerBlock = 16;
        break;
    case DXGI_FORMAT_R8G8_B8G8_UNORM:
    case DXGI_FORMAT_G8R8_G8B8_UNORM:
        packed = true;
        break;
    }

    if (bc)
    {
        unsigned int numBlocksWide = 0;
        if (auiWidth > 0)
        {
            numBlocksWide = (auiWidth + 3) / 4;
            if (numBlocksWide < 1)
                numBlocksWide = 1;
        }
        unsigned int numBlocksHigh = 0;
        if (auiHeight > 0)
        {
            numBlocksHigh = (auiHeight + 3) / 4;
            if (numBlocksHigh < 1)
                numBlocksHigh = 1;
        }
        rowBytes = numBlocksWide * bcnumBytesPerBlock;
        numRows = numBlocksHigh;
    }
    else if (packed)
    {
        rowBytes = ((auiWidth + 1) >> 1) * 4;
        numRows = auiHeight;
    }
    else
    {
        unsigned int bpp = BitsPerPixel(aeFormat);
        rowBytes = (auiWidth * bpp + 7) / 8;
        numRows = auiHeight;
    }

    numBytes = rowBytes * numRows;
    *apNumBytesOut = numBytes;
    *apRowBytesOut = rowBytes;
}
}
}   // namespace f4m_141d36c10

// @f4 0x141d36d00
namespace f4m_141d36d00 {
// stand-in: the texture description stored with a texture archive record
struct BSTextureHeader {
    uint16_t height;
    uint16_t width;
    uint8_t mipCount;
    uint8_t format;     // DXGI_FORMAT
    uint8_t flags;      // bit 0: cube map
};

// stand-in: same layout as D3D11_SUBRESOURCE_DATA
struct BSTextureSubresource {
    const void* sysMem;
    uint32_t sysMemPitch;
    uint32_t sysMemSlicePitch;
};

uint32_t FUN_141d365e0(uint32_t format);

// fills one subresource record per face and mip level, starting at the given mip level
void FUN_141d36d00(const BSTextureHeader* header, uint32_t firstMip, const uint8_t* data, uint32_t size, BSTextureSubresource* initData)
{
    uint32_t width = header->width >> firstMip;
    uint32_t height = header->height >> firstMip;
    uint32_t arraySize = (header->flags & 1) ? 6 : 1;
    uint32_t mipCount = header->mipCount - firstMip;
    const uint8_t* end = data + size;
    const uint8_t* srcBits = data;
    uint32_t index = 0;
    for (uint32_t j = 0; j < arraySize; j++) {
        uint32_t w = width;
        uint32_t h = height;
        for (uint32_t i = 0; i < mipCount; i++) {
            uint32_t bytesPerBlock = 0;
            bool packed = false;
            switch (header->format) {
            case 70: case 71: case 72:  // BC1
            case 79: case 80: case 81:  // BC4
                bytesPerBlock = 8;
                break;
            case 73: case 74: case 75:  // BC2
            case 76: case 77: case 78:  // BC3
            case 82: case 83: case 84:  // BC5
            case 94: case 95: case 96:  // BC6H
            case 97: case 98: case 99:  // BC7
                bytesPerBlock = 16;
                break;
            case 68: case 69:           // R8G8_B8G8, G8R8_G8B8
                packed = true;
                break;
            }
            uint32_t rowBytes;
            uint32_t numRows;
            if (bytesPerBlock) {
                uint32_t blocksWide = 0;
                if (w > 0)
                    blocksWide = (w + 3) / 4 < 1 ? 1 : (w + 3) / 4;
                uint32_t blocksHigh = 0;
                if (h > 0)
                    blocksHigh = (h + 3) / 4 < 1 ? 1 : (h + 3) / 4;
                rowBytes = blocksWide * bytesPerBlock;
                numRows = blocksHigh;
            } else if (packed) {
                rowBytes = ((w + 1) >> 1) * 4;
                numRows = h;
            } else {
                rowBytes = (w * FUN_141d365e0(header->format) + 7) / 8;
                numRows = h;
            }
            uint32_t numBytes = rowBytes * numRows;
            initData[index].sysMem = srcBits;
            initData[index].sysMemPitch = rowBytes;
            initData[index].sysMemSlicePitch = numBytes;
            index++;
            srcBits = srcBits + numBytes <= end ? srcBits + numBytes : data;
            w >>= 1;
            if (w == 0)
                w = 1;
            h >>= 1;
            if (h == 0)
                h = 1;
        }
    }
}
}   // namespace f4m_141d36d00

// @f4 0x141d36f10
namespace f4m_141d36f10 {
struct NodePool;

// Owner of the node pool.
struct PoolOwner
{
    uint8_t pad00[0x90];
    NodePool* pool;  // 0x90
};

// Global system state; the pool owner sits at 0x08.
struct SystemState
{
    void* unk00;
    PoolOwner* owner;  // 0x08
};

extern SystemState* DAT_14609bf80;
extern uint32_t DAT_146541f88;

void* FUN_141d1e880(NodePool* pool);
uint8_t FUN_141d36860(uint8_t flags);

// Key a node is created for.
struct NodeKey
{
    uint32_t id;
    uint8_t type;      // 0x04
    uint8_t flags;     // 0x05
    uint8_t extra;     // 0x06
    uint8_t pending;   // 0x07

    NodeKey() : id(0), type(0), flags(0), extra(0), pending(0) {}
};

// Pooled node.
struct Node
{
    Node* next;
    Node* previous;   // 0x08
    uint64_t data10;
    uint64_t data18;
    uint64_t data20;
    NodeKey key;      // 0x28
    uint32_t count30;
    uint32_t state;   // 0x34
    uint32_t serial;  // 0x38
    union
    {
        uint32_t status;  // 0x3c
        struct
        {
            uint8_t active;  // 0x3c
            uint8_t type;    // 0x3d
        };
    };

    Node()
        : next(0), previous(0), data10(0), data18(0), data20(0), key(), count30(0), state(0), serial(DAT_146541f88), status(0)
    {
    }
};

// Creates a node from the pool for the key, optionally adjusting its flags.
Node* FUN_141d36f10(const NodeKey* key, bool adjustFlags)
{
    void* memory = FUN_141d1e880(DAT_14609bf80->owner->pool);
    Node* node = memory ? new (memory) Node() : 0;
    node->state = 1;
    node->active = 0;
    node->type = key->type;
    node->key = *key;
    node->key.pending = 0;
    if (adjustFlags)
        node->key.flags = FUN_141d36860(node->key.flags);
    node->previous = 0;
    node->next = 0;
    return node;
}
}   // namespace f4m_141d36f10

// @f4 0x141d36fd0
namespace f4m_141d36fd0 {
extern long DAT_146542b20;
extern uint64_t DAT_146542b18;

struct D3D11_TEXTURE2D_DESC {
    uint32_t Width;
    uint32_t Height;
    uint32_t MipLevels;
    uint32_t ArraySize;
    uint32_t Format;
    uint32_t SampleCount;
    uint32_t SampleQuality;
    uint32_t Usage;
    uint32_t BindFlags;
    uint32_t CPUAccessFlags;
    uint32_t MiscFlags;
};

struct ID3D11Texture2D {
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void GetType();
    virtual void SetEvictionPriority();
    virtual void GetEvictionPriority();
    virtual void GetDesc(D3D11_TEXTURE2D_DESC* pDesc);
};

namespace BSGraphics {

struct TextureHeader {
    uint16_t usHeight;
    uint16_t usWidth;
    uint8_t ucMipLevels;
    uint8_t ucFormat;
    bool bCubeMap;
    uint8_t ucTileMode;
};

void GetMipSizes(unsigned int* apMipSizes, const TextureHeader& aHeader);

// src: PDB signature
void RegisterD3DTexture(ID3D11Texture2D* apTexture) {
    D3D11_TEXTURE2D_DESC desc;
    TextureHeader header;
    unsigned int uiMipSizes[20];

    _InterlockedIncrement(&DAT_146542b20);

    apTexture->GetDesc(&desc);

    header.usWidth = static_cast<uint16_t>(desc.Width);
    uint8_t ucMipLevels = static_cast<uint8_t>(desc.MipLevels);
    header.usHeight = static_cast<uint16_t>(desc.Height);
    header.ucMipLevels = ucMipLevels;
    header.bCubeMap = false;
    header.ucTileMode = 0;
    header.ucFormat = static_cast<uint8_t>(desc.Format);

    GetMipSizes(uiMipSizes, header);

    uint32_t uiTotalSize = 0;
    for (uint32_t i = 0; i < ucMipLevels; ++i) {
        uiTotalSize += uiMipSizes[i];
    }

    DAT_146542b18 += desc.ArraySize * uiTotalSize;
}

}
}   // namespace f4m_141d36fd0
