// src/f4staging/f4blk_1425f0000_d_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1425fd700
namespace f4m_1425fd700 {
void FUN_1425ff4c0(void* self, void* arg);
void FUN_1425ff040(void* obj);

struct _FUN_1425fea60 {
    char data[0xa30];
    _FUN_1425fea60();
    ~_FUN_1425fea60() { FUN_1425ff040(this); }
    operator void*() { return this; }
};

struct Target {
    char pad[0x18];
    void* field;
};

void FUN_1425fd700(Target* self) {
    FUN_1425ff4c0(&self->field, _FUN_1425fea60());
}
}   // namespace f4m_1425fd700
