// src/f4staging/f4blk_141a70000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a7aa50
namespace f4m_141a7aa50 {
// src: PC_PDB_2019 0x141a7aa50

// The allocator exposes a table of functions; the fifth entry frees a block.
struct AllocFunctions {
    void* reserved[4];
    void (*deallocate)(void* allocator, void* block, uint32_t bytes);
};
struct Alloc {
    const AllocFunctions* functions;
};
extern Alloc DAT_14382a4d0;

// A fixed-size element array: data pointer, element count, capacity/flags.
struct hkArray {
    void* data;
    int size;
    int capacity;

    void release() {
        size = 0;
        if (capacity >= 0) {
            DAT_14382a4d0.functions->deallocate(&DAT_14382a4d0, data,
                                                 static_cast<uint32_t>((capacity & 0x3fffffff) * 4));
        }
        data = nullptr;
        capacity = static_cast<int>(0x80000000u);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    char reserved[8];
};

class __declspec(novtable) hkbSequenceInternalState : public hkBaseObject {
public:
    hkArray m_nextSampleEvents;
    hkArray m_nextSampleReals;
    hkArray m_nextSampleBools;
    hkArray m_nextSampleInts;
    float m_time;
    int m_isEnabled;

    virtual ~hkbSequenceInternalState();
};

hkbSequenceInternalState::~hkbSequenceInternalState() {
    m_nextSampleInts.release();
    m_nextSampleBools.release();
    m_nextSampleReals.release();
    m_nextSampleEvents.release();
}
}   // namespace f4m_141a7aa50
