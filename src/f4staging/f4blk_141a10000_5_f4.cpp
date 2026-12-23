// src/f4staging/f4blk_141a10000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a15d70
namespace f4m_141a15d70 {
namespace hkbInternal {
struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};
namespace LuaPlus {
class LuaState;
class LuaObject {
public:
    LuaObject(const LuaObject& src);
    ~LuaObject();
    LuaObject operator[](int index) const;
    LuaObject FUN_141a43f10(int index) const;   // LuaObject::GetByType<int>
    LuaState* m_state;      // 00
    HksObject m_object;     // 08
    LuaObject* m_next;      // 18
    LuaObject* m_prev;      // 20
};
}
}

// src: PC_PDB_2019 0x141a15d70
hkbInternal::LuaPlus::LuaObject hkbInternal::LuaPlus::LuaObject::operator[](int index) const {
    return FUN_141a43f10(index);
}
}   // namespace f4m_141a15d70
