// src/f4staging/f4blk_141a30000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a361a0
namespace f4m_141a361a0 {
namespace hkbInternal
{
struct HksFile;
struct lua_State;

namespace hks
{
class InternString;
class HashTable;
struct Metatable;
}

struct HksObject
{
    unsigned int t;
    union
    {
        void* ptr;
        hks::InternString* str;
        float number;
    } v;
};

namespace hks
{
enum
{
    TNIL = 0,
    TSTRING = 4
};

enum Metamethod
{
    TM_MODE = 0
};

struct ChunkHeader
{
    unsigned __int64 m_header0;
    unsigned __int64 m_header1;
};

struct GenericChunkHeader
{
    unsigned __int64 m_flags;
};

class InternString : public GenericChunkHeader
{
public:
    unsigned __int64 m_lengthbits;
    unsigned int m_hash;
    char m_data[30];
};

class HashTable : public ChunkHeader
{
public:
    HksObject getNext(HksObject* key);

    Metatable* m_meta;
};

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod event);

inline unsigned int typeOf(HksObject obj)
{
    return obj.t & 0xf;
}

inline InternString* stringOf(HksObject obj)
{
    return obj.v.str;
}

// hkbInternal::hks::heavy (0x141a36740): does the value refer to a collectable object. A file-static of the same unit
// in the original (it has no entry in the shared symbol map), so it is defined here; the caller relies on its register
// use (r8 stays live across the call), as the game's code does.
static bool FUN_141a36740(const HksObject* o)
{
    unsigned int type = o->t & 0xf;
    return (type >= 4 && type <= 10) || type == 12;
}

class Visitor
{
public:
    virtual ~Visitor();

protected:
    virtual void pre(HashTable* obj);

    unsigned char m_unk08[0x18 - 8];
};

class HeapVisualizer : public Visitor
{
protected:
    virtual void pre(HashTable* obj);

private:
    void write(const char* format, ...);
    void print_object_start(void* obj, const char* type);
    void print_link(void* obj, const char* name);
    void print_field_link(int index, void* obj, bool weak);

    HksFile* m_file;
    lua_State* m_root;
};

// src: PC_PDB_2019 0x141a361a0
void HeapVisualizer::pre(HashTable* obj)
{
    print_object_start(obj, "HashTable");
    if (obj->m_meta)
        print_link(obj->m_meta, "(metatable)");

    // Q14: the locals live in an inner block, so the closing write() is a tail call as in the game
    {
        unsigned int mode = 0;
        HksObject key;
        HksObject value;
        key.t = TNIL;
        int index = 1;
        if (obj->m_meta)
        {
            HksObject modeObj = HKS_METATABLE_GET(m_root, obj->m_meta, TM_MODE);
            if (typeOf(modeObj) == TSTRING)
            {
                InternString* modeString = stringOf(modeObj);
                unsigned __int64 length = modeString->m_lengthbits & 0x3fffffffffffffffull;
                for (const char* p = modeString->m_data; length > 0; ++p, --length)
                {
                    if (*p == 'k')
                        mode |= 2;
                    else if (*p == 'v')
                        mode |= 1;
                }
            }
        }
        bool weakKeys = (mode >> 1) & 1;
        bool weakValues = mode & 1;
        while (((value = obj->getNext(&key)).t & 0xf) != TNIL)
        {
            if (FUN_141a36740(&key) || FUN_141a36740(&value))
            {
                if (FUN_141a36740(&key))
                    print_field_link(index, key.v.ptr, weakKeys);
                if (FUN_141a36740(&value))
                    print_field_link(index, value.v.ptr, weakValues);
                ++index;
            }
        }
    }
    write("\t</object>\n");
}
}
}
}   // namespace f4m_141a361a0

