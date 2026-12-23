// src/f4staging/f4blk_142010000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x1420150e0
namespace f4m_1420150e0 {
extern "C" void hkaCheckKeycode();
extern "C" void hkaProcessFlyingColors(hkBool *);
extern hkBool DAT_146577429;

namespace hkaPredictiveBlockCompression {

struct __declspec(align(16)) Block {
  enum { CHANNELS = 16, FRAMES = 16 };
  short data[CHANNELS][FRAMES];
};

namespace ScalarDecoder {

static __forceinline void unpack(uint64_t &dst,
                                 const unsigned char *end) {
  unsigned char *p = reinterpret_cast<unsigned char *>(&dst);
  for (int i = 0; i < 8; ++i)
    p[i] = end[-i - 1];
}

static __forceinline short signExtend(short sample, int count) {
  int shift = 16 - count;
  return static_cast<short>(static_cast<unsigned>(sample) << shift) >> shift;
}

static __forceinline void decodePair(uint64_t &low, uint64_t &high,
                                     short *right) {
  int code = static_cast<int>(low);
  // The low nibble gives the width without the two guard bits.
  int width = code & 15;
  int count = width + 2;
  short first = static_cast<short>((code >> 2) & ~3);
  short second = static_cast<short>((code >> (width + 4)) * 4);
  short *left = right - 1;
  *left = signExtend(first, count);
  *right = signExtend(second, count);

  int used = count * 2;
  int64_t shiftCount = used;
  // A full word consumes 32 bits and needs all 32 mask bits.
  unsigned mask = (1u << (used & 31)) - 1u - ((used >> 5) & 1);
  uint64_t carry = high & mask;
  low = (carry << (64 - used)) | (low >> shiftCount);
  high >>= shiftCount;
}

static __forceinline void decodeSegment(const unsigned char *coded,
                                        short *decoded) {
  uint64_t high = 0, low = 0;
  unpack(high, coded - 8);
  unpack(low, coded);
  if (!DAT_146577429) {
    hkaCheckKeycode();
    hkaProcessFlyingColors(&DAT_146577429);
    if (!DAT_146577429)
      return;
  }
  decodePair(low, high, decoded + 1);
  decodePair(low, high, decoded + 3);
  decodePair(low, high, decoded + 5);
  decodePair(low, high, decoded + 7);
}

static __forceinline void removeGuardBits(short *samples) {
  for (int i = 0; i < 8; ++i)
    samples[i] >>= 2;
}

// src: PC_PDB_2019 0x1420150e0
const unsigned char *decodeWholeBlock(const unsigned char *data, Block *block) {
  const unsigned char *header = data;
  data += Block::CHANNELS;
  for (int row = 0; row < Block::CHANNELS; ++row) {
    short *samples = block->data[row];
    int second = *header;
    int first = (static_cast<unsigned>(second) >> 4) + 1;
    second = (second & 15) + 1;
    data += first;
    decodeSegment(data, samples);
    data += second;
    decodeSegment(data, samples + 8);

    // Undo the three difference passes before removing the guard bits.
    for (int pass = 0; pass < 3; ++pass) {
      for (int i = 0; i < 5; ++i) {
        short *p = samples + 3 * i;
        p[1] += p[0];
        p[2] += p[1];
        p[3] += p[2];
      }
    }
    removeGuardBits(samples);
    removeGuardBits(samples + 8);
    ++header;
  }
  return data;
}
} // namespace ScalarDecoder
} // namespace hkaPredictiveBlockCompression
}   // namespace f4m_1420150e0

// @f4 0x142015770
namespace f4m_142015770 {
extern const char DAT_142c5e298[];
extern const char DAT_142ead510[];
extern const char DAT_142ead530[];
extern const char DAT_142ead550[];
extern const char DAT_142ead560[];
extern const char DAT_142ead570[];
extern hkError* DAT_145b03130;

__declspec(noalias) void FUN_142015d50(hkInt16* track, int nframes, hkUint8*& out, hkUint8& sizeByte);

namespace hkaPredictiveBlockCompression
{
    struct __declspec(align(16)) Block
    {
        enum { FRAMES = 16, CHANNELS = 16 };

        hkInt16 data[CHANNELS][FRAMES];
    };

