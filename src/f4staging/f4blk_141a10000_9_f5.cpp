// src/f4staging/f4blk_141a10000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141a194f0
namespace f4m_141a194f0 {
namespace hkbInternal
{
    namespace hks
    {
        namespace dlmalloc
        {
            // src: dlmalloc 2.8.6 (malloc_chunk)
            struct malloc_chunk
            {
                size_t prev_foot;         // 0x00
                size_t head;              // 0x08
                malloc_chunk* fd;         // 0x10
                malloc_chunk* bk;         // 0x18
            };

            // src: dlmalloc 2.8.6 (malloc_state, the fields this function uses; offsets from the game code)
            struct malloc_state
            {
                char cData00[0x10];
                size_t topsize;           // 0x10
                char cData18[0x28 - 0x18];
                malloc_chunk* top;        // 0x28
            };

            // src: dlmalloc 2.8.6 (malloc_params)
            struct malloc_params
            {
                size_t magic;             // 0x00
                size_t page_size;         // 0x08
                size_t granularity;       // 0x10
                size_t mmap_threshold;    // 0x18
                size_t trim_threshold;    // 0x20
            };

            void* hks_mspace_malloc(void* msp, size_t bytes);
        }
    }
}

using hkbInternal::hks::dlmalloc::malloc_chunk;
using hkbInternal::hks::dlmalloc::malloc_state;

extern hkbInternal::hks::dlmalloc::malloc_params DAT_145b0a4d8;   // mparams

void FUN_141a17a30(malloc_state* m, void* mem);   // the allocator's free (unnamed in the symbols)

// The chunk macros of dlmalloc.
static const size_t PINUSE_BIT = 1;
static const size_t CINUSE_BIT = 2;
static const size_t INUSE_BITS = PINUSE_BIT | CINUSE_BIT;
static const size_t CHUNK_ALIGN_MASK = 7;
static const size_t MIN_CHUNK_SIZE = 0x20;
static const size_t MAX_REQUEST = (size_t)-128;

static inline size_t chunksize(const malloc_chunk* p) { return p->head & ~(size_t)7; }
static inline bool is_mmapped(const malloc_chunk* p) { return (p->head & INUSE_BITS) == 0; }
static inline size_t overhead_for(const malloc_chunk* p) { return is_mmapped(p) ? 16 : 8; }
static inline malloc_chunk* chunk_plus_offset(malloc_chunk* p, size_t s) { return (malloc_chunk*)((char*)p + s); }
static inline malloc_chunk* mem2chunk(void* mem) { return (malloc_chunk*)((char*)mem - 16); }
static inline void* chunk2mem(malloc_chunk* p) { return (char*)p + 16; }
static inline size_t request2size(size_t req) { return req < MIN_CHUNK_SIZE - 8 - 1 ? MIN_CHUNK_SIZE : (req + 8 + CHUNK_ALIGN_MASK) & ~CHUNK_ALIGN_MASK; }
static inline void set_inuse(malloc_chunk* p, size_t s)
{
    p->head = (p->head & PINUSE_BIT) | s | CINUSE_BIT;
    chunk_plus_offset(p, s)->head |= PINUSE_BIT;
}

static inline void set_inuse_and_pinuse(malloc_chunk* p, size_t s)
{
    p->head = s | PINUSE_BIT | CINUSE_BIT;
    chunk_plus_offset(p, s)->head |= PINUSE_BIT;
}

// mmap_resize (file-static, unnamed in the symbols): keeps a mapped chunk if it is big enough but not too big (no remapping here).
static malloc_chunk* FUN_141a181e0(malloc_state* m, malloc_chunk* oldp, size_t nb)
{
    size_t oldsize = chunksize(oldp);
    if ((nb >> 3) < 32)
        return 0;
    if (oldsize >= nb + sizeof(size_t) && (oldsize - nb) <= (DAT_145b0a4d8.granularity << 1))
        return oldp;
    return 0;
}

// hkbInternal::hks::dlmalloc::internal_realloc (dlmalloc's internal_realloc): shrinks in place, grows into the top
// chunk, or else allocates, copies and frees. It is file-static in the game, so it carries no decorated name and
// keeps its placeholder name here.
// src: PC_PDB_2019 0x141a194f0
void* FUN_141a194f0(malloc_state* m, void* oldmem, size_t bytes)
{
    if (bytes >= MAX_REQUEST)
        return 0;

    malloc_chunk* oldp = mem2chunk(oldmem);
    size_t oldsize = chunksize(oldp);
    malloc_chunk* next = chunk_plus_offset(oldp, oldsize);
    malloc_chunk* newp = 0;
    void* extra = 0;

    // Try to either shrink or extend into top. Else malloc-copy-free.
    size_t nb = request2size(bytes);
    if (is_mmapped(oldp))
        newp = FUN_141a181e0(m, oldp, nb);
    else if (oldsize >= nb)
    {
        // already big enough
        size_t rsize = oldsize - nb;
        newp = oldp;
        if (rsize >= MIN_CHUNK_SIZE)
        {
            malloc_chunk* remainder = chunk_plus_offset(newp, nb);
            set_inuse(newp, nb);
            set_inuse_and_pinuse(remainder, rsize);
            extra = chunk2mem(remainder);
        }
    }
    else if (next == m->top && oldsize + m->topsize > nb)
    {
        // Expand into top
        size_t newsize = oldsize + m->topsize;
        size_t newtopsize = newsize - nb;
        malloc_chunk* newtop = chunk_plus_offset(oldp, nb);
        set_inuse(oldp, nb);
        newtop->head = newtopsize | PINUSE_BIT;
        m->top = newtop;
        m->topsize = newtopsize;
        newp = oldp;
    }

    if (newp != 0)
    {
        if (extra != 0)
            FUN_141a17a30(m, extra);
        return chunk2mem(newp);
    }
    else
    {
        void* newmem = hkbInternal::hks::dlmalloc::hks_mspace_malloc(m, bytes);
        if (newmem != 0)
        {
            size_t oc = oldsize - overhead_for(oldp);
            memcpy(newmem, oldmem, (oc < bytes) ? oc : bytes);
            FUN_141a17a30(m, oldmem);
        }
        return newmem;
    }
}
}   // namespace f4m_141a194f0

