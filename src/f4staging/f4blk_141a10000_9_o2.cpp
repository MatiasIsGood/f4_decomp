// src/f4staging/f4blk_141a10000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stddef.h>
#include <string.h>

// @f4 0x141a19300
namespace f4m_141a19300 {
// src: PC_PDB_2019 0x141a19300

namespace hkbInternal {
namespace hks {
namespace dlmalloc {

struct mchunk {
    uint64_t prev_foot;
    uint64_t head;
    mchunk* fd;
    mchunk* bk;
};

struct tchunk {
    uint64_t prev_foot;
    uint64_t head;
    tchunk* fd;
    tchunk* bk;
    tchunk* child[2];
    tchunk* parent;
    uint32_t index;
    uint32_t pad;
};

struct mstate {
    uint32_t smallmap;
    uint32_t treemap;
    uint64_t dvsize;
    uint64_t topsize;
    uint8_t* least_addr;
    mchunk* dv;
    uint8_t unk28[0x20];
    mchunk* smallbins[66];
    tchunk* treebins[32];
};

static inline void insert_small_chunk(mstate* m, mchunk* p, uint64_t s) {
    uint32_t i = static_cast<uint32_t>(s >> 3);
    mchunk* b = reinterpret_cast<mchunk*>(&m->smallbins[i * 2]);
    mchunk* f = b;
    uint32_t bit = 1u << i;
    if ((m->smallmap & bit) == 0) {
        m->smallmap |= bit;
    } else {
        f = b->fd;
    }
    b->fd = p;
    f->bk = p;
    p->fd = f;
    p->bk = b;
}

void* tmalloc_small(mstate* m, uint64_t nb) {
    tchunk* t;
    tchunk* v;
    uint64_t rsize;
    unsigned long i;
    uint32_t leastbit = m->treemap & static_cast<uint32_t>(-static_cast<int32_t>(m->treemap));
    _BitScanForward(&i, leastbit);
    v = t = m->treebins[i];
    rsize = (t->head & ~7ULL) - nb;

    while ((t = t->child[0] ? t->child[0] : t->child[1]) != nullptr) {
        uint64_t trem = (t->head & ~7ULL) - nb;
        if (trem < rsize) {
            rsize = trem;
            v = t;
        }
    }

    tchunk* r = reinterpret_cast<tchunk*>(reinterpret_cast<uint8_t*>(v) + nb);
    tchunk* x = v->bk;
    tchunk* xp = v->parent;
    if (x != v) {
        tchunk* f = v->fd;
        f->bk = x;
        x->fd = f;
    } else {
        tchunk** rp = &v->child[1];
        if ((x = *rp) != nullptr || (rp = &v->child[0], (x = *rp) != nullptr)) {
            tchunk** cp;
            tchunk* c;
            for (;;) {
                cp = &x->child[1];
                c = *cp;
                if (c == nullptr) {
                    cp = &x->child[0];
                    c = *cp;
                    if (c == nullptr) {
                        break;
                    }
                }
                rp = cp;
                x = c;
            }
            *rp = nullptr;
        }
    }
    if (xp != nullptr) {
        if (v == m->treebins[v->index]) {
            m->treebins[v->index] = x;
            if (x == nullptr) {
                m->treemap &= ~(1u << v->index);
            }
        } else {
            if (xp->child[0] == v) {
                xp->child[0] = x;
            } else {
                xp->child[1] = x;
            }
        }
        if (x != nullptr) {
            tchunk* f;
            x->parent = xp;
            if ((f = v->child[0]) != nullptr) {
                x->child[0] = f;
                f->parent = x;
            }
            if ((f = v->child[1]) != nullptr) {
                x->child[1] = f;
                f->parent = x;
            }
        }
    }

    if (rsize < 0x20) {
        v->head = (rsize + nb) | 3ULL;
        reinterpret_cast<mchunk*>(reinterpret_cast<uint8_t*>(v) + rsize + nb)->head |= 1ULL;
    } else {
        v->head = nb | 3ULL;
        r->head = rsize | 1ULL;
        reinterpret_cast<mchunk*>(reinterpret_cast<uint8_t*>(r) + rsize)->prev_foot = rsize;
        if (m->dvsize != 0) {
            insert_small_chunk(m, m->dv, m->dvsize);
        }
        m->dvsize = rsize;
        m->dv = reinterpret_cast<mchunk*>(r);
    }
    return reinterpret_cast<uint8_t*>(v) + 0x10;
}

}  // namespace dlmalloc
}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a19300

// @f4 0x141a197d0
namespace f4m_141a197d0 {
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int FUN_141a197d0()
{
    return 0;
}
}   // namespace f4m_141a197d0

// @f4 0x141a197e0
namespace f4m_141a197e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141a197e0()
{
}
}   // namespace f4m_141a197e0

// @f4 0x141a197f0
namespace f4m_141a197f0 {
namespace hkbInternal {
    struct lua_State;
}

namespace hkbInternal { namespace hks {
    void pushCompatibilityErrorString(hkbInternal::lua_State*, char);
}}

namespace hkbInternal {
    // src: PC_PDB_2019 0x141a52750
    void hksi_lua_pushlstring(hkbInternal::lua_State*, const char*, unsigned __int64);

