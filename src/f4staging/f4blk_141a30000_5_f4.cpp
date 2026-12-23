// src/f4staging/f4blk_141a30000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a35fc0
namespace f4m_141a35fc0 {
namespace hkbInternal {

struct lua_State;
struct HksFile;

typedef void* (*HksAllocFn)(void* ud, void* ptr, size_t osize, size_t nsize);

HksAllocFn hksi_lua_getallocf(lua_State* L, void** ud);
HksFile* hksf_fopen(const char* filename, const char* mode, HksAllocFn alloc, void* ud);
int hksi_luaL_error(lua_State* L, const char* fmt, ...);

extern const char DAT_142dfa440[];      // fopen mode
extern const char DAT_142dfa470[];      // header text

namespace hks {

class Visitor
{
public:
    Visitor(lua_State* L) : m_unused(0), m_L(L) {}
    virtual ~Visitor();
    void visit(lua_State* L);

    void* m_unused;         // 0x08
    lua_State* m_L;         // 0x10
};

class HeapVisualizer : public Visitor
{
public:
    HeapVisualizer(lua_State* L, const char* filename);

    HksFile* m_file;        // 0x18
    lua_State* m_root;      // 0x20

private:
    void write(const char* fmt, ...);
};

// src: PC_PDB_2019 0x141a35fc0
HeapVisualizer::HeapVisualizer(lua_State* L, const char* filename)
    : Visitor(L), m_root(L)
{
    void* allocatorUD;
    HksAllocFn allocator = hksi_lua_getallocf(L, &allocatorUD);
    m_file = hksf_fopen(filename, DAT_142dfa440, allocator, allocatorUD);
    if (!m_file)
    {
        hksi_luaL_error(m_root, "Error opening %s in HeapVisualizer", filename);
        return;
    }
    write(DAT_142dfa470);
    visit(m_root);
}

}}
}   // namespace f4m_141a35fc0