    namespace ScalarEncoder
    {
        // src: PC_PDB_2019 0x142015770
        __declspec(safebuffers) hkUint8* encodeBlock(Block* data, int nframes, int nchannels, hkUint8* out) throw()
        {
            hkUint8* const start = out;

            {
                Block b = *data;

                int channel = 0;
                for (; channel < nchannels; ++channel)
                {
                    hkInt16* track = b.data[channel];
                    for (int frame = 0; frame < Block::FRAMES; ++frame)
                        track[frame] <<= 2;
                    for (int pass = 0; pass < 3; ++pass)
                        for (int frame = Block::FRAMES - 1; frame > 0; --frame)
                            track[frame] -= track[frame - 1];
                    for (int frame = 0; frame < Block::FRAMES; ++frame)
                        track[frame] >>= 2;
                }

                hkUint8* header = out;
                out += Block::CHANNELS;
                for (channel = 0; channel < nchannels; ++channel)
                    FUN_142015d50(b.data[channel], nframes, out, header[channel]);

                for (; channel < Block::CHANNELS; ++channel)
                {
                    header[channel] = 0;
                    out[0] = 0;
                    out[1] = 0;
                    out += 2;
                }
            }

            DAT_145b03130->sectionBegin(0x9832bf32, DAT_142ead510);

            {
                char reportBuf[512];
                hkErrStream ostr(reportBuf, sizeof(reportBuf));
                ostr << DAT_142c5e298 << nframes * nchannels << DAT_142ead530
                     << (int)(out - start) << DAT_142ead550
                     << (int)((out - start) * 100 / (2 * nframes * nchannels)) << DAT_142ead560;
                hkError::messageReport(-1, reportBuf, DAT_142ead570, 309);
            }

            DAT_145b03130->sectionEnd();

            return out;
        }
    }
}
}   // namespace f4m_142015770

// @f4 0x142015aa0
namespace f4m_142015aa0 {
bool FUN_142015aa0(int value, int numBits)
{
    if (numBits == 0)
    {
        return value == 0;
    }
    int shiftedValue = value >> (numBits - 1);
    return shiftedValue == -1 || shiftedValue == 0;
}
}   // namespace f4m_142015aa0

// @f4 0x142015ad0
namespace f4m_142015ad0 {
// src: PC_PDB_2019 0x142015ad0
// hkaPredictiveBlockCompression::ScalarEncoder::writeBits
//
// Appends the low nbits of value to the bit stream at data/pos, most
// significant bits of the field written first.

namespace hkaPredictiveBlockCompression
{
    class ScalarEncoder
    {
    public:
        static void writeBits(unsigned char* data, int& pos, int value, int nbits);
    };
}

void hkaPredictiveBlockCompression::ScalarEncoder::writeBits(unsigned char* data, int& pos, int value, int nbits)
{
    // Finish the byte the stream is currently inside, if any.
    int offset = pos % 8;
    if (offset != 0)
    {
        int n = nbits;
        if (8 - offset < n)
            n = 8 - offset;

        nbits -= n;
        unsigned char mask = (unsigned char)((1 << (n & 31)) - ((n >> 5) & 1) - 1);
        data[pos / 8] |= (unsigned char)((value & mask) << offset);
        value >>= n;
        pos += n;
    }

    // Byte-aligned now: write the whole bytes of the field.
    int alignedBits = nbits / 8 * 8;
    int wholeBytes = alignedBits / 8;
    if (wholeBytes > 0)
    {
        unsigned long long left = (unsigned int)wholeBytes;
        nbits -= wholeBytes * 8;
        do
        {
            data[pos / 8] = (unsigned char)value;
            pos += 8;
            value >>= 8;
        }
        while (--left != 0);
    }

    // Partial trailing byte.
    if (nbits > 0)
    {
        unsigned char mask = (unsigned char)((1 << (nbits & 31)) - ((nbits >> 5) & 1) - 1);
        data[pos / 8] = (unsigned char)(value & mask);
        pos += nbits;
    }
}
}   // namespace f4m_142015ad0