    // src: PC_PDB_2019 0x141a036c0
    void hksi_lua_concat(hkbInternal::lua_State*, int);
}

// src: PC_PDB_2019 0x141a197f0 (function name)
// src: PDB 1.10.155 (parameter names)
void hkbInternal::hks::pushCompatibilityErrorString(hkbInternal::lua_State* s, char bits)
{
    int value;

    hkbInternal::hksi_lua_pushlstring(s, "Header mismatch when loading bytecode. The following build settings differ:", 0x4b);
    value = 1;
    if ((bits & 1U) == 0)
    {
        hkbInternal::hksi_lua_pushlstring(s, " HKS_GETGLOBAL_MEMOIZATION", 0x1a);
        value = 2;
    }
    if ((bits & 2U) == 0)
    {
        hkbInternal::hksi_lua_pushlstring(s, " HKS_STRUCTURE_EXTENSION_ON", 0x1b);
        value = value + 1;
    }
    if ((bits & 4U) != 0)
    {
        hkbInternal::hksi_lua_pushlstring(s, " HKS_SELF", 9);
        value = value + 1;
    }
    if ((bits & 8U) != 0)
    {
        hkbInternal::hksi_lua_pushlstring(s, " HKS_WITHDOUBLES", 0x10);
        value = value + 1;
    }
    if ((bits & 0x10U) != 0)
    {
        hkbInternal::hksi_lua_pushlstring(s, " HKS_WITHNATIVEINT", 0x12);
        value = value + 1;
    }
    hkbInternal::hksi_lua_concat(s, value);
}
}   // namespace f4m_141a197f0

// @f4 0x141a198d0
namespace f4m_141a198d0 {
struct Object_141a198d0;
struct Object2_141a198d0;
struct Object3_141a198d0;

struct Object_141a198d0
{
    void* m0; 
    void* m8; 
    void* m10; 
    uint8_t pad18[0x50];
    int m68; 
    uint8_t pad6c[0xc];
    void* m78; 
    void* m80; 
    unsigned char m88; 
    uint8_t pad89[0x3];
    int m8c; 
};

struct Object2_141a198d0
{
    uint8_t pad0[0x10];
    Object3_141a198d0* m10; 
};

struct Object3_141a198d0
{
    uint8_t pad0[0x158];
    void* m158; 
};

void FUN_141a1ade0(void*, void*, void*, void*, void*, void*);

void* FUN_141a198d0(Object_141a198d0* apArg1, Object2_141a198d0* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, void* apArg7)
{
    apArg1->m0 = apArg2;
    FUN_141a1ade0(&apArg1->m10, apArg2, apArg3, apArg4, apArg5, apArg6);
    apArg1->m68 = 0;
    apArg1->m80 = apArg7;
    apArg1->m78 = 0;
    apArg1->m88 = 0;
    apArg1->m8c = 0;
    apArg1->m8 = apArg2->m10->m158;
    apArg2->m10->m158 = apArg1;
    apArg1->m10 = apArg1;
    return apArg1;
}
}   // namespace f4m_141a198d0

// @f4 0x141a19960
namespace f4m_141a19960 {
// src: PC_PDB_2019 0x141a19960

namespace hkbInternal
{
class HksCompilerSettings;

namespace hks
{
class BytecodeReader;
class Method;

class HksGlobal
{
public:
    unsigned char m_reserved[0x158];
    BytecodeReader* m_bytecodeReader;
};

struct lua_State
{
    unsigned char m_reserved[16];
    HksGlobal* m_global;
};

class BytecodeReader
{
public:
    class Reader
    {
    public:
        void FUN_141a1ae30();

