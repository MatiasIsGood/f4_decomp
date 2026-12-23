// src/f4staging/f4blk_1408b0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1408bd300
namespace f4m_1408bd300 {

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_145a5c770;
void FUN_14087c1b0(void* object, void* argument);
void FUN_1408ad7b0(void* member, void* argument);
void FUN_140f3fe10(void* local, void* argument);
void FUN_140f3fe30(void* local);
void FUN_1411decc0(void* context, void* object, void** result);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
void FUN_14249c4f0(void* counted);

struct Counted {
    long refCount;
};

struct Handler;

struct HandlerVTable {
    void* slot_00;
    void* slot_01;
    void* slot_02;
    void* slot_03;
    void* slot_04;
    void* slot_05;
    void* slot_06;
    void* slot_07;
    void* slot_08;
    void* slot_09;
    void* slot_0a;
    void* slot_0b;
    void* slot_0c;
    void (*Run)(Handler* self, Counted** result);
};

struct Handler {
    Handler(void* argument) { FUN_140f3fe10(this, argument); }
    ~Handler() { FUN_140f3fe30(this); }

    const HandlerVTable* vtable;
    void* field_08;
};

struct Owner {
    char field_00[0x80];
    int mode;
    char field_84[0x14];
    char field_98[8];
};

// Updates the object from an argument and, in one mode, runs a handler and releases its result.
void FUN_1408bd300(Owner* owner, void* argument) {
    FUN_14087c1b0(owner, argument);
    FUN_1408ad7b0(owner->field_98, argument);
    if (owner->mode == 8) {
        Handler handler(argument);
        Counted* result = 0;
        FUN_1411decc0(DAT_145a5c770, owner, reinterpret_cast<void**>(&result));
        handler.vtable->Run(&handler, &result);
        Counted* counted = result;
        if (counted && _InterlockedDecrement(&counted->refCount) == 0) {
            FUN_14249c4f0(counted);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, counted, false);
        }
    }
}





}   // namespace f4m_1408bd300
