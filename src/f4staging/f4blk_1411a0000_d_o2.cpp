// src/f4staging/f4blk_1411a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1411ad770
namespace f4m_1411ad770 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for the created object; its constructor is FUN_1411a3300.
class Created_FUN_1411a3300
{
public:
    virtual ~Created_FUN_1411a3300();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    void IncRef() { _InterlockedIncrement(&refCount); }
    long DecRef() { return _InterlockedDecrement(&refCount); }

    volatile long refCount;    // 0x08
    char pad0c[0x1c0 - 0xc];
};

Created_FUN_1411a3300* FUN_1411a3300(void* self, void* first, void* second) throw();

struct Owner_1411ad770
{
    Created_FUN_1411a3300* FUN_1411ad770();

    Created_FUN_1411a3300* created;      // 0x00
    char first[0x40];                    // 0x08
    char second[8];                      // 0x48
};

Created_FUN_1411a3300* Owner_1411ad770::FUN_1411ad770()
{
    void* memory = Created_FUN_1411a3300::operator new(0x1c0);
    Created_FUN_1411a3300* object = memory ? FUN_1411a3300(memory, first, second) : 0;
    Created_FUN_1411a3300* old = created;
    if (object != old)
    {
        if (object)
            object->IncRef();
        created = object;
        if (old && old->DecRef() == 0)
            delete old;
    }
    return created;
}
}   // namespace f4m_1411ad770

// @f4 0x1411ad800
namespace f4m_1411ad800 {
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void __fastcall FUN_141b0f450(void* mgr, uint32_t* flag);
extern "C" void* __fastcall FUN_141b0efd0(void* mgr, size_t sz, uint32_t align, bool b);

struct _1411ad800_Ref {
    virtual void* ScalarDtor(uint32_t flags) = 0;
    int32_t refCount;
};

extern "C" _1411ad800_Ref* __fastcall FUN_1411a3430(void* mem, void* a, void* b);

struct _1411ad800_Ptr {
    _1411ad800_Ref* p;
    void operator=(_1411ad800_Ref* rhs) {
        _1411ad800_Ref* old = p;
        if (rhs != old) {
            if (rhs) {
                _InterlockedIncrement((long*)&rhs->refCount);
            }
            p = rhs;
            if (old && _InterlockedDecrement((long*)&old->refCount) == 0) {
                old->ScalarDtor(1);
            }
        }
    }
};

struct _1411ad800_Obj {
    _1411ad800_Ptr ptr;
    uint8_t pad8[0x50];
    uint8_t end40[8];

    // src: reasoned name
    _1411ad800_Ref* __fastcall InitPtr();
};

_1411ad800_Ref* __fastcall _1411ad800_Obj::InitPtr() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x1d0, 0, false);
    _1411ad800_Ref* res = mem ? FUN_1411a3430(mem, pad8, end40) : 0;
    ptr = res;
    return ptr.p;
}
}   // namespace f4m_1411ad800

// @f4 0x1411ad890
namespace f4m_1411ad890 {
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void __fastcall FUN_141b0f450(void* mgr, uint32_t* flag);
extern "C" void* __fastcall FUN_141b0efd0(void* mgr, size_t sz, uint32_t align, bool b);

struct _1411ad890_Ref {
    virtual void* ScalarDtor(uint32_t flags) = 0;
    int32_t refCount;
};

extern "C" _1411ad890_Ref* __fastcall FUN_1411a3530(void* mem, void* a, void* b);

struct _1411ad890_Ptr {
    _1411ad890_Ref* p;
    void operator=(_1411ad890_Ref* rhs) {
        _1411ad890_Ref* old = p;
        if (rhs != old) {
            if (rhs) {
                _InterlockedIncrement((long*)&rhs->refCount);
            }
            p = rhs;
            if (old && _InterlockedDecrement((long*)&old->refCount) == 0) {
                old->ScalarDtor(1);
            }
        }
    }
};

struct _1411ad890_Obj {
    _1411ad890_Ptr ptr;
    uint8_t pad8[0x30];
    uint8_t end40[8];

