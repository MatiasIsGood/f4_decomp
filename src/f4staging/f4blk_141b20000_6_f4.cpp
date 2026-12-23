// src/f4staging/f4blk_141b20000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x141b26070
namespace f4m_141b26070 {
struct RumbleEntry_141b26070 {
    float intensity;
    float time;
};

struct RumbleArr_141b26070 : public BSTArrayHeapAllocator, public BSTArrayBase {
    RumbleEntry_141b26070* Elements() const {
        return reinterpret_cast<RumbleEntry_141b26070*>(data);
    }
};

extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" BSSpinLock DAT_145b5be50;
extern "C" RumbleArr_141b26070 DAT_145b5bdc0;
extern "C" RumbleArr_141b26070 DAT_145b5bdd8;

struct AutoMemContext_141b26070 {
    explicit AutoMemContext_141b26070(uint32_t id) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = id;
    }
    ~AutoMemContext_141b26070() {
        DAT_146a8c9c0 = prev;
    }
    uint32_t prev;
};

namespace Rumble {
enum RUMBLE_TYPE {
    RUMBLE_LEFT = 0,
    RUMBLE_RIGHT = 1
};

// src: PC_PDB_2019 0x141b26070
void AddDiscreteRumble(RUMBLE_TYPE aeType, float afIntensity, float afTime) {
    AutoMemContext_141b26070 ctx(0x56);
    DAT_145b5be50.Lock();
    RumbleEntry_141b26070 dtemp;
    dtemp.time = afTime;
    dtemp.intensity = afIntensity;
    if (aeType == RUMBLE_RIGHT) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_145b5bdd8);
        uint32_t idx = DAT_145b5bdd8.AddUninitialized(functor, DAT_145b5bdd8.capacity, sizeof(RumbleEntry_141b26070));
        if (idx != 0xffffffffu) {
            RumbleEntry_141b26070* slot = &DAT_145b5bdd8.Elements()[idx];
            if (slot) {
                *slot = dtemp;
            }
        }
    } else {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_145b5bdc0);
        uint32_t idx = DAT_145b5bdc0.AddUninitialized(functor, DAT_145b5bdc0.capacity, sizeof(RumbleEntry_141b26070));
        if (idx != 0xffffffffu) {
            RumbleEntry_141b26070* slot = &DAT_145b5bdc0.Elements()[idx];
            if (slot) {
                *slot = dtemp;
            }
        }
    }
    DAT_145b5be50.Unlock();
}
}
}   // namespace f4m_141b26070

// @f4 0x141b26390
namespace f4m_141b26390 {
class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase {
public:
    explicit BSTArrayIterator(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    BSTArrayIterator& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

template <class T>
struct Array_141b26390 {
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(!size ? 0 : data); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(!size ? 0 : data + size); }

    T* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

struct Entry_141b26390 {
    float value;
    uint32_t key;     // +0x04
};

extern BSSpinLock DAT_145b5be50;
extern Array_141b26390<Entry_141b26390> DAT_145b5be08;
extern Array_141b26390<Entry_141b26390> DAT_145b5bdf0;

namespace Rumble { void ModifyContinuous(unsigned int auiKey, float afIntensity); }

// src: PC_PDB_2019 0x141b26390
// Sets the intensity of the continuous rumble with that key, in whichever list holds it, under the rumble lock.
void Rumble::ModifyContinuous(unsigned int auiKey, float afIntensity)
{
    BSAutoLock<BSSpinLock> guard(DAT_145b5be50);
    for (Entry_141b26390& entry : DAT_145b5be08) {
        if (entry.key == auiKey) {
            entry.value = afIntensity;
            return;
        }
    }
    for (Entry_141b26390& entry : DAT_145b5bdf0) {
        if (entry.key == auiKey) {
            entry.value = afIntensity;
            return;
        }
    }
}
}   // namespace f4m_141b26390
