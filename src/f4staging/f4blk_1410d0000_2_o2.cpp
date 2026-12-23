// src/f4staging/f4blk_1410d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x1410d22b0
namespace f4m_1410d22b0 {
extern "C" void FUN_1402f7b50(void* self, void* arg, uint32_t flags);

extern "C" void* FUN_1410d22b0(void* self, void* obj)
{
    void* inner = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xE0);
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(inner) + 0x180);
    if (target == nullptr || *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(target) + 0x1A) != 0x2B) {
        target = nullptr;
    }
    FUN_1402f7b50(self, target, 0);
    return self;
}
}   // namespace f4m_1410d22b0

// @f4 0x1410d2480
namespace f4m_1410d2480 {
extern "C" bool FUN_1409cb2f0(void* self);

extern "C" uint32_t FUN_1410d2480(void** self, void** keyPtr)
{
    void* key = *keyPtr;
    bool found = FUN_1409cb2f0(key);
    void* value = found ? *keyPtr : nullptr;
    void** slot = static_cast<void**>(*self);
    *slot = value;
    return *static_cast<void**>(*self) == nullptr ? 1U : 0U;
}
}   // namespace f4m_1410d2480

// @f4 0x1410d24e0
namespace f4m_1410d24e0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1410d24e0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1410d24e0

