// src/f4staging/f4blk_141a10000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141a18600
#pragma push_macro("CHUNK_ALIGN_MASK")
#pragma push_macro("CHUNK_OVERHEAD")
#pragma push_macro("CINUSE_BIT")
#pragma push_macro("FENCEPOST_HEAD")
#pragma push_macro("FLAG_BITS")
#pragma push_macro("FOUR_SIZE_T_SIZES")
#pragma push_macro("INUSE_BITS")
#pragma push_macro("MALLOC_ALIGNMENT")
#pragma push_macro("MIN_CHUNK_SIZE")
#pragma push_macro("NSMALLBINS")
#pragma push_macro("NTREEBINS")
#pragma push_macro("PINUSE_BIT")
#pragma push_macro("SIZE_T_BITSIZE")
#pragma push_macro("SIZE_T_ONE")
#pragma push_macro("SIZE_T_SIZE")
#pragma push_macro("SMALLBIN_SHIFT")
#pragma push_macro("TOP_FOOT_SIZE")
#pragma push_macro("TREEBIN_SHIFT")
#pragma push_macro("TWO_SIZE_T_SIZES")
#pragma push_macro("align_offset")
#pragma push_macro("chunk2mem")
#pragma push_macro("chunk_plus_offset")
#pragma push_macro("chunksize")
#pragma push_macro("clear_pinuse")
#pragma push_macro("compute_tree_index")
#pragma push_macro("idx2bit")
#pragma push_macro("insert_chunk")
#pragma push_macro("insert_large_chunk")
#pragma push_macro("insert_small_chunk")
#pragma push_macro("is_small")
#pragma push_macro("leftshift_for_tree_index")
#pragma push_macro("mark_smallmap")
#pragma push_macro("mark_treemap")
#pragma push_macro("pad_request")
#pragma push_macro("set_foot")
#pragma push_macro("set_free_with_pinuse")
#pragma push_macro("set_size_and_pinuse_of_free_chunk")
#pragma push_macro("set_size_and_pinuse_of_inuse_chunk")
#pragma push_macro("small_index")
#pragma push_macro("smallbin_at")
#pragma push_macro("smallmap_is_marked")
#pragma push_macro("treebin_at")
#pragma push_macro("treemap_is_marked")
namespace f4m_141a18600 {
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

            // src: dlmalloc 2.8.4 (malloc_tree_chunk)
            struct malloc_tree_chunk
            {
                size_t prev_foot;                 // 0x00
                size_t head;                      // 0x08
                malloc_tree_chunk* fd;            // 0x10
                malloc_tree_chunk* bk;            // 0x18
                malloc_tree_chunk* child[2];      // 0x20
                malloc_tree_chunk* parent;        // 0x30
                unsigned int index;               // 0x38
            };

            // src: dlmalloc 2.8.4 (malloc_segment)
            struct malloc_segment
            {
                char* base;               // 0x00
                size_t size;              // 0x08
                malloc_segment* next;     // 0x10
                unsigned int sflags;      // 0x18
            };

            // src: dlmalloc 2.8.4 (malloc_state, 64-bit, no locks; offsets from the game code)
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
                malloc_tree_chunk* treebins[32];         // 0x258
                size_t footprint;               // 0x358
                size_t max_footprint;           // 0x360
                unsigned int mflags;            // 0x368
                malloc_segment seg;             // 0x370
            };
        }
    }
}

using hkbInternal::hks::dlmalloc::malloc_chunk;
using hkbInternal::hks::dlmalloc::malloc_tree_chunk;
using hkbInternal::hks::dlmalloc::malloc_segment;
using hkbInternal::hks::dlmalloc::malloc_state;

typedef malloc_chunk* mchunkptr;
typedef malloc_chunk* sbinptr;
typedef malloc_tree_chunk* tchunkptr;
typedef malloc_tree_chunk* tbinptr;
typedef malloc_segment* msegmentptr;
typedef malloc_state* mstate;
typedef unsigned int bindex_t;
typedef unsigned int binmap_t;
typedef unsigned int flag_t;

