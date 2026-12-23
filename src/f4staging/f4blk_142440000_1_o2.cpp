// src/f4staging/f4blk_142440000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142441220
namespace f4m_142441220 {
// Character classes in the scanner's per-instance table.
enum : unsigned char {
    kDigitClass = 0x19,
    kSuffixClass = 0x12
};

// Continuation of the numeric scan after a leading 'x'.
int FUN_1424411b0(void* self, const char* p, const char* end, const char** out);

// Stand-in fields keep the class table at its in-game offset of 0x90.
struct Scanner {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88;
    unsigned char classTable[256];
};

int FUN_142441220(void* self, const char* p, const char* end, const char** out) {
    const Scanner* scanner = static_cast<const Scanner*>(self);

    if (p == end)
        goto no_more_input;

    unsigned char c = static_cast<unsigned char>(*p);
    if (c == 'x')
        return FUN_1424411b0(self, p + 1, end, out);

    if (scanner->classTable[c] != kDigitClass) {
        *out = p;
        return 0;
    }

    ++p;
    while (p != end) {
        c = static_cast<unsigned char>(*p);
        unsigned char cls = scanner->classTable[c];
        if (cls == kSuffixClass) {
            const char*& cur = p;
            *out = cur + 1;
            return 10;
        }
        if (cls != kDigitClass) {
            *out = p;
            return 0;
        }
        ++p;
    }
    return -1;

no_more_input:
    return -1;
}
}   // namespace f4m_142441220
