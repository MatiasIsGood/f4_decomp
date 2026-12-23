// src/f4staging/f4blk_141100000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1411037a0
namespace f4m_1411037a0 {
void FUN_141102610();

void FUN_1411037a0(void)
{
    FUN_141102610();
    return;
}
}   // namespace f4m_1411037a0

// @f4 0x1411037b0
namespace f4m_1411037b0 {
void FUN_1411026a0();

void FUN_1411037b0(void)
{
    FUN_1411026a0();
    return;
}
}   // namespace f4m_1411037b0

// @f4 0x1411037c0
namespace f4m_1411037c0 {
void FUN_141102730();

void FUN_1411037c0(void)
{
    FUN_141102730();
    return;
}
}   // namespace f4m_1411037c0

// @f4 0x1411037d0
namespace f4m_1411037d0 {
void FUN_1411027e0();

void FUN_1411037d0(void)
{
    FUN_1411027e0();
    return;
}
}   // namespace f4m_1411037d0

// @f4 0x1411037e0
namespace f4m_1411037e0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d0e8d8[];
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;
}

void* FUN_1411037e0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce34 & 1)) {
        DAT_145a5ce34 |= 1;
        val = FUN_14108a550(DAT_142d0e8d8);
        DAT_145a5ce30 = val;
    } else {
        val = DAT_145a5ce30;
    }
    if (val == id && obj) {
        return obj + 264;
    }
    return nullptr;
}
}   // namespace f4m_1411037e0

// @f4 0x141103850
namespace f4m_141103850 {
extern int DAT_145a5ce34;
extern int DAT_145a5ce30;
int FUN_14108a550(const char*);

void* FUN_141103850(void* a1, int a2)
{
    int& flag = DAT_145a5ce34;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = FUN_14108a550("CombatPathDestinationNone");
        DAT_145a5ce30 = result;
    }
    if (DAT_145a5ce30 == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0xd0;
    }
    return nullptr;
}
}   // namespace f4m_141103850

// @f4 0x1411038c0
namespace f4m_1411038c0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

struct Actor
{
    uint8_t unknown000[0xb0];
    uint8_t unknown0b0;
};

uint32_t FUN_14108a550(const char* className);

uint8_t* FUN_1411038c0(Actor* object, uint32_t typeID)
{
    uint32_t cachedTypeID;
    if ((DAT_145a5ce34 & 1) == 0)
    {
        DAT_145a5ce34 |= 1;
        cachedTypeID = FUN_14108a550("CombatPathDestinationNone");
        DAT_145a5ce30 = cachedTypeID;
    }
    else
    {
        cachedTypeID = DAT_145a5ce30;
    }
    if (cachedTypeID == typeID && object != NULL)
        return &object->unknown0b0;
    return NULL;
}
}   // namespace f4m_1411038c0

// @f4 0x141103930
namespace f4m_141103930 {
extern int DAT_145a5ce34;
extern int DAT_145a5ce30;

int FUN_14108a550(const char*);

void* FUN_141103930(void* a1, int a2)
{
    if ((DAT_145a5ce34 & 1) == 0)
    {
        DAT_145a5ce34 = DAT_145a5ce34 | 1;
        DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
    }

    if (DAT_145a5ce30 != a2 || a1 == nullptr)
    {
        return nullptr;
    }

    return reinterpret_cast<uint8_t*>(a1) + 0x78;
}
}   // namespace f4m_141103930

// @f4 0x1411039a0
namespace f4m_1411039a0 {
// The sub-object handed out at 0xD0.
struct SubObject
{
    int unk00;
};

// The object being queried.
struct SomeObject
{
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    SubObject target;  // D0
};

uint32_t FUN_141102530(SomeObject* object);

// Hands out the sub-object when the object reports the wanted kind.
SubObject* FUN_1411039a0(SomeObject* object, uint32_t kind)
{
    if (FUN_141102530(object) == kind && object != 0)
        return &object->target;
    return 0;
}
}   // namespace f4m_1411039a0

