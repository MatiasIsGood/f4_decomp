// src/f4staging/f4blk_141a10000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdio.h>
#include <stdarg.h>
#include <windows.h>
#include <intrin.h>
#include <ctype.h>
#include <stddef.h>
#include <cstddef>
#include <cstdint>
#include <stdlib.h>

// @f4 0x141a17000
namespace f4m_141a17000 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{

void FUN_141a17000(char const* format, char* args)
{
    char buffer[1000];
    _vsnprintf_s(buffer, 1000, (size_t)-1, format, (va_list)args);
    OutputDebugStringA(buffer);
}

}
}   // namespace f4m_141a17000

// @f4 0x141a17040
namespace f4m_141a17040 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142df6570[];

Object* FUN_141a17040(Object* apArg1)
{
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142df6570;
    return apArg1;
}
}   // namespace f4m_141a17040

// @f4 0x141a17060
namespace f4m_141a17060 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142df6570[];
void FUN_141a170c0(Object*);

void* FUN_141a17060(Object* apArg1)
{
    apArg1->m8 = 0;
    apArg1->m0 = DAT_142df6570;
    apArg1->m10 = 0;
    FUN_141a170c0(apArg1);
    return apArg1;
}
}   // namespace f4m_141a17060

// @f4 0x141a170a0
namespace f4m_141a170a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142df6570[];
void FUN_141a17130(Object*);

void FUN_141a170a0(Object* apArg1)
{
    apArg1->m0 = DAT_142df6570;
    FUN_141a17130(apArg1);
}
}   // namespace f4m_141a170a0

// @f4 0x141a170c0
namespace f4m_141a170c0 {
struct Object_141a170c0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    void* field08;
};

extern char DAT_142df65c4;

void* FUN_141a03340(void* arg, void** out);
void* FUN_141a16c30(void* arg, const char* name, void* a, void* b);

bool FUN_141a170c0(Object_141a170c0* self, void* arg1, void* arg2)
{
    self->unk10();

    void* local;
    void* result = FUN_141a03340(arg1, &local);
    void* created = FUN_141a16c30(arg2, &DAT_142df65c4, result, local);
    self->field08 = created;
    return created != 0;
}
}   // namespace f4m_141a170c0

// @f4 0x141a17130
namespace f4m_141a17130 {
// addr: 0x141a17130
// src: reasoned from the guarded tail call

namespace hkbInternal
{
    struct HksFile;
    int hksf_fclose(HksFile* file, bool close);
}

struct Object_141a17130
{
    uint64_t unk00;
    hkbInternal::HksFile* file;
    uint8_t enabled;
};

void FUN_141a17130(Object_141a17130* self)
{
    if (self->file != 0 && self->enabled != 0)
        hkbInternal::hksf_fclose(self->file, true);
}
}   // namespace f4m_141a17130

// @f4 0x141a17160
namespace f4m_141a17160 {
// src: PC_PDB_2019 0x141a17160

namespace hkbInternal
{
    struct HksFile
    {
    };

    // The printf-style helper of the Lua file interface.
    int hksf_fprintf(HksFile* pFile, char const* pfmt, ...);

    namespace LuaPlus
    {
        // A Lua output file; the file handle sits at offset 8.
        class LuaStateOutFile
        {
        public:
            virtual void Print(char const* pfmt, ...);

        private:
            HksFile* m_pFile;
        };

        // src: PC_PDB_2019 0x141a17160
        void LuaStateOutFile::Print(char const* pfmt, ...)
        {
            va_list args;
            va_start(args, pfmt);
            hksf_fprintf(m_pFile, pfmt, args);
            va_end(args);
        }
    }
}
}   // namespace f4m_141a17160

// @f4 0x141a171b0
namespace f4m_141a171b0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal { namespace LuaPlus {

struct LuaStateOutFile
{
    virtual void* unknown000(unsigned int flags);
    virtual bool unknown008(void* state, const char* filename);
    virtual void unknown010();
    virtual void unknown018(const char* format, ...);
};

}}

void FUN_141a171b0(hkbInternal::LuaPlus::LuaStateOutFile* object, unsigned int indentLevel)
{
    char spaces[500];
    unsigned int index = 0;
    for (; index < indentLevel; ++index)
        spaces[index] = 9;
    spaces[index] = 0;
    object->unknown018(spaces);
}
}   // namespace f4m_141a171b0

// @f4 0x141a17200
namespace f4m_141a17200 {
namespace hkbInternal {

struct lua_State;

namespace LuaPlus {

// src: PC_PDB_2019 0x141a17200
void hks_default_luaplus_errorFunc(lua_State*, const char* msg)
{
    fprintf(stderr, "LuaFunction Error: %s\n", msg);
    __debugbreak();
}

}
}
}   // namespace f4m_141a17200

