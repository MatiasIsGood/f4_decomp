// src/f4staging/f4blk_140bd0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140bd00a0
namespace f4m_140bd00a0 {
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
void FUN_140bcf890(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_140bcffb0(Manager* manager, Pair* pair);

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
void FUN_140bd00a0(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_140bcf890(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_140bcffb0(manager, &pair);
        }
    }
}
}   // namespace f4m_140bd00a0

// @f4 0x140bd0130
namespace f4m_140bd0130 {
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
void FUN_140bcfb90(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_140bcfef0(Manager* manager, Pair* pair);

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
void FUN_140bd0130(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_140bcfb90(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_140bcfef0(manager, &pair);
        }
    }
}
}   // namespace f4m_140bd0130

// @f4 0x140bd0310
namespace f4m_140bd0310 {
struct HoldLock;
struct HoldNode;
struct HoldArgs
{
    void*     owner;
    HoldNode* node;
    uint8_t*  flag;
};

void FUN_141b10930(HoldLock* lock);
void FUN_141b10bf0(HoldLock* lock);
HoldNode* FUN_140080680(void* pool, uint8_t size);
void FUN_140bcfad0(void* dest, HoldArgs* args);

struct HoldNode
{
    uint8_t unk00[0x18];
    uint8_t body;
};

struct HoldGuard
{
    HoldLock* l;
    HoldGuard(HoldLock* p) : l(p) { FUN_141b10930(p); }
    ~HoldGuard() { if (l) FUN_141b10bf0(l); }
};

struct HoldHolder
{
    uint8_t unk00[8];
    uint8_t pool;
    uint8_t unk09[0x17];
    uint8_t lock;

    void FUN_140bd0310(void* arg);
};

void HoldHolder::FUN_140bd0310(void* arg)
{
    HoldNode* node;
    {
        HoldGuard guard(reinterpret_cast<HoldLock*>(&lock));
        node = FUN_140080680(&pool, 0x50);
    }
    if (node)
    {
        uint8_t flag = 1;
        HoldArgs args;
        args.owner = arg;
        args.node = node;
        args.flag = &flag;
        FUN_140bcfad0(&node->body, &args);
    }
}
}   // namespace f4m_140bd0310
