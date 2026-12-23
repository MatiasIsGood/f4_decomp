// src/f4staging/f4blk_141a10000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstddef>
#include <cstdint>

// @f4 0x141a18000
namespace f4m_141a18000 {
struct RangeNode_141a18000 {
    uint64_t start;   
    uint64_t length;  
    RangeNode_141a18000* next;  
};

struct Object_141a18000 {
    char pad00[0x370];
    RangeNode_141a18000 root;  
};

void FUN_141a18000(Object_141a18000* object, uint64_t value)
{
    RangeNode_141a18000* node = &object->root;
    for (;;) {
        if (value >= node->start && value < node->start + node->length)
            return;
        node = node->next;
        if (node == 0)
            return;
    }
}
}   // namespace f4m_141a18000

// @f4 0x141a18030
namespace f4m_141a18030 {
struct RangeNode_141a18030
{
    uint64_t unk00;
    uint64_t unk08;
    RangeNode_141a18030* next;
};

struct RangeQuery_141a18030
{
    uint64_t start;
    uint64_t length;
};

int FUN_141a18030(RangeNode_141a18030* node, RangeQuery_141a18030* query)
{
    uint64_t start = query->start;
    RangeNode_141a18030* current = (RangeNode_141a18030*)((char*)node + 0x370);

    for (;;)
    {
        if ((uint64_t)current >= start)
        {
            uint64_t end = query->length + start;
            if ((uint64_t)current < end)
                return 1;
        }

        current = current->next;
        if (current == 0)
            return 0;
    }
}
}   // namespace f4m_141a18030

// @f4 0x141a18070
namespace f4m_141a18070 {
// src: PC_PDB_2019 0x141a18070
struct SYSTEM_INFO_141a18070
{
    unsigned int dwOemId;
    unsigned int dwPageSize;
    void* lpMinimumApplicationAddress;
    void* lpMaximumApplicationAddress;
    unsigned __int64 dwActiveProcessorMask;
    unsigned int dwNumberOfProcessors;
    unsigned int dwProcessorType;
    unsigned int dwAllocationGranularity;
    unsigned short wProcessorLevel;
    unsigned short wProcessorRevision;
};
extern "C" __declspec(dllimport) void __stdcall GetSystemInfo(SYSTEM_INFO_141a18070* lpSystemInfo);

namespace hkbInternal { namespace hks { namespace dlmalloc {

struct malloc_params
{
    volatile unsigned __int64 magic;
    unsigned __int64 page_size;
    unsigned __int64 granularity;
    unsigned __int64 mmap_threshold;
    unsigned __int64 trim_threshold;
    unsigned int default_mflags;
};

} } }

extern hkbInternal::hks::dlmalloc::malloc_params DAT_145b0a4d8; // mparams

namespace hkbInternal { namespace hks { namespace dlmalloc {

int FUN_141a18070()
{
    if (DAT_145b0a4d8.magic == 0)
    {
        SYSTEM_INFO_141a18070 system_info;
        GetSystemInfo(&system_info);
        unsigned __int64 psize = system_info.dwPageSize;
        unsigned __int64 gsize = system_info.dwAllocationGranularity;
        if ((gsize & (gsize - 1)) != 0 || (psize & (psize - 1)) != 0)
            __debugbreak();
        DAT_145b0a4d8.granularity = gsize;
        DAT_145b0a4d8.page_size = psize;
        DAT_145b0a4d8.mmap_threshold = 0x40000;
        DAT_145b0a4d8.trim_threshold = 0x200000;
        DAT_145b0a4d8.default_mflags = 5;
        unsigned __int64 s = __rdtsc() ^ 0x5555555555555555ull;
        s |= 8;
        s &= ~(unsigned __int64)7;
        DAT_145b0a4d8.magic = s;
    }
    return 1;
}

} } }
}   // namespace f4m_141a18070

