// src/f4staging/f4blk_1409c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x1409c01e0
namespace f4m_1409c01e0 {
struct Block64 {
    uint64_t q0, q1, q2, q3, q4, q5, q6, q7;
};
struct Block128 {
    Block64 b0, b1;
};

struct Vec2 {
    float x, y;
};

struct ArrHeader {
    uint32_t f0, f4, f8;
    Vec2 items[1];
};

struct Sub {
    Block64 f00;
    uint64_t f40, f48, f50;
    ArrHeader* m58;
};

struct Obj {
    Block128 f000, f080;
    uint64_t f100, f108, f110, f118, f120, f128, f130;
    Sub* m138;
};

extern uint32_t DAT_145a5d3a0;
extern uint32_t DAT_145a5d3a4;
extern uint32_t DAT_145a5d3b0[30];
extern BSSpinLock DAT_145a5d568;
extern void* DAT_145a5d570[30];
extern Obj* DAT_145a5d660[30];
extern uint32_t DAT_146721cc4;
extern "C" void FUN_1409bf5f0(uint32_t a, uint32_t b);
extern "C" void FUN_1409bf7d0(uint32_t a);

void cand_1409c01e0(uint32_t* arg1, Vec2* out) {
    DAT_145a5d568.Lock();
    for (uint32_t i = 0; i < DAT_145a5d3a0; ++i) {
        if (DAT_145a5d3b0[i] == *arg1) {
            if (out) {
                Sub* sub = DAT_145a5d660[i]->m138;
                if (sub) {
                    Vec2 v = sub->m58->items[DAT_146721cc4];
                    out->x = v.x;
                    out->y = v.y;
                }
            }
            if (DAT_145a5d570[i] == nullptr) {
                FUN_1409bf5f0(i, DAT_145a5d3a0 - 1);
            } else {
                FUN_1409bf5f0(i, DAT_145a5d3a4 - 1);
                if (DAT_145a5d3a4 != DAT_145a5d3a0) {
                    FUN_1409bf5f0(DAT_145a5d3a4 - 1, DAT_145a5d3a0 - 1);
                }
                --DAT_145a5d3a4;
            }
            FUN_1409bf7d0(DAT_145a5d3a0 - 1);
            --DAT_145a5d3a0;
            i = DAT_145a5d3a0;
        }
    }
    *arg1 = 0xffffffffu;
    DAT_145a5d568.Unlock();
}
}   // namespace f4m_1409c01e0

// @f4 0x1409c0360
namespace f4m_1409c0360 {
extern BSSpinLock DAT_145a5d568;
extern uint32_t DAT_145a5d3a0;
extern uint32_t DAT_145a5d3b0[];
extern float DAT_145a5d430[];
extern uint16_t DAT_145a5d4a8[];

void FUN_1409c0360(uint32_t key, float val) {
    DAT_145a5d568.Lock();
    uint32_t n = DAT_145a5d3a0;
    for (uint32_t i = 0; i < n; ++i) {
        if (DAT_145a5d3b0[i] == key) {
            DAT_145a5d430[i] = val;
            DAT_145a5d4a8[i] = 16;
            i = n;
        }
    }
    DAT_145a5d568.Unlock();
}
}   // namespace f4m_1409c0360

// @f4 0x1409c0af0
namespace f4m_1409c0af0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// Locks a spin lock for the scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            FUN_1400244d0(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock DAT_145a5d568;
extern uint32_t DAT_145a5d3a0;
extern uint32_t DAT_145a5d3b0[];
extern uint16_t DAT_145a5d4a8[];

// Marks the registered entry for id with flag 0x100.
void FUN_1409c0af0(uint32_t id) {
    BSAutoLock guard(&DAT_145a5d568);
    uint32_t count = DAT_145a5d3a0;
    for (uint32_t i = 0; i < count; ++i) {
        if (DAT_145a5d3b0[i] == id) {
            DAT_145a5d4a8[i] |= 0x100;
            i = count;
        }
    }
}
}   // namespace f4m_1409c0af0

// @f4 0x1409c0b80
namespace f4m_1409c0b80 {
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t flag);
extern "C" uint32_t DAT_145a5d3a0;
extern "C" volatile long DAT_145a5d568;
extern "C" volatile long DAT_145a5d56c;
extern "C" uint8_t DAT_140000000;