// @f4 0x1411039e0
namespace f4m_1411039e0 {
int FUN_141102530(void* a1);

void* FUN_1411039e0(void* a1, int a2)
{
    int result = FUN_141102530(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace f4m_1411039e0

// @f4 0x141103a20
namespace f4m_141103a20 {
int FUN_141102530(void* a1);

void* FUN_141103a20(void* a1, int a2)
{
    int result = FUN_141102530(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace f4m_141103a20

// @f4 0x141103a60
namespace f4m_141103a60 {
int FUN_141102530(void* a1);

void* FUN_141103a60(void* a1, int a2)
{
    int result = FUN_141102530(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace f4m_141103a60

// @f4 0x141103aa0
namespace f4m_141103aa0 {
void FUN_140872020();

void FUN_141103aa0(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_141103aa0

// @f4 0x141103ab0
namespace f4m_141103ab0 {
void FUN_1408720a0();

void FUN_141103ab0(void)
{
    FUN_1408720a0();
    return;
}
}   // namespace f4m_141103ab0

// @f4 0x141103ac0
namespace f4m_141103ac0 {
extern uint32_t DAT_145a59528, DAT_145a59524;
extern const char DAT_142d09110[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t FUN_141103ac0() {
    if (!(DAT_145a59528 & 1)) {
        DAT_145a59528 |= 1;
        return DAT_145a59524 = FUN_14108a550(DAT_142d09110);
    }
    return DAT_145a59524;
}
}   // namespace f4m_141103ac0

// @f4 0x141103b00
namespace f4m_141103b00 {
extern uint32_t DAT_145a594f4, DAT_145a594f0;
extern const char DAT_142d08f48[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t FUN_141103b00() {
    if (!(DAT_145a594f4 & 1)) {
        DAT_145a594f4 |= 1;
        return DAT_145a594f0 = FUN_14108a550(DAT_142d08f48);
    }
    return DAT_145a594f0;
}
}   // namespace f4m_141103b00

// @f4 0x141103b50
namespace f4m_141103b50 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* FUN_141103b50(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_141103b50

// @f4 0x141103b60
namespace f4m_141103b60 {
// FUN_141103b60: qword getter at far offset 0x98.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_141103b60(void* self) { return *(long long*)((char*)self + 0x98); }
}   // namespace f4m_141103b60

// @f4 0x141103b70
namespace f4m_141103b70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void* FUN_141103b70(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_141103b70

// @f4 0x141103b80
namespace f4m_141103b80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_141103b80(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_141103b80

// @f4 0x141103b90
namespace f4m_141103b90 {
// The object whose first pointer this returns (src: reasoned name).
struct UnkObject_141103b90
{
    void* unk00;
};

void* FUN_141103b90(UnkObject_141103b90* object)
{
    return object->unk00;
}
}   // namespace f4m_141103b90

// @f4 0x141103ba0
namespace f4m_141103ba0 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* FUN_141103ba0(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_141103ba0

// @f4 0x141103bb0
namespace f4m_141103bb0 {
// FUN_141103bb0: qword getter at far offset 0x98.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_141103bb0(void* self) { return *(long long*)((char*)self + 0x98); }
}   // namespace f4m_141103bb0

// @f4 0x141103bc0
namespace f4m_141103bc0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void* FUN_141103bc0(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_141103bc0

// @f4 0x141103bd0
namespace f4m_141103bd0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_141103bd0(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_141103bd0

// @f4 0x141103be0
namespace f4m_141103be0 {
void FUN_141102530();

void FUN_141103be0(void)
{
    FUN_141102530();
    return;
}
}   // namespace f4m_141103be0

// @f4 0x141103bf0
namespace f4m_141103bf0 {
void FUN_141102530();

void FUN_141103bf0(void)
{
    FUN_141102530();
    return;
}
}   // namespace f4m_141103bf0

// @f4 0x141103c00
namespace f4m_141103c00 {
void FUN_141102530();

void FUN_141103c00(void)
{
    FUN_141102530();
    return;
}
}   // namespace f4m_141103c00

// @f4 0x141103c10
namespace f4m_141103c10 {
void FUN_141102530();

void FUN_141103c10(void)
{
    FUN_141102530();
    return;
}
}   // namespace f4m_141103c10

// @f4 0x141103c20
namespace f4m_141103c20 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern int DAT_145a5ce5c;
extern int DAT_145a5ce58;

struct Object
{
    uint8_t unknown000[0x1e8];
    uint8_t unknown1e8;
};

void FUN_141b10470(int* policyIndex, const char* policyName, int defaultIndex, int searchFlags);

uint8_t* FUN_141103c20(Object* object, int searchPolicy)
{
    int flags = DAT_145a5ce5c;
    int policy;
    if ((flags & 1) == 0)
    {
        int policyIndex = 0;
        DAT_145a5ce5c |= 1;
        FUN_141b10470(&policyIndex, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = policyIndex;
        policy = policyIndex;
    }
    else
    {
        policy = DAT_145a5ce58;
    }
    if (policy == searchPolicy && object != NULL)
        return &object->unknown1e8;
    return NULL;
}
}   // namespace f4m_141103c20

// @f4 0x141103ca0
namespace f4m_141103ca0 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0ebb0[];
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
}

void* FUN_141103ca0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d0ebb0, 0, 0);
        val = tmp;
        DAT_145a5ce58 = val;
    } else {
        val = DAT_145a5ce58;
    }
    if (val == id && obj) {
        return obj + 488;
    }
    return nullptr;
}
}   // namespace f4m_141103ca0

// @f4 0x141103d60
namespace f4m_141103d60 {
extern int DAT_145ad9078;
extern unsigned char DAT_145ad9070[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebef0();

void* FUN_141103d60()
{
    if ((DAT_145ad9078 & 1) == 0)
    {
        DAT_145ad9078 = DAT_145ad9078 | 1;
        FUN_141b41d40(DAT_145ad9070, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bebef0);
    }
    return DAT_145ad9070;
}
}   // namespace f4m_141103d60

// @f4 0x141103dc0
namespace f4m_141103dc0 {
extern char DAT_145ad9030;
extern uint32_t DAT_145ad9038;
extern char DAT_142bebf00;
extern void FUN_141b41d40(void*, const char*);
extern void FUN_142936bcc(void*);

void* FUN_141103dc0()
{
    uint32_t fl = DAT_145ad9038;
    if ((fl & 1) == 0) {
        fl |= 1;
        DAT_145ad9038 = fl;
        FUN_141b41d40(&DAT_145ad9030, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(&DAT_142bebf00);
    }
    return &DAT_145ad9030;
}
}   // namespace f4m_141103dc0

// @f4 0x141103e20
namespace f4m_141103e20 {
extern int DAT_145ad9058;
extern unsigned char DAT_145ad9050[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebf10();

void* FUN_141103e20()
{
    if ((DAT_145ad9058 & 1) == 0)
    {
        DAT_145ad9058 = DAT_145ad9058 | 1;
        FUN_141b41d40(DAT_145ad9050, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebf10);
    }
    return DAT_145ad9050;
}
}   // namespace f4m_141103e20

// @f4 0x141103e80
namespace f4m_141103e80 {
extern int DAT_145ad9048;
extern unsigned char DAT_145ad9040[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebf20();

void* FUN_141103e80()
{
    if ((DAT_145ad9048 & 1) == 0)
    {
        DAT_145ad9048 = DAT_145ad9048 | 1;
        FUN_141b41d40(DAT_145ad9040, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebf20);
    }
    return DAT_145ad9040;
}
}   // namespace f4m_141103e80

// @f4 0x141103ee0
namespace f4m_141103ee0 {
extern int DAT_145ad9068;
extern unsigned char DAT_145ad9060[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebf30();

void* FUN_141103ee0()
{
    if ((DAT_145ad9068 & 1) == 0)
    {
        DAT_145ad9068 = DAT_145ad9068 | 1;
        FUN_141b41d40(DAT_145ad9060, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebf30);
    }
    return DAT_145ad9060;
}
}   // namespace f4m_141103ee0

// @f4 0x141103f40
namespace f4m_141103f40 {
void FUN_141102890();

void FUN_141103f40(void)
{
    FUN_141102890();
    return;
}
}   // namespace f4m_141103f40

// @f4 0x141103f50
namespace f4m_141103f50 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return DAT_146a8c8f0;}
class CombatBehaviorContextCloseMovement {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class Context, class FunctionType> template<class T> inline CombatBehaviorMemberFunc<Context,FunctionType>::operator T() const {
    return (CurrentBehaviorContext<Context>()->*Function)();
}
struct CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class T, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual T GetValue() const;
};
// src: PC_PDB_2019 0x141103f50
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextCloseMovement>()->*Value.Expression.Function)();
}
}   // namespace f4m_141103f50

// @f4 0x141103fb0
namespace f4m_141103fb0 {
extern "C" uint8_t FUN_1411fab70(void* self, void* param);
extern "C" void FUN_1411e6ac0(void* self, void* param);
extern "C" void FUN_14086baf0(void* self);

struct Object_141103fb0 {
    uint8_t unk000[0x1c0];
    void* field1c0;
    uint8_t unk1c8[0x8];
    uint8_t field1d0[0x8];
};

extern "C" bool FUN_141103fb0(Object_141103fb0* self, void* param)
{
    uint32_t result = FUN_1411fab70(self->field1d0, (uint8_t*)param + 8);
    if (result == 5) {
        FUN_1411e6ac0(self, param);
        FUN_14086baf0(self);
    } else if (result == 2) {
        self->field1c0 = param;
    }
    return result == 1;
}
}   // namespace f4m_141103fb0