// @f4 0x141a196a0
namespace f4m_141a196a0 {
namespace hkbInternal
{
    namespace hks
    {
        namespace dlmalloc
        {
            // src: dlmalloc 2.8.4 (malloc_chunk)
            struct malloc_chunk
            {
                size_t prev_foot;         // 0x00
                size_t head;              // 0x08
                malloc_chunk* fd;         // 0x10
                malloc_chunk* bk;         // 0x18
            };

            // src: dlmalloc 2.8.4 (malloc_segment)
            struct malloc_segment
            {
                char* base;               // 0x00
                size_t size;              // 0x08
                malloc_segment* next;     // 0x10
                unsigned int sflags;      // 0x18
            };

            // src: dlmalloc 2.8.4 (malloc_state, 64-bit, no locks; offsets from the game code), with three fields
            // the game's copy adds after exts (their names are not known)
            struct malloc_state
            {
                unsigned int smallmap;          // 0x00
                unsigned int treemap;           // 0x04
                size_t dvsize;                  // 0x08
                size_t topsize;                 // 0x10
                char* least_addr;               // 0x18
                malloc_chunk* dv;               // 0x20
                malloc_chunk* top;              // 0x28
                size_t trim_check;              // 0x30
                size_t release_checks;          // 0x38
                size_t magic;                   // 0x40
                malloc_chunk* smallbins[(32 + 1) * 2];   // 0x48
                void* treebins[32];             // 0x258
                size_t footprint;               // 0x358
                size_t max_footprint;           // 0x360
                unsigned int mflags;            // 0x368
                malloc_segment seg;             // 0x370
                void* extp;                     // 0x390
                size_t exts;                    // 0x398
                size_t uiExtra3a0;              // 0x3a0
                size_t uiStateSize;             // 0x3a8
                size_t uiInitialSize;           // 0x3b0
                char cData3b8[0x3d0 - 0x3b8];
            };

