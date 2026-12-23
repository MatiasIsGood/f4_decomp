// src/f4staging/f4blk_1403e0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"

// @f4 0x1403e8980
namespace f4m_1403e8980 {
class TESObjectREFR;

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class H>
class BSPointerHandle {
public:
    uint32_t value;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

template <class T>
struct BSTScatterTableDefaultHashPolicy {};

struct BSTScatterTableDefaultKVStorage {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableBase {
protected:
    ~BSTScatterTableBase();
};

typedef BSTScatterTableBase<
    BSTScatterTableTraits<
        RefHandle,
        uint32_t,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<RefHandle>,
        BSTScatterTableHeapAllocator<
            BSTScatterTableEntry<RefHandle, uint32_t, BSTScatterTableDefaultKVStorage>
        >,
        8
    >
> MapBase;

struct Map : public MapBase {
    ~Map() {}
};

extern "C" void FUN_1403e8550(void*, bool);
extern "C" void FUN_141b11250(void*);
extern "C" void FUN_141b10fc0(void*);

extern uint64_t DAT_1459d6e70;

struct ArrWrap {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    ~ArrWrap() {
        FUN_1403e8550(this, true);
        FUN_141b10fc0(&base);
        FUN_141b11250(&alloc);
    }
};

struct SingletonBase {
    ~SingletonBase() {
        DAT_1459d6e70 = 0;
    }
};

struct RefTracker2 : public SingletonBase {
    uint64_t pad00;
    ArrWrap arr;
    uint8_t pad20[8];
    Map map;

    ~RefTracker2();
};

RefTracker2::~RefTracker2() {}
}   // namespace f4m_1403e8980