    // src: reasoned name
    _1411ad890_Ref* __fastcall InitPtr();
};

_1411ad890_Ref* __fastcall _1411ad890_Obj::InitPtr() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x1b0, 0, false);
    _1411ad890_Ref* res = mem ? FUN_1411a3530(mem, pad8, end40) : 0;
    ptr = res;
    return ptr.p;
}
}   // namespace f4m_1411ad890

// @f4 0x1411ad920
namespace f4m_1411ad920 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_1411ad770(void*);

void FUN_1411ad920(Object* apArg1)
{
    FUN_1411ad770(&apArg1->md0);
}
}   // namespace f4m_1411ad920

// @f4 0x1411ad930
namespace f4m_1411ad930 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_1411ad800(void*);

void FUN_1411ad930(Object* apArg1)
{
    FUN_1411ad800(&apArg1->md0);
}
}   // namespace f4m_1411ad930

// @f4 0x1411ad940
namespace f4m_1411ad940 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_1411ad890(void*);

void FUN_1411ad940(Object* apArg1)
{
    FUN_1411ad890(&apArg1->md0);
}
}   // namespace f4m_1411ad940

// @f4 0x1411ad950
namespace f4m_1411ad950 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_1411ad770(void*);

void FUN_1411ad950(Object* apArg1)
{
    FUN_1411ad770(&apArg1->m98);
}
}   // namespace f4m_1411ad950

// @f4 0x1411ad960
namespace f4m_1411ad960 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_1411ad800(void*);

void FUN_1411ad960(Object* apArg1)
{
    FUN_1411ad800(&apArg1->m98);
}
}   // namespace f4m_1411ad960

// @f4 0x1411ad970
namespace f4m_1411ad970 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_1411ad890(void*);

void FUN_1411ad970(Object* apArg1)
{
    FUN_1411ad890(&apArg1->m98);
}
}   // namespace f4m_1411ad970

// @f4 0x1411ad980
namespace f4m_1411ad980 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_1411ad770(void*);

void FUN_1411ad980(Object* apArg1)
{
    FUN_1411ad770(&apArg1->m78);
}
}   // namespace f4m_1411ad980

// @f4 0x1411ad990
namespace f4m_1411ad990 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_1411ad800(void*);

void FUN_1411ad990(Object* apArg1)
{
    FUN_1411ad800(&apArg1->m78);
}
}   // namespace f4m_1411ad990

// @f4 0x1411ad9a0
namespace f4m_1411ad9a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_1411ad890(void*);

void FUN_1411ad9a0(Object* apArg1)
{
    FUN_1411ad890(&apArg1->m78);
}
}   // namespace f4m_1411ad9a0

// @f4 0x1411ad9b0
namespace f4m_1411ad9b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1411ad770(void*);

void FUN_1411ad9b0(Object* apArg1)
{
    FUN_1411ad770(&apArg1->m40);
}
}   // namespace f4m_1411ad9b0

// @f4 0x1411ad9c0
namespace f4m_1411ad9c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1411ad800(void*);

void FUN_1411ad9c0(Object* apArg1)
{
    FUN_1411ad800(&apArg1->m40);
}
}   // namespace f4m_1411ad9c0

// @f4 0x1411ad9d0
namespace f4m_1411ad9d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1411ad890(void*);

void FUN_1411ad9d0(Object* apArg1)
{
    FUN_1411ad890(&apArg1->m40);
}
}   // namespace f4m_1411ad9d0

// @f4 0x1411ad9e0
namespace f4m_1411ad9e0 {
// Does nothing (an empty override or callback).
void FUN_1411ad9e0()
{
}
}   // namespace f4m_1411ad9e0

