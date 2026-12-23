// src/f4staging/f4blk_141a30000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a36760
namespace f4m_141a36760 {
// Display names of the chunk allocation types, indexed like the counters below.
extern const char* DAT_14383b730[23];

namespace hkbInternal {
struct lua_State;
struct HksFile;
typedef void* (*lua_Alloc)(void* userData, void* block, size_t oldSize, size_t newSize);
lua_Alloc hksi_lua_getallocf(lua_State* L, void** userData);
HksFile* hksf_fopen(const char* name, const char* mode, lua_Alloc allocator, void* userData);
int hksf_fprintf(HksFile* file, const char* format, ...);
int hksf_fclose(HksFile* file, bool flush);

namespace hks {
struct Visitor {
    void* m_link;
    void* m_owner;
    void* m_extra;
};

class MemoryAllocationsByType : public Visitor {
public:
    unsigned __int64 m_bytes[23];
    unsigned __int64 m_count[23];

private:
    void print(lua_State* L, const char* filename);
};

// src: PC_PDB_2019 0x141a36760
// Writes the per-type allocation table and the total to a text file.
void MemoryAllocationsByType::print(lua_State* L, const char* filename)
{
    void* allocatorUD;
    lua_Alloc allocator = hksi_lua_getallocf(L, &allocatorUD);
    HksFile* file = hksf_fopen(filename, "w", allocator, allocatorUD);
    if (!file) {
        return;
    }
    unsigned __int64 total = 0;
    for (int i = 0; i < 23; ++i) {
        total += m_bytes[i];
    }
    hksf_fprintf(file, "[   count | total bytes | percent ]\n");
    for (int i = 0; i < 23; ++i) {
        unsigned int bytes = (unsigned int)m_bytes[i];
        hksf_fprintf(file, "[ %7lu | %11lu |   %5.2f ] %s\n", (unsigned int)m_count[i], bytes,
                     (double)bytes / (double)total * 100.0, DAT_14383b730[i]);
    }
    hksf_fprintf(file, "%5.2fkb live data in heap\n", (double)total / 1024.0);
    hksf_fclose(file, true);
}
}
}
}   // namespace f4m_141a36760

// @f4 0x141a36d30
namespace f4m_141a36d30 {
struct Value_141a36d30
{
    uint32_t type;   
    uint32_t unk04;
    float value;     
};

int FUN_141a36d30(const Value_141a36d30* v)
{
    if ((v->type & 0xf) != 3)
        return -1;

    int truncated = (int)v->value;
    float back = (float)truncated;
    if (back == v->value)
        return truncated;

    return -1;
}
}   // namespace f4m_141a36d30
