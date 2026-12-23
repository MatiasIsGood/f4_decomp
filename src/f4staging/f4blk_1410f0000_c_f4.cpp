// src/f4staging/f4blk_1410f0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1410fcf80
namespace f4m_1410fcf80 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A behavior that waits.  src: RTTI (name); layout src: reasoned (8 bytes)
class CombatBehaviorIdle {
public:
    CombatBehaviorIdle(float duration = 0.25f) { FUN_1410c5060(duration); }

    // CombatBehaviorIdle::CombatBehaviorIdle(float)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorIdle* FUN_1410c5060(float duration);

    uint8_t data[8];
};

// A behavior that waits while it keeps moving.  src: RTTI
class CombatBehaviorMovementIdle : public CombatBehaviorIdle {
public:
    CombatBehaviorMovementIdle(float duration = 0.25f) : CombatBehaviorIdle(duration) {}
};

// Makes room for a CombatBehaviorMovementIdle on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorMovementIdle>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorMovementIdle) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorMovementIdle();
    return object;
}
}   // namespace f4m_1410fcf80

// @f4 0x1410fcfe0
namespace f4m_1410fcfe0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    template <class T, class A1>
    ObjectPtr Allocate(A1& a1);

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A behavior that waits.  src: RTTI (name); layout src: reasoned (8 bytes)
class CombatBehaviorIdle {
public:
    CombatBehaviorIdle(float duration = 0.25f) { FUN_1410c5060(duration); }

    // CombatBehaviorIdle::CombatBehaviorIdle(float)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorIdle* FUN_1410c5060(float duration);

    uint8_t data[8];
};

// A behavior that waits while it keeps moving.  src: RTTI
class CombatBehaviorMovementIdle : public CombatBehaviorIdle {
public:
    CombatBehaviorMovementIdle(float duration = 0.25f) : CombatBehaviorIdle(duration) {}
};

// Makes room for a CombatBehaviorMovementIdle on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorMovementIdle, float>(float& a1)
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorMovementIdle) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorMovementIdle(a1);
    return object;
}
}   // namespace f4m_1410fcfe0
