// src/f4staging/f4blk_142670000_d_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14267d500
namespace f4m_14267d500 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void FUN_1426104d0(void* ring, const void* item) throw(...);
    void FUN_14260cf40(void* dst, const char* src) throw(...);
    size_t FUN_14259b740(const char* s) throw(...);
    void FUN_1426287e0(void* dst, const char* src, size_t len) throw(...);
}

struct BNetBuf_14267d500 {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf_14267d500() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf_14267d500() throw() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct Entry2040_14267d500 {
    BNetBuf_14267d500 s0;
    BNetBuf_14267d500 s1;
    uint8_t pad100[0x1f40];
};

struct Ring_14267d500 {
    Entry2040_14267d500* end;
    Entry2040_14267d500* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040_14267d500* Back() {
        Entry2040_14267d500* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040_14267d500*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container_14267d500 {
    uint8_t pad00[0x1198];
    Ring_14267d500 ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV_14267d500(Container_14267d500* self, const char* const* pKey, const char* const* pVal) {
    {
        Entry2040_14267d500 tmp;
        FUN_1426104d0(&self->ring, &tmp);
    }
    Entry2040_14267d500* b1 = self->ring.Back();
    const char* k = *pKey;
    b1->s0.len = 0;
    b1->s0.flags = 0;
    b1->s0.cur = b1->s0.ptr;
    FUN_14260cf40(&b1->s0, k);

    Entry2040_14267d500* b2 = self->ring.Back();
    const char* v = *pVal;
    size_t len = FUN_14259b740(v);
    FUN_1426287e0(&b2->s1, v, len + 1);
}
}   // namespace f4m_14267d500

// @f4 0x14267d660
namespace f4m_14267d660 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void FUN_1426104d0(void* ring, const void* item) throw(...);
    void FUN_14260cf40(void* dst, const char* src) throw(...);
    size_t FUN_14259b740(const char* s) throw(...);
    void FUN_1426287e0(void* dst, const char* src, size_t len) throw(...);
}

struct BNetBuf_14267d660 {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf_14267d660() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf_14267d660() throw() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct Entry2040_14267d660 {
    BNetBuf_14267d660 s0;
    BNetBuf_14267d660 s1;
    uint8_t pad100[0x1f40];
};

struct Ring_14267d660 {
    Entry2040_14267d660* end;
    Entry2040_14267d660* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040_14267d660* Back() {
        Entry2040_14267d660* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040_14267d660*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container_14267d660 {
    uint8_t pad00[0x1198];
    Ring_14267d660 ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV_14267d660(Container_14267d660* self, const char* const* pKey, const char* const* pVal) {
    {
        Entry2040_14267d660 tmp;
        FUN_1426104d0(&self->ring, &tmp);
    }
    Entry2040_14267d660* b1 = self->ring.Back();
    const char* k = *pKey;
    b1->s0.len = 0;
    b1->s0.flags = 0;
    b1->s0.cur = b1->s0.ptr;
    FUN_14260cf40(&b1->s0, k);

    Entry2040_14267d660* b2 = self->ring.Back();
    const char* v = *pVal;
    size_t len = FUN_14259b740(v);
    FUN_1426287e0(&b2->s1, v, len + 1);
}
}   // namespace f4m_14267d660

// @f4 0x14267d7c0
namespace f4m_14267d7c0 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void FUN_1426104d0(void* ring, const void* item) throw(...);
    void FUN_14260cf40(void* dst, const void* src) throw(...);
    void FUN_14260d1c0(void* dst, const void* src) throw(...);
}

struct BNetBuf_14267d7c0 {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf_14267d7c0() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf_14267d7c0() throw() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct Entry2040_14267d7c0 {
    BNetBuf_14267d7c0 s0;
    BNetBuf_14267d7c0 s1;
    uint8_t pad100[0x1f40];
};

struct Ring_14267d7c0 {
    Entry2040_14267d7c0* end;
    Entry2040_14267d7c0* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040_14267d7c0* Back() {
        Entry2040_14267d7c0* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040_14267d7c0*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container_14267d7c0 {
    uint8_t pad00[0x1198];
    Ring_14267d7c0 ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV_14267d7c0(Container_14267d7c0* self, const void* const* pKey, const void* const* pVal) {
    {
        Entry2040_14267d7c0 tmp;
        FUN_1426104d0(&self->ring, &tmp);
    }
    BNetBuf_14267d7c0* s0 = &self->ring.Back()->s0;
    const void* k = *pKey;
    s0->len = 0;
    s0->flags = 0;
    s0->cur = s0->ptr;
    FUN_14260cf40(s0, k);

    Entry2040_14267d7c0* e = self->ring.Back();
    const void* v = *pVal;
    BNetBuf_14267d7c0* s1 = &e->s1;
    s1->len = 0;
    s1->flags = 0;
    s1->cur = s1->ptr;
    FUN_14260d1c0(s1, v);
}
}   // namespace f4m_14267d7c0
