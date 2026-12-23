// src/f4staging/f4blk_142600000_7_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142607f90
namespace f4m_142607f90 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void FUN_1426104d0(void* ring, const void* item) throw(...);
    void FUN_14260c350(void* dst, const void* src) throw(...);
    void FUN_14260c3c0(void* dst, const void* src) throw(...);
}

struct BNetBuf_142607f90 {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf_142607f90() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf_142607f90() throw() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct Entry2040_142607f90 {
    BNetBuf_142607f90 s0;
    BNetBuf_142607f90 s1;
    uint8_t pad100[0x1f40];
};

struct Ring_142607f90 {
    Entry2040_142607f90* end;
    Entry2040_142607f90* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040_142607f90* Back() {
        Entry2040_142607f90* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040_142607f90*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container_142607f90 {
    uint8_t pad00[0x1198];
    Ring_142607f90 ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV_142607f90(Container_142607f90* self, const void* pKey, const void* pVal) {
    {
        Entry2040_142607f90 tmp;
        FUN_1426104d0(&self->ring, &tmp);
    }
    Entry2040_142607f90* b1 = self->ring.Back();
    FUN_14260c350(&b1->s0, pKey);

    Entry2040_142607f90* b2 = self->ring.Back();
    FUN_14260c3c0(&b2->s1, pVal);
}
}   // namespace f4m_142607f90