// @f4 0x142015d50
namespace f4m_142015d50 {
uint32_t FUN_142015bf0(const uint16_t* source, int count, char** output);

void FUN_142015d50(const uint16_t* source, int count, char** output, uint8_t* result)
{
    uint32_t first;
    uint32_t second;
    if (count > 8)
    {
        first = FUN_142015bf0(source, 8, output);
        second = FUN_142015bf0(source + 8, count - 8, output);
    }
    else
    {
        first = FUN_142015bf0(source, count, output);
        **output = 0;
        ++*output;
        second = 1;
    }
    uint8_t high = (uint8_t)(first - 1);
    uint8_t low = (uint8_t)(second - 1);
    *result = (uint8_t)((high << 4) | low);
}
}   // namespace f4m_142015d50

// @f4 0x142015e20
namespace f4m_142015e20 {
extern unsigned char DAT_146577429;
extern void FUN_142035240();
extern void FUN_142034e10(unsigned char* flyingColors);

namespace hkaPredictiveBlockCompression
{

inline short signExtend(unsigned short value, int nbits)
{
    int shift = 16 - nbits;
    return (short)(value << shift) >> shift;
}

namespace ScalarDecoder
{

// src: PC_PDB_2019 0x142015e20
void decodeSegment(const unsigned char* coded, short* decoded)
{
    unsigned long long high = 0;
    unsigned long long low = 0;
    unsigned char* highBytes = (unsigned char*)&high;
    unsigned char* lowBytes = (unsigned char*)&low;

    highBytes[0] = coded[-9];
    highBytes[1] = coded[-10];
    highBytes[2] = coded[-11];
    highBytes[3] = coded[-12];
    highBytes[4] = coded[-13];
    highBytes[5] = coded[-14];
    highBytes[6] = coded[-15];
    highBytes[7] = coded[-16];
    lowBytes[0] = coded[-1];
    lowBytes[1] = coded[-2];
    lowBytes[2] = coded[-3];
    lowBytes[3] = coded[-4];
    lowBytes[4] = coded[-5];
    lowBytes[5] = coded[-6];
    lowBytes[6] = coded[-7];
    lowBytes[7] = coded[-8];

    if (DAT_146577429 != 0
        || (FUN_142035240(), FUN_142034e10(&DAT_146577429), DAT_146577429 != 0))
    {
        int n;
        int nbits;
        int used;

        n = (int)low & 0xF;
        nbits = n + 2;
        *decoded++ = signExtend((unsigned short)(((int)low >> 2) & 0xFFFC), nbits);
        *decoded++ = signExtend((unsigned short)(4 * (unsigned short)((int)low >> (n + 4))), nbits);
        used = nbits + nbits;
        low = (low >> (unsigned long long)used)
            | ((high & (unsigned long long)(unsigned int)((1 << (used & 0x1F)) - ((used >> 5) & 1) - 1)) << (64 - used));
        high >>= used;

        n = (int)low & 0xF;
        nbits = n + 2;
        *decoded++ = signExtend((unsigned short)(((int)low >> 2) & 0xFFFC), nbits);
        *decoded++ = signExtend((unsigned short)(4 * (unsigned short)((int)low >> (n + 4))), nbits);
        used = nbits + nbits;
        low = (low >> (unsigned long long)used)
            | ((high & (unsigned long long)(unsigned int)((1 << (used & 0x1F)) - ((used >> 5) & 1) - 1)) << (64 - used));
        high >>= used;

        n = (int)low & 0xF;
        nbits = n + 2;
        *decoded++ = signExtend((unsigned short)(((int)low >> 2) & 0xFFFC), nbits);
        *decoded++ = signExtend((unsigned short)(4 * (unsigned short)((int)low >> (n + 4))), nbits);
        used = nbits + nbits;
        low = (low >> (unsigned long long)used)
            | ((high & (unsigned long long)(unsigned int)((1 << (used & 0x1F)) - ((used >> 5) & 1) - 1)) << (64 - used));
        high >>= used;

        n = (int)low & 0xF;
        nbits = n + 2;
        *decoded++ = signExtend((unsigned short)(((int)low >> 2) & 0xFFFC), nbits);
        *decoded++ = signExtend((unsigned short)(4 * (unsigned short)((int)low >> (n + 4))), nbits);
    }
}

}
}
}   // namespace f4m_142015e20
