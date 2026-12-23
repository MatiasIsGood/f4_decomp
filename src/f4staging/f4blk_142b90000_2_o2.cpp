// src/f4staging/f4blk_142b90000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142b92290
namespace f4m_142b92290 {
struct HandleObject {
    virtual void Destroy();
    virtual void DeleteThis();

    long referenceState;

    void Release() {
        const uint32_t remaining = _InterlockedExchangeAdd(&referenceState, -1) - 1;
        if (!(remaining & 0x3ff)) {
            DeleteThis();
        }
    }
};

struct ObjectHandleSlot {
    HandleObject* object;
    uint32_t generation;
    uint32_t nextFreeSlot;
};

const int32_t HandleSlotCount = 1 << 21;
extern ObjectHandleSlot DAT_1438cd038[HandleSlotCount];

void FUN_142b92290() {
    int32_t index = HandleSlotCount - 1;
    ObjectHandleSlot* slot = DAT_1438cd038 + HandleSlotCount;
    do {
        HandleObject* object = (--slot)->object;
        if (object) {
            object->Release();
        }
    } while (--index >= 0);
}
}   // namespace f4m_142b92290

// @f4 0x142b92330
namespace f4m_142b92330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dbf60;
void FUN_1402d1cf0(void *object);

void FUN_142b92330() { FUN_1402d1cf0(&DAT_1459dbf60); }
}   // namespace f4m_142b92330

// @f4 0x142b92340
namespace f4m_142b92340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dbeb8;
void FUN_1402d1cf0(void *object);

void FUN_142b92340() { FUN_1402d1cf0(&DAT_1459dbeb8); }
}   // namespace f4m_142b92340

// @f4 0x142b92350
namespace f4m_142b92350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dbef0;
void FUN_1402d1cf0(void *object);

void FUN_142b92350() { FUN_1402d1cf0(&DAT_1459dbef0); }
}   // namespace f4m_142b92350

// @f4 0x142b92360
namespace f4m_142b92360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dc040;
void FUN_1402d1cf0(void *object);

void FUN_142b92360() { FUN_1402d1cf0(&DAT_1459dc040); }
}   // namespace f4m_142b92360

// @f4 0x142b92370
namespace f4m_142b92370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dc008;
void FUN_1402d1cf0(void *object);

void FUN_142b92370() { FUN_1402d1cf0(&DAT_1459dc008); }
}   // namespace f4m_142b92370

// @f4 0x142b92380
namespace f4m_142b92380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dbdd8;
void FUN_1402d1cf0(void *object);

void FUN_142b92380() { FUN_1402d1cf0(&DAT_1459dbdd8); }
}   // namespace f4m_142b92380

// @f4 0x142b92390
namespace f4m_142b92390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dbe10;
void FUN_1402d1cf0(void *object);

void FUN_142b92390() { FUN_1402d1cf0(&DAT_1459dbe10); }
}   // namespace f4m_142b92390

// @f4 0x142b923a0
namespace f4m_142b923a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dbda0;
void FUN_1402d1cf0(void *object);

void FUN_142b923a0() { FUN_1402d1cf0(&DAT_1459dbda0); }
}   // namespace f4m_142b923a0

// @f4 0x142b923b0
namespace f4m_142b923b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dbd68;
void FUN_1402d1cf0(void *object);

void FUN_142b923b0() { FUN_1402d1cf0(&DAT_1459dbd68); }
}   // namespace f4m_142b923b0

// @f4 0x142b923c0
namespace f4m_142b923c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dc270;
void FUN_1402d1cf0(void *object);

void FUN_142b923c0() { FUN_1402d1cf0(&DAT_1459dc270); }
}   // namespace f4m_142b923c0

// @f4 0x142b923d0
namespace f4m_142b923d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dbf98;
void FUN_1402d1cf0(void *object);

void FUN_142b923d0() { FUN_1402d1cf0(&DAT_1459dbf98); }
}   // namespace f4m_142b923d0

// @f4 0x142b923e0
namespace f4m_142b923e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dbba8;
void FUN_1402d1cf0(void *object);

void FUN_142b923e0() { FUN_1402d1cf0(&DAT_1459dbba8); }
}   // namespace f4m_142b923e0

// @f4 0x142b923f0
namespace f4m_142b923f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dc120;
void FUN_1402d1cf0(void *object);

void FUN_142b923f0() { FUN_1402d1cf0(&DAT_1459dc120); }
}   // namespace f4m_142b923f0

// @f4 0x142b92400
namespace f4m_142b92400 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dc0e8;
void FUN_1402d1cf0(void *object);

void FUN_142b92400() { FUN_1402d1cf0(&DAT_1459dc0e8); }
}   // namespace f4m_142b92400

