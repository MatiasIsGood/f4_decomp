// src/f4staging/f4blk_1405b0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1405bc9f0
namespace f4m_1405bc9f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// The pending model data (+0x1B8): its node at +0xA0.
struct C9F0Model {
    char unk00[0xA0];   // 00
    void* node;         // A0
};

// The object being updated.
struct C9F0Object {
    char unk000[0x68];          // 000
    char part68[0x08];          // 068
    uint8_t unk70;              // 070
    char unk071[0x107];         // 071
    char part178[0x40];         // 178
    C9F0Model* model;           // 1B8
    char unk1C0[0x88];          // 1C0
    void* cache;                // 248
    char unk250[0x18];          // 250
    C9F0Model* pendingModel;    // 268
    char unk270[0x14];          // 270
    float scaleA;               // 284
    float scaleB;               // 288
};

// The change record: the old flags at +0x40 and the new flags at +0x44.
struct C9F0Changes {
    char unk00[0x40];       // 00
    uint32_t oldFlags;      // 40
    uint32_t newFlags;      // 44
};

struct C9F0DataHandler;

extern C9F0DataHandler* DAT_1458cf080;  // the data handler

void FUN_1405a2b80(C9F0Object* object, C9F0Changes* changes);      // applies the base changes
void FUN_1405c0390(C9F0Object* object, void* unk1, void* unk2);     // rebuilds the model
void FUN_140138410(void* part, void* node);                         // attaches a node
void FUN_1405b43e0(C9F0Object* object);                             // rebuilds the first part
void FUN_1405b97c0(C9F0Object* object);                             // rebuilds the second part
void FUN_140149720(void* part, uint32_t unk1, bool enable, bool unk2);  // updates the +0x68 part
void FUN_1405a2b90(C9F0Object* object, uint32_t changed);           // reports what changed
void FUN_1405c6a90(C9F0DataHandler* handler, uint32_t event, C9F0Object** object);  // sends an event

// Whether a bit is set.
inline bool C9F0Bit(uint32_t value, int bit)
{
    return (value >> bit) & 1;
}

// Whether a flag bit has just been set.
inline bool C9F0Became(const C9F0Changes* changes, int bit)
{
    return C9F0Bit(changes->newFlags, bit) && !C9F0Bit(changes->oldFlags, bit);
}

// src: reasoned name (applies flag changes to an object; the real name is not known yet).
// Applies the base changes, then for each newly set flag: bit 25 swaps in the pending model, bit 11 drops the cache
// and rebuilds two parts, bit 24 updates the +0x68 part. Zero scales become one. What changed is reported, and flags
// 11, 14 or 24 in the old set send event 0x2D.
void FUN_1405bc9f0(C9F0Object* object, C9F0Changes* changes)
{
    FUN_1405a2b80(object, changes);
    uint8_t changed = 0;
    if (C9F0Became(changes, 25) && object->pendingModel) {
        object->model = object->pendingModel;
        object->pendingModel = NULL;
        FUN_1405c0390(object, NULL, NULL);
        changed = 0x3B;
        FUN_140138410(object->part178, object->model->node);
    }
    if (0.0f == object->scaleA) {
        object->scaleA = 1.0f;
    }
    if (0.0f == object->scaleB) {
        object->scaleB = 1.0f;
    }
    if (C9F0Became(changes, 11)) {
        void* cache = object->cache;
        if (cache) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(cache, false);
            object->cache = NULL;
        }
        changed |= 8;
        FUN_1405b43e0(object);
        FUN_1405b97c0(object);
    }
    if (C9F0Became(changes, 24)) {
        FUN_140149720(object->part68, 1, (~object->unk70) & 1, true);
        changed |= 0x3B;
    }
    if (changed) {
        FUN_1405a2b90(object, changed);
    }
    if (changes->oldFlags & 0x1004800) {
        C9F0Object* sent = object;
        FUN_1405c6a90(DAT_1458cf080, 0x2D, &sent);
    }
}
}   // namespace f4m_1405bc9f0