            // src: dlmalloc 2.8.4 (malloc_params)
            struct malloc_params
            {
                volatile size_t magic;    // 0x00 (volatile as declared in malloc-2.8.4.c:2477)
                size_t page_size;         // 0x08
                size_t granularity;       // 0x10
                size_t mmap_threshold;    // 0x18
                size_t trim_threshold;    // 0x20
                unsigned int default_mflags;   // 0x28
            };
        }
    }
}

using hkbInternal::hks::dlmalloc::malloc_chunk;
using hkbInternal::hks::dlmalloc::malloc_state;

extern hkbInternal::hks::dlmalloc::malloc_params DAT_145b0a4d8;   // hkbInternal::hks::dlmalloc::mparams (file-static)

void FUN_141a18220(malloc_state* m, malloc_chunk* p, size_t psize);   // hkbInternal::hks::dlmalloc::init_top (file-static)

// The chunk macros of dlmalloc.
static const size_t PINUSE_BIT = 1;
static const size_t CINUSE_BIT = 2;
static const size_t CHUNK_ALIGN_MASK = 7;
static const size_t MALLOC_ALIGNMENT = 8;
static const size_t TOP_FOOT_SIZE = 0x48;
static const size_t MAX_RELEASE_CHECK_RATE = 4095;
static const unsigned int USE_NONCONTIGUOUS_BIT = 4;

static inline size_t align_offset(const void* a)
{
    return ((size_t)a & CHUNK_ALIGN_MASK) == 0 ? 0 : ((MALLOC_ALIGNMENT - ((size_t)a & CHUNK_ALIGN_MASK)) & CHUNK_ALIGN_MASK);
}
static inline void* chunk2mem(void* p) { return (char*)p + 16; }
static inline malloc_chunk* mem2chunk(void* mem) { return (malloc_chunk*)((char*)mem - 16); }
// Q14: the game aligns on the block address itself (the same low bits as its chunk2mem).
static inline malloc_chunk* align_as_chunk(char* a) { return (malloc_chunk*)(a + align_offset(a)); }
static inline size_t pad_request(size_t req) { return (req + 8 + CHUNK_ALIGN_MASK) & ~CHUNK_ALIGN_MASK; }
static inline malloc_chunk* smallbin_at(malloc_state* m, unsigned int i) { return (malloc_chunk*)&m->smallbins[i << 1]; }

// hkbInternal::hks::dlmalloc::init_bins (file-static): links every small bin to itself.
static void FUN_141a18270(malloc_state* m)
{
    for (unsigned int i = 0; i < 32; ++i)
    {
        malloc_chunk* bin = smallbin_at(m, i);
        bin->fd = bin->bk = bin;
    }
}

// hkbInternal::hks::dlmalloc::init_user_mstate (dlmalloc's): builds an allocator state at the start of a
// caller-supplied block. It is file-static in the game, so it carries no decorated name and keeps its placeholder
// name here.
// src: PC_PDB_2019 0x141a196a0
malloc_state* FUN_141a196a0(char* tbase, size_t tsize)
{
    size_t msize = pad_request(sizeof(malloc_state));
    malloc_chunk* mn;
    malloc_chunk* msp = align_as_chunk(tbase);
    malloc_state* m = (malloc_state*)(chunk2mem(msp));
    memset(m, 0, msize);
    // Q14: both parameters are read into locals here, before the stores, as the game's code does.
    const size_t magic = DAT_145b0a4d8.magic;
    const unsigned int mflags = DAT_145b0a4d8.default_mflags;
    msp->head = (msize | PINUSE_BIT | CINUSE_BIT);
    m->seg.base = m->least_addr = tbase;
    m->seg.size = m->footprint = m->max_footprint = tsize;
    m->magic = magic;
    m->release_checks = MAX_RELEASE_CHECK_RATE;
    m->mflags = mflags | USE_NONCONTIGUOUS_BIT;
    m->extp = 0;
    m->exts = 0;
    m->uiExtra3a0 = 0;
    m->uiStateSize = msize;
    m->uiInitialSize = tsize;
    FUN_141a18270(m);
    // next_chunk(mem2chunk(m)), written out (Q14: the order of the additions).
    mn = (malloc_chunk*)((char*)m - 16 + (mem2chunk(m)->head & ~(size_t)7));
    FUN_141a18220(m, mn, (size_t)((tbase + tsize) - (char*)mn) - TOP_FOOT_SIZE);
    return m;
}
}   // namespace f4m_141a196a0
