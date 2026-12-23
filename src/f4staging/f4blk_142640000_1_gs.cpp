// src/f4staging/f4blk_142640000_1_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142641c20
namespace f4m_142641c20 {
struct hash_state;

extern "C" void FUN_1426b57b0(const char *expr, const char *file, int line);
extern "C" int FUN_14263ff90(hash_state *, unsigned char *);

int FUN_142641c20(hash_state *md, unsigned char *out) {
    unsigned char tmp[28];
    if (md == 0)
        FUN_1426b57b0("md != NULL", "src\\hashes\\sha2\\sha224.c", 0x48);
    if (out == 0)
        FUN_1426b57b0("out != NULL", "src\\hashes\\sha2\\sha224.c", 0x49);
    int result = FUN_14263ff90(md, tmp);
    *(unsigned __int64 *)(out) = *(unsigned __int64 *)(tmp);
    *(unsigned __int64 *)(out + 8) = *(unsigned __int64 *)(tmp + 8);
    *(unsigned __int64 *)(out + 0x10) = *(unsigned __int64 *)(tmp + 0x10);
    *(unsigned int *)(out + 0x18) = *(unsigned int *)(tmp + 0x18);
    return result;
}
}   // namespace f4m_142641c20

// @f4 0x142641cc0
namespace f4m_142641cc0 {
struct hash_state {
    uint64_t count;
    uint32_t state[8];
    uint32_t unk28;
    uint8_t unk2c[0xe4];
};

struct HashCheckEntry_142641cc0 {
    const char* text;
    uint8_t expected[0x1c];
    uint32_t unk24;
};

extern HashCheckEntry_142641cc0 DAT_1430577a0[];

void FUN_14263fe60(hash_state* state, const char* data, size_t length);
int FUN_14263ff90(hash_state* state, uint8_t* digest);

int FUN_142641cc0()
{
    HashCheckEntry_142641cc0* entries = DAT_1430577a0;
    HashCheckEntry_142641cc0* entry = entries;
    int index = 0;
    for (; index < 2; ++index, ++entry) {
        const char* text = entry->text;
        uint8_t digest[0x20];
        uint8_t computed[0x1c];
        hash_state state;
        state.unk28 = 0;
        state.count = 0;
        state.state[0] = 0xc1059ed8;
        state.state[1] = 0x367cd507;
        state.state[2] = 0x3070dd17;
        state.state[3] = 0xf70e5939;
        state.state[4] = 0xffc00b31;
        state.state[5] = 0x68581511;
        state.state[6] = 0x64f98fa7;
        state.state[7] = 0xbefa4fa4;
        FUN_14263fe60(&state, text, strlen(text));
        FUN_14263ff90(&state, digest);
        memcpy(computed, digest, 0x1c);
        if (memcmp(computed, entries[index].expected, 0x1c) != 0)
            return 5;
    }
    return 0;
}
}   // namespace f4m_142641cc0
