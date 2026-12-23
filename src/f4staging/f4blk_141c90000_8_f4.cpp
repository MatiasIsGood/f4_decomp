// src/f4staging/f4blk_141c90000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c984c0
namespace f4m_141c984c0 {
class BSFixedString {
    const char* data;

public:
    BSFixedString();
    ~BSFixedString();
};

class NiTexture;
template <class T> class NiPointer;

namespace BSResource {
enum ErrorCode { kNotFound = 1 };
struct FileID {
    unsigned int uiFile;
    unsigned int uiExt;
};
struct ID : FileID {
    unsigned int uiDir;
};

template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits {
    struct CArgs;
};
template <class T, class Args> class Entry;
template <class E, class DB> class RHandleType;
}

namespace BSGraphics {
struct TextureHeader {
    union {
        struct {
            uint16_t height;
            uint16_t width;
            uint8_t mipCount;
            uint8_t format;
            uint8_t flags;
            uint8_t tileMode;
        };
        uint64_t raw;
    };

    TextureHeader() : raw(0) {}
};
}

namespace BSTextureStreamer {
struct TextureDescHeader {
    BSResource::ID id;
    uint8_t dataFileIndex;
    uint8_t chunkCount;
    uint16_t chunkOffset;

    TextureDescHeader(unsigned short offset);
    ~TextureDescHeader();
};

struct ChunkDesc {
    uint64_t offset;
    uint32_t compressedSize;
    uint32_t uncompressedSize;
    uint16_t firstMip;
    uint16_t lastMip;

    ChunkDesc();
    ~ChunkDesc();
};

template <class Header> struct NativeDesc : TextureDescHeader {
    Header header;
    ChunkDesc chunks[4];
    BSFixedString name;

    NativeDesc() : TextureDescHeader(0)
    {
        chunkOffset = sizeof(TextureDescHeader) + sizeof(Header);
    }
};

typedef NativeDesc<BSGraphics::TextureHeader> TextureDesc;
bool GetDesc(const BSResource::ID& id, TextureDesc& desc);
}

namespace BSTextureDB {
struct DBTraits;
typedef BSResource::EntryDB<DBTraits> TextureDB;
typedef BSResource::EntryDBTraits<DBTraits, TextureDB> TextureTraits;
typedef BSResource::Entry<NiPointer<NiTexture>, TextureTraits::CArgs> TextureEntry;
typedef BSResource::RHandleType<TextureEntry, TextureDB> TextureHandle;

BSResource::ErrorCode StreamerRequestHelper(TextureHandle& handle, const BSTextureStreamer::TextureDesc& desc,
                                            const char* name, bool forceSRGB, unsigned int minLOD,
                                            unsigned int priority, bool allowDegrade);

// src: PC_PDB_2019 0x141c984c0
BSResource::ErrorCode StreamerRequest(TextureHandle& arHandle, const BSResource::ID& arID,
                                      bool abForceSRGB, unsigned int auiMinLOD,
                                      unsigned int auiPriority, bool aAllowDegrade)
{
    BSTextureStreamer::TextureDesc desc;
    BSResource::ErrorCode result = BSResource::kNotFound;
    if (BSTextureStreamer::GetDesc(arID, desc))
        result = StreamerRequestHelper(arHandle, desc, nullptr, abForceSRGB, auiMinLOD, auiPriority, aAllowDegrade);
    return result;
}
}
}   // namespace f4m_141c984c0
