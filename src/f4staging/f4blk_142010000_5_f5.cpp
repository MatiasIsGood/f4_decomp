// src/f4staging/f4blk_142010000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142015bf0
namespace f4m_142015bf0 {
// Havok Animation, hkaPredictiveBlockCompression scalar encoder (same unit as encodeBlock 0x142015770 and writeBits
// 0x142015ad0). The target and its fit test have no PDB names: both are written under their FUN_ addresses.
namespace hkaPredictiveBlockCompression {
class ScalarEncoder {
  public:
    static void writeBits(unsigned char *buffer, int &bitPos, int value, int nbits);
};
} // namespace hkaPredictiveBlockCompression

// Does value fit in nbits signed bits? The game keeps edx (nbits) and r9d (the first sample) live across calls to
// it, so the unit saw this body (out of line under the unit's /Ob1).
// @f4-second-body 0x142015aa0
static bool FUN_142015aa0(int value, int nbits) {
    if (nbits == 0)
        return value == 0;
    int top = value >> (nbits - 1);
    return top == 0 || top == -1;
}

// Encodes one channel's samples as pairs: a 4-bit width, then both samples at that width, into a 16-byte bit
// buffer, copied to out in reverse byte order. Returns the byte count (the game keeps it in eax through the copy).
int FUN_142015bf0(short *data, int n, unsigned char *&out) {
    unsigned char buffer[16] = {0};
    int bitPos = 0;
    if (n % 2 != 0)
        data[n] = 0;
    for (int i = 0; i < n; i += 2) {
        int nbits = 0;
        while (!FUN_142015aa0(data[i], nbits) || !FUN_142015aa0(data[i + 1], nbits))
            nbits++;
        hkaPredictiveBlockCompression::ScalarEncoder::writeBits(buffer, bitPos, nbits, 4);
        hkaPredictiveBlockCompression::ScalarEncoder::writeBits(buffer, bitPos, data[i], nbits);
        hkaPredictiveBlockCompression::ScalarEncoder::writeBits(buffer, bitPos, data[i + 1], nbits);
    }
    int nbytes = (bitPos + 7) / 8;
    for (int k = 0; k < nbytes; k++)
        *out++ = buffer[nbytes - 1 - k];
    return nbytes;
}
}   // namespace f4m_142015bf0