// @f4 0x141a36490
namespace f4m_141a36490 {
extern const char DAT_142dfa590[];   // the closure's upvalue-count line format
extern const char DAT_142dfa4e8[];   // the object end line

namespace hkbInternal
{
struct HksFile;

struct HksObject
{
    unsigned int t;
    union
    {
        void* ptr;
        float number;
    } v;
};

struct lua_State
{
    unsigned char m_header[0x70];
    HksObject globals;
};

namespace hks
{
class HashTable;

struct ChunkHeader
{
    unsigned __int64 m_header0;
    unsigned __int64 m_header1;
};

struct Method : ChunkHeader
{
    unsigned short m_numUpvals;
};

struct UpValue : ChunkHeader
{
    unsigned char m_unk10[0x20 - 0x10];
    HksObject* m_v;
};

struct HksClosure : ChunkHeader
{
    struct MethodCache
    {
        unsigned char m_data[0x17];
    };

    Method* m_method;
    HashTable* m_env;
    unsigned char m_mayHaveUpvalues;
    MethodCache m_cache;
    UpValue* m_upvalues[1];
};

// hkbInternal::hks::heavy (0x141a36740): does the value refer to a collectable object
static bool FUN_141a36740(const HksObject* o)
{
    unsigned int type = o->t & 0xf;
    return (type >= 4 && type <= 10) || type == 12;
}

class Visitor
{
public:
    virtual ~Visitor();

protected:
    virtual void pre(HksClosure* obj);

    unsigned char m_unk08[0x18 - 8];
};

class HeapVisualizer : public Visitor
{
protected:
    virtual void pre(HksClosure* obj);

private:
    void write(const char* format, ...);
    void print_object_start(void* obj, const char* type);
    void print_link(void* obj, const char* name);

    HksFile* m_file;
    lua_State* m_root;
};

// src: PC_PDB_2019 0x141a36490
void HeapVisualizer::pre(HksClosure* obj)
{
    print_object_start(obj, "HksClosure");
    write(DAT_142dfa590, obj->m_method->m_numUpvals);
    print_link(obj->m_method, "method");
    for (int i = 0; i < obj->m_method->m_numUpvals; ++i)
    {
        HksObject* v = obj->m_upvalues[i]->m_v;
        if (FUN_141a36740(v))
            print_link(v->v.ptr, "upvalue");
    }
    if (obj->m_env != m_root->globals.v.ptr)
        print_link(obj->m_env, "environment");
    write(DAT_142dfa4e8);
}
}
}
}   // namespace f4m_141a36490

// @f4 0x141a36da0
namespace f4m_141a36da0 {
extern const unsigned char DAT_142df50b0[256];   // hks log2 table: ceil(log2(x + 1)) of one byte

namespace hkbInternal
{
namespace hks
{
class InternString;
class HashTable;
}

struct HksObject
{
    unsigned int t;
    union Value
    {
        void* ptr;
        hks::InternString* str;
        hks::HashTable* table;
        float number;
        bool boolean;
    } v;
};

namespace hks
{
enum
{
    TNUMBER = 3
};

// hkbInternal::hks toIntIndex (0x141a36d30): the array index a number key stands for, else -1
static int FUN_141a36d30(const HksObject* key)
{
    if ((key->t & 0xf) == TNUMBER)
    {
        int k = static_cast<int>(key->v.number);
        if (static_cast<float>(k) == key->v.number)
            return k;
    }
    return -1;
}

inline unsigned int ceilLog2(unsigned int x)
{
    x--;
    int l = 0;
    while (x >= 256)
    {
        l += 8;
        x >>= 8;
    }
    return l + DAT_142df50b0[x];
}

// src: PC_PDB_2019 0x141a36da0
bool updateIntegerCounts(const HksObject* key, int* slicedIntCount)
{
    int k = FUN_141a36d30(key);
    if (0 < k && k <= 0x1000000)
    {
        slicedIntCount[ceilLog2(k)]++;
        return true;
    }
    return false;
}
}
}
}   // namespace f4m_141a36da0