// @f4 0x141a18110
namespace f4m_141a18110 {
// src: dlmalloc mstate (Havok's copy)
struct malloc_state {
    char unknown000[0x18];
    char* least_addr;
    char unknown020[0x358 - 0x20];
    size_t footprint;
    size_t max_footprint;
};

// src: dlmalloc malloc_chunk
struct malloc_chunk {
    size_t prev_foot;
    size_t head;
};

// src: dlmalloc mparams.page_size
extern size_t DAT_145b0a4e8;

char* FUN_141a176a0(malloc_state* m, size_t size);

// src: dlmalloc mmap_alloc
void* FUN_141a18110(malloc_state* m, size_t nb)
{
    size_t mmsize = (nb + 6 * sizeof(size_t) + 7 + (DAT_145b0a4e8 - 1)) & ~(DAT_145b0a4e8 - 1);
    if (mmsize > nb) {
        char* mm = FUN_141a176a0(m, mmsize);
        if (mm != (char*)~(size_t)0) {
            size_t offset = ((size_t)(mm + 16) & 7) == 0 ? 0 : ((8 - ((size_t)(mm + 16) & 7)) & 7);
            size_t psize = mmsize - offset - 0x20;
            malloc_chunk* p = (malloc_chunk*)(mm + offset);
            p->prev_foot = offset;
            p->head = psize;
            ((malloc_chunk*)((char*)p + psize))->head = 0xb;
            ((malloc_chunk*)((char*)p + psize + sizeof(size_t)))->head = 0;
            if (m->least_addr == 0 || mm < m->least_addr)
                m->least_addr = mm;
            if ((m->footprint += mmsize) > m->max_footprint)
                m->max_footprint = m->footprint;
            return (char*)p + 16;
        }
    }
    return 0;
}
}   // namespace f4m_141a18110

// @f4 0x141a181e0
namespace f4m_141a181e0 {
extern uint64_t DAT_145b0a4e8;

struct Block_141a181e0 {
    uint64_t unk00;
    uint64_t field08;
};

Block_141a181e0* FUN_141a181e0(Block_141a181e0* unused, Block_141a181e0* block, uint64_t ptr)
{
    uint64_t blockAddr = block->field08 & ~(uint64_t)7;
    uint64_t alignedPtr = ptr & ~(uint64_t)7;

    if (alignedPtr < 0x100)
        goto fail;
    if (blockAddr < ptr + 8)
        goto fail;
    if (blockAddr - ptr > DAT_145b0a4e8 * 2)
        goto fail;
    return block;
fail:
    return 0;
}
}   // namespace f4m_141a181e0

// @f4 0x141a18220
namespace f4m_141a18220 {
struct AllocBlock_141a18220
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

extern uint64_t DAT_145b0a4f8;

void FUN_141a18220(AllocBlock_141a18220* block, uint64_t address, uint64_t size)
{
    uint64_t align = address & 7;
    if (align == 0)
        align = 0;
    else
        align = (uint64_t)(-(int64_t)align) & 7;

    address += align;
    size -= align;

    block->unk28 = address;
    block->unk10 = size;

    *(uint64_t*)(address + 8) = size | 1;
    uint64_t marker = DAT_145b0a4f8;
    *(uint64_t*)(address + size + 8) = 0x48;
    block->unk30 = marker;
}
}   // namespace f4m_141a18220

// @f4 0x141a18270
namespace f4m_141a18270 {
struct malloc_chunk {
    malloc_chunk* prev_foot;
    size_t head;
    malloc_chunk* fd;
    malloc_chunk* bk;
};

struct malloc_state {
    uint32_t smallmap;
    uint32_t treemap;
    size_t dvsize;
    size_t topsize;
    char* least_addr;
    malloc_chunk* dv;
    malloc_chunk* top;
    size_t trim_check;
    size_t release_checks;
    size_t magic;
    malloc_chunk* smallbins[66];
};

void FUN_141a18270(malloc_state* m)
{
    for (uint32_t i = 0; i < 32; ++i) {
        malloc_chunk* bin = (malloc_chunk*)&m->smallbins[i << 1];
        bin->fd = bin->bk = bin;
    }
}
}   // namespace f4m_141a18270