// @f4 0x1410d2560
namespace f4m_1410d2560 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410d2560(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410d2560

// @f4 0x1410d25e0
namespace f4m_1410d25e0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410d25e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410d25e0

// @f4 0x1410d2670
namespace f4m_1410d2670 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1410d2670(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410d2670

// @f4 0x1410d2690
namespace f4m_1410d2690 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1410d2690(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410d2690

// @f4 0x1410d26e0
namespace f4m_1410d26e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410d26e0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410d26e0

// @f4 0x1410d2730
namespace f4m_1410d2730 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410d2730(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410d2730

// @f4 0x1410d27b0
namespace f4m_1410d27b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410d27b0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410d27b0

// @f4 0x1410d2800
namespace f4m_1410d2800 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410d2800(ManagedObject* const& object)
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
}   // namespace f4m_1410d2800

// @f4 0x1410d2880
namespace f4m_1410d2880 {
struct EntryFilter1410d2880 { const uint8_t* acceptedType; void** receiver; };
void FUN_140011500(void* receiver, const void* const* entry);

int FUN_1410d2880(const EntryFilter1410d2880* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        FUN_140011500(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_1410d2880

// @f4 0x1410d28c0
namespace f4m_1410d28c0 {
void FUN_1400115b0(void* apArg1);

int FUN_1410d28c0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1410d28c0

// @f4 0x1410d2a00
namespace f4m_1410d2a00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object3* m0;
    Object5* m8;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

struct Object3
{
    void* m0;
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x20];
    uint32_t m20;
};

struct Object5
{
    Object6* m0;
};

struct Object6
{
    void* m0;
};

unsigned char FUN_1409cb2f0(__int64);

int FUN_1410d2a00(Object* apArg1, Object2* apArg2)
{
    uint32_t result = 1;
    if (apArg2 != 0)
    {
        Object3* slot = apArg1->m0;
        void* form = apArg2->m8;
        uint32_t count = (uint32_t)apArg2->m0;
        slot->m0 = form;
        Object4* node = slot->m8;
        if (node != 0)
        {
            if (count < result)
                count = result;
            node->m20 = count;
        }
        Object3* value = apArg1->m0;
        Object5* value4 = apArg1->m8;
        void* chosen;
        if (FUN_1409cb2f0((__int64)value->m0) != 0)
        {
            chosen = value->m0;
        }
        else
        {
            chosen = 0;
        }
        value4->m0->m0 = chosen;
        result = (value4->m0->m0 == 0);
    }
    return result;
}
}   // namespace f4m_1410d2a00

// @f4 0x1410d2ab0
namespace f4m_1410d2ab0 {
struct Form_1410d2ab0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1410d2ab0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_1410d2ab0** form);

struct Functor_1410d2ab0
{
    const uint8_t* formType;
    Collector_1410d2ab0** collector;

    uint32_t operator()(Form_1410d2ab0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_1410d2ab0(Functor_1410d2ab0* self, Form_1410d2ab0** form)
{
    return (*self)(form);
}
}   // namespace f4m_1410d2ab0

// @f4 0x1410d2b20
namespace f4m_1410d2b20 {
// src: PC_PDB_2019 0x1410d2b20 (Game/AI/Combat/CombatBehaviorAcquire.cpp)

class __single_inheritance CombatBehaviorContextAcquireObject;

struct OpEquals;

// An expression that calls a member function of the context.
template <class Context, class Func>
class CombatBehaviorMemberFunc {
public:
    Func m_func;
};

// lhs <Op> value, with the value kept in its own 8-byte slot.
template <class Lhs, class Value, class Op>
class CombatBehaviorBinaryExpression {
public:
    struct Operand {
        union {
            Value value;
            uint64_t storage;
        };

        Operand(const Value& v) { value = v; }
    };

    CombatBehaviorBinaryExpression(Lhs lhs, const Value& value) : m_lhs(lhs), m_value(value) {}

    Lhs m_lhs;
    Operand m_value;
};

template <class T>
class CombatBehaviorExpression {
public:
    CombatBehaviorExpression(const T& expr) : m_expr(expr) {}

    template <class Value>
    CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, Value, OpEquals> > operator==(const Value& arValue1);

    T m_expr;
};

template <class T>
template <class Value>
CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, Value, OpEquals> > CombatBehaviorExpression<T>::operator==(const Value& arValue1)
{
    return CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, Value, OpEquals> >(
        CombatBehaviorBinaryExpression<T, Value, OpEquals>(m_expr, arValue1));
}

typedef CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()> AcquireObjectFunc;

template CombatBehaviorExpression<CombatBehaviorBinaryExpression<AcquireObjectFunc, bool, OpEquals> >
CombatBehaviorExpression<AcquireObjectFunc>::operator==<bool>(const bool& arValue1);
}   // namespace f4m_1410d2b20

// @f4 0x1410d2b50
namespace f4m_1410d2b50 {
// addr: 0x1410d2b50
// src: reasoned from PC_PDB_2019 0x1410d2b50 (CombatBehaviorBinaryExpression operator unsigned int)

struct Entry_1410d2b50 {
    void* pData;
    unsigned int uiOffset;
    unsigned int pad0C;
};

struct Stack_1410d2b50 {
    char* pBase;
    void* pad08;
    unsigned int uiFlags;
    unsigned int pad14;
    union {
        Entry_1410d2b50* pEntries;
        Entry_1410d2b50 kEntries[1];
    };
    Entry_1410d2b50* GetEntries() { return (uiFlags & 0x80000000) ? kEntries : pEntries; }
};

struct StackRef_1410d2b50 {
    Stack_1410d2b50* pStack;
    unsigned int uiIndex;
};

struct Thread_1410d2b50 {
    char pad000[0x128];
    StackRef_1410d2b50 kCurrent;
};

extern __declspec(thread) Thread_1410d2b50* DAT_146a8c8f0;

struct ContextObj_1410d2b50 {
    bool Get();
};

struct Expr_1410d2b50 {
    bool (ContextObj_1410d2b50::*fn)();
    bool value;
    unsigned int FUN_1410d2b50() const;
};

unsigned int Expr_1410d2b50::FUN_1410d2b50() const
{
    Thread_1410d2b50* pThread = DAT_146a8c8f0;
    StackRef_1410d2b50 kRef = pThread->kCurrent;
    ContextObj_1410d2b50* pObj = (ContextObj_1410d2b50*)(kRef.pStack->pBase + kRef.pStack->GetEntries()[kRef.uiIndex].uiOffset);
    return (pObj->*fn)() == value;
}
}   // namespace f4m_1410d2b50

// @f4 0x1410d2bb0
namespace f4m_1410d2bb0 {
// addr: 0x1410d2b50
// src: reasoned from PC_PDB_2019 0x1410d2b50 (CombatBehaviorBinaryExpression operator unsigned int)

struct Entry_1410d2b50 {
    void* pData;
    unsigned int uiOffset;
    unsigned int pad0C;
};

struct Stack_1410d2b50 {
    char* pBase;
    void* pad08;
    unsigned int uiFlags;
    unsigned int pad14;
    union {
        Entry_1410d2b50* pEntries;
        Entry_1410d2b50 kEntries[1];
    };
    Entry_1410d2b50* GetEntries() { return (uiFlags & 0x80000000) ? kEntries : pEntries; }
};

struct StackRef_1410d2b50 {
    Stack_1410d2b50* pStack;
    unsigned int uiIndex;
};

struct Thread_1410d2b50 {
    char pad000[0x128];
    StackRef_1410d2b50 kCurrent;
};

extern __declspec(thread) Thread_1410d2b50* DAT_146a8c8f0;

struct ContextObj_1410d2b50 {
    bool Get();
};

struct Expr_1410d2b50 {
    bool (ContextObj_1410d2b50::*fn)();
    bool value;
    unsigned int FUN_1410d2bb0() const;
};

unsigned int Expr_1410d2b50::FUN_1410d2bb0() const
{
    Thread_1410d2b50* pThread = DAT_146a8c8f0;
    StackRef_1410d2b50 kRef = pThread->kCurrent;
    ContextObj_1410d2b50* pObj = (ContextObj_1410d2b50*)(kRef.pStack->pBase + kRef.pStack->GetEntries()[kRef.uiIndex].uiOffset);
    return (pObj->*fn)() == value;
}
}   // namespace f4m_1410d2bb0

// @f4 0x1410d2e80
namespace f4m_1410d2e80 {
struct CombatBehaviorStackFrame
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

struct CombatBehaviorStack
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct CombatBehaviorStackObjectPtr
{
    CombatBehaviorStack* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStackObjectPtr GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    CombatBehaviorStackObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class TESForm;
class TBO_InstanceData;

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& aRhs);

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class CombatAcquireObject
{
public:
    uint32_t eType;
    BGSObjectInstance kObject;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
};

class CombatBehaviorContextAcquireObject
{
public:
    const CombatAcquireObject& GetAcquireObject() const;
};

template <class T, class F>
class CombatBehaviorMemberFunc
{
public:
    template <class R> operator R() const
    {
        return (DAT_146a8c8f0->GetCurrentObject().Get<T>()->*pFunc)();
    }

    F pFunc;
};

// src: PC_PDB_2019 0x1410d2e80
template CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>::operator CombatAcquireObject() const;
}   // namespace f4m_1410d2e80

// @f4 0x1410d2f20
namespace f4m_1410d2f20 {
extern "C" {
    void* FUN_1410c0d60();
}

void FUN_1410d2f20(void* self) {
    void* target_func = FUN_1410c0d60();
    void* vtable_entry = *(void**)self;
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    typedef void (*FuncType)(void*);
    FuncType func = (FuncType)(*(void**)self);
    func(target_func);
}
}   // namespace f4m_1410d2f20

// @f4 0x1410d2f90
namespace f4m_1410d2f90 {
extern "C" {
    void* FUN_1410c0d60();
}

void FUN_1410d2f90(void* self) {
    void* target_func = FUN_1410c0d60();
    void* vtable_entry = *(void**)self;
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    typedef void (*FuncType)(void*);
    FuncType func = (FuncType)(*(void**)self);
    func(target_func);
}
}   // namespace f4m_1410d2f90
