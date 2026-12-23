// src/f4staging/f4blk_141c90000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141c99d10
namespace f4m_141c99d10 {
// Binary header of a streamed texture.
namespace BSGraphics {
struct TextureHeader {
    uint64_t width;
    uint64_t height;
    uint64_t format;
};
}

// Fixed-capacity engine string.
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

namespace BSTextureStreamer {

// One chunk of a streamed texture.
class ChunkDesc {
public:
    ~ChunkDesc();
    uint64_t offset;
    uint64_t size;
    uint64_t data;
};

// Header shared by every texture descriptor.
class TextureDescHeader {
public:
    ~TextureDescHeader();
    uint64_t width;
    uint64_t height;
    uint64_t flags;
};

template <class T>
class NativeDesc : public TextureDescHeader {
public:
    ~NativeDesc() {}
    ChunkDesc chunks[4];
    BSFixedString name;
};

} // namespace BSTextureStreamer

template class BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>;
}   // namespace f4m_141c99d10