// @f4 0x141a182a0
namespace f4m_141a182a0 {
namespace hkbInternal {
namespace hks {
namespace dlmalloc {

struct malloc_chunk {
    size_t prev_foot;
    size_t head;
    malloc_chunk* fd;
    malloc_chunk* bk;
};

struct malloc_tree_chunk {
    size_t prev_foot;
    size_t head;
    malloc_tree_chunk* fd;
    malloc_tree_chunk* bk;
    malloc_tree_chunk* child[2];
    malloc_tree_chunk* parent;
    uint32_t index;
};

struct malloc_segment {
    char* base;
    size_t size;
    malloc_segment* next;
    uint32_t sflags;
};

struct malloc_state {
    uint32_t smallmap;
    uint32_t treemap;
    size_t dvsize;
    size_t topsize;
    char* least_addr;
    malloc_chunk* dv;
    malloc_chunk* top;
    size_t trim_check;
    size_t release_checks;
    size_t magic;
    malloc_chunk* smallbins[66];
    malloc_tree_chunk* treebins[32];
    size_t footprint;
    size_t max_footprint;
    uint32_t mflags;
    malloc_segment seg;
};

static inline uint32_t compute_tree_index(size_t S) {
    size_t X = S >> 8;
    if (X == 0) {
        return 0;
    } else if (X > 0xffff) {
        return 31;
    } else {
        unsigned long K;
        _BitScanReverse(&K, static_cast<unsigned long>(X));
        return static_cast<uint32_t>((K << 1) + ((S >> (K + 7)) & 1));
    }
}

static inline malloc_chunk* align_as_chunk(char* A) {
    size_t a = reinterpret_cast<size_t>(A);
    size_t off = (a & 7) == 0 ? 0 : ((8 - (a & 7)) & 7);
    return reinterpret_cast<malloc_chunk*>(A + off);
}

// src: PC_PDB_2019 0x141a182a0
void* prepend_alloc(malloc_state* m, char* newbase, char* oldbase, size_t nb) {
    malloc_chunk* p = align_as_chunk(newbase);
    malloc_chunk* oldfirst = align_as_chunk(oldbase);
    size_t psize = static_cast<size_t>(reinterpret_cast<char*>(oldfirst) - reinterpret_cast<char*>(p));
    malloc_chunk* q = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) + nb);
    size_t qsize = psize - nb;
    p->head = nb | 3;

