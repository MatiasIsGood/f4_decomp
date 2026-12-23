// src/f4staging/f4blk_140ac0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140acfd70
namespace f4m_140acfd70 {
class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& a_other);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& a_other);

    const char* data;
};

struct AutoLoadDoorRolloverData {
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    uint32_t id;
    BSFixedStringCS name;
};

template <class T>
class BSTOptional {
public:
    T& Value() { return *reinterpret_cast<T*>(storage); }
    const T& Value() const { return *reinterpret_cast<const T*>(storage); }

    BSTOptional& operator=(const BSTOptional& a_other)
    {
        if (&a_other != this) {
            if (a_other.hasValue) {
                if (hasValue) {
                    Value() = a_other.Value();
                } else {
                    new (storage) T(a_other.Value());
                    hasValue = true;
                }
            } else if (hasValue) {
                Value().~T();
                hasValue = false;
            }
        }
        return *this;
    }

    uint64_t storage[sizeof(T) / 8];
    bool hasValue;
};

struct AutoLoadDoorRolloverEvent;

template <class E>
class BSTValueEventSink {
    void OnEventReceived(const BSTOptional<AutoLoadDoorRolloverData>& arRHS);

public:
    uint64_t unk00;
    BSTOptional<AutoLoadDoorRolloverData> value;   // +0x08
    bool changed;                                       // +0x20
    uint8_t pad21[7];
    BSSpinLock lock;                                    // +0x28
};

// src: PC_PDB_2019 0x140acfd70
// Stores the received optional value and marks it changed, under the lock.
template <>
void BSTValueEventSink<AutoLoadDoorRolloverEvent>::OnEventReceived(const BSTOptional<AutoLoadDoorRolloverData>& arRHS)
{
    BSAutoLock<BSSpinLock> guard(lock);
    value = arRHS;
    changed = true;
}
}   // namespace f4m_140acfd70