// @f4 0x141a17230
namespace f4m_141a17230 {
// An output stream with a printf-style virtual writer; the class is not identified yet.
class Unknown141a17230Writer {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Printf(const char* format, ...);
};

// Writes a string in double quotes, escaping quotes, backslashes, control characters and unprintable bytes.
void FUN_141a17230(Unknown141a17230Writer* writer, const char* text, size_t length)
{
    writer->Printf("%c", '"');
    for (; length--; ++text) {
        switch (*text) {
        case '"':
        case '\\':
            writer->Printf("\\%c", *text);
            break;
        case '\a':
            writer->Printf("\\a");
            break;
        case '\b':
            writer->Printf("\\b");
            break;
        case '\f':
            writer->Printf("\\f");
            break;
        case '\n':
            writer->Printf("\\n");
            break;
        case '\r':
            writer->Printf("\\r");
            break;
        case '\t':
            writer->Printf("\\t");
            break;
        case '\v':
            writer->Printf("\\v");
            break;
        default:
            if (isprint(static_cast<unsigned char>(*text))) {
                writer->Printf("%c", *text);
            } else {
                writer->Printf("\\x%02x", static_cast<unsigned char>(*text));
            }
            break;
        }
    }
    writer->Printf("%c", '"');
}
}   // namespace f4m_141a17230

// @f4 0x141a17410
namespace f4m_141a17410 {
extern "C" __declspec(dllimport) int isdigit(int ch);
extern "C" __declspec(dllimport) int isalnum(int ch);

extern const char DAT_142c57b00[];
extern const char DAT_142db955c[];
extern const char DAT_142d38004[];

namespace hkbInternal
{
struct lua_State;
struct HksObject;

float hks_obj_tonumber(lua_State* state, const HksObject* object);
const char* hks_obj_tolstring(lua_State* state, HksObject* object, unsigned __int64* length);

namespace LuaPlus
{
struct LuaStateOutFile
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void Print(const char* format, ...);
};

struct LuaObject
{
    lua_State* m_state;
    uint32_t m_type;

    unsigned __int64 ObjLen() const;
};
}
}

extern void FUN_141a17230(hkbInternal::LuaPlus::LuaStateOutFile* file, const char* str, unsigned __int64 len);

namespace hkbInternal
{
namespace LuaPlus
{
// src: PC_PDB_2019 0x141a17410
void WriteKey(LuaStateOutFile* file, LuaObject* key)
{
    uint32_t kind = key->m_type & 0xf;

    if (kind == 3)
    {
        float value = hks_obj_tonumber(key->m_state, reinterpret_cast<const HksObject*>(&key->m_type));
        return file->Print("[%.16g]", value);
    }

    if (kind == 4)
    {
        const char* text = hks_obj_tolstring(key->m_state, reinterpret_cast<HksObject*>(&key->m_type), 0);
        const char* p = text;
        bool valid = true;
        if (isdigit(*p))
            valid = false;

        for (; *p; ++p)
        {
            if (!isalnum(*p) && *p != '_')
            {
                valid = false;
                break;
            }
        }

        if (valid)
        {
            const char* name = hks_obj_tolstring(key->m_state, reinterpret_cast<HksObject*>(&key->m_type), 0);
            file->Print(DAT_142c57b00, name);
            return;
        }

        file->Print(DAT_142db955c);
        unsigned __int64 len = key->ObjLen();
        const char* rest = hks_obj_tolstring(key->m_state, reinterpret_cast<HksObject*>(&key->m_type), 0);
        FUN_141a17230(file, rest, len);
        file->Print(DAT_142d38004);
    }
}
}
}
}   // namespace f4m_141a17410

// @f4 0x141a17560
namespace f4m_141a17560 {
extern const char DAT_142df6670[];

// src: PC_PDB_2019 0x141a17560 hkbInternal::hksDefaultErrorFunction
int FUN_141a17560(void* a, int b, void* c, int e, void* f, void* g)
{
  printf(DAT_142df6670, e, f, c, g, a, b);
  return 1;
}
}   // namespace f4m_141a17560

// @f4 0x141a175b0
namespace f4m_141a175b0 {
void* FUN_141a175b0(void* unused, void* source, size_t size, size_t alignment)
{
    void* result = 0;

    if (alignment != 0)
    {
        result = _aligned_malloc(alignment, 0x10);

        if (source != 0)
            memcpy(result, source, size);
    }

    if (source != 0)
        _aligned_free(source);

    return result;
}
}   // namespace f4m_141a175b0

// @f4 0x141a17620
namespace f4m_141a17620 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    void* hks_defaultAllocator(void*, void*, unsigned __int64, unsigned __int64);
}