    private:
        unsigned char m_reserved[88];
    };

    ~BytecodeReader();

private:
    lua_State* m_state;
    BytecodeReader* m_next;
    Reader m_reader;
    unsigned int m_ccallDepth;
    const char* m_chunkName;
    Method* m_method;
    const HksCompilerSettings* m_compilerSettings;
    char m_formatVersion;
    int m_prototypesDataPlace;
};

BytecodeReader::~BytecodeReader()
{
    m_state->m_global->m_bytecodeReader = m_next;
    m_reader.FUN_141a1ae30();
}
}
}
}   // namespace f4m_141a19960

// @f4 0x141a19990
namespace f4m_141a19990 {
namespace hkbInternal
{
struct HksObject
{
    int t;
    void* value;
};
struct lua_State
{
    char stateHeader[0x48];
    struct ApiStack
    {
        HksObject* top;
        HksObject* base;
    } m_apistack;
};
void hksi_lua_createtable(lua_State*, int, int);
void hksi_lua_pushlstring(lua_State*, const char*, size_t);
const void* hksi_lua_topointer(lua_State*, int);
namespace hks
{
extern const char DAT_142df6840[], DAT_142df4050[], DAT_142df6850[], DAT_142df6898[], DAT_142df68d0[],
    DAT_142df69b0[];
void pushCompatibilityErrorString(lua_State*, char);
enum AllocTypes
{
    ALLOC_METHOD = 5
};
void* getMemoryNoSweep(lua_State*, size_t, AllocTypes);
class InternString;
struct Method
{
    char gcHeader[16];
    char body[64];
};
class BytecodeReader;
struct StructProto
{
    static int undumpPrototypes(lua_State*, int, BytecodeReader*);
};
struct HashTable
{
    char tableHeader[0x1c];
    unsigned lastIndex;
};
struct HksCompilerSettings
{
    char options[24];
    unsigned sharingMode;
};
struct BytecodeHeader
{
    char signature[4];
    char version, format, endian, intSize, sizeTSize, instructionSize, numberSize, integral, compatibility,
        shared;
};
// This specialization reads exactly four bytes into a signed integer.
extern int FUN_141a1afc0(void*, int&);
class BytecodeReader
{
  public:
    int readBytecode(const char* name);

  protected:
    class Reader
    {
        friend class BytecodeReader;

