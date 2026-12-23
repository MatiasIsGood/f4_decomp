// src/f4staging/f4blk_142010000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x1420141c0
namespace f4m_1420141c0 {
void FUN_142015770();

void FUN_1420141c0(void)
{
    FUN_142015770();
    return;
}
}   // namespace f4m_1420141c0

// @f4 0x1420141d0
namespace f4m_1420141d0 {
void FUN_1420150e0();

void FUN_1420141d0(void)
{
    FUN_1420150e0();
    return;
}
}   // namespace f4m_1420141d0

// @f4 0x1420141e0
namespace f4m_1420141e0 {
void FUN_142014200();

void FUN_1420141e0(void)
{
    FUN_142014200();
    return;
}
}   // namespace f4m_1420141e0

// @f4 0x1420141f0
namespace f4m_1420141f0 {
void FUN_142014960();

void FUN_1420141f0(void)
{
    FUN_142014960();
    return;
}
}   // namespace f4m_1420141f0

// @f4 0x142014200
namespace f4m_142014200 {
extern "C" void hkaCheckKeycode();
extern "C" void hkaProcessFlyingColors(hkBool *);
extern hkBool DAT_146577429;

namespace hkaPredictiveBlockCompression {

enum { CHANNELS = 16, FRAMES = 16 };

namespace ScalarDecoder {

static __forceinline void unpack(uint64_t &dst,
                                 const unsigned char *end) {
  unsigned char *p = reinterpret_cast<unsigned char *>(&dst);
  for (int i = 0; i < 8; ++i)
    p[i] = end[-1 - i];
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

static __forceinline const unsigned char *decodeChannel(
    const unsigned char *middle, int second, short *channeldata) {
  decodeSegment(middle, channeldata);
  const unsigned char *next = middle + second;
  decodeSegment(next, channeldata + 8);
  return next;
}

// src: PC_PDB_2019 0x142014200
const unsigned char *decodeSingleFrame(const unsigned char *data,
                                       int whichFrame, short *out) {
  const unsigned char *header = data;
  data += CHANNELS;
  short channeldata[FRAMES];
  for (int channel = 0; channel < CHANNELS; ++channel) {
    int second = *header;
    int first = (static_cast<unsigned>(second) >> 4) + 1;
    second = (second & 15) + 1;
    data = decodeChannel(data + first, second, channeldata);

    // Undo all three difference passes before removing the guard bits.
    for (int pass = 0; pass < 3; ++pass) {
      short sum = channeldata[0];
      sum += channeldata[1];
      channeldata[1] = sum;
      sum += channeldata[2];
      channeldata[2] = sum;
      sum += channeldata[3];
      channeldata[3] = sum;
      sum += channeldata[4];
      channeldata[4] = sum;
      sum += channeldata[5];
      channeldata[5] = sum;
      sum += channeldata[6];
      channeldata[6] = sum;
      sum += channeldata[7];
      channeldata[7] = sum;
      sum += channeldata[8];
      channeldata[8] = sum;
      sum += channeldata[9];
      channeldata[9] = sum;
      sum += channeldata[10];
      channeldata[10] = sum;
      sum += channeldata[11];
      channeldata[11] = sum;
      sum += channeldata[12];
      channeldata[12] = sum;
      sum += channeldata[13];
      channeldata[13] = sum;
      sum += channeldata[14];
      channeldata[14] = sum;
      sum += channeldata[15];
      channeldata[15] = sum;
    }
    removeGuardBits(channeldata);
    removeGuardBits(channeldata + 8);
    *out++ = channeldata[whichFrame];
    ++header;
  }
  return data;
}
} // namespace ScalarDecoder
} // namespace hkaPredictiveBlockCompression
}   // namespace f4m_142014200

// @f4 0x142014960
namespace f4m_142014960 {
extern "C" void hkaCheckKeycode();
extern "C" void hkaProcessFlyingColors(hkBool *);
extern hkBool DAT_146577429;

namespace hkaPredictiveBlockCompression {

enum { CHANNELS = 16, FRAMES = 16 };

namespace ScalarDecoder {

static __forceinline void unpack(uint64_t &dst,
                                 const unsigned char *end) {
  unsigned char *p = reinterpret_cast<unsigned char *>(&dst);
  for (int i = 0; i < 8; ++i)
    p[i] = end[-1 - i];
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

static __forceinline const unsigned char *decodeChannel(
    const unsigned char *middle, int second, short *channeldata) {
  decodeSegment(middle, channeldata);
  const unsigned char *next = middle + second;
  decodeSegment(next, channeldata + 8);
  return next;
}

// src: PC_PDB_2019 0x142014960
const unsigned char *decodeAdjacentFrames(const unsigned char *data,
                                       int whichFrame, short *out) {
  const unsigned char *header = data;
  data += CHANNELS;
  short channeldata[FRAMES];
  for (int channel = 0; channel < CHANNELS; ++channel) {
    int second = *header;
    int first = (static_cast<unsigned>(second) >> 4) + 1;
    second = (second & 15) + 1;
    data = decodeChannel(data + first, second, channeldata);

    // Undo all three difference passes before removing the guard bits.
    for (int pass = 0; pass < 3; ++pass) {
      short sum = channeldata[0];
      sum += channeldata[1];
      channeldata[1] = sum;
      sum += channeldata[2];
      channeldata[2] = sum;
      sum += channeldata[3];
      channeldata[3] = sum;
      sum += channeldata[4];
      channeldata[4] = sum;
      sum += channeldata[5];
      channeldata[5] = sum;
      sum += channeldata[6];
      channeldata[6] = sum;
      sum += channeldata[7];
      channeldata[7] = sum;
      sum += channeldata[8];
      channeldata[8] = sum;
      sum += channeldata[9];
      channeldata[9] = sum;
      sum += channeldata[10];
      channeldata[10] = sum;
      sum += channeldata[11];
      channeldata[11] = sum;
      sum += channeldata[12];
      channeldata[12] = sum;
      sum += channeldata[13];
      channeldata[13] = sum;
      sum += channeldata[14];
      channeldata[14] = sum;
      sum += channeldata[15];
      channeldata[15] = sum;
    }
    removeGuardBits(channeldata);
    removeGuardBits(channeldata + 8);
    out[0] = channeldata[whichFrame];
    out[CHANNELS] = channeldata[whichFrame + 1];
    ++out;
    ++header;
  }
  return data;
}
} // namespace ScalarDecoder
} // namespace hkaPredictiveBlockCompression
}   // namespace f4m_142014960
