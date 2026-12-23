// src/f4staging/f4blk_142910000_d_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>

// @f4 0x14291d070
namespace f4m_14291d070 {
// SHA-1 block transform used by Umbra::sha1Hash (0x14291d230): processes one
// 64-byte block and adds the result into the five-word digest.
// Real name unknown; identified from its caller sha1Hash and the SHA-1 constants.

namespace Umbra
{
    struct Sha1Digest
    {
        uint32_t h[5];   // the five SHA-1 state words (a real array, not filler)
    };
}

extern const uint32_t DAT_1430a1a20[4];   // SHA-1 round constants K[0..3]

void FUN_14291d070(const uint8_t* pBlock, Umbra::Sha1Digest* pDigest)
{
    uint32_t W[80];   // SHA-1 message schedule size; only 16 entries are used (ring index)

    uint32_t a = pDigest->h[0];
    uint32_t b = pDigest->h[1];
    uint32_t c = pDigest->h[2];
    uint32_t d = pDigest->h[3];
    uint32_t e = pDigest->h[4];

    for (int i = 0; i < 16; i++)
    {
        uint32_t uiWord = *(const uint32_t*)pBlock;
        pBlock += 4;
        const uint8_t* pBytes = (const uint8_t*)&uiWord;
        W[i] = (((((uint32_t)pBytes[0] << 8) | pBytes[1]) << 8 | pBytes[2]) << 8) | pBytes[3];
    }

    for (int t = 0; t < 80; t++)
    {
        int s = t & 15;
        if (t >= 16)
            W[s] = _rotl(W[(s - 8) & 15] ^ W[(s - 3) & 15] ^ W[(s + 2) & 15] ^ W[s], 1);

        uint32_t f;
        if (t < 20)
            f = (b & c) | (~b & d);
        else if (t < 40)
            f = b ^ c ^ d;
        else if (t < 60)
            f = (b & c) | ((b | c) & d);
        else
            f = b ^ c ^ d;

        uint32_t temp = _rotl(a, 5) + DAT_1430a1a20[t / 20] + W[s] + f + e;
        e = d;
        d = c;
        c = _rotr(b, 2);
        b = a;
        a = temp;
    }

    pDigest->h[0] += a;
    pDigest->h[1] += b;
    pDigest->h[2] += c;
    pDigest->h[3] += d;
    pDigest->h[4] += e;
}
}   // namespace f4m_14291d070

// @f4 0x14291d230
namespace f4m_14291d230 {
namespace Umbra
{
struct Sha1Digest
{
    unsigned int m_words[5];
};

size_t FUN_14291cfa0(const unsigned char* data, size_t size, unsigned char* tail);
void FUN_14291d070(const unsigned char* block, unsigned int* state);

// src: PDB 1.10.155 0x14291d230 (Umbra::sha1Hash); shape from the CK twin 0x142c8a9f0
Sha1Digest sha1Hash(const unsigned char* data, size_t size)
{
    unsigned int state[5];
    state[0] = 0x67452301;
    state[1] = 0xefcdab89;
    state[2] = 0x98badcfe;
    state[3] = 0x10325476;
    state[4] = 0xc3d2e1f0;
    size_t totalBlocks = (size + 72) / 64;
    unsigned char tail[128];
    size_t tailBlocks = FUN_14291cfa0(data, size, tail);
    for (size_t i = 0; i < totalBlocks - tailBlocks; i++)
        FUN_14291d070(data + i * 64, state);
    for (size_t i = 0; i < tailBlocks; i++)
        FUN_14291d070(tail + i * 64, state);
    Sha1Digest digest;
    digest.m_words[0] = state[0];
    digest.m_words[1] = state[1];
    digest.m_words[2] = state[2];
    digest.m_words[3] = state[3];
    digest.m_words[4] = state[4];
    return digest;
}
}
}   // namespace f4m_14291d230

// @f4 0x14291d440
namespace f4m_14291d440 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint64_t DAT_1438cc190;

void FUN_14291d440(uint64_t *argument1)
{
  uint8_t buffer48 [32];
  uint32_t buffer28 [4];
  uint64_t frame18;

  frame18 = DAT_1438cc190 ^ (uint64_t)buffer48;
  if (*(char *)(argument1 + 2) == '\0') {
    *(uint8_t *)(argument1 + 2) = 1;
    buffer28[0] = 0xfffffffe;
    ((Callback3V)(*(uint64_t *)(*(int64_t *)*argument1 + 8)))((uint64_t)((int64_t *)*argument1), (uint64_t)(buffer28), (uint64_t)(0xc));
  }
  return;
}
}   // namespace f4m_14291d440

// @f4 0x14291d4a0
namespace f4m_14291d4a0 {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);
extern uint64_t DAT_1438cc190;

bool FUN_14291d4a0(uint64_t *argument1)
{
  int value1;
  uint8_t buffer48 [32];
  uint32_t buffer28 [4];
  uint64_t frame18;

  frame18 = DAT_1438cc190 ^ (uint64_t)buffer48;
  *(uint8_t *)(argument1 + 2) = 1;
  buffer28[0] = 0xfffffffe;
  value1 = (int32_t)(((Callback3R)(*(uint64_t *)(*(int64_t *)*argument1 + 8)))((uint64_t)((int64_t *)*argument1), (uint64_t)(buffer28), (uint64_t)(0xc)));
  return value1 == 0xc;
}
}   // namespace f4m_14291d4a0

// @f4 0x14291d500
namespace f4m_14291d500 {
namespace Umbra
{
class OutputStream
{
 public:
    virtual ~OutputStream();
    virtual unsigned int write(const void* data, unsigned int numBytes);
};

class PatchWriter
{
 public:
    bool patch(const void* location, const void* target);

 private:
    OutputStream* m_stream;
    uintptr_t m_base;
};

// src: PDB 1.10.155 0x14291d500 (Umbra::PatchWriter::patch(const void*, const void*))
bool PatchWriter::patch(const void* location, const void* target)
{
    int record[3];
    record[1] = (int)((uintptr_t)location - m_base);
    record[2] = (int)((uintptr_t)target - m_base);
    record[0] = -1;
    return m_stream->write(record, sizeof(record)) == sizeof(record);
}
}
}   // namespace f4m_14291d500

// @f4 0x14291d560
namespace f4m_14291d560 {
struct Params {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct Inner { void** vtable; };
struct Obj { Inner* inner; uint32_t field8; };

bool FUN_14291d560(Obj* self, uint32_t edx, uint32_t r8, uint32_t r9, void* arg5) {
    Params p;
    p.a = r8;
    p.b = r9 - edx;
    p.c = (uint32_t)((uintptr_t)arg5 - (uintptr_t)self->field8);
    Inner* inner = self->inner;
    return ((uint32_t (*)(Inner*, Params*, uint32_t))inner->vtable[1])(inner, &p, 12) == 12;
}
}   // namespace f4m_14291d560