    if (oldfirst == m->top) {
        size_t tsize = m->topsize += qsize;
        m->top = q;
        q->head = tsize | 1;
    } else if (oldfirst == m->dv) {
        size_t dsize = m->dvsize += qsize;
        m->dv = q;
        q->head = dsize | 1;
        reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(q) + dsize)->prev_foot = dsize;
    } else {
        if ((oldfirst->head & 3) == 1) {
            size_t nsize = oldfirst->head & ~static_cast<size_t>(7);
            if ((nsize >> 3) < 32) {
                uint32_t idx = static_cast<uint32_t>(nsize >> 3);
                malloc_chunk* f = oldfirst->fd;
                malloc_chunk* b = oldfirst->bk;
                if (f == b) {
                    m->smallmap &= ~(1u << idx);
                } else {
                    f->bk = b;
                    b->fd = f;
                }
            } else {
                malloc_tree_chunk* tp = reinterpret_cast<malloc_tree_chunk*>(oldfirst);
                malloc_tree_chunk* xp = tp->parent;
                malloc_tree_chunk* r;
                if (tp->bk != tp) {
                    malloc_tree_chunk* f = tp->fd;
                    r = tp->bk;
                    f->bk = r;
                    r->fd = f;
                } else {
                    malloc_tree_chunk** rp;
                    if ((r = *(rp = &(tp->child[1]))) != 0 || (r = *(rp = &(tp->child[0]))) != 0) {
                        malloc_tree_chunk** cp;
                        while ((*(cp = &(r->child[1])) != 0) || (*(cp = &(r->child[0])) != 0)) {
                            r = *(rp = cp);
                        }
                        *rp = 0;
                    }
                }
                if (xp != 0) {
                    malloc_tree_chunk** h = &m->treebins[tp->index];
                    if (tp == *h) {
                        if ((*h = r) == 0) {
                            m->treemap &= ~(1u << tp->index);
                        }
                    } else {
                        if (xp->child[0] == tp) {
                            xp->child[0] = r;
                        } else {
                            xp->child[1] = r;
                        }
                    }
                    if (r != 0) {
                        r->parent = xp;
                        malloc_tree_chunk* c0;
                        malloc_tree_chunk* c1;
                        if ((c0 = tp->child[0]) != 0) {
                            r->child[0] = c0;
                            c0->parent = r;
                        }
                        if ((c1 = tp->child[1]) != 0) {
                            r->child[1] = c1;
                            c1->parent = r;
                        }
                    }
                }
            }
            oldfirst = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(oldfirst) + nsize);
            qsize += nsize;
        }
        oldfirst->head &= ~static_cast<size_t>(1);
        q->head = qsize | 1;
        reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(q) + qsize)->prev_foot = qsize;
        if ((qsize >> 3) < 32) {
            uint32_t sidx = static_cast<uint32_t>(qsize >> 3);
            malloc_chunk* b = reinterpret_cast<malloc_chunk*>(&m->smallbins[sidx << 1]);
            malloc_chunk* f = b;
            if ((m->smallmap & (1u << sidx)) == 0) {
                m->smallmap |= (1u << sidx);
            } else {
                f = b->fd;
            }
            b->fd = q;
            f->bk = q;
            q->fd = f;
            q->bk = b;
        } else {
            malloc_tree_chunk* tp = reinterpret_cast<malloc_tree_chunk*>(q);
            uint32_t tidx = compute_tree_index(qsize);
            tp->index = tidx;
            tp->child[0] = tp->child[1] = 0;
            malloc_tree_chunk** h = &m->treebins[tidx];
            if ((m->treemap & (1u << tidx)) == 0) {
                m->treemap |= (1u << tidx);
                *h = tp;
                tp->parent = reinterpret_cast<malloc_tree_chunk*>(h);
                tp->fd = tp->bk = tp;
            } else {
                malloc_tree_chunk* cur = *h;
                size_t k = qsize << ((tidx == 31) ? 0 : (static_cast<size_t>(63) - ((tidx >> 1) + 6)));
                for (;;) {
                    if ((cur->head & ~static_cast<size_t>(7)) != qsize) {
                        malloc_tree_chunk** c = &(cur->child[(k >> 63) & 1]);
                        k <<= 1;
                        if (*c != 0) {
                            cur = *c;
                        } else {
                            *c = tp;
                            tp->parent = cur;
                            tp->fd = tp->bk = tp;
                            break;
                        }
                    } else {
                        malloc_tree_chunk* f = cur->fd;
                        cur->fd = f->bk = tp;
                        tp->fd = f;
                        tp->bk = cur;
                        tp->parent = 0;
                        break;
                    }
                }
            }
        }
    }
    return &p->fd;
}

}  // namespace dlmalloc
}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a182a0

