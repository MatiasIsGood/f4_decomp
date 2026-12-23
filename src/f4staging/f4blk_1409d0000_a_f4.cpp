// src/f4staging/f4blk_1409d0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1409da6b0
namespace f4m_1409da6b0 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_1409d7800(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_1409d9800(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_1409da6b0(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_1409d7800(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_1409d9800(manager, &pair);
        }
    }
}
}   // namespace f4m_1409da6b0

// @f4 0x1409da740
namespace f4m_1409da740 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_1409d7940(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_1409d9530(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_1409da740(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_1409d7940(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_1409d9530(manager, &pair);
        }
    }
}
}   // namespace f4m_1409da740

// @f4 0x1409da7d0
namespace f4m_1409da7d0 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_1409d7c30(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_1409d9890(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_1409da7d0(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_1409d7c30(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_1409d9890(manager, &pair);
        }
    }
}
}   // namespace f4m_1409da7d0

// @f4 0x1409da860
namespace f4m_1409da860 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_1409d7f10(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_1409d95c0(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_1409da860(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_1409d7f10(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_1409d95c0(manager, &pair);
        }
    }
}
}   // namespace f4m_1409da860

// @f4 0x1409da8f0
namespace f4m_1409da8f0 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_1409d82c0(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_1409d99c0(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_1409da8f0(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_1409d82c0(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_1409d99c0(manager, &pair);
        }
    }
}
}   // namespace f4m_1409da8f0

// @f4 0x1409daa10
namespace f4m_1409daa10 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_1409d8600(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_1409d9400(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_1409daa10(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_1409d8600(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_1409d9400(manager, &pair);
        }
    }
}
}   // namespace f4m_1409daa10

// @f4 0x1409daaa0
namespace f4m_1409daaa0 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_1409d88f0(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_1409d96e0(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_1409daaa0(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_1409d88f0(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_1409d96e0(manager, &pair);
        }
    }
}
}   // namespace f4m_1409daaa0

// @f4 0x1409dab30
namespace f4m_1409dab30 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_1409d8a20(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_1409d9360(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_1409dab30(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_1409d8a20(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_1409d9360(manager, &pair);
        }
    }
}
}   // namespace f4m_1409dab30

// @f4 0x1409dabc0
namespace f4m_1409dabc0 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_1409d8b40(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_1409d9770(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_1409dabc0(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_1409d8b40(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_1409d9770(manager, &pair);
        }
    }
}
}   // namespace f4m_1409dabc0

// @f4 0x1409dac50
namespace f4m_1409dac50 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_1409d8ce0(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_1409d9650(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_1409dac50(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_1409d8ce0(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_1409d9650(manager, &pair);
        }
    }
}
}   // namespace f4m_1409dac50