extern "C" void FUN_1409c0b80(uint32_t id)
{
    FUN_1400244d0(reinterpret_cast<BSSpinLock*>(const_cast<long*>(&DAT_145a5d568)), 0);
    uint32_t count = DAT_145a5d3a0;
    uint32_t i = 0;
    if (count != 0) {
        uint8_t* base = &DAT_140000000;
        do {
            if (*reinterpret_cast<uint32_t*>(base + 0x5a5d3b0 + static_cast<uint64_t>(i) * 4) == id) {
                *reinterpret_cast<uint16_t*>(base + 0x5a5d4a8 + static_cast<uint64_t>(i) * 2) &= 0xfeff;
                i = count;
            }
            ++i;
        } while (i < count);
    }
    long lockCount = DAT_145a5d56c;
    if (lockCount - 1 == 0) {
        DAT_145a5d568 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145a5d56c, 0, lockCount);
    } else {
        _InterlockedDecrement(&DAT_145a5d56c);
    }
}
}   // namespace f4m_1409c0b80

// @f4 0x1409c0c30
namespace f4m_1409c0c30 {
// src: reasoned (refcounted smart-pointer swap at 0x1409c0c30)
class RefObject {
public:
    virtual void Unknown0();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) DeleteThis();
    }

    long refCount;
};

class SmartPointer {
public:
    SmartPointer& operator=(const SmartPointer& rhs) {
        RefObject* old = object;
        RefObject* value = rhs.object;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    SmartPointer& operator=(RefObject* rhs) {
        RefObject* old = object;
        RefObject* value = rhs;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }

    RefObject* object;
};

class Holder {
public:
    SmartPointer pointer;
};

void FUN_1409c0c30(Holder* self, SmartPointer* other) {
    RefObject* temp = other->object;
    if (temp) temp->IncRefCount();

    *other = self->pointer;
    self->pointer = temp;

    if (temp) temp->DecRefCount();
}
}   // namespace f4m_1409c0c30

// @f4 0x1409c0cc0
namespace f4m_1409c0cc0 {
// src: reasoned (refcounted smart-pointer swap at 0x1409c0c30)
class RefObject {
public:
    virtual void Unknown0();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) DeleteThis();
    }

    long refCount;
};

class SmartPointer {
public:
    SmartPointer& operator=(const SmartPointer& rhs) {
        RefObject* old = object;
        RefObject* value = rhs.object;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    SmartPointer& operator=(RefObject* rhs) {
        RefObject* old = object;
        RefObject* value = rhs;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }

    RefObject* object;
};

class Holder {
public:
    SmartPointer pointer;
};

void FUN_1409c0cc0(Holder* self, SmartPointer* other) {
    RefObject* temp = other->object;
    if (temp) temp->IncRefCount();

    *other = self->pointer;
    self->pointer = temp;

    if (temp) temp->DecRefCount();
}
}   // namespace f4m_1409c0cc0

// @f4 0x1409c0d50
namespace f4m_1409c0d50 {
// src: reasoned (refcounted smart-pointer swap at 0x1409c0c30)
class RefObject {
public:
    virtual void Unknown0();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) DeleteThis();
    }

    long refCount;
};

class SmartPointer {
public:
    SmartPointer& operator=(const SmartPointer& rhs) {
        RefObject* old = object;
        RefObject* value = rhs.object;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    SmartPointer& operator=(RefObject* rhs) {
        RefObject* old = object;
        RefObject* value = rhs;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }

    RefObject* object;
};

class Holder {
public:
    SmartPointer pointer;
};

void FUN_1409c0d50(Holder* self, SmartPointer* other) {
    RefObject* temp = other->object;
    if (temp) temp->IncRefCount();

    *other = self->pointer;
    self->pointer = temp;

    if (temp) temp->DecRefCount();
}
}   // namespace f4m_1409c0d50

// @f4 0x1409c0de0
namespace f4m_1409c0de0 {
// src: reasoned (refcounted smart-pointer swap at 0x1409c0c30)
class RefObject {
public:
    virtual void Unknown0();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) DeleteThis();
    }

    long refCount;
};

class SmartPointer {
public:
    SmartPointer& operator=(const SmartPointer& rhs) {
        RefObject* old = object;
        RefObject* value = rhs.object;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    SmartPointer& operator=(RefObject* rhs) {
        RefObject* old = object;
        RefObject* value = rhs;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }

    RefObject* object;
};

class Holder {
public:
    SmartPointer pointer;
};

void FUN_1409c0de0(Holder* self, SmartPointer* other) {
    RefObject* temp = other->object;
    if (temp) temp->IncRefCount();

    *other = self->pointer;
    self->pointer = temp;

    if (temp) temp->DecRefCount();
}
}   // namespace f4m_1409c0de0