// @f4 0x141a18ae0
namespace f4m_141a18ae0 {
namespace hkbInternal {
namespace hks {
namespace dlmalloc {

struct malloc_chunk {
    size_t prev_foot;
    size_t head;
    malloc_chunk* fd;
    malloc_chunk* bk;
};

struct malloc_tree_chunk {
    size_t prev_foot;
    size_t head;
    malloc_tree_chunk* fd;
    malloc_tree_chunk* bk;
    malloc_tree_chunk* child[2];
    malloc_tree_chunk* parent;
    uint32_t index;
};

struct malloc_segment {
    char* base;
    size_t size;
    malloc_segment* next;
    uint32_t sflags;
};

struct malloc_state {
    uint32_t smallmap;
    uint32_t treemap;
    size_t dvsize;
    size_t topsize;
    char* least_addr;
    malloc_chunk* dv;
    malloc_chunk* top;
    size_t trim_check;
    size_t release_checks;
    size_t magic;
    malloc_chunk* smallbins[66];
    malloc_tree_chunk* treebins[32];
    size_t footprint;
    size_t max_footprint;
    uint32_t mflags;
    malloc_segment seg;
};

int hks_unmap(malloc_state* m, void* ptr, size_t size);

static inline uint32_t compute_tree_index(size_t S) {
    size_t X = S >> 8;
    if (X == 0) {
        return 0;
    } else if (X > 0xffff) {
        return 31;
    } else {
        unsigned long K;
        _BitScanReverse(&K, static_cast<unsigned long>(X));
        return static_cast<uint32_t>((K << 1) + ((S >> (K + 7)) & 1));
    }
}

// src: PC_PDB_2019 0x141a18ae0
size_t release_unused_segments(malloc_state* m) {
    size_t released = 0;
    int nsegs = 0;
    malloc_segment* pred = &m->seg;
    malloc_segment* sp = pred->next;
    while (sp != 0) {
        char* base = sp->base;
        size_t size = sp->size;
        malloc_segment* next = sp->next;
        ++nsegs;
        if ((sp->sflags & 1) != 0 && (sp->sflags & 8) == 0) {
            size_t align = (reinterpret_cast<size_t>(base) & 7) == 0
                ? 0
                : ((8 - (reinterpret_cast<size_t>(base) & 7)) & 7);
            malloc_chunk* p = reinterpret_cast<malloc_chunk*>(base + align);
            size_t psize = p->head & ~static_cast<size_t>(7);
            if ((p->head & 3) == 1 && reinterpret_cast<char*>(p) + psize >= base + size - 0x48) {
                malloc_tree_chunk* tp = reinterpret_cast<malloc_tree_chunk*>(p);
                if (p == m->dv) {
                    m->dv = 0;
                    m->dvsize = 0;
                } else {
                    malloc_tree_chunk* xp = tp->parent;
                    malloc_tree_chunk* r;
                    if (tp->bk != tp) {
                        malloc_tree_chunk* f = tp->fd;
                        r = tp->bk;
                        f->bk = r;
                        r->fd = f;
                    } else {
                        malloc_tree_chunk** rp;
                        if ((r = *(rp = &(tp->child[1]))) != 0 || (r = *(rp = &(tp->child[0]))) != 0) {
                            malloc_tree_chunk** cp;
                            while ((*(cp = &(r->child[1])) != 0) || (*(cp = &(r->child[0])) != 0)) {
                                r = *(rp = cp);
                            }
                            *rp = 0;
                        }
                    }
                    if (xp != 0) {
                        malloc_tree_chunk** h = &m->treebins[tp->index];
                        if (tp == *h) {
                            if ((*h = r) == 0) {
                                m->treemap &= ~(1u << tp->index);
                            }
                        } else {
                            if (xp->child[0] == tp) {
                                xp->child[0] = r;
                            } else {
                                xp->child[1] = r;
                            }
                        }
                        if (r != 0) {
                            r->parent = xp;
                            malloc_tree_chunk* c0;
                            malloc_tree_chunk* c1;
                            if ((c0 = tp->child[0]) != 0) {
                                r->child[0] = c0;
                                c0->parent = r;
                            }
                            if ((c1 = tp->child[1]) != 0) {
                                r->child[1] = c1;
                                c1->parent = r;
                            }
                        }
                    }
                }
                if (hks_unmap(m, base, size) == 0) {
                    released += size;
                    m->footprint -= size;
                    sp = pred;
                    sp->next = next;
                } else {
                    uint32_t idx = compute_tree_index(psize);
                    tp->index = idx;
                    tp->child[0] = tp->child[1] = 0;
                    malloc_tree_chunk** h = &m->treebins[idx];
                    if ((m->treemap & (1u << idx)) == 0) {
                        m->treemap |= (1u << idx);
                        *h = tp;
                        tp->parent = reinterpret_cast<malloc_tree_chunk*>(h);
                        tp->fd = tp->bk = tp;
                    } else {
                        malloc_tree_chunk* t = *h;
                        size_t k = psize << ((idx == 31) ? 0 : (static_cast<size_t>(63) - ((idx >> 1) + 6)));
                        for (;;) {
                            if ((t->head & ~static_cast<size_t>(7)) != psize) {
                                malloc_tree_chunk** c = &(t->child[(k >> 63) & 1]);
                                k <<= 1;
                                if (*c != 0) {
                                    t = *c;
                                } else {
                                    *c = tp;
                                    tp->parent = t;
                                    tp->fd = tp->bk = tp;
                                    break;
                                }
                            } else {
                                malloc_tree_chunk* f = t->fd;
                                t->fd = f->bk = tp;
                                tp->fd = f;
                                tp->bk = t;
                                tp->parent = 0;
                                break;
                            }
                        }
                    }
                }
            }
        }
        pred = sp;
        sp = next;
    }
    m->release_checks = (nsegs > 0xfff) ? nsegs : 0xfff;
    return released;
}

}  // namespace dlmalloc
}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a18ae0

// @f4 0x141a18f30
namespace f4m_141a18f30 {
namespace hkbInternal {
namespace hks {
namespace dlmalloc {

struct malloc_chunk {
    size_t prev_foot;
    size_t head;
    malloc_chunk* fd;
    malloc_chunk* bk;
};

struct malloc_tree_chunk {
    size_t prev_foot;
    size_t head;
    malloc_tree_chunk* fd;
    malloc_tree_chunk* bk;
    malloc_tree_chunk* child[2];
    malloc_tree_chunk* parent;
    uint32_t index;
};

struct malloc_segment {
    char* base;
    size_t size;
    malloc_segment* next;
    uint32_t sflags;
};

struct malloc_state {
    uint32_t smallmap;
    uint32_t treemap;
    size_t dvsize;
    size_t topsize;
    char* least_addr;
    malloc_chunk* dv;
    malloc_chunk* top;
    size_t trim_check;
    size_t release_checks;
    size_t magic;
    malloc_chunk* smallbins[66];
    malloc_tree_chunk* treebins[32];
    size_t footprint;
    size_t max_footprint;
    uint32_t mflags;
    malloc_segment seg;
};

static inline uint32_t compute_tree_index(size_t S) {
    size_t X = S >> 8;
    if (X == 0) {
        return 0;
    } else if (X > 0xffff) {
        return 31;
    } else {
        unsigned long K;
        _BitScanReverse(&K, static_cast<unsigned long>(X));
        return static_cast<uint32_t>((K << 1) + ((S >> (K + 7)) & 1));
    }
}

// src: PC_PDB_2019 0x141a18f30
void* tmalloc_large(malloc_state* m, size_t nb) {
    malloc_tree_chunk* v = 0;
    size_t rsize = 0 - nb;
    malloc_tree_chunk* t;
    uint32_t idx = compute_tree_index(nb);

    if ((t = m->treebins[idx]) != 0) {
        size_t sizebits = nb << ((idx == 31) ? 0 : (static_cast<size_t>(63) - ((idx >> 1) + 6)));
        malloc_tree_chunk* rst = 0;
        for (;;) {
            size_t trem = (t->head & ~static_cast<size_t>(7)) - nb;
            if (trem < rsize) {
                v = t;
                if ((rsize = trem) == 0) {
                    break;
                }
            }
            malloc_tree_chunk* rt = t->child[1];
            t = t->child[(sizebits >> 63) & 1];
            if (rt != 0 && rt != t) {
                rst = rt;
            }
            if (t == 0) {
                t = rst;
                break;
            }
            sizebits <<= 1;
        }
    }

    if (t == 0 && v == 0) {
        uint32_t leftbits = ((~static_cast<uint32_t>(0) << idx) << 1) & m->treemap;
        if (leftbits != 0) {
            uint32_t leastbit = leftbits & (0u - leftbits);
            unsigned long i;
            _BitScanForward(&i, leastbit);
            t = m->treebins[i];
        }
    }

    while (t != 0) {
        size_t trem = (t->head & ~static_cast<size_t>(7)) - nb;
        if (trem < rsize) {
            rsize = trem;
            v = t;
        }
        t = (t->child[0] != 0) ? t->child[0] : t->child[1];
    }

    if (v != 0 && rsize < m->dvsize - nb) {
        malloc_chunk* r = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(v) + nb);
        {
            malloc_tree_chunk* xp = v->parent;
            malloc_tree_chunk* rep;
            if (v->bk != v) {
                malloc_tree_chunk* f = v->fd;
                rep = v->bk;
                f->bk = rep;
                rep->fd = f;
            } else {
                malloc_tree_chunk** rp;
                if ((rep = *(rp = &(v->child[1]))) != 0 || (rep = *(rp = &(v->child[0]))) != 0) {
                    malloc_tree_chunk** cp;
                    while ((*(cp = &(rep->child[1])) != 0) || (*(cp = &(rep->child[0])) != 0)) {
                        rep = *(rp = cp);
                    }
                    *rp = 0;
                }
            }
            if (xp != 0) {
                malloc_tree_chunk** h = &m->treebins[v->index];
                if (v == *h) {
                    if ((*h = rep) == 0) {
                        m->treemap &= ~(1u << v->index);
                    }
                } else {
                    if (xp->child[0] == v) {
                        xp->child[0] = rep;
                    } else {
                        xp->child[1] = rep;
                    }
                }
                if (rep != 0) {
                    rep->parent = xp;
                    malloc_tree_chunk* c0;
                    malloc_tree_chunk* c1;
                    if ((c0 = v->child[0]) != 0) {
                        rep->child[0] = c0;
                        c0->parent = rep;
                    }
                    if ((c1 = v->child[1]) != 0) {
                        rep->child[1] = c1;
                        c1->parent = rep;
                    }
                }
            }
        }
        if (rsize < 0x20) {
            v->head = (rsize + nb) | 3;
            reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(v) + rsize + nb)->head |= 1;
        } else {
            v->head = nb | 3;
            r->head = rsize | 1;
            reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(r) + rsize)->prev_foot = rsize;
            if ((rsize >> 3) < 32) {
                uint32_t sidx = static_cast<uint32_t>(rsize >> 3);
                malloc_chunk* b = reinterpret_cast<malloc_chunk*>(&m->smallbins[sidx << 1]);
                malloc_chunk* f = b;
                if ((m->smallmap & (1u << sidx)) == 0) {
                    m->smallmap |= (1u << sidx);
                } else {
                    f = b->fd;
                }
                b->fd = r;
                f->bk = r;
                r->fd = f;
                r->bk = b;
            } else {
                malloc_tree_chunk* tp = reinterpret_cast<malloc_tree_chunk*>(r);
                uint32_t tidx = compute_tree_index(rsize);
                tp->index = tidx;
                tp->child[0] = tp->child[1] = 0;
                malloc_tree_chunk** h = &m->treebins[tidx];
                if ((m->treemap & (1u << tidx)) == 0) {
                    m->treemap |= (1u << tidx);
                    *h = tp;
                    tp->parent = reinterpret_cast<malloc_tree_chunk*>(h);
                    tp->fd = tp->bk = tp;
                } else {
                    malloc_tree_chunk* cur = *h;
                    size_t k = rsize << ((tidx == 31) ? 0 : (static_cast<size_t>(63) - ((tidx >> 1) + 6)));
                    for (;;) {
                        if ((cur->head & ~static_cast<size_t>(7)) != rsize) {
                            malloc_tree_chunk** c = &(cur->child[(k >> 63) & 1]);
                            k <<= 1;
                            if (*c != 0) {
                                cur = *c;
                            } else {
                                *c = tp;
                                tp->parent = cur;
                                tp->fd = tp->bk = tp;
                                break;
                            }
                        } else {
                            malloc_tree_chunk* f = cur->fd;
                            cur->fd = f->bk = tp;
                            tp->fd = f;
                            tp->bk = cur;
                            tp->parent = 0;
                            break;
                        }
                    }
                }
            }
        }
        return &v->fd;
    }
    return 0;
}

}  // namespace dlmalloc
}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a18f30