typedef void* (*Allocator)(void*, void*, unsigned __int64, unsigned __int64);

struct AllocatedBlock
{
    uint8_t unknown000[8];
    Allocator allocator;
    void* source;
};

void* FUN_141a17620(void* allocator, void* source)
{
    Allocator chosen = allocator ? (Allocator)allocator : &hkbInternal::hks_defaultAllocator;
    AllocatedBlock* block;
    if (chosen)
    {
        block = (AllocatedBlock*)chosen(source, nullptr, 0, 0x18);
        if (block)
        {
            block->allocator = chosen;
            block->source = source;
        }
    }
    else
    {
        block = nullptr;
    }
    return block;
}
}   // namespace f4m_141a17620

// @f4 0x141a17680
namespace f4m_141a17680 {
void FUN_141a17680(void* object)
{
    struct Caller {
        uint8_t unknown000[8];
        void (*unknown008)(void*, void*, uint32_t, uint32_t);
        void* unknown010;
    };
    Caller* caller = static_cast<Caller*>(object);
    caller->unknown008(caller->unknown010, object, 0x18, 0);
}
}   // namespace f4m_141a17680

// @f4 0x141a176a0
namespace f4m_141a176a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal { namespace hks { namespace dlmalloc {

class malloc_state
{
public:
    uint8_t unknown000[0x390];
    void* (*unknown390)(void*, uint64_t, uint64_t, uint64_t);
    void* unknown398;
    uint8_t unknown3a0[0x10];
    uint64_t unknown3b0;
    uint64_t (*unknown3b8)(malloc_state*);
};

} } }

using namespace hkbInternal::hks::dlmalloc;

void* FUN_141a176a0(malloc_state* object, uint64_t size)
{
    if (object->unknown3b8(object) >= size)
    {
        void* context = object->unknown398;
        void* result = object->unknown390(context, 0, 0, size);
        if (result)
        {
            object->unknown3b0 += size;
            return result;
        }
    }
    return (void*)-1;
}
}   // namespace f4m_141a176a0

// @f4 0x141a17700
namespace f4m_141a17700 {
// addr: 0x141a17700
// src: reasoned

struct State141a17700 {
    uint8_t unk000[0x390];
    uint64_t unk390;
    uint64_t unk398;
    uint8_t unk3a0[0x10];
    uint64_t unk3b0;
};

typedef uint64_t (*Callback_141a17700)(uint64_t, void*, uint64_t, uint64_t);

int FUN_141a17700(State141a17700* state, void* arg, uint64_t amount)
{
    Callback_141a17700 callback = (Callback_141a17700)state->unk390;
    callback(state->unk398, arg, amount, 0);
    state->unk3b0 -= amount;
    return 0;
}
}   // namespace f4m_141a17700

