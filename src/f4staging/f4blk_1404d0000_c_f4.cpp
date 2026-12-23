// src/f4staging/f4blk_1404d0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x1404dc570
namespace f4m_1404dc570 {
struct Flagged_1404dc570 {
    uint8_t unk00[0x1a];
    uint8_t kind;              // +0x1a
    uint8_t unk1b[0x2cf - 0x1b];
    int8_t level;              // +0x2cf

    int32_t GetLevel() const { return level; }
};

struct Entry_1404dc570 {
    Flagged_1404dc570* owner;  // +0x00
    uint8_t unk08[0x20];
};

template <class T>
class Iter_1404dc570 {
public:
    explicit Iter_1404dc570(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
    Iter_1404dc570& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const Iter_1404dc570& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

struct EntryArray_1404dc570 {
    Iter_1404dc570<Entry_1404dc570> begin()
    {
        Entry_1404dc570* first = 0;
        if (size) {
            first = data;
        }
        return Iter_1404dc570<Entry_1404dc570>(first);
    }
    Iter_1404dc570<Entry_1404dc570> end()
    {
        Entry_1404dc570* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return Iter_1404dc570<Entry_1404dc570>(last);
    }

    Entry_1404dc570* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;             // +0x10
};

struct Functor_1404dc570 {
    uint32_t operator()(Entry_1404dc570& a_entry) const
    {
        float*& out = *value;
        float v;
        switch (a_entry.owner->GetLevel()) {
        case 5:
        case 6:
        case 7:
            v = 1.0f;
            break;
        default:
            v = 0.0f;
            break;
        }
        *out = v;
        return !(v > 0.0f);
    }
    float** value;
};

class AIProcess {
public:
    BSSpinLock* FUN_140e7ace0();
    EntryArray_1404dc570* FUN_140e7ad00();
    uint32_t FUN_1404dc570(uint8_t a_kind, const Functor_1404dc570& a_functor);
};

// AIProcess::ForEachEquippedItem<lambda> in the 2019 build's symbols (a lambda instantiation has no name to give
// it here). Runs the functor on every equipped item of that form type until it says stop, under the process lock;
// the functor writes 1.0 when the item's owner is at level 5-7 (else 0.0) and stops at the first 1.0.
uint32_t AIProcess::FUN_1404dc570(uint8_t a_kind, const Functor_1404dc570& a_functor)
{
    BSAutoLock<BSSpinLock> guard(FUN_140e7ace0());
    EntryArray_1404dc570* entries = FUN_140e7ad00();
    uint32_t result;
    if (entries) {
        result = 1;
        for (Entry_1404dc570& entry : *entries) {
            if (entry.owner->kind == a_kind) {
                result = a_functor(entry);
            } else {
                result = 1;
            }
            if (result != 1) {
                break;
            }
        }
    } else {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1404dc570

// @f4 0x1404dcbe0
namespace f4m_1404dcbe0 {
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
void FUN_1404dc2e0(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_1404dc4a0(Manager* manager, Pair* pair);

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
void FUN_1404dcbe0(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_1404dc2e0(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_1404dc4a0(manager, &pair);
        }
    }
}
}   // namespace f4m_1404dcbe0
