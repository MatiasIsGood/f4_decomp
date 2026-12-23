// src/f4staging/f4blk_140040000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14004c2f0
namespace f4m_14004c2f0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The level span below the highest level that still counts as epic.
extern uint32_t DAT_1436ce100;

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pAllocator(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    void* pAllocator;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14004c2f0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, const Unknown14004c2f0Functor& functor, uint32_t count, uint32_t itemSize);

// A random number in [aiMin, aiMax).  src: f4decomp_symbols.json
namespace BSRandom {
int Int(int aiMin, int aiMax);
}

// A position in an index array.
class Unknown14004c2f0Iterator {
public:
    explicit Unknown14004c2f0Iterator(const uint32_t* item) : item(item) {}
    const uint32_t& operator*() const { return *item; }
    Unknown14004c2f0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown14004c2f0Iterator& other) const { return item != other.item; }

    const uint32_t* item;
};

// A BSTArray of indices on the scrap heap.  src: PC_PDB_2019 (BSScrapArray)
class Unknown14004c2f0Array {
public:
    explicit Unknown14004c2f0Array(uint32_t reserve)
    {
        FUN_141b10d00(&base);
        Unknown14004c2f0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, reserve, sizeof(uint32_t));
    }
    ~Unknown14004c2f0Array()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    const uint32_t* Data() const { return static_cast<const uint32_t*>(allocator.data); }
    const uint32_t& operator[](uint32_t auiIndex) const { return Data()[auiIndex]; }

    Unknown14004c2f0Iterator begin() const
    {
        const uint32_t* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return Unknown14004c2f0Iterator(first);
    }
    Unknown14004c2f0Iterator end() const
    {
        const uint32_t* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown14004c2f0Iterator(last);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The settings the pick reads.
struct Unknown14004c2f0Settings {
    uint32_t unk00;
    uint16_t unk04;
    bool bPreferEpic;
};

// One entry of the table the indices point into.
struct Unknown14004c2f0Entry {
    void* pObject;
    uint8_t ucLevel;
};

// The table the indices point into.
struct Unknown14004c2f0Table {
    Unknown14004c2f0Entry* pEntries;
};

// The captures of the lambda: the settings and the table, both by reference.
struct Unknown14004c2f0Lambda {
    // Picks one index of arArray at random, from the highest-level ones when epic picks are preferred.
    uint32_t FUN_14004c2f0(const Unknown14004c2f0Array& arArray) const;

    const Unknown14004c2f0Settings& settings;
    const Unknown14004c2f0Table& table;
};

// src: PC_PDB_2019 0x14004c2f0 (a lambda's operator())
uint32_t Unknown14004c2f0Lambda::FUN_14004c2f0(const Unknown14004c2f0Array& arArray) const
{
    uint32_t result = 0xffffffff;
    if (settings.bPreferEpic) {
        uint32_t maxLevel = 0;
        for (auto& index : arArray) {
            uint32_t level = table.pEntries[index].ucLevel;
            if (maxLevel <= level) {
                maxLevel = level;
            }
        }
        if (maxLevel > DAT_1436ce100) {
            uint32_t minLevel = maxLevel - DAT_1436ce100;
            Unknown14004c2f0Array epicA(arArray.base.size);
            for (auto& index : arArray) {
                uint32_t item = index;
                if (table.pEntries[item].ucLevel >= minLevel) {
                    Unknown14004c2f0Functor functor;
                    functor.vtable = DAT_142c49db8;
                    functor.allocator = &epicA.allocator;
                    uint32_t added = epicA.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), epicA.allocator.capacity, sizeof(uint32_t));
                    functor.vtable = DAT_142c496c8;
                    if (added != 0xffffffff) {
                        uint32_t* slot = static_cast<uint32_t*>(epicA.allocator.data) + added;
                        if (slot) {
                            *slot = item;
                        }
                    }
                }
            }
            if (epicA.base.size) {
                result = epicA[BSRandom::Int(0, epicA.base.size)];
            }
        }
    }
    if (result == 0xffffffff) {
        result = arArray[BSRandom::Int(0, arArray.base.size)];
    }
    return result;
}
}   // namespace f4m_14004c2f0
