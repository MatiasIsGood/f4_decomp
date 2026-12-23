// src/f4staging/f4blk_140df0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <cstdint>

// @f4 0x140dfb4f0
namespace f4m_140dfb4f0 {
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

struct SmallArr_dfb4f0 {
    uint32_t capacity;
    uint32_t unk04;
    union {
        void** ptr;
        void* inlineBuf[1];
    };
    uint32_t size;

    void** Data() { return (capacity & 0x80000000) ? inlineBuf : ptr; }
};

struct Obj_140dfb4f0 {
    uint8_t unk00[0x40];
    SmallArr_dfb4f0 arr40;
    uint8_t unk54[0x70];
    BSSpinLock lock_c8;

    void TargetFunc(float** valPtr);
};

extern "C" void* DAT_1458d5390;

extern "C" bool FUN_141626a10(void* graph, void* name, float val);

void Obj_140dfb4f0::TargetFunc(float** valPtr) {
    MemTagGuard tag(0x73);
    LockGuard guard(&lock_c8);
    for (uint32_t i = 0; i < arr40.size; ++i) {
        void* graph = arr40.Data()[i];
        if (graph) {
            FUN_141626a10(graph, &DAT_1458d5390, **valPtr);
        }
    }
}
}   // namespace f4m_140dfb4f0