// src: dlmalloc 2.8.4 (malloc_params)
struct malloc_params
{
    volatile size_t magic;    // 0x00 (volatile as declared in malloc-2.8.4.c:2477)
    size_t page_size;         // 0x08
    size_t granularity;       // 0x10
    size_t mmap_threshold;    // 0x18
    size_t trim_threshold;    // 0x20
    flag_t default_mflags;    // 0x28
};

extern malloc_params DAT_145b0a4d8;   // hkbInternal::hks::dlmalloc::mparams (file-static)

// src: dlmalloc 2.8.4 (the chunk and bin macros this function uses, from malloc-2.8.4.c; the build has no run-time
// checks, so the RTCHECK branches are left out)
#define SIZE_T_SIZE             (sizeof(size_t))
#define SIZE_T_BITSIZE          (sizeof(size_t) << 3)
#define SIZE_T_ONE              ((size_t)1)
#define TWO_SIZE_T_SIZES        (SIZE_T_SIZE << 1)
#define FOUR_SIZE_T_SIZES       (SIZE_T_SIZE << 2)
#define MALLOC_ALIGNMENT        ((size_t)8U)
#define CHUNK_ALIGN_MASK        (MALLOC_ALIGNMENT - SIZE_T_ONE)
#define CHUNK_OVERHEAD          (SIZE_T_SIZE)
#define MIN_CHUNK_SIZE          ((sizeof(malloc_chunk) + CHUNK_ALIGN_MASK) & ~CHUNK_ALIGN_MASK)
#define TOP_FOOT_SIZE           (0x48)
#define PINUSE_BIT              (SIZE_T_ONE)
#define CINUSE_BIT              (SIZE_T_ONE << 1)
#define INUSE_BITS              (PINUSE_BIT | CINUSE_BIT)
#define FLAG_BITS               (PINUSE_BIT | CINUSE_BIT | (SIZE_T_ONE << 2))
#define FENCEPOST_HEAD          (INUSE_BITS | SIZE_T_SIZE)
#define NTREEBINS               (32U)
#define SMALLBIN_SHIFT          (3U)
#define TREEBIN_SHIFT           (8U)
#define NSMALLBINS              (32U)
#define align_offset(A) ((((size_t)(A) & CHUNK_ALIGN_MASK) == 0) ? 0 : ((MALLOC_ALIGNMENT - ((size_t)(A) & CHUNK_ALIGN_MASK)) & CHUNK_ALIGN_MASK))
#define pad_request(req)        (((req) + CHUNK_OVERHEAD + CHUNK_ALIGN_MASK) & ~CHUNK_ALIGN_MASK)
#define chunk2mem(p)            ((void*)((char*)(p) + TWO_SIZE_T_SIZES))
#define chunksize(p)            ((p)->head & ~(FLAG_BITS))
#define chunk_plus_offset(p, s) ((mchunkptr)(((char*)(p)) + (s)))
#define clear_pinuse(p)         ((p)->head &= ~PINUSE_BIT)
#define set_foot(p, s)          (((mchunkptr)((char*)(p) + (s)))->prev_foot = (s))
#define set_size_and_pinuse_of_free_chunk(p, s) ((p)->head = (s | PINUSE_BIT), set_foot(p, s))
#define set_free_with_pinuse(p, s, n) (clear_pinuse(n), set_size_and_pinuse_of_free_chunk(p, s))
#define set_size_and_pinuse_of_inuse_chunk(M, p, s) ((p)->head = (s | PINUSE_BIT | CINUSE_BIT))
#define is_small(s)             (((s) >> SMALLBIN_SHIFT) < NSMALLBINS)
#define small_index(s)          ((s) >> SMALLBIN_SHIFT)
#define smallbin_at(M, i)       ((sbinptr)((char*)&((M)->smallbins[(i) << 1])))
#define treebin_at(M, i)        (&((M)->treebins[i]))
#define idx2bit(i)              ((binmap_t)(1) << (i))
#define mark_smallmap(M, i)     ((M)->smallmap |= idx2bit(i))
#define smallmap_is_marked(M, i) ((M)->smallmap & idx2bit(i))
#define mark_treemap(M, i)      ((M)->treemap |= idx2bit(i))
#define treemap_is_marked(M, i) ((M)->treemap & idx2bit(i))
#define leftshift_for_tree_index(i) ((i == NTREEBINS - 1) ? 0 : ((SIZE_T_BITSIZE - SIZE_T_ONE) - (((i) >> 1) + TREEBIN_SHIFT - 2)))

