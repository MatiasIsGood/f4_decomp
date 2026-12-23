// src/f4staging/f4blk_1423d0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423d78c0
namespace f4m_1423d78c0 {

struct Source {
    char field_00[0x10];
    int64_t base;
};

struct Subject {
    char field_00[0xa8];
    char skip;
};

extern char DAT_142ebd460;
extern void (*DAT_146593090)(int64_t key, void* argument, void* value);
extern int DAT_146593098;

struct Variant;
void FUN_1420c6890(Variant* variant);
void FUN_1420c6b30(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

void FUN_1420852c0(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void FUN_1423d78c0(void* unused, Subject* subject, Source* source, void* argument, uint32_t count, void* extra)
{
    int64_t base = source->base;
    void* value = 0;
    if (count > 0) {
        Variant result;
        FUN_1420852c0(subject, &DAT_142ebd460, &result, extra);
        value = result.value;
    }
    if (!subject->skip) {
        DAT_146593090(DAT_146593098 + base, argument, value);
    }
}



}   // namespace f4m_1423d78c0