// @f4 0x1411ad9f0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411ad9f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1411ad9f0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411ad9f0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411ada10
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411ada10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1411ada10(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411ada10
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411ada30
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411ada30 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1411ada30(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411ada30
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411ada50
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411ada50 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1411ada50(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411ada50
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411ada70
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411ada70 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1411ada70(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411ada70
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411ada90
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411ada90 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1411ada90(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411ada90
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411adab0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411adab0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1411adab0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411adab0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411adad0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411adad0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1411adad0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411adad0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411adaf0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411adaf0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1411adaf0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411adaf0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411adb10
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411adb10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1411adb10(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411adb10
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411adb30
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411adb30 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1411adb30(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411adb30
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411adb50
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411adb50 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1411adb50(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411adb50
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411adb70
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_1411adb70 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_1411adb70(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_1411adb70
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1411adb90
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_1411adb90 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_1411adb90(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_1411adb90
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1411adbb0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_1411adbb0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_1411adbb0(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_1411adbb0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1411adbd0
#pragma push_macro("BSPathingLockData_DESTRUCTOR_DECLARED")
namespace f4m_1411adbd0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingLockData_DESTRUCTOR_DECLARED
#define BSPathingLockData_DESTRUCTOR_DECLARED
class BSPathingLockData {
public:
    virtual ~BSPathingLockData();
};
#endif

void FUN_1411adbd0(void*, BSPathingLockData* product)
{
    delete product;
}
}   // namespace f4m_1411adbd0
#pragma pop_macro("BSPathingLockData_DESTRUCTOR_DECLARED")

// @f4 0x1411adbf0
namespace f4m_1411adbf0 {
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
    const void* pActiveNode;
    char pad140[8];
    int eStatus;
    void Ascend();
    void Descend(unsigned int auiChild);
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return DAT_146a8c8f0;}
class CombatBehaviorContextSearch {};
struct OpGreaterThan {};
template<class Context, class F> class CombatBehaviorMemberFunc {
public:
    F Function;
};
template<class E, class V, class Op> class CombatBehaviorBinaryExpression {
public:
    E Operand1;
    V Operand2;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
struct CombatBehaviorTreeNode {
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x20];
};
template<class E> class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeNode {
public:
    E Condition;
    bool bFailOnFalse;
    virtual void Enter(CombatBehaviorThread* apThread) const;
};
// src: PC_PDB_2019 0x1411adbf0
template<>
void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextSearch, unsigned int (CombatBehaviorContextSearch::*)() const>, unsigned int, OpGreaterThan > > >::Enter(CombatBehaviorThread* apThread) const {
    if ((CurrentBehaviorContext<CombatBehaviorContextSearch>()->*Condition.Expression.Operand1.Function)() > Condition.Expression.Operand2) {
        apThread->Descend(0);
    } else {
        if (bFailOnFalse)
            apThread->eStatus = 1;
        apThread->Ascend();
    }
}
}   // namespace f4m_1411adbf0

// @f4 0x1411adc90
namespace f4m_1411adc90 {
extern "C" void* FUN_1410c0ca0(void* self);
extern "C" void FUN_1410c7c40(void* self, int flag);
extern "C" void FUN_1410c7be0(void* self);

struct Cls_1411adc90 {
    uint8_t unk00[0x28];
    bool (*unk28)(void*);
    uint8_t unk30;
};

struct Cls_1411adc90_arg {
    uint8_t unk00[0x148];
    uint32_t unk148;
};

extern "C" void FUN_1411adc90(Cls_1411adc90* self, Cls_1411adc90_arg* arg)
{
    void* rax = FUN_1410c0ca0(self);
    void* rcx;
    if (rax != nullptr) {
        rcx = reinterpret_cast<uint8_t*>(rax) + 0x128;
    } else {
        rcx = nullptr;
    }
    if (self->unk28(rcx)) {
        FUN_1410c7c40(arg, 0);
        return;
    }
    if (self->unk30 != 0) {
        arg->unk148 = 1;
    }
    FUN_1410c7be0(arg);
}
}   // namespace f4m_1411adc90

// @f4 0x1411add00
namespace f4m_1411add00 {
extern "C" void* FUN_1410c0bb0(void* self);
extern "C" void* FUN_1410c9860(void* self);
extern "C" void FUN_1410c7c40(void* self, int value);
extern "C" void FUN_1410c7be0(void* self);

struct Cls_1411add00 {
    uint8_t unk00[0x28];
    bool (*unk28)(void*, void*);
    uint8_t unk30[8];
    uint8_t unk38;
};

extern "C" void FUN_1411add00(Cls_1411add00* self, void* arg)
{
    void* rbx = FUN_1410c0bb0(self);
    void* rax = FUN_1410c9860(&self->unk30);
    if (!self->unk28(rbx, rax)) {
        FUN_1410c7c40(arg, 0);
        return;
    }
    if (self->unk38 != 0) {
        *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(arg) + 0x148) = 1;
    }
    FUN_1410c7be0(arg);
}
}   // namespace f4m_1411add00

// @f4 0x1411ade00
namespace f4m_1411ade00 {
struct Object_1411ade00
{
    uint8_t* data;    
    uint32_t unk08;   
    uint32_t count;   
};

struct Context_1411ade00
{
    void* unk00;    
    void* unk08;    
    void* unk10;    
    void* unk18;    
    void* unk20;    
    double (*evaluator)(void* object, void* key);    
    uint8_t unk30;  
    uint8_t unk31;  
};

void FUN_14086c050(Object_1411ade00* buffer, uint32_t size);
void* FUN_1410c9860(uint8_t* field);
void* FUN_1410c97a0(uint8_t* field);
void FUN_1410c5060(uint8_t* dest, double value);

void FUN_1411ade00(Context_1411ade00* context, Object_1411ade00* buffer)
{
    uint32_t newCount = buffer->count + 8;
    FUN_14086c050(buffer, newCount);
    uint32_t oldCount = buffer->count;
    buffer->count = newCount;
    uint8_t* dest = buffer->data + oldCount;
    if (dest != 0)
    {
        void* key = FUN_1410c9860(&context->unk31);
        void* object = FUN_1410c97a0(&context->unk30);
        double result = context->evaluator(object, key);
        FUN_1410c5060(dest, result);
    }
}
}   // namespace f4m_1411ade00

// @f4 0x1411ade80
namespace f4m_1411ade80 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Object
{
	char pad00[0x28];
	unsigned int u28;
};

void FUN_14086c050(Arg1*, unsigned int);
void FUN_1411a3750(unsigned __int64, unsigned int);
void FUN_1411963a0(unsigned __int64);

void FUN_1411ade80(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apArg1->uc + 0x10;
	FUN_14086c050(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apArg1->u0;
	if ((v2))
	{
	FUN_1411a3750(v2, apThis->u28);
	}
	FUN_1411963a0((unsigned __int64)apArg1->u120 + apArg1->u0);
}
}   // namespace f4m_1411ade80

// @f4 0x1411adee0
namespace f4m_1411adee0 {
struct CombatSearchLocation;
struct CombatSearchState
{
    CombatSearchLocation* location;
};

struct BehaviorArena
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t usedSize;

    void FUN_14086c050(uint32_t requiredSize);

    void* Reserve(uint32_t size)
    {
        const uint32_t newSize = usedSize + size;
        FUN_14086c050(newSize);
        const uint32_t offset = usedSize;
        usedSize = newSize;
        return data + offset;
    }

    CombatSearchState* CurrentState() const
    {
        const size_t stateOffset = 0x120;
        const uint8_t* fields = reinterpret_cast<const uint8_t*>(this);
        return reinterpret_cast<CombatSearchState*>(data + *reinterpret_cast<const uint32_t*>(fields + stateOffset));
    }
};

struct CombatBehaviorSearchCenter
{
    uint32_t Priority() const
    {
        const size_t priorityOffset = 0x28;
        const uint8_t* fields = reinterpret_cast<const uint8_t*>(this);
        return *reinterpret_cast<const uint32_t*>(fields + priorityOffset);
    }

    void FUN_1411adee0(BehaviorArena* arena);
};

void FUN_1411a3870(CombatSearchState* state, uint32_t priority);
void FUN_141198620(CombatSearchState* state);

void CombatBehaviorSearchCenter::FUN_1411adee0(BehaviorArena* arena)
{
    CombatSearchState* state = static_cast<CombatSearchState*>(arena->Reserve(sizeof(CombatSearchState)));
    if (state)
        FUN_1411a3870(state, Priority());

    return FUN_141198620(arena->CurrentState());
}
}   // namespace f4m_1411adee0

// @f4 0x1411adf40
namespace f4m_1411adf40 {
void FUN_14086c050(uint64_t, uint32_t);
void FUN_1410c5060(uint64_t, double);
void FUN_1411991b0(uint64_t);

void FUN_1411adf40(int64_t arg1,int64_t *arg2)
{
  uint32_t value1;
  int value2;
  int64_t value3;
  double value4;
  
  value2 = *(int *)((int64_t)arg2 + 0xc) + 0x10;
  FUN_14086c050((uint64_t)(arg2), (uint32_t)(value2));
  value1 = *(uint32_t *)((int64_t)arg2 + 0xc);
  *(int *)((int64_t)arg2 + 0xc) = value2;
  value3 = (uint64_t)value1 + *arg2;
  if (value3 != 0) {
    value4 = (*(double (**)(uint64_t))(arg1 + 0x28))((uint64_t)(*(uint64_t *)(arg1 + 0x30)));
    FUN_1410c5060((uint64_t)(value3), value4);
    *(uint64_t *)(value3 + 8) = 0;
  }
  FUN_1411991b0((uint64_t)((uint64_t)*(uint32_t *)(arg2 + 0x24) + *arg2));
  return;
}
}   // namespace f4m_1411adf40

// @f4 0x1411adfb0
namespace f4m_1411adfb0 {
// The behavior thread keeps its stack in a growable buffer: the stack header
// holds the buffer pointer and the current stack size in dwords.
// src: PDB 1.10.155
struct CombatBehaviorStack {
    char* pBuffer;            // 0x00
    unsigned int pad08;       // 0x08
    unsigned int uiSize;      // 0x0C
};

// A behavior thread: its behavior stack is the first member, and the position
// of the top stack entry follows the stack header.
// src: PDB 1.10.155
struct CombatBehaviorThread {
    CombatBehaviorStack Stack;    // 0x00
    char pad10[0x110];
    unsigned int uiStackPosition; // 0x120
};

// One search-location entry pushed on the behavior stack (144 bytes).
// src: PDB 1.10.155
struct CombatBehaviorSearchLocation {
    char pad00[0x90];
};

// CombatBehaviorTreeNodeObject1<CombatBehaviorSearchLocation,
// CombatSearchLocation::PRIORITY>: the tree node owns a copy of the
// location's priority value used to initialize pushed entries.
// src: PDB 1.10.155
struct CombatBehaviorSearchLocationNode {
    void* vtable;             // 0x00
    char pad08[0x20];
    unsigned int Data1;       // 0x28
};

extern "C" void FUN_14086c050(CombatBehaviorStack* aStack, unsigned int aRequiredSize);   // CombatBehaviorStack::CheckBuffer // src: PDB 1.10.155
extern "C" void FUN_1411a3930(CombatBehaviorSearchLocation* aLocation, unsigned int aPriority); // CombatBehaviorSearchLocation ctor // src: PDB 1.10.155
extern "C" void FUN_1411971c0(CombatBehaviorSearchLocation* aLocation);                   // CombatBehaviorSearchLocation::Enter // src: PDB 1.10.155

// CombatBehaviorTreeNodeObject1<CombatBehaviorSearchLocation, CombatSearchLocation::PRIORITY>::Enter
// Pushes a search-location entry onto the thread's behavior stack (sized to
// hold one more entry), constructs it from the node's priority, then enters it.
// src: PDB 1.10.155
void FUN_1411adfb0(CombatBehaviorSearchLocationNode* aThis, CombatBehaviorThread* apThread)
{
    unsigned int newSize = apThread->Stack.uiSize + 144;
    FUN_14086c050(&apThread->Stack, newSize);

    unsigned int oldSize = apThread->Stack.uiSize;
    apThread->Stack.uiSize = newSize;

    CombatBehaviorSearchLocation* entry =
        (CombatBehaviorSearchLocation*)(apThread->Stack.pBuffer + oldSize);
    if (entry != nullptr)
        FUN_1411a3930(entry, aThis->Data1);

    return FUN_1411971c0(
        (CombatBehaviorSearchLocation*)(apThread->Stack.pBuffer + apThread->uiStackPosition));
}
}   // namespace f4m_1411adfb0