// The library's block macros, each on one line.
#define compute_tree_index(S, I) { size_t X = S >> TREEBIN_SHIFT; if (X == 0) I = 0; else if (X > 0xFFFF) I = NTREEBINS - 1; else { unsigned int K; _BitScanReverse((unsigned long*)&K, (unsigned long)X); I = (bindex_t)((K << 1) + ((S >> (K + (TREEBIN_SHIFT - 1)) & 1))); } }
#define insert_small_chunk(M, P, S) { bindex_t I = (bindex_t)small_index(S); mchunkptr B = smallbin_at(M, I); mchunkptr F = B; if (!smallmap_is_marked(M, I)) mark_smallmap(M, I); else F = B->fd; B->fd = P; F->bk = P; P->fd = F; P->bk = B; }
#define insert_large_chunk(M, X, S) { tbinptr* H; bindex_t I; compute_tree_index(S, I); H = treebin_at(M, I); X->index = I; X->child[0] = X->child[1] = 0; if (!treemap_is_marked(M, I)) { mark_treemap(M, I); *H = X; X->parent = (tchunkptr)H; X->fd = X->bk = X; } else { tchunkptr T = *H; size_t K = S << leftshift_for_tree_index(I); for (;;) { if (chunksize(T) != S) { tchunkptr* C = &(T->child[(K >> (SIZE_T_BITSIZE - SIZE_T_ONE)) & 1]); K <<= 1; if (*C != 0) T = *C; else { *C = X; X->parent = T; X->fd = X->bk = X; break; } } else { tchunkptr F = T->fd; T->fd = F->bk = X; X->fd = F; X->bk = T; X->parent = 0; break; } } } }
#define insert_chunk(M, P, S) if (is_small(S)) insert_small_chunk(M, P, S) else { tchunkptr TP = (tchunkptr)(P); insert_large_chunk(M, TP, S); }

// hkbInternal::hks::dlmalloc::init_top (file-static): makes a chunk the top chunk.
static void FUN_141a18220(mstate m, mchunkptr p, size_t psize)
{
    // Ensure alignment
    size_t offset = align_offset(chunk2mem(p));
    p = (mchunkptr)((char*)p + offset);
    psize -= offset;

    m->top = p;
    m->topsize = psize;
    p->head = psize | PINUSE_BIT;
    // set size of fake trailing chunk holding overhead space only once
    chunk_plus_offset(p, psize)->head = TOP_FOOT_SIZE;
    m->trim_check = DAT_145b0a4d8.trim_threshold; // reset on each update
}

// hkbInternal::hks::dlmalloc::segment_holding (file-static): the segment that holds an address, or 0.
static msegmentptr FUN_141a18000(mstate m, char* addr)
{
    msegmentptr sp = &m->seg;
    for (;;)
    {
        if (addr >= sp->base && addr < sp->base + sp->size)
            return sp;
        if ((sp = sp->next) == 0)
            return 0;
    }
}

