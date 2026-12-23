// src/f4staging/f4blk_140640000_0_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140640c60
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140640c60 {
#define BSTARRAY_SPECIAL_MEMBERS

class TESObjectREFR;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class BSPrecisionTimer {
public:
    static int64_t GetTimer();
};

class BSPrecisionTimeStamp {
public:
    BSPrecisionTimeStamp() { Reset(); }
    void Reset() { ticks = BSPrecisionTimer::GetTimer(); }
    int64_t ticks;
};

class BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocatorCore() : capacity(0), local(1) {}
    void Deallocate();
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        uint32_t inlineBodyID;
    };
};

class TriggerBodyArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    ~TriggerBodyArray() {
        if (local || heap) {
            Deallocate();
            size = 0;
        }
    }
};

namespace ActiveTriggers {
struct TrapTriggerInfo {
    RefHandle trigger;
    RefHandle ref;
    TriggerBodyArray bodies;
    BSPrecisionTimeStamp timestamp;

    TrapTriggerInfo(RefHandle trigger, RefHandle ref) : trigger(trigger), ref(ref) {
        timestamp.Reset();
    }
};

bool CompareTrapTriggerInfo(const TrapTriggerInfo&, const TrapTriggerInfo&);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* buffer() const { return static_cast<const T*>(data); }
};

template <class Key, class Compare, class Allocator, class T>
inline uint32_t Find(const BSTArray<T, Allocator>& array, const Key& key, uint32_t start, Compare& compare) {
    uint32_t found = UINT32_MAX;
    const uint32_t count = array.size;
    uint32_t i = start;
    if (i < count) {
        // Q14: Cache the entry buffer only for a nonempty search range.
        const T* entries = array.buffer();
        do {
            if (found != UINT32_MAX)
                break;
            if (compare(entries[i], key))
                found = i;
        } while (++i < count);
    }
    return found;
}

extern BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator> DAT_1459db860;

namespace ActiveTriggers {

// src: PC_PDB_2019 0x140640c60
bool IsRefInTrigger(RefHandle ahRef, RefHandle ahTrigger) {
    TrapTriggerInfo temp(ahTrigger, ahRef);
    return Find(DAT_1459db860, temp, 0, CompareTrapTriggerInfo) != UINT32_MAX;
}
}
}   // namespace f4m_140640c60
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140640db0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140640db0 {
#define BSTARRAY_SPECIAL_MEMBERS

extern uint32_t DAT_1438cce04;

class TESObjectREFR;

template <int OffsetBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(DAT_1438cce04) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}

    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
    bool operator==(const BSPointerHandle& other) const { return this->value == other.value; }
};

class BSPrecisionTimer {
public:
    static __int64 GetTimer();
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
};

template <int Bytes>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator()
    {
        capacity = 0;
        isLocal = 1;
    }
    void* QBuffer() { return isLocal ? inlineData : heapData; }

    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        void* heapData;
        char inlineData[Bytes];
    };
};

struct hknpBodyId;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    BSTArray(const BSTArray& other);
    ~BSTArray()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }
};

struct TrapInfo_140640db0 {
    typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Handle;

    TrapInfo_140640db0(const Handle& handle) : trigger(handle), time(BSPrecisionTimer::GetTimer())
    {
        time = BSPrecisionTimer::GetTimer();
    }

    Handle trigger;
    Handle reference;
    BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4> > bodies;
    __int64 time;
};

struct TrapInfoArray_140640db0 : BSTArrayHeapAllocator, BSTArrayBase {
    class iterator {
    public:
        iterator(TrapInfo_140640db0* ap) : p(ap) {}
        TrapInfo_140640db0& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& o) const { return p != o.p; }
        TrapInfo_140640db0* p;
    };
    iterator begin() { return iterator(size == 0 ? 0 : (TrapInfo_140640db0*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (TrapInfo_140640db0*)data + size); }
};

extern TrapInfoArray_140640db0 DAT_1459db860;

namespace ActiveTriggers {

// src: PC_PDB_2019 0x140640db0
unsigned int GetNumRefsInTrigger(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTrigger)
{
    unsigned int count = 0;
    TrapInfo_140640db0 temp(ahTrigger);
    TrapInfoArray_140640db0::iterator pIter = DAT_1459db860.begin();
    TrapInfoArray_140640db0::iterator pEnd = DAT_1459db860.end();
    for (; pIter != pEnd; ++pIter) {
        TrapInfo_140640db0 curInfo = *pIter;
        if (curInfo.trigger == temp.trigger)
            ++count;
    }
    return count;
}

}
}   // namespace f4m_140640db0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