// @f4 0x141a17740
namespace f4m_141a17740 {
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

extern "C" void* FUN_141a19300(malloc_state* m, size_t nb);
extern "C" void* FUN_141a18f30(malloc_state* m, size_t nb);
extern "C" void* FUN_141a18870(malloc_state* m, size_t nb);

// src: PC_PDB_2019 0x141a17740
void* hks_mspace_malloc(void* msp, size_t bytes) {
    malloc_state* m = static_cast<malloc_state*>(msp);
    void* mem;
    size_t nb;

    if (bytes <= 0xf0) {
        nb = (bytes < 0x17) ? 0x20 : ((bytes + 0xf) & ~static_cast<size_t>(7));
        uint32_t idx = static_cast<uint32_t>(nb >> 3);
        uint32_t smallbits = m->smallmap >> idx;

        if ((smallbits & 3) != 0) {
            idx += ~smallbits & 1;
            malloc_chunk* b = reinterpret_cast<malloc_chunk*>(&m->smallbins[idx << 1]);
            malloc_chunk* p = b->fd;
            malloc_chunk* f = p->fd;
            if (b == f) {
                m->smallmap &= ~(1u << idx);
            } else {
                b->fd = f;
                f->bk = b;
            }
            size_t psize = static_cast<size_t>(idx << 3);
            p->head = psize | 3;
            reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) + psize)->head |= 1;
            return &p->fd;
        } else if (nb > m->dvsize) {
            if (smallbits != 0) {
                uint32_t leftbits = (smallbits << idx) & ((~static_cast<uint32_t>(0) << idx) << 1);
                uint32_t leastbit = leftbits & (0u - leftbits);
                unsigned long i;
                _BitScanForward(&i, leastbit);
                malloc_chunk* b = reinterpret_cast<malloc_chunk*>(&m->smallbins[i << 1]);
                malloc_chunk* p = b->fd;
                malloc_chunk* f = p->fd;
                if (b == f) {
                    m->smallmap &= ~(1u << i);
                } else {
                    b->fd = f;
                    f->bk = b;
                }
                size_t psize = static_cast<size_t>(i << 3);
                size_t rsize = psize - nb;
                if (rsize < 0x20) {
                    p->head = psize | 3;
                    reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) + psize)->head |= 1;
                } else {
                    p->head = nb | 3;
                    malloc_chunk* r = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) + nb);
                    r->head = rsize | 1;
                    reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(r) + rsize)->prev_foot = rsize;
                    if (m->dvsize != 0) {
                        malloc_chunk* dv = m->dv;
                        size_t dvsize = m->dvsize;
                        uint32_t dvidx = static_cast<uint32_t>(dvsize >> 3);
                        malloc_chunk* dvb = reinterpret_cast<malloc_chunk*>(&m->smallbins[dvidx << 1]);
                        malloc_chunk* dvf = dvb;
                        if ((m->smallmap & (1u << dvidx)) == 0) {
                            m->smallmap |= (1u << dvidx);
                        } else {
                            dvf = dvb->fd;
                        }
                        dvb->fd = dv;
                        dvf->bk = dv;
                        dv->fd = dvf;
                        dv->bk = dvb;
                    }
                    m->dvsize = rsize;
                    m->dv = r;
                }
                return &p->fd;
            } else if (m->treemap != 0 && (mem = FUN_141a19300(m, nb)) != 0) {
                return mem;
            }
        }
    } else if (bytes >= (0 - static_cast<size_t>(0x80))) {
        nb = ~static_cast<size_t>(0);
    } else {
        nb = (bytes + 0xf) & ~static_cast<size_t>(7);
        if (m->treemap != 0 && (mem = FUN_141a18f30(m, nb)) != 0) {
            return mem;
        }
    }

    if (nb <= m->dvsize) {
        size_t rsize = m->dvsize - nb;
        malloc_chunk* p = m->dv;
        if (rsize >= 0x20) {
            malloc_chunk* r = m->dv = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) + nb);
            m->dvsize = rsize;
            r->head = rsize | 1;
            reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(r) + rsize)->prev_foot = rsize;
            p->head = nb | 3;
        } else {
            size_t dvs = m->dvsize;
            m->dvsize = 0;
            m->dv = 0;
            p->head = dvs | 3;
            reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) + dvs)->head |= 1;
        }
        return &p->fd;
    } else if (nb < m->topsize) {
        size_t rsize = m->topsize -= nb;
        malloc_chunk* p = m->top;
        malloc_chunk* r = m->top = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) + nb);
        r->head = rsize | 1;
        p->head = nb | 3;
        return &p->fd;
    }

    return FUN_141a18870(m, nb);
}

}  // namespace dlmalloc
}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a17740

