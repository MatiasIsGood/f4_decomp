// src/f4staging/f4blk_141a40000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a48cb0
namespace f4m_141a48cb0 {
namespace hkbInternal {
struct lua_State;
namespace hks {
// src: reasoned
class Visitor {
public:
    virtual ~Visitor() {}
    void* m_unused;
    lua_State* m_state;
    Visitor(lua_State* s) : m_unused(0), m_state(s) {}
    void visit(lua_State* s);
};

// src: PC_PDB_2019 0x141a48cb0
class MemoryAllocationsByType : public Visitor {
public:
    unsigned long long m_bytes[23];
    unsigned long long m_count[23];
    MemoryAllocationsByType(lua_State* s, const char* filename);
    virtual ~MemoryAllocationsByType() {}
private:
    void print(lua_State* s, const char* filename);
};

MemoryAllocationsByType::MemoryAllocationsByType(lua_State* s, const char* filename) : Visitor(s) {
    for (int i = 0; i < 23; ++i) {
        m_bytes[i] = 0;
        m_count[i] = 0;
    }
    visit(s);
    print(s, filename);
}
} }
}   // namespace f4m_141a48cb0