// @f4 0x142b92410
namespace f4m_142b92410 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dc238;
void FUN_1402d1cf0(void *object);

void FUN_142b92410() { FUN_1402d1cf0(&DAT_1459dc238); }
}   // namespace f4m_142b92410

// @f4 0x142b92420
namespace f4m_142b92420 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dc078;
void FUN_1402d1cf0(void *object);

void FUN_142b92420() { FUN_1402d1cf0(&DAT_1459dc078); }
}   // namespace f4m_142b92420

// @f4 0x142b92430
namespace f4m_142b92430 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dc190;
void FUN_1402d1cf0(void *object);

void FUN_142b92430() { FUN_1402d1cf0(&DAT_1459dc190); }
}   // namespace f4m_142b92430

// @f4 0x142b92440
namespace f4m_142b92440 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dc200;
void FUN_1402d1cf0(void *object);

void FUN_142b92440() { FUN_1402d1cf0(&DAT_1459dc200); }
}   // namespace f4m_142b92440

// @f4 0x142b92450
namespace f4m_142b92450 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dc158;
void FUN_1402d1cf0(void *object);

void FUN_142b92450() { FUN_1402d1cf0(&DAT_1459dc158); }
}   // namespace f4m_142b92450

// @f4 0x142b92460
namespace f4m_142b92460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dc1c8;
void FUN_1402d1cf0(void *object);

void FUN_142b92460() { FUN_1402d1cf0(&DAT_1459dc1c8); }
}   // namespace f4m_142b92460

// @f4 0x142b92470
namespace f4m_142b92470 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dbe80;
void FUN_1402d1cf0(void *object);

void FUN_142b92470() { FUN_1402d1cf0(&DAT_1459dbe80); }
}   // namespace f4m_142b92470

// @f4 0x142b92480
namespace f4m_142b92480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dbe48;
void FUN_1402d1cf0(void *object);

void FUN_142b92480() { FUN_1402d1cf0(&DAT_1459dbe48); }
}   // namespace f4m_142b92480

// @f4 0x142b92490
namespace f4m_142b92490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dc0b0;
void FUN_1402d1cf0(void *object);

void FUN_142b92490() { FUN_1402d1cf0(&DAT_1459dc0b0); }
}   // namespace f4m_142b92490

// @f4 0x142b924a0
namespace f4m_142b924a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dbc18;
void FUN_1402d1cf0(void *object);

void FUN_142b924a0() { FUN_1402d1cf0(&DAT_1459dbc18); }
}   // namespace f4m_142b924a0

// @f4 0x142b924b0
namespace f4m_142b924b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dbcf8;
void FUN_1402d1cf0(void *object);

void FUN_142b924b0() { FUN_1402d1cf0(&DAT_1459dbcf8); }
}   // namespace f4m_142b924b0

// @f4 0x142b924c0
namespace f4m_142b924c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dbc50;
void FUN_1402d1cf0(void *object);

void FUN_142b924c0() { FUN_1402d1cf0(&DAT_1459dbc50); }
}   // namespace f4m_142b924c0

// @f4 0x142b924d0
namespace f4m_142b924d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dbc88;
void FUN_1402d1cf0(void *object);

void FUN_142b924d0() { FUN_1402d1cf0(&DAT_1459dbc88); }
}   // namespace f4m_142b924d0

// @f4 0x142b924e0
namespace f4m_142b924e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dbcc0;
void FUN_1402d1cf0(void *object);

void FUN_142b924e0() { FUN_1402d1cf0(&DAT_1459dbcc0); }
}   // namespace f4m_142b924e0

// @f4 0x142b924f0
namespace f4m_142b924f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dbd30;
void FUN_1402d1cf0(void *object);

void FUN_142b924f0() { FUN_1402d1cf0(&DAT_1459dbd30); }
}   // namespace f4m_142b924f0

// @f4 0x142b92500
namespace f4m_142b92500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dbf28;
void FUN_1402d1cf0(void *object);

void FUN_142b92500() { FUN_1402d1cf0(&DAT_1459dbf28); }
}   // namespace f4m_142b92500

// @f4 0x142b92510
namespace f4m_142b92510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dbfd0;
void FUN_1402d1cf0(void *object);

void FUN_142b92510() { FUN_1402d1cf0(&DAT_1459dbfd0); }
}   // namespace f4m_142b92510

// @f4 0x142b92520
namespace f4m_142b92520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dbbe0;
void FUN_1402d1cf0(void *object);

void FUN_142b92520() { FUN_1402d1cf0(&DAT_1459dbbe0); }
}   // namespace f4m_142b92520
