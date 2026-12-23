// src/f4staging/f4blk_141130000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x14113f080
namespace f4m_14113f080 {
// addr: 0x14070dfe0
// src: reasoned; PC_PDB_2019 0x14070dfe0 (lambda operator() in BGSProcedureUseMagic, params __formal, ahRef, local spref)

struct BSHandleRefObject_14070dfe0 {
    virtual void V00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct TESObjectREFR_14070dfe0 {
    char pad00[0x20];
    BSHandleRefObject_14070dfe0 handleRef;
};

template <class T>
struct NiPointer_14070dfe0 {
    T* m_pObject;

    ~NiPointer_14070dfe0() throw() {
        if (m_pObject) {
            BSHandleRefObject_14070dfe0* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct Closure_14070dfe0 {
    void* pOwner;
};

bool FUN_14000ab60(const uint32_t& ahRef, TESObjectREFR_14070dfe0*& aspOut);
int FUN_14113e060(void* apOwner, TESObjectREFR_14070dfe0* apRef);

int FUN_14113f080(Closure_14070dfe0* apThis, int, const uint32_t& ahRef) {
    TESObjectREFR_14070dfe0* raw = 0;
    FUN_14000ab60(ahRef, raw);
    NiPointer_14070dfe0<TESObjectREFR_14070dfe0> spref;
    spref.m_pObject = raw;
    if (spref.m_pObject) {
        return FUN_14113e060(apThis->pOwner, spref.m_pObject);
    }
    return 1;
}
}   // namespace f4m_14113f080

// @f4 0x14113f590
namespace f4m_14113f590 {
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
Node* FUN_1411409d0(void* owner, bool flag);
void FUN_141b41fc0(void* destination, const BSFixedString& source);
void FUN_1410cb9e0(Node* node, void* context);
void FUN_1410c95a0(void* result, void* name, void* context);

// Creates a named node, labels it and registers it.
void* FUN_14113f590(void* result, void* name, void* owner, void* context)
{
    Node* node = FUN_1411409d0(owner, true);
    char buffer[260];
    FormatTextBuffer(buffer, 260, "ConditionalNode - %s", name);
    FUN_141b41fc0(node->name, BSFixedString(buffer));
    FUN_1410cb9e0(node, context);
    FUN_1410c95a0(result, name, context);
    return result;
}
}   // namespace f4m_14113f590

// @f4 0x14113f640
namespace f4m_14113f640 {
// FUN_14113f640: creates a node with FUN_141140a70, names it "ConditionalNode - <name>", hands it the context, and
// returns the result that FUN_1410c95a0 fills from the name and the context. The node, its creator, the context and
// the result are private stand-ins in own words; BSFixedString's constructor and destructor and FormatTextBuffer are
// bound by name; the format text is a shared global.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    void FUN_141b41fc0(const BSFixedString& other);   // assignment

    uint8_t unknown000[0x8];
};

struct Node
{
    uint8_t unknown000[0x8];
    BSFixedString name;
};

class Result;
class Creator;
class Context;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char DAT_142d0ca68[];   // "ConditionalNode - %s"
Node* FUN_141140a70(Creator* creator, int unknown);
void FUN_1410cb9e0(Node* node, Context* context);
void FUN_1410c95a0(Result* result, const char* name, Context* context);

Result* FUN_14113f640(Result* result, const char* name, Creator* creator, Context* context)
{
    Node* node = FUN_141140a70(creator, 0);
    char text[0x104];
    FormatTextBuffer(text, sizeof(text), DAT_142d0ca68, name);
    node->name.FUN_141b41fc0(BSFixedString(text));
    FUN_1410cb9e0(node, context);
    FUN_1410c95a0(result, name, context);
    return result;
}
}   // namespace f4m_14113f640

// @f4 0x14113f6f0
namespace f4m_14113f6f0 {
// BSFixedString: a pooled engine string, one pointer wide. The constructor from text, assignment from text and the
// destructor are bound by name; the move construction and move assignment are called by their addresses.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString& operator=(const char* a_string);