// @f4 0x141a17a30
#pragma push_macro("CINUSE_BIT")
#pragma push_macro("CORRUPTION_ERROR_ACTION")
#pragma push_macro("FLAG_BITS")
#pragma push_macro("INUSE_BITS")
#pragma push_macro("MMAP_FOOT_PAD")
#pragma push_macro("NSMALLBINS")
#pragma push_macro("NTREEBINS")
#pragma push_macro("PINUSE_BIT")
#pragma push_macro("POSTACTION")
#pragma push_macro("PREACTION")
#pragma push_macro("RTCHECK")
#pragma push_macro("SIZE_T_BITSIZE")
#pragma push_macro("SIZE_T_ONE")
#pragma push_macro("SMALLBIN_SHIFT")
#pragma push_macro("TREEBIN_SHIFT")
#pragma push_macro("USAGE_ERROR_ACTION")
#pragma push_macro("chunk_minus_offset")
#pragma push_macro("chunk_plus_offset")
#pragma push_macro("chunksize")
#pragma push_macro("cinuse")
#pragma push_macro("clear_pinuse")
#pragma push_macro("clear_smallmap")
#pragma push_macro("clear_treemap")
#pragma push_macro("idx2bit")
#pragma push_macro("is_mmapped")
#pragma push_macro("is_small")
#pragma push_macro("leftshift_for_tree_index")
#pragma push_macro("mark_smallmap")
#pragma push_macro("mark_treemap")
#pragma push_macro("mem2chunk")
#pragma push_macro("ok_address")
#pragma push_macro("ok_inuse")
#pragma push_macro("ok_magic")
#pragma push_macro("ok_next")
#pragma push_macro("ok_pinuse")
#pragma push_macro("pinuse")
#pragma push_macro("set_foot")
#pragma push_macro("set_free_with_pinuse")
#pragma push_macro("set_size_and_pinuse_of_free_chunk")
#pragma push_macro("should_trim")
#pragma push_macro("small_index")
#pragma push_macro("smallbin_at")
#pragma push_macro("smallmap_is_marked")
#pragma push_macro("treebin_at")
#pragma push_macro("treemap_is_marked")
namespace f4m_141a17a30 {
// Havok Script's embedded copy of Doug Lea's dlmalloc (public domain), built
// INSECURE, without FOOTERS and without locks.
namespace hkbInternal { namespace hks { namespace dlmalloc {

typedef unsigned int bindex_t;
typedef unsigned int binmap_t;

struct malloc_chunk
{
    size_t prev_foot;
    size_t head;
    malloc_chunk* fd;
    malloc_chunk* bk;
};
typedef malloc_chunk* mchunkptr;
typedef malloc_chunk* sbinptr;

struct malloc_tree_chunk
{
    size_t prev_foot;
    size_t head;
    malloc_tree_chunk* fd;
    malloc_tree_chunk* bk;
    malloc_tree_chunk* child[2];
    malloc_tree_chunk* parent;
    bindex_t index;
};
typedef malloc_tree_chunk* tchunkptr;
typedef malloc_tree_chunk* tbinptr;

struct malloc_state
{
    binmap_t smallmap;
    binmap_t treemap;
    size_t dvsize;
    size_t topsize;
    char* least_addr;
    mchunkptr dv;
    mchunkptr top;
    size_t trim_check;
    size_t release_checks;
    size_t magic;
    mchunkptr smallbins[(32 + 1) * 2];
    tbinptr treebins[32];
    size_t footprint;
};
typedef malloc_state* mstate;

int hks_unmap(malloc_state* m, void* ptr, size_t size);
size_t release_unused_segments(malloc_state* m);
int FUN_141a18e00(malloc_state* m, size_t pad);

#define SIZE_T_ONE ((size_t)1)
#define SIZE_T_BITSIZE (sizeof(size_t) << 3)
#define PINUSE_BIT (SIZE_T_ONE)
#define CINUSE_BIT ((size_t)2)
#define INUSE_BITS (PINUSE_BIT | CINUSE_BIT)
#define FLAG_BITS ((size_t)7)
#define MMAP_FOOT_PAD ((size_t)0x20)
#define NSMALLBINS (32U)
#define NTREEBINS (32U)
#define SMALLBIN_SHIFT (3U)
#define TREEBIN_SHIFT (8U)

#define mem2chunk(mem) ((mchunkptr)((char*)(mem) - 0x10))
#define chunksize(p) ((p)->head & ~(FLAG_BITS))
#define cinuse(p) ((p)->head & CINUSE_BIT)
#define pinuse(p) ((p)->head & PINUSE_BIT)
#define is_mmapped(p) (((p)->head & INUSE_BITS) == 0)
#define chunk_plus_offset(p, s) ((mchunkptr)(((char*)(p)) + (s)))
#define chunk_minus_offset(p, s) ((mchunkptr)(((char*)(p)) - (s)))
#define clear_pinuse(p) ((p)->head &= ~PINUSE_BIT)
#define set_foot(p, s) (((mchunkptr)((char*)(p) + (s)))->prev_foot = (s))
#define set_size_and_pinuse_of_free_chunk(p, s) ((p)->head = (s | PINUSE_BIT), set_foot(p, s))
#define set_free_with_pinuse(p, s, n) (clear_pinuse(n), set_size_and_pinuse_of_free_chunk(p, s))

#define is_small(s) (((s) >> SMALLBIN_SHIFT) < NSMALLBINS)
#define small_index(s) (bindex_t)((s) >> SMALLBIN_SHIFT)
#define smallbin_at(M, i) ((sbinptr)((char*)&((M)->smallbins[(i) << 1])))
#define treebin_at(M, i) (&((M)->treebins[i]))
#define idx2bit(i) ((binmap_t)(1) << (i))
#define mark_smallmap(M, i) ((M)->smallmap |= idx2bit(i))
#define clear_smallmap(M, i) ((M)->smallmap &= ~idx2bit(i))
#define smallmap_is_marked(M, i) ((M)->smallmap & idx2bit(i))
#define mark_treemap(M, i) ((M)->treemap |= idx2bit(i))
#define clear_treemap(M, i) ((M)->treemap &= ~idx2bit(i))
#define treemap_is_marked(M, i) ((M)->treemap & idx2bit(i))
#define leftshift_for_tree_index(i) ((i == NTREEBINS - 1) ? 0 : ((SIZE_T_BITSIZE - SIZE_T_ONE) - (((i) >> 1) + TREEBIN_SHIFT - 2)))
#define RTCHECK(e) (1)
#define ok_address(M, a) (1)
#define ok_next(b, n) (1)
#define ok_inuse(p) (1)
#define ok_pinuse(p) (1)
#define ok_magic(M) (1)
#define PREACTION(M) (0)
#define POSTACTION(M)
#define USAGE_ERROR_ACTION(m, p) abort()
#define CORRUPTION_ERROR_ACTION(m) abort()
#define should_trim(M, s) ((s) > (M)->trim_check)

static __forceinline bindex_t compute_tree_index(size_t S)
{
    bindex_t I;
    size_t X = S >> TREEBIN_SHIFT;
    if (X == 0)
        I = 0;
    else if (X > 0xFFFF)
        I = NTREEBINS - 1;
    else {
        unsigned int K;
        _BitScanReverse((unsigned long*)&K, (unsigned long)X);
        I = (bindex_t)((K << 1) + ((S >> (K + (TREEBIN_SHIFT - 1)) & 1)));
    }
    return I;
}

static __forceinline void insert_small_chunk(mstate M, mchunkptr P, size_t S)
{
    bindex_t I = small_index(S);
    mchunkptr B = smallbin_at(M, I);
    mchunkptr F = B;
    if (!smallmap_is_marked(M, I))
        mark_smallmap(M, I);
    else if (RTCHECK(ok_address(M, B->fd)))
        F = B->fd;
    else {
        CORRUPTION_ERROR_ACTION(M);
    }
    B->fd = P;
    F->bk = P;
    P->fd = F;
    P->bk = B;
}

static __forceinline void unlink_small_chunk(mstate M, mchunkptr P, size_t S)
{
    mchunkptr F = P->fd;
    mchunkptr B = P->bk;
    bindex_t I = small_index(S);
    if (F == B)
        clear_smallmap(M, I);
    else if (RTCHECK((F == smallbin_at(M, I) || ok_address(M, F)) &&
                     (B == smallbin_at(M, I) || ok_address(M, B)))) {
        F->bk = B;
        B->fd = F;
    }
    else {
        CORRUPTION_ERROR_ACTION(M);
    }
}

static __forceinline void insert_large_chunk(mstate M, tchunkptr X, size_t S)
{
    tbinptr* H;
    bindex_t I = compute_tree_index(S);
    H = treebin_at(M, I);
    X->index = I;
    X->child[0] = X->child[1] = 0;
    if (!treemap_is_marked(M, I)) {
        mark_treemap(M, I);
        *H = X;
        X->parent = (tchunkptr)H;
        X->fd = X->bk = X;
    }
    else {
        tchunkptr T = *H;
        size_t K = S << leftshift_for_tree_index(I);
        for (;;) {
            if (chunksize(T) != S) {
                tchunkptr* C = &(T->child[(K >> (SIZE_T_BITSIZE - SIZE_T_ONE)) & 1]);
                K <<= 1;
                if (*C != 0)
                    T = *C;
                else if (RTCHECK(ok_address(M, C))) {
                    *C = X;
                    X->parent = T;
                    X->fd = X->bk = X;
                    break;
                }
                else {
                    CORRUPTION_ERROR_ACTION(M);
                    break;
                }
            }
            else {
                tchunkptr F = T->fd;
                if (RTCHECK(ok_address(M, T) && ok_address(M, F))) {
                    T->fd = F->bk = X;
                    X->fd = F;
                    X->bk = T;
                    X->parent = 0;
                    break;
                }
                else {
                    CORRUPTION_ERROR_ACTION(M);
                    break;
                }
            }
        }
    }
}

static __forceinline void unlink_large_chunk(mstate M, tchunkptr X)
{
    tchunkptr XP = X->parent;
    tchunkptr R;
    if (X->bk != X) {
        tchunkptr F = X->fd;
        R = X->bk;
        if (RTCHECK(ok_address(M, F))) {
            F->bk = R;
            R->fd = F;
        }
        else {
            CORRUPTION_ERROR_ACTION(M);
        }
    }
    else {
        tchunkptr* RP;
        if (((R = *(RP = &(X->child[1]))) != 0) ||
            ((R = *(RP = &(X->child[0]))) != 0)) {
            tchunkptr* CP;
            while ((*(CP = &(R->child[1])) != 0) ||
                   (*(CP = &(R->child[0])) != 0)) {
                R = *(RP = CP);
            }
            if (RTCHECK(ok_address(M, RP)))
                *RP = 0;
            else {
                CORRUPTION_ERROR_ACTION(M);
            }
        }
    }
    if (XP != 0) {
        tbinptr* H = treebin_at(M, X->index);
        if (X == *H) {
            if ((*H = R) == 0)
                clear_treemap(M, X->index);
        }
        else if (RTCHECK(ok_address(M, XP))) {
            if (XP->child[0] == X)
                XP->child[0] = R;
            else
                XP->child[1] = R;
        }
        else
            CORRUPTION_ERROR_ACTION(M);
        if (R != 0) {
            if (RTCHECK(ok_address(M, R))) {
                tchunkptr C0, C1;
                R->parent = XP;
                if ((C0 = X->child[0]) != 0) {
                    if (RTCHECK(ok_address(M, C0))) {
                        R->child[0] = C0;
                        C0->parent = R;
                    }
                    else
                        CORRUPTION_ERROR_ACTION(M);
                }
                if ((C1 = X->child[1]) != 0) {
                    if (RTCHECK(ok_address(M, C1))) {
                        R->child[1] = C1;
                        C1->parent = R;
                    }
                    else
                        CORRUPTION_ERROR_ACTION(M);
                }
            }
            else
                CORRUPTION_ERROR_ACTION(M);
        }
    }
}

static __forceinline void unlink_chunk(mstate M, mchunkptr P, size_t S)
{
    if (is_small(S))
        unlink_small_chunk(M, P, S);
    else {
        tchunkptr TP = (tchunkptr)(P);
        unlink_large_chunk(M, TP);
    }
}

}}}

namespace hkbInternal { namespace hks { namespace dlmalloc {

// src: PC_PDB_2019 0x141a17a30
void hks_mspace_free(void* msp, void* mem)
{
    if (mem != 0) {
        mchunkptr p = mem2chunk(mem);
        mstate fm = (mstate)msp;
        if (!ok_magic(fm)) {
            USAGE_ERROR_ACTION(fm, p);
            return;
        }
        if (!PREACTION(fm)) {
            if (RTCHECK(ok_address(fm, p) && ok_inuse(p))) {
                size_t psize = chunksize(p);
                mchunkptr next = chunk_plus_offset(p, psize);
                if (!pinuse(p)) {
                    size_t prevsize = p->prev_foot;
                    if (is_mmapped(p)) {
                        psize += prevsize + MMAP_FOOT_PAD;
                        if (hks_unmap(fm, (char*)p - prevsize, psize) == 0)
                            fm->footprint -= psize;
                        goto postaction;
                    }
                    else {
                        mchunkptr prev = chunk_minus_offset(p, prevsize);
                        psize += prevsize;
                        p = prev;
                        if (RTCHECK(ok_address(fm, prev))) {
                            if (p != fm->dv) {
                                unlink_chunk(fm, p, prevsize);
                            }
                            else if ((next->head & INUSE_BITS) == INUSE_BITS) {
                                fm->dvsize = psize;
                                set_free_with_pinuse(p, psize, next);
                                goto postaction;
                            }
                        }
                        else
                            goto erroraction;
                    }
                }

                if (RTCHECK(ok_next(p, next) && ok_pinuse(next))) {
                    if (!cinuse(next)) {
                        if (next == fm->top) {
                            size_t tsize = fm->topsize += psize;
                            fm->top = p;
                            p->head = tsize | PINUSE_BIT;
                            if (p == fm->dv) {
                                fm->dv = 0;
                                fm->dvsize = 0;
                            }
                            if (should_trim(fm, tsize))
                                FUN_141a18e00(fm, 0);
                            goto postaction;
                        }
                        else if (next == fm->dv) {
                            size_t dsize = fm->dvsize += psize;
                            fm->dv = p;
                            set_size_and_pinuse_of_free_chunk(p, dsize);
                            goto postaction;
                        }
                        else {
                            size_t nsize = chunksize(next);
                            psize += nsize;
                            unlink_chunk(fm, next, nsize);
                            set_size_and_pinuse_of_free_chunk(p, psize);
                            if (p == fm->dv) {
                                fm->dvsize = psize;
                                goto postaction;
                            }
                        }
                    }
                    else
                        set_free_with_pinuse(p, psize, next);

                    if (is_small(psize)) {
                        insert_small_chunk(fm, p, psize);
                    }
                    else {
                        tchunkptr tp = (tchunkptr)p;
                        insert_large_chunk(fm, tp, psize);
                        if (--fm->release_checks == 0)
                            release_unused_segments(fm);
                    }
                    goto postaction;
                }
            }
        erroraction:
            USAGE_ERROR_ACTION(fm, p);
        postaction:
            POSTACTION(fm);
        }
    }
}

}}}
}   // namespace f4m_141a17a30
#pragma pop_macro("CINUSE_BIT")
#pragma pop_macro("CORRUPTION_ERROR_ACTION")
#pragma pop_macro("FLAG_BITS")
#pragma pop_macro("INUSE_BITS")
#pragma pop_macro("MMAP_FOOT_PAD")
#pragma pop_macro("NSMALLBINS")
#pragma pop_macro("NTREEBINS")
#pragma pop_macro("PINUSE_BIT")
#pragma pop_macro("POSTACTION")
#pragma pop_macro("PREACTION")
#pragma pop_macro("RTCHECK")
#pragma pop_macro("SIZE_T_BITSIZE")
#pragma pop_macro("SIZE_T_ONE")
#pragma pop_macro("SMALLBIN_SHIFT")
#pragma pop_macro("TREEBIN_SHIFT")
#pragma pop_macro("USAGE_ERROR_ACTION")
#pragma pop_macro("chunk_minus_offset")
#pragma pop_macro("chunk_plus_offset")
#pragma pop_macro("chunksize")
#pragma pop_macro("cinuse")
#pragma pop_macro("clear_pinuse")
#pragma pop_macro("clear_smallmap")
#pragma pop_macro("clear_treemap")
#pragma pop_macro("idx2bit")
#pragma pop_macro("is_mmapped")
#pragma pop_macro("is_small")
#pragma pop_macro("leftshift_for_tree_index")
#pragma pop_macro("mark_smallmap")
#pragma pop_macro("mark_treemap")
#pragma pop_macro("mem2chunk")
#pragma pop_macro("ok_address")
#pragma pop_macro("ok_inuse")
#pragma pop_macro("ok_magic")
#pragma pop_macro("ok_next")
#pragma pop_macro("ok_pinuse")
#pragma pop_macro("pinuse")
#pragma pop_macro("set_foot")
#pragma pop_macro("set_free_with_pinuse")
#pragma pop_macro("set_size_and_pinuse_of_free_chunk")
#pragma pop_macro("should_trim")
#pragma pop_macro("small_index")
#pragma pop_macro("smallbin_at")
#pragma pop_macro("smallmap_is_marked")
#pragma pop_macro("treebin_at")
#pragma pop_macro("treemap_is_marked")

