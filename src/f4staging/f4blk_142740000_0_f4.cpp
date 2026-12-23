// src/f4staging/f4blk_142740000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <cstdint>

// @f4 0x142740d60
namespace f4m_142740d60 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemTagGuard {
    uint32_t oldTag;
    explicit MemTagGuard(uint32_t tag) : oldTag(DAT_146a8c9c0) { DAT_146a8c9c0 = tag; }
    ~MemTagGuard() { DAT_146a8c9c0 = oldTag; }
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Obj_142740d60 {
    uint8_t unk00[0xbe80];
    BSSpinLock lock_be80;
    uint64_t u_be88;
    uint64_t u_be90;

    bool TargetFunc(float budget);
};

extern "C" void* DAT_142ebe538;

extern "C" bool FUN_142755d40(float budget, uint64_t*, uint64_t*, uint32_t*, void*, Obj_142740d60*);

bool Obj_142740d60::TargetFunc(float budget) {
    MemTagGuard tag(0x14);
    LockGuard guard(&lock_be80);
    uint32_t dummy;
    return FUN_142755d40(budget, &u_be90, &u_be88, &dummy, &DAT_142ebe538, this);
}
}   // namespace f4m_142740d60

// @f4 0x142740e30
namespace f4m_142740e30 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemTagGuard {
    uint32_t oldTag;
    explicit MemTagGuard(uint32_t tag) : oldTag(DAT_146a8c9c0) { DAT_146a8c9c0 = tag; }
    ~MemTagGuard() { DAT_146a8c9c0 = oldTag; }
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Obj_142740e30 {
    uint8_t unk00[0xbe58];
    BSSpinLock lock_be58;
    uint64_t u_be60;
    uint64_t u_be68;

    bool TargetFunc(float budget);
};

extern "C" void* DAT_14307e814;

extern "C" bool FUN_1427560b0(float budget, uint64_t*, uint64_t*, uint32_t*, void*, Obj_142740e30*);

bool Obj_142740e30::TargetFunc(float budget) {
    MemTagGuard tag(0x14);
    LockGuard guard(&lock_be58);
    uint32_t dummy;
    return FUN_1427560b0(budget, &u_be68, &u_be60, &dummy, &DAT_14307e814, this);
}
}   // namespace f4m_142740e30

// @f4 0x142740f00
namespace f4m_142740f00 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemTagGuard {
    uint32_t oldTag;
    explicit MemTagGuard(uint32_t tag) : oldTag(DAT_146a8c9c0) { DAT_146a8c9c0 = tag; }
    ~MemTagGuard() { DAT_146a8c9c0 = oldTag; }
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Obj_142740f00 {
    uint8_t unk00[0xbdf8];
    BSSpinLock lock_bdf8;
    uint8_t unk_be00[0x30];
    uint64_t u_be30;
    uint64_t unk_be38;
    uint64_t u_be40;
    uint64_t unk_be48;
    uint32_t u_be50;

    bool TargetFunc(float budget, uint32_t* outCount);
};

extern "C" void* DAT_142ca5e14;

extern "C" bool FUN_142755ee0(float budget, uint64_t*, uint64_t*, uint32_t*, void*, Obj_142740f00*);

bool Obj_142740f00::TargetFunc(float budget, uint32_t* outCount) {
    MemTagGuard tag(0x14);
    LockGuard guard(&lock_bdf8);
    *outCount = u_be50;
    uint32_t dummy;
    return FUN_142755ee0(budget, &u_be40, &u_be30, &dummy, &DAT_142ca5e14, this);
}
}   // namespace f4m_142740f00
