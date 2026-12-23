// src/f4staging/f4blk_142540000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142541ff0
namespace f4m_142541ff0 {
// The out-of-line constructor and destructor of the array base (see BSTArray.h).
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
// BSTArrayBase::InitialReserve
bool FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// The scrap-heap block of a BSTArray.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}

    // src: PC_PDB_2019 0x141b114b0
    void Deallocate();

    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(uint32_t initialCapacity, uint32_t initialSize)
    {
        FUN_141b10d00(this);
        size = 0;
        uint32_t reserveCount = initialSize > initialCapacity ? initialSize : initialCapacity;
        if (InitialReserve(reserveCount)) {
            if (initialSize) {
                size = initialSize;
            }
        }
    }

    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    bool InitialReserve(uint32_t count)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return FUN_141b10d50(this, functor, count, sizeof(T));
    }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// A source of saved values read one at a time.
class Unknown142541ff0Reader {
public:
    virtual void Unk00();
    virtual void ReadValue(uint32_t* value);
    virtual void Unk10();
    virtual void Unk18();
    virtual void ReadCount(uint32_t* count);
};

// One saved record of three values.
struct Unknown142541ff0Record {
    uint32_t first;
    uint32_t second;
    uint32_t third;
};

class Unknown142541ff0Target;

void FUN_141cf7ae0(Unknown142541ff0Target* target, BSTArray<Unknown142541ff0Record, BSScrapArrayAllocator>& records, uint32_t value);

// Reads a counted list of three-value records and a trailing value, then hands them to the target.
void FUN_142541ff0(Unknown142541ff0Reader* reader, Unknown142541ff0Target* target)
{
    uint32_t count = 0;
    reader->ReadCount(&count);
    BSTArray<Unknown142541ff0Record, BSScrapArrayAllocator> records(count, count);
    for (uint32_t i = 0; i < count; ++i) {
        Unknown142541ff0Record& record = records[i];
        reader->ReadValue(&record.first);
        reader->ReadValue(&record.second);
        reader->ReadValue(&record.third);
    }
    uint32_t value = 0;
    reader->ReadCount(&value);
    if (count > 0) {
        FUN_141cf7ae0(target, records, value);
    }
}
}   // namespace f4m_142541ff0