// @f4 0x141a17ef0
namespace f4m_141a17ef0 {
void FUN_141a17740(void* a, void* b);
void FUN_141a194f0(void* a, void* b, void* c);

void FUN_141a17ef0(void* a, void* b, void* c)
{
    if (b == 0)
        return FUN_141a17740(a, c);
    return FUN_141a194f0(a, b, c);
}
}   // namespace f4m_141a17ef0

// @f4 0x141a17f10
namespace f4m_141a17f10 {
struct Object_141a17f10
{
    void* unk00;
    uint64_t size;
    Object_141a17f10* next;
    uint32_t flags;
};

struct Owner_141a17f10
{
    uint8_t unk00[0x370];
    Object_141a17f10 first;
};

int FUN_141a17700(Owner_141a17f10* owner, void* data, uint64_t size);

uint64_t FUN_141a17f10(Owner_141a17f10* owner)
{
    uint64_t total = 0;
    Object_141a17f10* entry = &owner->first;
    while (entry != 0)
    {
        uint32_t flags = entry->flags;
        void* data = entry->unk00;
        uint64_t size = entry->size;
        entry = entry->next;
        if ((flags & 1) != 0 && (flags & 8) == 0)
        {
            if (FUN_141a17700(owner, data, size) == 0)
                total += size;
        }
    }
    return total;
}
}   // namespace f4m_141a17f10

