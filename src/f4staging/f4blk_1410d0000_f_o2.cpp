// src/f4staging/f4blk_1410d0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1410df030
namespace f4m_1410df030 {
extern int DAT_145ad8d28;
extern unsigned char DAT_145ad8d20[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beba70();

void* FUN_1410df030()
{
    if ((DAT_145ad8d28 & 1) == 0)
    {
        DAT_145ad8d28 = DAT_145ad8d28 | 1;
        FUN_141b41d40(DAT_145ad8d20, "CombatBehaviorTreeNodeEvaluateFunction");
        FUN_142936bcc(FUN_142beba70);
    }
    return DAT_145ad8d20;
}
}   // namespace f4m_1410df030

// @f4 0x1410df090
namespace f4m_1410df090 {
// FUN_1410df090: returns the type name string "CombatBehaviorTreeNodeObject", building the
// shared string on first use and scheduling its release at exit.

extern uint32_t DAT_145ad8ce8;
extern BSFixedString DAT_145ad8ce0;

BSFixedString* FUN_141b41d40(BSFixedString* a_string, const char* a_text);
void DAT_142beba80();
int FUN_142936bcc(void (*a_function)());

const BSFixedString* FUN_1410df090()
{
    if (!(DAT_145ad8ce8 & 1)) {
        DAT_145ad8ce8 |= 1;
        FUN_141b41d40(&DAT_145ad8ce0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(DAT_142beba80);
    }
    return &DAT_145ad8ce0;
}
}   // namespace f4m_1410df090

// @f4 0x1410df0f0
namespace f4m_1410df0f0 {
extern int DAT_145ad8cd8;
extern unsigned char DAT_145ad8cd0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beba90();

void* FUN_1410df0f0()
{
    if ((DAT_145ad8cd8 & 1) == 0)
    {
        DAT_145ad8cd8 = DAT_145ad8cd8 | 1;
        FUN_141b41d40(DAT_145ad8cd0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beba90);
    }
    return DAT_145ad8cd0;
}
}   // namespace f4m_1410df0f0

// @f4 0x1410df150
namespace f4m_1410df150 {
extern int DAT_145ad8cf8;
extern unsigned char DAT_145ad8cf0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebaa0();

void* FUN_1410df150()
{
    if ((DAT_145ad8cf8 & 1) == 0)
    {
        DAT_145ad8cf8 = DAT_145ad8cf8 | 1;
        FUN_141b41d40(DAT_145ad8cf0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebaa0);
    }
    return DAT_145ad8cf0;
}
}   // namespace f4m_1410df150

// @f4 0x1410df1b0
namespace f4m_1410df1b0 {
extern int DAT_145ad8d08;
extern unsigned char DAT_145ad8d00[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebab0();

void* FUN_1410df1b0()
{
    if ((DAT_145ad8d08 & 1) == 0)
    {
        DAT_145ad8d08 = DAT_145ad8d08 | 1;
        FUN_141b41d40(DAT_145ad8d00, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebab0);
    }
    return DAT_145ad8d00;
}
}   // namespace f4m_1410df1b0

// @f4 0x1410df210
namespace f4m_1410df210 {
extern int DAT_145ad8d18;
extern unsigned char DAT_145ad8d10[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebac0();

void* FUN_1410df210()
{
    if ((DAT_145ad8d18 & 1) == 0)
    {
        DAT_145ad8d18 = DAT_145ad8d18 | 1;
        FUN_141b41d40(DAT_145ad8d10, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebac0);
    }
    return DAT_145ad8d10;
}
}   // namespace f4m_1410df210

// @f4 0x1410df270
namespace f4m_1410df270 {
extern int DAT_145ad8d38;
extern unsigned char DAT_145ad8d30[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebad0();

void* FUN_1410df270()
{
    if ((DAT_145ad8d38 & 1) == 0)
    {
        DAT_145ad8d38 = DAT_145ad8d38 | 1;
        FUN_141b41d40(DAT_145ad8d30, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebad0);
    }
    return DAT_145ad8d30;
}
}   // namespace f4m_1410df270

// @f4 0x1410df2d0
namespace f4m_1410df2d0 {
extern int DAT_145ad8cc8;
extern unsigned char DAT_145ad8cc0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebae0();

void* FUN_1410df2d0()
{
    if ((DAT_145ad8cc8 & 1) == 0)
    {
        DAT_145ad8cc8 = DAT_145ad8cc8 | 1;
        FUN_141b41d40(DAT_145ad8cc0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebae0);
    }
    return DAT_145ad8cc0;
}
}   // namespace f4m_1410df2d0

// @f4 0x1410df330
namespace f4m_1410df330 {
struct CombatInventorySlots
{
    uint64_t unk00, unk08;
    unsigned int slotCount;         // 0x10
};
class CombatInventory
{
public:
    unsigned int FUN_1410df330() const;

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8;
    CombatInventorySlots* slots;    // 0xe0
};

// Number of child branches the equip part of the combat behavior tree starts: one without slot data.
unsigned int CombatInventory::FUN_1410df330() const
{
    return slots ? slots->slotCount : 1;
}
}   // namespace f4m_1410df330

// @f4 0x1410df350
namespace f4m_1410df350 {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* FUN_1410dfad0();

int FUN_1410df350()
{
    Object* obj = FUN_1410dfad0();
    return obj->field;
}
}   // namespace f4m_1410df350

// @f4 0x1410df370
namespace f4m_1410df370 {
struct UnkStruct_1410d8d10 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410d8d10* FUN_1410dfad0();

extern "C" uint32_t FUN_1410df370()
{
    UnkStruct_1410d8d10* ptr = FUN_1410dfad0();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace f4m_1410df370

// @f4 0x1410df390
namespace f4m_1410df390 {
extern int DAT_145ad8d48;
extern unsigned char DAT_145ad8d40[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beba60();

void* FUN_1410df390()
{
    if ((DAT_145ad8d48 & 1) == 0)
    {
        DAT_145ad8d48 = DAT_145ad8d48 | 1;
        FUN_141b41d40(DAT_145ad8d40, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142beba60);
    }
    return DAT_145ad8d40;
}
}   // namespace f4m_1410df390

// @f4 0x1410df3f0
namespace f4m_1410df3f0 {
extern int DAT_145ad8d28;
extern unsigned char DAT_145ad8d20[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beba70();

void* FUN_1410df3f0()
{
    if ((DAT_145ad8d28 & 1) == 0)
    {
        DAT_145ad8d28 = DAT_145ad8d28 | 1;
        FUN_141b41d40(DAT_145ad8d20, "CombatBehaviorTreeNodeEvaluateFunction");
        FUN_142936bcc(FUN_142beba70);
    }
    return DAT_145ad8d20;
}
}   // namespace f4m_1410df3f0

// @f4 0x1410df450
namespace f4m_1410df450 {
extern int DAT_145ad8ce8;
extern unsigned char DAT_145ad8ce0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beba80();

void* FUN_1410df450()
{
    if ((DAT_145ad8ce8 & 1) == 0)
    {
        DAT_145ad8ce8 = DAT_145ad8ce8 | 1;
        FUN_141b41d40(DAT_145ad8ce0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beba80);
    }
    return DAT_145ad8ce0;
}
}   // namespace f4m_1410df450

// @f4 0x1410df4b0
namespace f4m_1410df4b0 {
extern int DAT_145ad8cd8;
extern unsigned char DAT_145ad8cd0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beba90();

void* FUN_1410df4b0()
{
    if ((DAT_145ad8cd8 & 1) == 0)
    {
        DAT_145ad8cd8 = DAT_145ad8cd8 | 1;
        FUN_141b41d40(DAT_145ad8cd0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beba90);
    }
    return DAT_145ad8cd0;
}
}   // namespace f4m_1410df4b0

// @f4 0x1410df510
namespace f4m_1410df510 {
extern int DAT_145ad8cf8;
extern unsigned char DAT_145ad8cf0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebaa0();

void* FUN_1410df510()
{
    if ((DAT_145ad8cf8 & 1) == 0)
    {
        DAT_145ad8cf8 = DAT_145ad8cf8 | 1;
        FUN_141b41d40(DAT_145ad8cf0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebaa0);
    }
    return DAT_145ad8cf0;
}
}   // namespace f4m_1410df510

// @f4 0x1410df570
namespace f4m_1410df570 {
extern int DAT_145ad8d08;
extern unsigned char DAT_145ad8d00[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebab0();

void* FUN_1410df570()
{
    if ((DAT_145ad8d08 & 1) == 0)
    {
        DAT_145ad8d08 = DAT_145ad8d08 | 1;
        FUN_141b41d40(DAT_145ad8d00, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebab0);
    }
    return DAT_145ad8d00;
}
}   // namespace f4m_1410df570

// @f4 0x1410df5d0
namespace f4m_1410df5d0 {
extern int DAT_145ad8d18;
extern unsigned char DAT_145ad8d10[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebac0();

void* FUN_1410df5d0()
{
    if ((DAT_145ad8d18 & 1) == 0)
    {
        DAT_145ad8d18 = DAT_145ad8d18 | 1;
        FUN_141b41d40(DAT_145ad8d10, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebac0);
    }
    return DAT_145ad8d10;
}
}   // namespace f4m_1410df5d0

// @f4 0x1410df630
namespace f4m_1410df630 {
extern uint32_t DAT_145ad8d38;
extern BSFixedString DAT_145ad8d30;
void FUN_141b41d40(BSFixedString* string, const char* text);
void DAT_142bebad0();
int FUN_142936bcc(void (*func)());

// src: STRING "CombatBehaviorTreeNodeObject" (function-local static type name)
BSFixedString* GetCombatBehaviorTreeNodeObjectString()
{
    if (!(DAT_145ad8d38 & 1)) {
        DAT_145ad8d38 |= 1;
        FUN_141b41d40(&DAT_145ad8d30, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(DAT_142bebad0);
    }
    return &DAT_145ad8d30;
}
}   // namespace f4m_1410df630

// @f4 0x1410df690
namespace f4m_1410df690 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_145ad8cc0;
extern uint32_t DAT_145ad8cc8;

void FUN_141b41d40(FixedString* destination, const char* text);
void FUN_142bebae0();
int FUN_142936bcc(void (*cleanup)());

FixedString* FUN_1410df690()
{
    if (!(DAT_145ad8cc8 & 1))
    {
        DAT_145ad8cc8 |= 1;
        FixedString* name = &DAT_145ad8cc0;
        FUN_141b41d40(name, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebae0);
    }
    return &DAT_145ad8cc0;
}
}   // namespace f4m_1410df690

// @f4 0x1410df6f0
namespace f4m_1410df6f0 {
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
enum COMBAT_WEAPON_TYPE { kCOMBAT_WEAPON_TYPE };
class CombatInventoryItem;
template<class T> class NiPointer {
public:
    T* pObject;
    operator T*() const { return pObject; }
};
class CombatBehaviorEquipContext {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class U> operator U() const;
};
template<class F, class E> class CombatBehaviorFunc1 {
public:
    F Function;
    E Arg1;
    template<class U> operator U() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
struct CombatBehaviorTreeNode {
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class R, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual R GetValue() const;
};
// src: PC_PDB_2019 0x1410df6f0
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(const CombatInventoryItem*), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> > > > >::GetValue() const {
    return Value.Expression.Function((CurrentBehaviorContext<CombatBehaviorEquipContext>()->*Value.Expression.Arg1.Expression.Function)());
}
}   // namespace f4m_1410df6f0

// @f4 0x1410df750
namespace f4m_1410df750 {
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
struct CombatInventoryItem { public: enum TYPE { kTYPE }; };
class CombatBehaviorEquipContext {};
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
// src: PC_PDB_2019 0x1410df750
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorEquipContext>()->*Value.Expression.Function)();
}
}   // namespace f4m_1410df750

// @f4 0x1410df7a0
namespace f4m_1410df7a0 {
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
class CombatBehaviorEquipContext {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
struct OpNot {};
template<class E, class Op> class CombatBehaviorUnaryExpression {
public:
    E Operand;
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
// src: PC_PDB_2019 0x1410df7a0
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot > > >::GetValue() const {
    return !(CurrentBehaviorContext<CombatBehaviorEquipContext>()->*Value.Expression.Operand.Function)();
}
}   // namespace f4m_1410df7a0

// @f4 0x1410df800
namespace f4m_1410df800 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int FUN_1410df800(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace f4m_1410df800

// @f4 0x1410df810
namespace f4m_1410df810 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int FUN_1410df810(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace f4m_1410df810

// @f4 0x1410df820
namespace f4m_1410df820 {
// Does nothing (an empty override or callback).
void FUN_1410df820()
{
}
}   // namespace f4m_1410df820

// @f4 0x1410df900
namespace f4m_1410df900 {
void FUN_14086c050(void*, int);

void FUN_1410df900(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    FUN_14086c050(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_1410df900

// @f4 0x1410df930
namespace f4m_1410df930 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

void FUN_14086c050(Arg1*, unsigned int);
void FUN_1410c4a00(unsigned __int64, float);
void FUN_1410c4cc0(unsigned __int64, unsigned __int64);

void FUN_1410df930(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apArg1->uc + 0x10;
	FUN_14086c050(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apArg1->u0;
	if ((v2))
	{
	FUN_1410c4a00(v2, 0.0f);
	}
	FUN_1410c4cc0((unsigned __int64)apArg1->u120 + apArg1->u0, auiArg2);
}
}   // namespace f4m_1410df930

// @f4 0x1410df990
namespace f4m_1410df990 {
void FUN_14086c050(void*, int);

void FUN_1410df990(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    FUN_14086c050(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_1410df990

// @f4 0x1410df9c0
namespace f4m_1410df9c0 {
void FUN_14086c050(void*, int);

void FUN_1410df9c0(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    FUN_14086c050(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_1410df9c0

// @f4 0x1410df9f0
namespace f4m_1410df9f0 {
void FUN_14086c050(void*, int);

void FUN_1410df9f0(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    FUN_14086c050(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_1410df9f0

// @f4 0x1410dfa20
namespace f4m_1410dfa20 {
void FUN_14086c050(void*, int);

void FUN_1410dfa20(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    FUN_14086c050(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_1410dfa20

// @f4 0x1410dfa50
namespace f4m_1410dfa50 {
struct Arg1;
struct Blob1;
struct Blob2;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Member10_Blob1
{
	char data[0x8];
};

struct Blob1
{
	char pad00[0x10];
	Member10_Blob1 k10;
	unsigned int u18;
	char pad1c[0x4];
	unsigned int u20;
};

void FUN_14086c050(Arg1*, unsigned int);
void FUN_141b10fd0(Blob1*);
void FUN_141b10d00(void*);
void FUN_1410c49c0(Blob2*, unsigned __int64);

void FUN_1410dfa50(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apArg1->uc + 0x28;
	FUN_14086c050(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	Blob1* v2 = (Blob1*)((char*)apArg1->u0 + (unsigned __int64)v1);
	if (v2)
	{
	FUN_141b10fd0(v2);
	FUN_141b10d00(&v2->k10);
	v2->u18 = 0;
	v2->u20 = 2;
	}
	FUN_1410c49c0((Blob2*)((char*)apArg1->u0 + (unsigned __int64)apArg1->u120), auiArg2);
}
}   // namespace f4m_1410dfa50

// @f4 0x1410dfad0
namespace f4m_1410dfad0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());
void FUN_142beba00();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray_1410dfad0 {
    SingletonArray_1410dfad0() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long DAT_145ad8c90;
extern uint32_t DAT_145ad8cb8;
extern SingletonArray_1410dfad0 DAT_145ad8c98;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray_1410dfad0* GetSingletonArray_1410dfad0()
{
    long state = DAT_145ad8c90;
    if (state != 2) {
        state = _InterlockedCompareExchange(&DAT_145ad8c90, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = DAT_145ad8c90;
            } while (state == 1);
        }
    }
    if (!(DAT_145ad8cb8 & 1)) {
        DAT_145ad8cb8 |= 1;
        DAT_145ad8c98.SingletonArray_1410dfad0::SingletonArray_1410dfad0();
        FUN_142936bcc(FUN_142beba00);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145ad8c90 = 2;
    }
    return &DAT_145ad8c98;
}
}   // namespace f4m_1410dfad0

// @f4 0x1410dfbc0
namespace f4m_1410dfbc0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_141106210(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_1410dfbc0(Context* context, Blob* blob, Arg* arg)
{
    FUN_141106210(blob->base + blob->offset, arg);
}
}   // namespace f4m_1410dfbc0

// @f4 0x1410dfbe0
namespace f4m_1410dfbe0 {
// Does nothing (an empty override or callback).
void FUN_1410dfbe0()
{
}
}   // namespace f4m_1410dfbe0

// @f4 0x1410dfbf0
namespace f4m_1410dfbf0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_1410c4c80(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_1410dfbf0(Context* context, Blob* blob, Arg* arg)
{
    FUN_1410c4c80(blob->base + blob->offset, arg);
}
}   // namespace f4m_1410dfbf0

// @f4 0x1410dfc10
namespace f4m_1410dfc10 {
// Does nothing (an empty override or callback).
void FUN_1410dfc10()
{
}
}   // namespace f4m_1410dfc10

// @f4 0x1410dfc20
namespace f4m_1410dfc20 {
// Does nothing (an empty override or callback).
void FUN_1410dfc20()
{
}
}   // namespace f4m_1410dfc20

// @f4 0x1410dfc30
namespace f4m_1410dfc30 {
// Does nothing (an empty override or callback).
void FUN_1410dfc30()
{
}
}   // namespace f4m_1410dfc30

// @f4 0x1410dfc40
namespace f4m_1410dfc40 {
// Does nothing (an empty override or callback).
void FUN_1410dfc40()
{
}
}   // namespace f4m_1410dfc40

// @f4 0x1410dfc50
namespace f4m_1410dfc50 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_1410c4960(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_1410dfc50(Context* context, Blob* blob, Arg* arg)
{
    FUN_1410c4960(blob->base + blob->offset, arg);
}
}   // namespace f4m_1410dfc50

// @f4 0x1410dfc70
namespace f4m_1410dfc70 {
// Does nothing (an empty override or callback).
void FUN_1410dfc70()
{
}
}   // namespace f4m_1410dfc70

// @f4 0x1410dfc80
namespace f4m_1410dfc80 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x1410dfc80
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee,
// bool (CombatBehaviorContextFlee::*)() const> > >::Update_1410dfc80

// The game keeps the active behavior context holder in a thread-local pointer (its .tls offset is 0x8f0).
extern "C" __declspec(thread) void* g_146a8c8f0;

class CombatBehaviorThread;
class CombatBehaviorTreeNode;

// The context the expression evaluates: an empty base is enough, the code only calls a stored member function on it.
class CombatBehaviorContextFlee {
public:
    bool IsFleeing() const;
};

// One entry of the context table: the low dword pair is unused here, the offset at +8 locates the context.
struct ContextEntry {
    uint64_t unk00;
    uint32_t offset;
    uint32_t unk0C;
};

// The context table: a base address the entry offsets are relative to, a flag word and the entry storage, which is
// either inline at +0x18 or a heap block whose pointer sits there.
struct ContextTable {
    uint8_t* base;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t flags;
    uint32_t unk14;
    union {
        ContextEntry* pHeap;
        ContextEntry inlineEntries[1];
    };
};

// The thread-local holder: the table pointer and the index of the context in use.
struct ContextHolder {
    uint8_t unk00[0x128];
    ContextTable* pTable;
    uint32_t index;
};

// The stored evaluation target of the expression.
template <class TContext, class TFunc>
class CombatBehaviorMemberFunc {
public:
    bool Evaluate(TContext* apContext) const { return (apContext->*pFunc)(); }

    TFunc pFunc;
};

// The expression wrapping the member function call.
template <class TMemberFunc>
class CombatBehaviorExpression {
public:
    template <class TContext>
    bool Evaluate(TContext* apContext) const { return m_MemberFunc.Evaluate(apContext); }

    TMemberFunc m_MemberFunc;
};

class CombatBehaviorThread {
public:
    void Ascend();

    uint8_t unk00[0x138];
    const CombatBehaviorTreeNode* pCurrentNode;   // 0x138
    const CombatBehaviorTreeNode* pPreviousNode;  // 0x140
    uint32_t eStatus;                             // 0x148
};

class CombatBehaviorTreeNode {
public:
    uint8_t unk00[0x20];
};

template <class TExpression>
class CombatBehaviorTreeNodeEvaluateFunction : public CombatBehaviorTreeNode {
public:
    virtual void Update_1410dfc80(CombatBehaviorThread* apThread) const;

    TExpression Expression;
};

template <class TExpression>
void CombatBehaviorTreeNodeEvaluateFunction<TExpression>::Update_1410dfc80(CombatBehaviorThread* apThread) const
{
    const CombatBehaviorTreeNode* pCurrentNode = apThread->pCurrentNode;
    ContextHolder* pHolder = static_cast<ContextHolder*>(g_146a8c8f0);
    uint32_t uiIndex = pHolder->index;
    ContextTable* pTable = pHolder->pTable;
    ContextEntry* pEntries = (pTable->flags & 0x80000000u) ? pTable->inlineEntries : pTable->pHeap;
    CombatBehaviorContextFlee* pContext = reinterpret_cast<CombatBehaviorContextFlee*>(pTable->base + pEntries[uiIndex].offset);
    if (!Expression.Evaluate(pContext))
        apThread->eStatus = 1;
    if (pCurrentNode == apThread->pCurrentNode)
        apThread->Ascend();
}

template class CombatBehaviorTreeNodeEvaluateFunction<
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee, bool (CombatBehaviorContextFlee::*)() const> > >;
}   // namespace f4m_1410dfc80

// @f4 0x1410dfd10
namespace f4m_1410dfd10 {
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_1410dfd10()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1410dfd10

// @f4 0x1410dfd40
namespace f4m_1410dfd40 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410dfd40 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410c4b10(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410dfd40 {
    void FUN_1410dfd40(BehaviorThread1410dfd40* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410dfd40::FUN_1410dfd40(BehaviorThread1410dfd40* thread)
{
    FUN_1410c4b10(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410dfd40

// @f4 0x1410dfd50
namespace f4m_1410dfd50 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410dfd50 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1411066b0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410dfd50 {
    void FUN_1410dfd50(BehaviorThread1410dfd50* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410dfd50::FUN_1410dfd50(BehaviorThread1410dfd50* thread)
{
    FUN_1411066b0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410dfd50

// @f4 0x1410dfd60
namespace f4m_1410dfd60 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410dfd60 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1411066b0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410dfd60 {
    void FUN_1410dfd60(BehaviorThread1410dfd60* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410dfd60::FUN_1410dfd60(BehaviorThread1410dfd60* thread)
{
    FUN_1411066b0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410dfd60

// @f4 0x1410dfd70
namespace f4m_1410dfd70 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410dfd70 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1411069a0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410dfd70 {
    void FUN_1410dfd70(BehaviorThread1410dfd70* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410dfd70::FUN_1410dfd70(BehaviorThread1410dfd70* thread)
{
    FUN_1411069a0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410dfd70

// @f4 0x1410dfd80
namespace f4m_1410dfd80 {
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_1410dfd80()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1410dfd80

// @f4 0x1410dfdb0
namespace f4m_1410dfdb0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410dfdb0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410c4330(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410dfdb0 {
    void FUN_1410dfdb0(BehaviorThread1410dfdb0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410dfdb0::FUN_1410dfdb0(BehaviorThread1410dfdb0* thread)
{
    FUN_1410c4330(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410dfdb0

// @f4 0x1410dfdc0
namespace f4m_1410dfdc0 {
// Thread-local slot that caches the current equip context node.
// src: reasoned name from the behavior-tree context-node role
extern "C" __declspec(thread) void* volatile DAT_146a8c8f0;

// FUN_1410dfdc0: behavior-tree equip-context node hook (virtual slot 10).
// src: RTTI (?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorEquipContext)
void FUN_1410dfdc0()
{
    void* context = DAT_146a8c8f0;
    DAT_146a8c8f0 = context;
}
}   // namespace f4m_1410dfdc0

// @f4 0x1410dfdf0
namespace f4m_1410dfdf0 {
bool FUN_1410bf200(void* apThis);
bool FUN_1410c3e90(void* apThis);

bool FUN_1410dfdf0(void* apThis)
{
	bool bA = FUN_1410bf200(apThis);
	if (!FUN_1410c3e90(apThis))
		bA = false;
	return bA;
}
}   // namespace f4m_1410dfdf0

// @f4 0x1410dfe30
namespace f4m_1410dfe30 {
// FUN_1410dfe30: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool FUN_1410dfe30(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_1410dfe30

// @f4 0x1410dfe40
namespace f4m_1410dfe40 {
// FUN_1410dfe40: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool FUN_1410dfe40(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_1410dfe40

// @f4 0x1410dfe50
namespace f4m_1410dfe50 {
// FUN_1410dfe50: a filter's test of an object: true when both FUN_1410bf200 and FUN_1410c3e90 accept it (both are
// always asked). The filter's own fields are not used. The filter and the object are private stand-ins in own words.

struct TestedObject;

bool FUN_1410bf200(TestedObject* object);
bool FUN_1410c3e90(TestedObject* object);

struct ObjectFilter
{
    bool FUN_1410dfe50(TestedObject* object);
};

bool ObjectFilter::FUN_1410dfe50(TestedObject* object)
{
    bool accepted = FUN_1410bf200(object);
    if (!FUN_1410c3e90(object))
        accepted = false;
    return accepted;
}
}   // namespace f4m_1410dfe50

// @f4 0x1410dfe90
namespace f4m_1410dfe90 {
extern void FUN_1410c4d80(void* value);

void FUN_1410dfe90(void*, void* value)
{
    FUN_1410c4d80(value);
}
}   // namespace f4m_1410dfe90

// @f4 0x1410dfea0
namespace f4m_1410dfea0 {
class CombatBehaviorEquipObject;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1410dfea0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1410dfea0

// @f4 0x1410dfeb0
namespace f4m_1410dfeb0 {
class CombatBehaviorEquipRangedWeapon;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1410dfeb0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1410dfeb0

// @f4 0x1410dfec0
namespace f4m_1410dfec0 {
class CombatBehaviorEquipSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1410dfec0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1410dfec0

// @f4 0x1410dfed0
namespace f4m_1410dfed0 {
class CombatBehaviorPause;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1410dfed0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1410dfed0

// @f4 0x1410dfee0
namespace f4m_1410dfee0 {
class CombatBehaviorSpawnParallel;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf200(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is above 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is above 0.
bool FUN_1410dfee0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf200(thread);
}
}   // namespace f4m_1410dfee0

// @f4 0x1410dfef0
namespace f4m_1410dfef0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1410dfef0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1410dfef0

// @f4 0x1410dff10
namespace f4m_1410dff10 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1410dff10(void **item);
};

bool HolderStub::FUN_1410dff10(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1410dff10

// @f4 0x1410dff50
namespace f4m_1410dff50 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1410dff50(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1410dff50

// @f4 0x1410dff60
namespace f4m_1410dff60 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410dff60(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410dff60

// @f4 0x1410dffb0
namespace f4m_1410dffb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410dffb0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410dffb0
