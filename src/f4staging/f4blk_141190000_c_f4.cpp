// src/f4staging/f4blk_141190000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14119c980
namespace f4m_14119c980 {
struct BSFixedString {
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct Node {
    char header[8];
    char name[8];
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
Node* FUN_14119e180(void* owner, bool flag);
void FUN_141b41fc0(void* destination, const BSFixedString& source);
void FUN_1410cb9e0(Node* node, void* context);
void FUN_1410c95a0(void* result, void* name, void* context);

// Creates a named node, labels it and registers it.
void* FUN_14119c980(void* result, void* name, void* owner, void* context)
{
    Node* node = FUN_14119e180(owner, true);
    char buffer[260];
    FormatTextBuffer(buffer, 260, "ConditionalNode - %s", name);
    FUN_141b41fc0(node->name, BSFixedString(buffer));
    FUN_1410cb9e0(node, context);
    FUN_1410c95a0(result, name, context);
    return result;
}
}   // namespace f4m_14119c980

// @f4 0x14119ca30
namespace f4m_14119ca30 {
struct BSFixedString {
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct Node {
    char header[8];
    char name[8];
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
Node* FUN_14119e220(void* owner, bool flag);
void FUN_141b41fc0(void* destination, const BSFixedString& source);
void FUN_1410cb9e0(Node* node, void* context);
void FUN_1410c95a0(void* result, void* name, void* context);

// Creates a named node, labels it and registers it.
void* FUN_14119ca30(void* result, void* name, void* owner, void* context)
{
    Node* node = FUN_14119e220(owner, true);
    char buffer[260];
    FormatTextBuffer(buffer, 260, "ConditionalNode - %s", name);
    FUN_141b41fc0(node->name, BSFixedString(buffer));
    FUN_1410cb9e0(node, context);
    FUN_1410c95a0(result, name, context);
    return result;
}
}   // namespace f4m_14119ca30

// @f4 0x14119cae0
namespace f4m_14119cae0 {
struct BSFixedString {
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct Node {
    char header[8];
    char name[8];
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
Node* FUN_14119e2b0(void* owner, bool flag);
void FUN_141b41fc0(void* destination, const BSFixedString& source);
void FUN_1410cb9e0(Node* node, void* context);
void FUN_1410c95a0(void* result, void* name, void* context);

// Creates a named node, labels it and registers it.
void* FUN_14119cae0(void* result, void* name, void* owner, void* context)
{
    Node* node = FUN_14119e2b0(owner, true);
    char buffer[260];
    FormatTextBuffer(buffer, 260, "ConditionalNode - %s", name);
    FUN_141b41fc0(node->name, BSFixedString(buffer));
    FUN_1410cb9e0(node, context);
    FUN_1410c95a0(result, name, context);
    return result;
}
}   // namespace f4m_14119cae0

// @f4 0x14119cb90
namespace f4m_14119cb90 {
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

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
};

// The blackboard values a context keeps on the behavior stack.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned (the data size at +0x18)
template <class Blackboard>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t pad000[0x18];
    uint32_t dataSize;
};

// src: modding community (Buffout 4 PDB)
class CombatBehaviorContextBase;
class CombatBehaviorContextSearch;

// src: modding community (Buffout 4 PDB)
template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase;

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextSearch, CombatBehaviorContextBase> ContextBlackboard;

// A singleton made on first use.  src: modding community (Buffout 4 PDB)
template <class T>
class BSTSingletonImplicit {
public:
    static T* QInstance();
};

// The singleton holding the flee blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...Search...>>::QInstance(void)  // src: modding community
    // (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* FUN_1411b5f90();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return FUN_1411b5f90(); }
};

// The context search behaviors run in.  src: RTTI (name); layout src: reasoned (0x30 bytes)
class CombatBehaviorContextSearch {
public:
    CombatBehaviorContextSearch() { FUN_1411a36f0(); }

    // CombatBehaviorContextSearch::CombatBehaviorContextSearch(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorContextSearch* FUN_1411a36f0();

    uint8_t data[0x30];
};

// Makes room for a CombatBehaviorContextSearch and its blackboard data on top of the stack (rounded up to 4 bytes), constructs it there
// and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextSearch>()
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = size + ((dataSize + sizeof(CombatBehaviorContextSearch) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorContextSearch();
    return object;
}
}   // namespace f4m_14119cb90

// @f4 0x14119cc00
namespace f4m_14119cc00 {
struct Stack_14119cc00;
struct ObjPtr_14119cc00 {
    Stack_14119cc00* stack;
    uint32_t offset;
    ObjPtr_14119cc00(Stack_14119cc00* s, uint32_t off) : stack(s), offset(off) {}
};
extern "C" {
void FUN_14086c050(Stack_14119cc00* self, uint32_t newSize);
void* FUN_1410c9860(const uint8_t* target);
void* FUN_1410c97a0(const uint8_t* attacker);
void FUN_1410c5060(void* dst, float val);
}
struct Expr_14119cc00 {
    float (*fn)(void*, void*);
    uint8_t attacker;
    uint8_t target;
    operator float() const {
        return fn(FUN_1410c97a0(&attacker), FUN_1410c9860(&target));
    }
};
struct Idle_14119cc00 {
    uint64_t dummy;
    Idle_14119cc00(float v) { FUN_1410c5060(this, v); }
};
struct Stack_14119cc00 {
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;

    ObjPtr_14119cc00 Allocate(const Expr_14119cc00& expr);
};
// src: PC_PDB_2019 0x14119cc00
ObjPtr_14119cc00 Stack_14119cc00::Allocate(const Expr_14119cc00& expr) {
    uint32_t newSize = size + 8;
    FUN_14086c050(this, newSize);
    uint32_t oldSize = size;
    ObjPtr_14119cc00 res(this, oldSize);
    size = newSize;
    void* p = buffer + oldSize;
    if (p) {
        new (p) Idle_14119cc00(expr);
    }
    return res;
}
}   // namespace f4m_14119cc00

// @f4 0x14119ccf0
namespace f4m_14119ccf0 {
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

// src: modding community (Buffout 4 PDB)
namespace CombatSearchLocation {
enum PRIORITY {
};
}

// A behavior that searches.  src: RTTI (name); layout src: reasoned (0x10 bytes)
class CombatBehaviorSearch {
public:
    CombatBehaviorSearch(uint32_t priority) { FUN_1411a3750(priority); }

    // CombatBehaviorSearch::CombatBehaviorSearch(uint)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorSearch* FUN_1411a3750(uint32_t priority);

    uint8_t data[0x10];
};

// Makes room for a CombatBehaviorSearch on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorSearch, CombatSearchLocation::PRIORITY>(CombatSearchLocation::PRIORITY& a1)
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorSearch) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorSearch(a1);
    return object;
}
}   // namespace f4m_14119ccf0