// hkbInternal::hks::dlmalloc::add_segment (dlmalloc's): adds a new segment and makes it the top, keeping the rest
// of the old top as a free chunk. It is file-static in the game, so it keeps its placeholder name here.
// src: PC_PDB_2019 0x141a18600
void FUN_141a18600(mstate m, char* tbase, size_t tsize, flag_t mmapped)
{
    // Determine locations and sizes of segment, fenceposts, old top
    char* old_top = (char*)m->top;
    msegmentptr oldsp = FUN_141a18000(m, old_top);
    char* old_end = oldsp->base + oldsp->size;
    size_t ssize = pad_request(sizeof(malloc_segment));
    char* rawsp = old_end - (ssize + FOUR_SIZE_T_SIZES + CHUNK_ALIGN_MASK);
    size_t offset = align_offset(chunk2mem(rawsp));
    char* asp = rawsp + offset;
    char* csp = (asp < (old_top + MIN_CHUNK_SIZE)) ? old_top : asp;
    mchunkptr sp = (mchunkptr)csp;
    msegmentptr ss = (msegmentptr)(chunk2mem(sp));
    mchunkptr tnext = chunk_plus_offset(sp, ssize);
    mchunkptr p = tnext;
    int nfences = 0;

    // reset top to new space
    FUN_141a18220(m, (mchunkptr)tbase, tsize - TOP_FOOT_SIZE);

    // Set up segment record
    set_size_and_pinuse_of_inuse_chunk(m, sp, ssize);
    *ss = m->seg; // Push current record
    m->seg.base = tbase;
    m->seg.size = tsize;
    m->seg.sflags = mmapped;
    m->seg.next = ss;

    // Insert trailing fenceposts
    for (;;)
    {
        mchunkptr nextp = chunk_plus_offset(p, SIZE_T_SIZE);
        p->head = FENCEPOST_HEAD;
        ++nfences;
        if ((char*)(&(nextp->head)) < old_end)
            p = nextp;
        else
            break;
    }

    // Insert the rest of old top into a bin as an ordinary free chunk
    if (csp != old_top)
    {
        mchunkptr q = (mchunkptr)old_top;
        size_t psize = csp - old_top;
        mchunkptr tn = chunk_plus_offset(q, psize);
        set_free_with_pinuse(q, psize, tn);
        insert_chunk(m, q, psize);
    }
}
}   // namespace f4m_141a18600
#pragma pop_macro("CHUNK_ALIGN_MASK")
#pragma pop_macro("CHUNK_OVERHEAD")
#pragma pop_macro("CINUSE_BIT")
#pragma pop_macro("FENCEPOST_HEAD")
#pragma pop_macro("FLAG_BITS")
#pragma pop_macro("FOUR_SIZE_T_SIZES")
#pragma pop_macro("INUSE_BITS")
#pragma pop_macro("MALLOC_ALIGNMENT")
#pragma pop_macro("MIN_CHUNK_SIZE")
#pragma pop_macro("NSMALLBINS")
#pragma pop_macro("NTREEBINS")
#pragma pop_macro("PINUSE_BIT")
#pragma pop_macro("SIZE_T_BITSIZE")
#pragma pop_macro("SIZE_T_ONE")
#pragma pop_macro("SIZE_T_SIZE")
#pragma pop_macro("SMALLBIN_SHIFT")
#pragma pop_macro("TOP_FOOT_SIZE")
#pragma pop_macro("TREEBIN_SHIFT")
#pragma pop_macro("TWO_SIZE_T_SIZES")
#pragma pop_macro("align_offset")
#pragma pop_macro("chunk2mem")
#pragma pop_macro("chunk_plus_offset")
#pragma pop_macro("chunksize")
#pragma pop_macro("clear_pinuse")
#pragma pop_macro("compute_tree_index")
#pragma pop_macro("idx2bit")
#pragma pop_macro("insert_chunk")
#pragma pop_macro("insert_large_chunk")
#pragma pop_macro("insert_small_chunk")
#pragma pop_macro("is_small")
#pragma pop_macro("leftshift_for_tree_index")
#pragma pop_macro("mark_smallmap")
#pragma pop_macro("mark_treemap")
#pragma pop_macro("pad_request")
#pragma pop_macro("set_foot")
#pragma pop_macro("set_free_with_pinuse")
#pragma pop_macro("set_size_and_pinuse_of_free_chunk")
#pragma pop_macro("set_size_and_pinuse_of_inuse_chunk")
#pragma pop_macro("small_index")
#pragma pop_macro("smallbin_at")
#pragma pop_macro("smallmap_is_marked")
#pragma pop_macro("treebin_at")
#pragma pop_macro("treemap_is_marked")

