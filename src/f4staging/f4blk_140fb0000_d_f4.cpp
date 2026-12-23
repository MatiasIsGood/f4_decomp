// src/f4staging/f4blk_140fb0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140fbd310
namespace f4m_140fbd310 {
// The handle-counted part of a reference.  src: modding community (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    uint8_t unk08[0x18];
    BSHandleRefObject handleRef;
};

struct RefHolder {
    RefHolder() : object(0) {}
    ~RefHolder() {
        if (object) {
            object->handleRef.DecRef();
        }
    }

    TESObjectREFR* object;
};

void FUN_140023870(const uint32_t* handle, RefHolder* result);

extern float DAT_14372a8d8;

struct ProjectileSource {
    uint8_t unk000[0x118];
    uint32_t targetHandle;
    uint8_t unk11c[0xc];
    float range;
};

struct RangeCheck {
    RangeCheck(ProjectileSource* source);

    TESObjectREFR* target;
    ProjectileSource* source;
    float range;
    float rangeSquared;
};

RangeCheck::RangeCheck(ProjectileSource* owner) : target(0), source(owner), rangeSquared(0.0f) {
    if (owner) {
        range = DAT_14372a8d8 * owner->range;
        rangeSquared = range * range;
        uint32_t handle = owner->targetHandle;
        RefHolder found;
        FUN_140023870(&handle, &found);
        target = found.object;
    }
}
}   // namespace f4m_140fbd310