      protected:
        template <int width> int readBytes(char*, size_t);
        char input[0x34];
        int swapEndian;
        int sizeTSize;
        char bufferState[0x1c];
        __forceinline int checkInt(int ok, int& value, int expected)
        {
            value = 0;
            return ok && FUN_141a1afc0(this, value) && value == expected;
        }
        __forceinline int checkType(int ok, int& value, int tag, const char* expected)
        {
            ok = checkInt(ok, value, tag);
            value = 0;
            if (!ok || !FUN_141a1afc0(this, value))
                return 0;
            const int length = value;
            char typeName[32];
            return readBytes<1>(typeName, length) && !typeName[length - 1] && !strcmp(typeName, expected);
        }
    };
    lua_State* m_state;
    void* m_input;
    Reader m_reader;
    unsigned m_depth;
    const char* m_name;
    Method* m_function;
    HksCompilerSettings* m_settings;
    char m_format;
    int m_storagePlace;
    int readFunction(Method*, InternString*);
    int updateStructBytecodes(Method*);
};

// src: PC_PDB_2019 0x141a19990
int BytecodeReader::readBytecode(const char* name)
{
    hksi_lua_createtable(m_state, 0, 0);
    m_storagePlace = int(m_state->m_apistack.top - m_state->m_apistack.base);
    m_name = name == DAT_142df4050 ? DAT_142df6840 : name;
    BytecodeHeader header;
    int ok = m_reader.readBytes<1>(reinterpret_cast<char*>(&header), sizeof(header));
    if (ok)
    {
        ok = !memcmp(header.signature, DAT_142df4050, 4) && header.version == 0x51;
        m_format = header.format;
        ok = ok && m_format == 14;
        m_reader.swapEndian = header.endian != 1;
        ok = ok && header.intSize == 4 && (header.sizeTSize == 4 || header.sizeTSize == 8);
        m_reader.sizeTSize = header.sizeTSize;
        ok = ok && header.instructionSize == 4 && header.numberSize == 4 && !header.integral;
        if (ok)
        {
            if (header.compatibility != 3)
            {
                pushCompatibilityErrorString(m_state, header.compatibility);
                return 0;
            }
            if (m_settings->sharingMode == 2)
            {
                if (header.shared != 1)
                {
                    hksi_lua_pushlstring(m_state, DAT_142df6850, 64);
                    return 0;
                }
            }
            else if (m_settings->sharingMode <= 1)
            {
                if (header.shared)
                {
                    hksi_lua_pushlstring(m_state, DAT_142df6898, 55);
                    return 0;
                }
                if (m_settings->sharingMode == 1 && m_reader.swapEndian)
                {
                    hksi_lua_pushlstring(m_state, DAT_142df68d0, 64);
                    return 0;
                }
            }
        }
        int value;
        ok = m_reader.checkInt(ok, value, 13);
        ok = m_reader.checkType(ok, value, 0, "TNIL");
        ok = m_reader.checkType(ok, value, 1, "TBOOLEAN");
        ok = m_reader.checkType(ok, value, 2, "TLIGHTUSERDATA");
        ok = m_reader.checkType(ok, value, 3, "TNUMBER");
        ok = m_reader.checkType(ok, value, 4, "TSTRING");
        ok = m_reader.checkType(ok, value, 5, "TTABLE");
        ok = m_reader.checkType(ok, value, 6, "TFUNCTION");
        ok = m_reader.checkType(ok, value, 7, "TUSERDATA");
        ok = m_reader.checkType(ok, value, 8, "TTHREAD");
        ok = m_reader.checkType(ok, value, 9, "TIFUNCTION");
        ok = m_reader.checkType(ok, value, 10, "TCFUNCTION");
        ok = m_reader.checkType(ok, value, 11, "TUI64");
        ok = m_reader.checkType(ok, value, 12, "TSTRUCT");
    }
    if (!ok)
    {
        hksi_lua_pushlstring(m_state, "Header mismatch when loading bytecode.", 38);
    }
    else
    {
        m_function = static_cast<Method*>(getMemoryNoSweep(m_state, sizeof(Method), ALLOC_METHOD));
        memset(m_function->body, 0, sizeof(m_function->body));
        ok = readFunction(m_function, 0) && StructProto::undumpPrototypes(m_state, m_storagePlace, this);
        const HashTable* table = static_cast<const HashTable*>(hksi_lua_topointer(m_state, m_storagePlace));
        if (table->lastIndex + 1)
        {
            if (m_settings->sharingMode == 0)
                ok = ok && updateStructBytecodes(m_function);
            else
            {
                hksi_lua_pushlstring(m_state, DAT_142df69b0, 83);
                return 0;
            }
        }
    }
    return ok;
}
}
}
}   // namespace f4m_141a19990