	BSFixedString() {}
	~BSFixedString();
	BSFixedString* FUN_141b41e40(BSFixedString* a_other);
	BSFixedString& FUN_141b41fc0(BSFixedString&& a_other);

	const char* m_data;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// src: RTTI (??_7?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBe
// haviorExpression@V?$CombatBehaviorFunc1@P6AMPEAV?$SettingT@VGameSettingCollection@@@@@ZPEAV1@@@@@@@@@@@6B@
// at DAT_142d6f588, the vtable installed here).
extern const void* const DAT_142d6f588;

// A game setting (its members are not used here).
class GameSettingCollection;
template <class T> class SettingT;

// The chance: an expression that calls a float function of a game setting, given the setting.
struct SettingFunctionChanceExpression
{
	float (*m_function)(SettingT<GameSettingCollection>*);  // 00
	SettingT<GameSettingCollection>* m_setting;             // 08
};

// The condition: a bool function of one float, called with the chance.
struct SettingFunctionRandomCondition
{
	bool (*m_function)(float);                 // 00
	SettingFunctionChanceExpression m_argument;  // 08
};

bool FUN_14087a320(float a_chance);

// A behaviour-tree node: vtable, name, the rest of the base part (built by FUN_1410cb900).
struct CombatBehaviorTreeNode
{
	const void* const* m_vtable;  // 00
	BSFixedString m_name;         // 08
	void* unk10;                  // 10
	void* unk18;                  // 18
	void* unk20;                  // 20
};

// The conditional node built here: the base node, its condition and a flag set on creation.
struct SettingFunctionRandomConditionalNode : CombatBehaviorTreeNode
{
	SettingFunctionRandomCondition m_condition;  // 28
	bool m_flag40;                             // 40
};


struct TreeBuilder;

// The value returned: what FUN_1410c95a0 makes of the node's name and the builder.
struct TreeNodeResult
{
	void* m_first;   // 00
	void* m_second;  // 08

	TreeNodeResult(const TreeNodeResult& a_other);
};

void FUN_1410cb900(CombatBehaviorTreeNode* a_node);
void FUN_1410cb9e0(CombatBehaviorTreeNode* a_node, TreeBuilder* a_builder);
TreeNodeResult FUN_1410c95a0(const char* a_name, TreeBuilder* a_builder);

// Creates a random node: a conditional node that passes with the given chance, named "RandomNode - <name>", hands
// it to the builder and returns the builder's result for the name.
TreeNodeResult FUN_14113f6f0(const char* a_name, const SettingFunctionChanceExpression* a_chance, TreeBuilder* a_builder)
{
	SettingFunctionRandomCondition condition;
	condition.m_function = FUN_14087a320;
	condition.m_argument = *a_chance;

	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	SettingFunctionRandomConditionalNode* node =
		static_cast<SettingFunctionRandomConditionalNode*>(DAT_1438cc980.Allocate(sizeof(SettingFunctionRandomConditionalNode), 0, false));
	if (node)
	{
		FUN_1410cb900(node);
		node->m_vtable = &DAT_142d6f588;
		node->m_condition = condition;
		node->m_flag40 = false;
	}
	else
	{
		node = 0;
	}

	char buffer[260];
	FormatTextBuffer(buffer, 260, "RandomNode - %s", a_name);
	node->m_name.FUN_141b41fc0(BSFixedString(buffer));
	FUN_1410cb9e0(node, a_builder);
	return FUN_1410c95a0(a_name, a_builder);
}
}   // namespace f4m_14113f6f0

// @f4 0x14113f800
namespace f4m_14113f800 {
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
class CombatBehaviorContextFlee;

// src: modding community (Buffout 4 PDB)
template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase;

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlee, CombatBehaviorContextBase> FleeBlackboard;

// A singleton made on first use.  src: modding community (Buffout 4 PDB)
template <class T>
class BSTSingletonImplicit {
public:
    static T* QInstance();
};

// The singleton holding the flee blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<FleeBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...Flee...>>::QInstance(void)  // src: modding community
    // (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<FleeBlackboard>* FUN_14114d0e0();
    static CombatStaticBlackboardMemberArray<FleeBlackboard>* QInstance() { return FUN_14114d0e0(); }
};

// The blackboard part of a context.  src: modding community (Buffout 4 PDB)
template <class Blackboard>
class CombatStaticBlackboard {
public:
    CombatStaticBlackboard() { FUN_1411445b0(); }