// @f4 0x141a18870
#pragma push_macro("CINUSE")
#pragma push_macro("FLAG4")
#pragma push_macro("FLAG_BITS")
#pragma push_macro("MALLOC_ALIGNMENT")
#pragma push_macro("MAX_RELEASE_CHECK_RATE")
#pragma push_macro("PREV_INUSE")
#pragma push_macro("SEG_IMMUTABLE")
#pragma push_macro("SIZE_T_SIZE")
#pragma push_macro("TOP_FOOT_SIZE")
#pragma push_macro("USE_MMAP_BIT")
#pragma push_macro("chunk2mem")
#pragma push_macro("chunk_plus_offset")
#pragma push_macro("mem2chunk")
#pragma push_macro("next_chunk")
namespace f4m_141a18870 {
// src: reasoned - dlmalloc 2.8 types and macros of hkbInternal::hks::dlmalloc,
// offsets checked against the code.
#define SIZE_T_SIZE 8
#define MALLOC_ALIGNMENT 8
#define TOP_FOOT_SIZE 72
#define PREV_INUSE 1
#define CINUSE 2
#define FLAG4 4
#define FLAG_BITS (PREV_INUSE | CINUSE | FLAG4)
#define USE_MMAP_BIT 1
#define MAX_RELEASE_CHECK_RATE 4095
#define SEG_IMMUTABLE 8

namespace hkbInternal
{
namespace hks
{
namespace dlmalloc
{

struct malloc_chunk;
struct malloc_tree_chunk;
struct malloc_segment;

struct malloc_chunk
{
  unsigned __int64 prev_foot;
  unsigned __int64 head;
  malloc_chunk* fd;
  malloc_chunk* bk;
};

struct malloc_tree_chunk
{
  unsigned __int64 prev_foot;
  unsigned __int64 head;
  malloc_tree_chunk* fd;
  malloc_tree_chunk* bk;
  malloc_tree_chunk* child[2];
  malloc_tree_chunk* parent;
  unsigned int index;
};

struct malloc_segment
{
  char* base;
  unsigned __int64 size;
  malloc_segment* next;
  unsigned int sflags;
};

struct malloc_state
{
  unsigned int smallmap;
  unsigned int treemap;
  unsigned __int64 dvsize;
  unsigned __int64 topsize;
  char* least_addr;
  malloc_chunk* dv;
  malloc_chunk* top;
  unsigned __int64 trim_check;
  unsigned __int64 release_checks;
  unsigned __int64 magic;
  malloc_chunk* smallbins[66];
  malloc_tree_chunk* treebins[32];
  unsigned __int64 footprint;
  unsigned __int64 max_footprint;
  unsigned int mflags;
  malloc_segment seg;
};

typedef malloc_state* mstate;
typedef malloc_segment* msegmentptr;
typedef malloc_chunk* mchunkptr;

#define chunk2mem(p) ((void*)((char*)(p) + 2 * SIZE_T_SIZE))
#define mem2chunk(mem) ((mchunkptr)((char*)(mem) - 2 * SIZE_T_SIZE))
#define chunk_plus_offset(p, s) ((mchunkptr)((char*)(p) + (s)))
#define next_chunk(p) ((mchunkptr)(((char*)(p)) + ((p)->head & ~FLAG_BITS)))

extern volatile unsigned __int64 DAT_145b0a4d8;  // mparams.magic (volatile in dlmalloc's malloc_params)
extern unsigned __int64 DAT_145b0a4e8;  // mparams.granularity
extern unsigned __int64 DAT_145b0a4f0;  // mparams.mmap_threshold

void* hks_mmap(mstate m, unsigned __int64 size);
void* prepend_alloc(mstate m, char* newbase, char* oldbase, unsigned __int64 nb);

void FUN_141a18070();                                                      // init_mparams
void* FUN_141a18110(mstate m, unsigned __int64 nb);                        // mmap_alloc
void FUN_141a18220(mstate m, mchunkptr p, unsigned __int64 s);              // init_top
void FUN_141a18600(mstate m, char* base, unsigned __int64 size, unsigned int sflags);  // add_segment

// @f4-second-body 0x141a18270
// init_bins: every small bin starts as an empty list pointing at itself.
static void FUN_141a18270(mstate m)
{
  for (unsigned int i = 0; i < 32; ++i)
  {
    mchunkptr bin = (mchunkptr)(&m->smallbins[i << 1]);
    bin->fd = bin->bk = bin;
  }
}

// src: PC_PDB_2019 0x141a18870
void* sys_alloc(mstate m, unsigned __int64 nb)
{
  char* tbase = (char*)-1;
  unsigned __int64 tsize = 0;
  unsigned int mmap_flag = 0;

  if (DAT_145b0a4d8 == 0)
    FUN_141a18070();

  // Large requests of an initialized mspace go straight to a mapping.
  if ((m->mflags & USE_MMAP_BIT) != 0 && nb >= DAT_145b0a4f0 && m->topsize != 0)
  {
    void* mem = FUN_141a18110(m, nb);
    if (mem != 0)
      return mem;
  }

  // dlmalloc tries MORECORE first; this build only maps.
  if (tbase == (char*)-1)
  {
    unsigned __int64 rsize = (nb + DAT_145b0a4e8 + TOP_FOOT_SIZE + MALLOC_ALIGNMENT - 1) & ~(DAT_145b0a4e8 - 1);
    if (rsize > nb)
    {
      char* mp = (char*)hks_mmap(m, rsize);
      if (mp != (char*)-1)
      {
        tbase = mp;
        tsize = rsize;
        mmap_flag = USE_MMAP_BIT;
      }
    }
  }

  if (tbase != (char*)-1)
  {
    if ((m->footprint += tsize) > m->max_footprint)
      m->max_footprint = m->footprint;

    if (m->top == 0)
    {
      // First segment of this mspace: the mstate itself sits in a chunk of it.
      if (m->least_addr == 0 || tbase < m->least_addr)
        m->least_addr = tbase;
      m->magic = DAT_145b0a4d8;
      m->seg.base = tbase;
      m->seg.size = tsize;
      m->seg.sflags = mmap_flag;
      m->release_checks = MAX_RELEASE_CHECK_RATE;
      FUN_141a18270(m);
      mchunkptr mn = next_chunk(mem2chunk(m));
      FUN_141a18220(m, mn, (unsigned __int64)((tbase + tsize) - (char*)mn) - TOP_FOOT_SIZE);
    }
    else
    {
      // The new mapping may continue an existing segment.
      msegmentptr s = &m->seg;
      while (s != 0 && tbase != s->base + s->size)
        s = s->next;

      if (s != 0 &&
          (s->sflags & SEG_IMMUTABLE) == 0 &&
          (s->sflags & USE_MMAP_BIT) == mmap_flag &&
          (char*)m->top >= s->base &&
          (char*)m->top < s->base + s->size)
      {
        s->size += tsize;
        FUN_141a18220(m, m->top, m->topsize + tsize);
      }
      else
      {
        if (tbase < m->least_addr)
          m->least_addr = tbase;

        // Or it may end where an existing segment starts.
        s = &m->seg;
        while (s != 0 && s->base != tbase + tsize)
          s = s->next;

        if (s != 0 && (s->sflags & SEG_IMMUTABLE) == 0 && (s->sflags & USE_MMAP_BIT) == mmap_flag)
        {
          char* base = s->base;
          s->size += tsize;
          s->base = tbase;
          return prepend_alloc(m, tbase, base, nb);
        }

        FUN_141a18600(m, tbase, tsize, mmap_flag);
      }
    }

    if (nb < m->topsize)
    {
      mchunkptr p = m->top;
      unsigned __int64 rest = m->topsize - nb;
      m->topsize = rest;
      m->top = chunk_plus_offset(p, nb);
      m->top->head = rest | PREV_INUSE;
      p->head = nb | PREV_INUSE | CINUSE;
      return chunk2mem(p);
    }
  }

  return 0;
}

}  // namespace dlmalloc
}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a18870
#pragma pop_macro("CINUSE")
#pragma pop_macro("FLAG4")
#pragma pop_macro("FLAG_BITS")
#pragma pop_macro("MALLOC_ALIGNMENT")
#pragma pop_macro("MAX_RELEASE_CHECK_RATE")
#pragma pop_macro("PREV_INUSE")
#pragma pop_macro("SEG_IMMUTABLE")
#pragma pop_macro("SIZE_T_SIZE")
#pragma pop_macro("TOP_FOOT_SIZE")
#pragma pop_macro("USE_MMAP_BIT")
#pragma pop_macro("chunk2mem")
#pragma pop_macro("chunk_plus_offset")
#pragma pop_macro("mem2chunk")
#pragma pop_macro("next_chunk")

// @f4 0x141a18e00
namespace f4m_141a18e00 {
namespace hkbInternal
{
    namespace hks
    {
        namespace dlmalloc
        {
            // src: dlmalloc 2.8.4 (malloc_segment; offsets from the game code)
            struct malloc_segment
            {
                char* base;               // 0x00
                size_t size;              // 0x08
                malloc_segment* next;     // 0x10
                unsigned int sflags;      // 0x18
            };

