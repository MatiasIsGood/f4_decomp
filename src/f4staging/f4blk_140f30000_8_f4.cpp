// src/f4staging/f4blk_140f30000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>

// @f4 0x140f382b0
namespace f4m_140f382b0 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3 operator-(const NiPoint3& other) const {
        NiPoint3 delta = {x - other.x, y - other.y, z - other.z};
        return delta;
    }
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
    void operator+=(const NiPoint3& delta) {
        x += delta.x;
        y += delta.y;
        z += delta.z;
    }
};

class BSReadWriteLock {
public:
    void UnlockWrite();
    uint32_t writer, state;
};
void FUN_141b109b0(BSReadWriteLock*);
struct WriteGuard {
    BSReadWriteLock* lock;
    WriteGuard(BSReadWriteLock& value) : lock(&value) { FUN_141b109b0(lock); }
    ~WriteGuard() { if (lock) lock->UnlockWrite(); }
};

struct RotationState {
    char header[0x20];
    NiPoint3 current;
    char interpolationState[0x10];
    float duration;
    char state[0x10];
    BSReadWriteLock lock;
    NiPoint3 target;
};
void FUN_140f38170(RotationState*, const NiPoint3&);

inline float WrapAngle(float angle) {
    const float pi = 3.14159265358979323846f;
    const float minimum = -pi;
    if (angle > pi)
        return fmodf(angle - minimum, 2.0f * pi) - pi;
    if (!(angle >= minimum))
        return fmodf(angle - minimum, 2.0f * pi) + pi;
    return angle;
}

// src: reasoned from wrapping each Euler angle delta and storing the interpolation target.
void SetRotationTarget(RotationState& rotation, const NiPoint3& requested, float duration) {
    WriteGuard guard(rotation.lock);
    if (!(duration >= 0.01f)) {
        FUN_140f38170(&rotation, requested);
        return;
    }

    NiPoint3 delta = requested - rotation.current;
    delta.x = WrapAngle(delta.x);
    delta.y = WrapAngle(delta.y);
    delta.z = WrapAngle(delta.z);
    rotation.target = rotation.current;
    rotation.target += delta;
    rotation.duration = duration;
}
}   // namespace f4m_140f382b0

// @f4 0x140f384c0
namespace f4m_140f384c0 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void FUN_141b109b0(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        FUN_141b109b0(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

extern float DAT_142c4b198;

struct Target_140f384c0 {
    uint8_t unk00[0x2c];
    float unk2c;
    uint8_t unk30[0x10];
    float unk40;
    uint8_t unk44[0x0c];
    BSReadWriteLock lock;
    uint8_t unk58[0x0c];
    float unk64;

    void Fn(float a1, float a2);
};

void Target_140f384c0::Fn(float a1, float a2) {
    AutoWriteLock guard(&lock);
    if (!(a2 >= DAT_142c4b198)) {
        AutoWriteLock guard2(&lock);
        unk40 = 0.0f;
        unk2c = a1;
        unk64 = a1;
    } else {
        unk64 = a1;
        unk40 = a2;
    }
}
}   // namespace f4m_140f384c0