    // CombatStaticBlackboard<...Flee...>::CombatStaticBlackboard(void)  // src: modding community (Buffout 4 PDB)
    CombatStaticBlackboard* FUN_1411445b0();

    uint32_t blackboardData;  // src: reasoned (the context is 4 bytes)
};

// The context flee behaviors run in.  src: RTTI
class CombatBehaviorContextFlee : public CombatStaticBlackboard<FleeBlackboard> {
};

// Makes room for a CombatBehaviorContextFlee and its blackboard data on top of the stack (rounded up to 4 bytes), constructs it there
// and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextFlee>()
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<FleeBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = size + ((dataSize + sizeof(CombatBehaviorContextFlee) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorContextFlee();
    return object;
}
}   // namespace f4m_14113f800

// @f4 0x14113f960
namespace f4m_14113f960 {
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
class CombatBlackboardFlag;

// A behavior that sets a blackboard flag while it runs.  src: RTTI (name); layout src: reasoned (8 bytes)
class CombatBehaviorEnableBlackboardFlag {
public:
    CombatBehaviorEnableBlackboardFlag(CombatBlackboardFlag* flag) { FUN_14116d600(flag); }

    // CombatBehaviorEnableBlackboardFlag::CombatBehaviorEnableBlackboardFlag(CombatBlackboardFlag*)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEnableBlackboardFlag* FUN_14116d600(CombatBlackboardFlag* flag);

    uint8_t data[8];
};

// Makes room for a CombatBehaviorEnableBlackboardFlag on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorEnableBlackboardFlag, CombatBlackboardFlag*>(CombatBlackboardFlag*& a1)
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorEnableBlackboardFlag) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorEnableBlackboardFlag(a1);
    return object;
}
}   // namespace f4m_14113f960

// @f4 0x14113fa20
namespace f4m_14113fa20 {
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

    template <class T, class A1, class A2>
    ObjectPtr Allocate(A1& a1, A2& a2);

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A behavior that turns to an angle.  src: RTTI (name); layout src: reasoned (0x10 bytes)
class CombatBehaviorFaceAngle {
public:
    CombatBehaviorFaceAngle(float angle, bool relative) { FUN_14116d0c0(angle, relative); }

    // CombatBehaviorFaceAngle::CombatBehaviorFaceAngle(float,bool)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorFaceAngle* FUN_14116d0c0(float angle, bool relative);

    uint8_t data[0x10];
};

// Makes room for a CombatBehaviorFaceAngle on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorFaceAngle, float, bool>(float& a1, bool& a2)
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorFaceAngle) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorFaceAngle(a1, a2);
    return object;
}
}   // namespace f4m_14113fa20

// @f4 0x14113fd70
namespace f4m_14113fd70 {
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

// The base the behavior gets its constructor from.  src: RTTI (name); layout src: reasoned (8 bytes)
class CombatBehaviorFollowPath {
public:
    CombatBehaviorFollowPath() { FUN_14116e6a0(); }

    // CombatBehaviorFollowPath::CombatBehaviorFollowPath(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorFollowPath* FUN_14116e6a0();

    uint8_t data[8];
};

// A behavior that moves to a reference.  src: RTTI
class CombatBehaviorMoveToReference : public CombatBehaviorFollowPath {
};

// Makes room for a CombatBehaviorMoveToReference on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorMoveToReference>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorMoveToReference) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorMoveToReference();
    return object;
}
}   // namespace f4m_14113fd70