            // src: dlmalloc 2.8.4 (malloc_state, the fields this function uses; offsets from the game code)
            struct malloc_state
            {
                char cData00[0x10];
                size_t topsize;           // 0x10
                char cData18[0x28 - 0x18];
                char* top;                // 0x28
                size_t trim_check;        // 0x30
                char cData38[0x358 - 0x38];
                size_t footprint;         // 0x358
                char cData360[0x370 - 0x360];
                malloc_segment seg;       // 0x370
            };

            // src: dlmalloc 2.8.4 (malloc_params)
            struct malloc_params
            {
                volatile size_t magic;    // 0x00 (volatile as declared in malloc-2.8.4.c:2477)
                size_t page_size;         // 0x08
                size_t granularity;       // 0x10
                size_t mmap_threshold;    // 0x18
                size_t trim_threshold;    // 0x20
            };

            int hks_unmap(malloc_state* m, void* ptr, size_t size);
            size_t release_unused_segments(malloc_state* m);
        }
    }
}

using hkbInternal::hks::dlmalloc::malloc_state;
using hkbInternal::hks::dlmalloc::malloc_segment;

extern hkbInternal::hks::dlmalloc::malloc_params DAT_145b0a4d8;   // hkbInternal::hks::dlmalloc::mparams (file-static)

int FUN_141a18070();   // hkbInternal::hks::dlmalloc::init_mparams (file-static)
void FUN_141a18220(malloc_state* m, char* p, size_t psize);   // hkbInternal::hks::dlmalloc::init_top (file-static)

// hkbInternal::hks::dlmalloc::segment_holding (file-static): the segment that holds an address, or 0.
static malloc_segment* FUN_141a18000(malloc_state* m, char* addr)
{
    malloc_segment* sp = &m->seg;
    for (;;)
    {
        if (addr >= sp->base && addr < sp->base + sp->size)
            return sp;
        if ((sp = sp->next) == 0)
            return 0;
    }
}

// hkbInternal::hks::dlmalloc::has_segment_link (file-static): whether a segment holds the list's own link (then it cannot be released).
static int FUN_141a18030(malloc_state* m, malloc_segment* ss)
{
    malloc_segment* sp = &m->seg;
    for (;;)
    {
        if ((char*)sp >= ss->base && (char*)sp < ss->base + ss->size)
            return 1;
        if ((sp = sp->next) == 0)
            return 0;
    }
}

// hkbInternal::hks::dlmalloc::sys_trim (dlmalloc's): gives unused memory at the top back to the system. It is
// file-static in the game, so it carries no decorated name and keeps its placeholder name here.
// src: PC_PDB_2019 0x141a18e00
int FUN_141a18e00(malloc_state* m, size_t pad)
{
    size_t released = 0;
    (void)(DAT_145b0a4d8.magic != 0 || FUN_141a18070());
    if (pad < (size_t)-128 && m->top != 0)
    {
        pad += 0x48;
        if (m->topsize > pad)
        {
            size_t unit = DAT_145b0a4d8.granularity;
            size_t extra = ((m->topsize - pad + (unit - 1)) / unit - 1) * unit;
            malloc_segment* sp = FUN_141a18000(m, m->top);
            if (!(sp->sflags & 8))
            {
                if (sp->sflags & 1)
                {
                    if (sp->size >= extra && !FUN_141a18030(m, sp))
                    {
                        size_t newsize = sp->size - extra;
                        if (hkbInternal::hks::dlmalloc::hks_unmap(m, sp->base + newsize, extra) == 0)
                            released = extra;
                    }
                }
                if (released != 0)
                {
                    sp->size -= released;
                    m->footprint -= released;
                    FUN_141a18220(m, m->top, m->topsize - released);
                }
            }
        }
        released += hkbInternal::hks::dlmalloc::release_unused_segments(m);
        if (released == 0 && m->topsize > m->trim_check)
            m->trim_check = (size_t)-1;
    }
    return (released != 0) ? 1 : 0;
}
}   // namespace f4m_141a18e00