// @f4 0x141a17f90
namespace f4m_141a17f90 {
// malloc_params of the dlmalloc allocator; magic is checked by every entry point
struct MParams_141a17f90 {
    volatile unsigned __int64 magic;
    unsigned __int64 page_size;
};

extern "C" MParams_141a17f90 DAT_145b0a4d8;

extern "C" void FUN_141a18070();

// malloc_state; the segment flags live at this offset
struct MState_141a17f90 {
    char pad0[0x388];
    int sflags; // src: reasoned
};

extern "C" MState_141a17f90* FUN_141a196a0(char* base, unsigned __int64 capacity);

namespace hkbInternal {
namespace hks {
namespace dlmalloc {

// src: PC_PDB_2019 0x141a17f90
void* hks_create_mspace_with_base(void* base, unsigned __int64 capacity, int locked)
{
    (void)locked;
    if (DAT_145b0a4d8.magic == 0)
        FUN_141a18070();
    if (capacity <= 0x420 || capacity >= (unsigned __int64)(-0x420LL - (__int64)DAT_145b0a4d8.page_size))
        return 0;
    MState_141a17f90* mspace = FUN_141a196a0((char*)base, capacity);
    mspace->sflags = 8;
    return mspace;
}

}
}
}
}   // namespace f4m_141a17f90
