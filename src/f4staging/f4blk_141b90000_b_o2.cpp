// src/f4staging/f4blk_141b90000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b9bbb0
namespace f4m_141b9bbb0 {
extern "C" {
void FUN_141b0f450(void* a, void* b);
void* FUN_141b0efd0(void* pool, uint32_t size, uint32_t arg3, uint32_t arg4);
void FUN_141b94ee0(void* obj);
void FUN_141b9e210(void* obj, uint32_t a, uint32_t b);
void FUN_141b949a0(void* self, void* obj, void* arg);
void FUN_141b9c710(void* obj, void* self);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142e14af8;
__declspec(thread) extern int DAT_146a8c9c0;
}

struct BSGeometrySegmentData {
    void* vptr;
    char pad08[8];
    void* field10;
    void* field18;
    void* field20;
    char pad28[0x10];
    uint32_t field38;
};

// Saves the thread-local state slot on entry and restores it on exit.
struct StateGuard {
    int saved;
    StateGuard() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x3b; }
    ~StateGuard() { DAT_146a8c9c0 = saved; }
};

void* FUN_141b9bbb0(void* self, void* arg)
{
    StateGuard guard;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    BSGeometrySegmentData* other =
        (BSGeometrySegmentData*)FUN_141b0efd0(&DAT_1438cc980, 0x40, 0, 0);
    if (other) {
        FUN_141b94ee0(other);
        other->vptr = &DAT_142e14af8;
        memset(&other->field10, 0, sizeof(other->field10));
        other->field18 = nullptr;
        other->field20 = nullptr;
        other->field38 = 0;
        FUN_141b9e210(other, 0, 0);
    } else {
        other = nullptr;
    }

    FUN_141b949a0(self, other, arg);
    FUN_141b9c710(other, self);
    return other;
}
}   // namespace f4m_141b9bbb0

// @f4 0x141b9bcb0
namespace f4m_141b9bcb0 {
void FUN_141b949a0(void*, void*);
void FUN_141b9c710(void*, void*);

void FUN_141b9bcb0(void* apArg1, void* apArg2)
{
    FUN_141b949a0(apArg1, apArg2);
    FUN_141b9c710(apArg2, apArg1);
}
}   // namespace f4m_141b9bcb0
