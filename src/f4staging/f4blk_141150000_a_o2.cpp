// src/f4staging/f4blk_141150000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <float.h>

// @f4 0x14115a020
namespace f4m_14115a020 {
struct Counted {
    virtual void Unk00();
    virtual void Destroy();
    uint32_t refCount;
};

struct Element {
    Counted* first;   // 00
    Counted* second;  // 08
    void* unk10;
    void* unk18;
};

struct Stack {
    uint8_t* data;     // 00
    uint32_t unk08;
    uint32_t used;     // 0c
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
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    uint32_t offset;   // 120
};

extern int32_t DAT_145ad9780;
void FUN_14114fe60(void* item) throw();

void FUN_14115a020(void* unused, Stack* stack)
{
    FUN_14114fe60(stack->data + stack->offset);
    Element* e = (Element*)(stack->data + (stack->used - 0x20));
    Counted* second = e->second;
    if (second) {
        uint32_t remaining = _InterlockedDecrement((long*)&second->refCount);
        if (remaining == 0)
            second->Destroy();
    }
    Counted* first = e->first;
    if (first) {
        uint32_t remaining = _InterlockedDecrement((long*)&first->refCount);
        if (remaining == 0)
            first->Destroy();
    }
    --DAT_145ad9780;
    stack->used -= 0x20;
}
}   // namespace f4m_14115a020

// @f4 0x14115a090
namespace f4m_14115a090 {
extern int32_t DAT_145ad9788;

struct RefObject {
    virtual void Dummy0();
    virtual void DeleteThis();
    long refCount;

    void DecRef() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }
};

struct StackEntry {
    RefObject* first;
    RefObject* second;
    uint64_t extra;
};

struct BehaviorStack {
    uint8_t* data;
    uint32_t capacity;
    uint32_t offset;
};

void FUN_14115a090(void* self, BehaviorStack* stack) {
    uint32_t newOffset = stack->offset - sizeof(StackEntry);
    StackEntry* entry = reinterpret_cast<StackEntry*>(stack->data + newOffset);
    if (entry->second) {
        entry->second->DecRef();
    }
    if (entry->first) {
        entry->first->DecRef();
    }
    --DAT_145ad9788;
    stack->offset -= sizeof(StackEntry);
}
}   // namespace f4m_14115a090

// @f4 0x14115a0f0
namespace f4m_14115a0f0 {
extern int32_t DAT_145ad9788;

struct RefObject {
    virtual void Dummy0();
    virtual void DeleteThis();
    long refCount;

    void DecRef() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }
};

struct StackEntry {
    RefObject* first;
    RefObject* second;
    uint64_t extra;
};

struct BehaviorStack {
    uint8_t* data;
    uint32_t capacity;
    uint32_t offset;
};

void FUN_14115a0f0(void* self, BehaviorStack* stack) {
    uint32_t newOffset = stack->offset - sizeof(StackEntry);
    StackEntry* entry = reinterpret_cast<StackEntry*>(stack->data + newOffset);
    if (entry->second) {
        entry->second->DecRef();
    }
    if (entry->first) {
        entry->first->DecRef();
    }
    --DAT_145ad9788;
    stack->offset -= sizeof(StackEntry);
}
}   // namespace f4m_14115a0f0

// @f4 0x14115a150
namespace f4m_14115a150 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack16 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void FUN_14115a150(void* owner, PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace f4m_14115a150

// @f4 0x14115a190
namespace f4m_14115a190 {
// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>, virtual function slot 3

// Reference-counted object; DeleteThis is the second virtual function.
class NiRefObject
{
public:
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long m_uiRefCount;   // +0x8
};

// Growth stack: byte offsets into one shared allocation.
struct BehaviorStack
{
    char*        m_data;    // +0x0
    int          m_reserved;// +0x8
    unsigned int m_size;    // +0xc
};

// Drops the reference-counted object held in the top stack slot, then pops the slot.
void FUN_14115a190(void* self, BehaviorStack& stack)
{
    NiRefObject** slot = reinterpret_cast<NiRefObject**>(
        stack.m_data + (stack.m_size - 8));
    if (*slot)
    {
        NiRefObject* obj = *slot;
        if (_InterlockedDecrement(&obj->m_uiRefCount) == 0)
            obj->DeleteThis();
    }
    stack.m_size -= 8;
}
}   // namespace f4m_14115a190

// @f4 0x14115a1d0
namespace f4m_14115a1d0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();
    long refCount;

    long DecRefCount()
    {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0)
            DeleteThis();
        return remaining;
    }
};

template <class T>
struct NiPointer {
    T* ptr;
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }
};

struct CombatBehaviorPerchAttack {
    NiPointer<NiRefObject> destination;
    NiPointer<NiRefObject> approach;
    unsigned char state[16];

};

struct CombatBehaviorThread {
    char* stack;
    unsigned capacity;
    unsigned size;
    unsigned char stackState[0x110];
    unsigned frameOffset;
};

extern void FUN_141151da0(CombatBehaviorPerchAttack*);

class CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread*) const = 0;
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned uiChildCount;
};

template<class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x14115a1d0
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::Exit(CombatBehaviorThread* apThread) const
{
    FUN_141151da0(reinterpret_cast<CombatBehaviorPerchAttack*>(apThread->stack + apThread->frameOffset));
    const unsigned size = sizeof(CombatBehaviorPerchAttack);
    CombatBehaviorPerchAttack* frame = reinterpret_cast<CombatBehaviorPerchAttack*>(apThread->stack + (apThread->size - size));
    frame->~CombatBehaviorPerchAttack();
    apThread->size -= size;
}
}   // namespace f4m_14115a1d0

// @f4 0x14115a240
namespace f4m_14115a240 {
class CombatBehaviorTakeoff;

// Value stack used by the combat behavior tree: a base pointer and a byte
// offset into it. Only the offset field is touched here.
struct CombatBehaviorTreeValueStack {
    void* unk00;
    int unk08;
    int unk0C;
};

template <typename T>
class CombatBehaviorTreeNodeObjectBase {
public:
    virtual void FUN_14115a240(CombatBehaviorTreeValueStack* stack);
};

// Removes this node's four-byte result from the value stack.
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::FUN_14115a240(CombatBehaviorTreeValueStack* stack)
{
    stack->unk0C -= 4;
}
}   // namespace f4m_14115a240

// @f4 0x14115a250
namespace f4m_14115a250 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint32_t* GetDwordArrayEntryAt8StrideC(const uint32_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 3;
}
}   // namespace f4m_14115a250

// @f4 0x14115a260
namespace f4m_14115a260 {
extern int DAT_145ad9870;
extern unsigned char DAT_145ad9868[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec740();

void* FUN_14115a260()
{
    if ((DAT_145ad9870 & 1) == 0)
    {
        DAT_145ad9870 = DAT_145ad9870 | 1;
        FUN_141b41d40(DAT_145ad9868, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bec740);
    }
    return DAT_145ad9868;
}
}   // namespace f4m_14115a260

// @f4 0x14115a2c0
namespace f4m_14115a2c0 {
extern int DAT_145ad9860;
extern unsigned char DAT_145ad9858[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec750();

void* FUN_14115a2c0()
{
    if ((DAT_145ad9860 & 1) == 0)
    {
        DAT_145ad9860 = DAT_145ad9860 | 1;
        FUN_141b41d40(DAT_145ad9858, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bec750);
    }
    return DAT_145ad9858;
}
}   // namespace f4m_14115a2c0

// @f4 0x14115a320
namespace f4m_14115a320 {
extern int DAT_145ad9830;
extern unsigned char DAT_145ad9828[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec760();

void* FUN_14115a320()
{
    if ((DAT_145ad9830 & 1) == 0)
    {
        DAT_145ad9830 = DAT_145ad9830 | 1;
        FUN_141b41d40(DAT_145ad9828, "CombatBehaviorTreeNodeCondition");
        FUN_142936bcc(FUN_142bec760);
    }
    return DAT_145ad9828;
}
}   // namespace f4m_14115a320

// @f4 0x14115a380
namespace f4m_14115a380 {
extern int DAT_145ad97d0;
extern unsigned char DAT_145ad97c8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec770();

void* FUN_14115a380()
{
    if ((DAT_145ad97d0 & 1) == 0)
    {
        DAT_145ad97d0 = DAT_145ad97d0 | 1;
        FUN_141b41d40(DAT_145ad97c8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec770);
    }
    return DAT_145ad97c8;
}
}   // namespace f4m_14115a380

// @f4 0x14115a3e0
namespace f4m_14115a3e0 {
extern int DAT_145ad9800;
extern unsigned char DAT_145ad97f8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec780();

void* FUN_14115a3e0()
{
    if ((DAT_145ad9800 & 1) == 0)
    {
        DAT_145ad9800 = DAT_145ad9800 | 1;
        FUN_141b41d40(DAT_145ad97f8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec780);
    }
    return DAT_145ad97f8;
}
}   // namespace f4m_14115a3e0

// @f4 0x14115a440
namespace f4m_14115a440 {
extern int DAT_145ad9820;
extern unsigned char DAT_145ad9818[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec790();

void* FUN_14115a440()
{
    if ((DAT_145ad9820 & 1) == 0)
    {
        DAT_145ad9820 = DAT_145ad9820 | 1;
        FUN_141b41d40(DAT_145ad9818, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec790);
    }
    return DAT_145ad9818;
}
}   // namespace f4m_14115a440

// @f4 0x14115a4a0
namespace f4m_14115a4a0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_145ad97e0;
extern FixedString DAT_145ad97d8;

void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*function)());
void FUN_142bec7a0();

// The node type name, built on first use and released at exit.
const FixedString* FUN_14115a4a0()
{
    if (!(DAT_145ad97e0 & 1))
    {
        DAT_145ad97e0 |= 1;
        FUN_141b41d40(&DAT_145ad97d8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec7a0);
    }
    return &DAT_145ad97d8;
}
}   // namespace f4m_14115a4a0

// @f4 0x14115a500
namespace f4m_14115a500 {
extern int DAT_145ad97f0;
extern unsigned char DAT_145ad97e8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec7b0();

void* FUN_14115a500()
{
    if ((DAT_145ad97f0 & 1) == 0)
    {
        DAT_145ad97f0 = DAT_145ad97f0 | 1;
        FUN_141b41d40(DAT_145ad97e8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec7b0);
    }
    return DAT_145ad97e8;
}
}   // namespace f4m_14115a500

// @f4 0x14115a560
namespace f4m_14115a560 {
extern int DAT_145ad9840;
extern unsigned char DAT_145ad9838[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec7c0();

void* FUN_14115a560()
{
    if ((DAT_145ad9840 & 1) == 0)
    {
        DAT_145ad9840 = DAT_145ad9840 | 1;
        FUN_141b41d40(DAT_145ad9838, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec7c0);
    }
    return DAT_145ad9838;
}
}   // namespace f4m_14115a560

// @f4 0x14115a5c0
namespace f4m_14115a5c0 {
extern int DAT_145ad9850;
extern unsigned char DAT_145ad9848[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec7d0();

void* FUN_14115a5c0()
{
    if ((DAT_145ad9850 & 1) == 0)
    {
        DAT_145ad9850 = DAT_145ad9850 | 1;
        FUN_141b41d40(DAT_145ad9848, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec7d0);
    }
    return DAT_145ad9848;
}
}   // namespace f4m_14115a5c0

// @f4 0x14115a620
namespace f4m_14115a620 {
extern int DAT_145ad97c0;
extern unsigned char DAT_145ad97b8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec7e0();

void* FUN_14115a620()
{
    if ((DAT_145ad97c0 & 1) == 0)
    {
        DAT_145ad97c0 = DAT_145ad97c0 | 1;
        FUN_141b41d40(DAT_145ad97b8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec7e0);
    }
    return DAT_145ad97b8;
}
}   // namespace f4m_14115a620

// @f4 0x14115a680
namespace f4m_14115a680 {
extern int DAT_145ad97b0;
extern unsigned char DAT_145ad97a8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec7f0();

void* FUN_14115a680()
{
    if ((DAT_145ad97b0 & 1) == 0)
    {
        DAT_145ad97b0 = DAT_145ad97b0 | 1;
        FUN_141b41d40(DAT_145ad97a8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec7f0);
    }
    return DAT_145ad97a8;
}
}   // namespace f4m_14115a680

// @f4 0x14115a6e0
namespace f4m_14115a6e0 {
extern int DAT_145ad9810;
extern unsigned char DAT_145ad9808[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec800();

void* FUN_14115a6e0()
{
    if ((DAT_145ad9810 & 1) == 0)
    {
        DAT_145ad9810 = DAT_145ad9810 | 1;
        FUN_141b41d40(DAT_145ad9808, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec800);
    }
    return DAT_145ad9808;
}
}   // namespace f4m_14115a6e0

// @f4 0x14115a740
namespace f4m_14115a740 {
extern int DAT_145ad97a0;
extern unsigned char DAT_145ad9798[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec810();

void* FUN_14115a740()
{
    if ((DAT_145ad97a0 & 1) == 0)
    {
        DAT_145ad97a0 = DAT_145ad97a0 | 1;
        FUN_141b41d40(DAT_145ad9798, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec810);
    }
    return DAT_145ad9798;
}
}   // namespace f4m_14115a740

// @f4 0x14115a7a0
namespace f4m_14115a7a0 {
extern uint32_t DAT_145ad9790, DAT_145ad978c;
extern const char DAT_142d6fb40[];
uint32_t FUN_14108a550(const char* typeName);

// src: string DiveBombPathController; caches the registered type ID.
uint32_t FUN_14115a7a0() {
    if (!(DAT_145ad9790 & 1)) {
        DAT_145ad9790 |= 1;
        return DAT_145ad978c = FUN_14108a550(DAT_142d6fb40);
    }
    return DAT_145ad978c;
}
}   // namespace f4m_14115a7a0

// @f4 0x14115a7e0
namespace f4m_14115a7e0 {
extern uint32_t DAT_145ad9790, DAT_145ad978c;
extern const char DAT_142d6fb40[];
uint32_t FUN_14108a550(const char* typeName);

// src: string DiveBombPathController; caches the registered type ID.
uint32_t FUN_14115a7e0() {
    if (!(DAT_145ad9790 & 1)) {
        DAT_145ad9790 |= 1;
        return DAT_145ad978c = FUN_14108a550(DAT_142d6fb40);
    }
    return DAT_145ad978c;
}
}   // namespace f4m_14115a7e0

// @f4 0x14115a820
namespace f4m_14115a820 {
extern int DAT_145ad9870;
extern unsigned char DAT_145ad9868[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec740();

void* FUN_14115a820()
{
    if ((DAT_145ad9870 & 1) == 0)
    {
        DAT_145ad9870 = DAT_145ad9870 | 1;
        FUN_141b41d40(DAT_145ad9868, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bec740);
    }
    return DAT_145ad9868;
}
}   // namespace f4m_14115a820

// @f4 0x14115a880
namespace f4m_14115a880 {
extern int DAT_145ad9860;
extern unsigned char DAT_145ad9858[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec750();

void* FUN_14115a880()
{
    if ((DAT_145ad9860 & 1) == 0)
    {
        DAT_145ad9860 = DAT_145ad9860 | 1;
        FUN_141b41d40(DAT_145ad9858, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bec750);
    }
    return DAT_145ad9858;
}
}   // namespace f4m_14115a880

// @f4 0x14115a8e0
namespace f4m_14115a8e0 {
class BSFixedString {
public:
    explicit BSFixedString(const char* value) throw();

private:
    const char* data;
};

extern BSFixedString DAT_145ad9828;
extern uint32_t DAT_145ad9830;

void FUN_142bec760();
int FUN_142936bcc(void (*callback)());

// src: string "CombatBehaviorTreeNodeCondition" returned by the node name accessor.
const BSFixedString& GetCombatBehaviorTreeConditionTypeName()
{
    const uint32_t initializationFlags = DAT_145ad9830;
    BSFixedString* name = &DAT_145ad9828;
    if ((initializationFlags & 1) == 0) {
        DAT_145ad9830 = initializationFlags | 1;
        ::new (name) BSFixedString("CombatBehaviorTreeNodeCondition");
        FUN_142936bcc(FUN_142bec760);
    }
    return *name;
}
}   // namespace f4m_14115a8e0

// @f4 0x14115a940
namespace f4m_14115a940 {
extern int DAT_145ad97d0;
extern unsigned char DAT_145ad97c8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec770();

void* FUN_14115a940()
{
    if ((DAT_145ad97d0 & 1) == 0)
    {
        DAT_145ad97d0 = DAT_145ad97d0 | 1;
        FUN_141b41d40(DAT_145ad97c8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec770);
    }
    return DAT_145ad97c8;
}
}   // namespace f4m_14115a940

// @f4 0x14115a9a0
namespace f4m_14115a9a0 {
struct FixedString;
extern FixedString DAT_145ad97f8;
extern uint32_t DAT_145ad9800;

void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*cleanup)());
void FUN_142bec780();

const FixedString* FUN_14115a9a0()
{
    if (!(DAT_145ad9800 & 1))
    {
        DAT_145ad9800 |= 1;
        FixedString* name = &DAT_145ad97f8;
        FUN_141b41d40(name, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec780);
    }
    return &DAT_145ad97f8;
}
}   // namespace f4m_14115a9a0

// @f4 0x14115aa00
namespace f4m_14115aa00 {
extern int DAT_145ad9820;
extern unsigned char DAT_145ad9818[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec790();

void* FUN_14115aa00()
{
    if ((DAT_145ad9820 & 1) == 0)
    {
        DAT_145ad9820 = DAT_145ad9820 | 1;
        FUN_141b41d40(DAT_145ad9818, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec790);
    }
    return DAT_145ad9818;
}
}   // namespace f4m_14115aa00

// @f4 0x14115aa60
namespace f4m_14115aa60 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_145ad97d8;
extern uint32_t DAT_145ad97e0;

FixedString* FUN_141b41d40(FixedString* destination, const char* text);
void FUN_142bec7a0();
int FUN_142936bcc(void (*cleanup)());

const FixedString* FUN_14115aa60()
{
    const uint32_t initialized = 1;
    if (!(DAT_145ad97e0 & initialized))
    {
        DAT_145ad97e0 |= initialized;
        FUN_141b41d40(&DAT_145ad97d8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec7a0);
    }
    return &DAT_145ad97d8;
}
}   // namespace f4m_14115aa60

// @f4 0x14115aac0
namespace f4m_14115aac0 {
extern int DAT_145ad97f0;
extern unsigned char DAT_145ad97e8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec7b0();

void* FUN_14115aac0()
{
    if ((DAT_145ad97f0 & 1) == 0)
    {
        DAT_145ad97f0 = DAT_145ad97f0 | 1;
        FUN_141b41d40(DAT_145ad97e8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec7b0);
    }
    return DAT_145ad97e8;
}
}   // namespace f4m_14115aac0

// @f4 0x14115ab20
namespace f4m_14115ab20 {
extern int DAT_145ad9840;
extern unsigned char DAT_145ad9838[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec7c0();

void* FUN_14115ab20()
{
    if ((DAT_145ad9840 & 1) == 0)
    {
        DAT_145ad9840 = DAT_145ad9840 | 1;
        FUN_141b41d40(DAT_145ad9838, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec7c0);
    }
    return DAT_145ad9838;
}
}   // namespace f4m_14115ab20

// @f4 0x14115ab80
namespace f4m_14115ab80 {
extern int DAT_145ad9850;
extern unsigned char DAT_145ad9848[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec7d0();

void* FUN_14115ab80()
{
    if ((DAT_145ad9850 & 1) == 0)
    {
        DAT_145ad9850 = DAT_145ad9850 | 1;
        FUN_141b41d40(DAT_145ad9848, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec7d0);
    }
    return DAT_145ad9848;
}
}   // namespace f4m_14115ab80

// @f4 0x14115abe0
namespace f4m_14115abe0 {
extern int DAT_145ad97c0;
extern unsigned char DAT_145ad97b8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec7e0();

void* FUN_14115abe0()
{
    if ((DAT_145ad97c0 & 1) == 0)
    {
        DAT_145ad97c0 = DAT_145ad97c0 | 1;
        FUN_141b41d40(DAT_145ad97b8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec7e0);
    }
    return DAT_145ad97b8;
}
}   // namespace f4m_14115abe0

// @f4 0x14115ac40
namespace f4m_14115ac40 {
extern int DAT_145ad97b0;
extern unsigned char DAT_145ad97a8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec7f0();

void* FUN_14115ac40()
{
    if ((DAT_145ad97b0 & 1) == 0)
    {
        DAT_145ad97b0 = DAT_145ad97b0 | 1;
        FUN_141b41d40(DAT_145ad97a8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec7f0);
    }
    return DAT_145ad97a8;
}
}   // namespace f4m_14115ac40

// @f4 0x14115aca0
namespace f4m_14115aca0 {
extern int DAT_145ad9810;
extern unsigned char DAT_145ad9808[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec800();

void* FUN_14115aca0()
{
    if ((DAT_145ad9810 & 1) == 0)
    {
        DAT_145ad9810 = DAT_145ad9810 | 1;
        FUN_141b41d40(DAT_145ad9808, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec800);
    }
    return DAT_145ad9808;
}
}   // namespace f4m_14115aca0

// @f4 0x14115ad00
namespace f4m_14115ad00 {
extern int DAT_145ad97a0;
extern unsigned char DAT_145ad9798[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec810();

void* FUN_14115ad00()
{
    if ((DAT_145ad97a0 & 1) == 0)
    {
        DAT_145ad97a0 = DAT_145ad97a0 | 1;
        FUN_141b41d40(DAT_145ad9798, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec810);
    }
    return DAT_145ad9798;
}
}   // namespace f4m_14115ad00

// @f4 0x14115ad60
namespace f4m_14115ad60 {
extern "C" void* FUN_1410c0ca0(void* self);

struct Cls_14115ad60 {
    uint8_t unk00[0x30];
    uint32_t (__fastcall* callback)(void*);
    uint32_t expected;
};

extern "C" uint32_t FUN_14115ad60(Cls_14115ad60* self)
{
    void* result = FUN_1410c0ca0(self);
    void* arg = result ? reinterpret_cast<uint8_t*>(result) + 0x128 : nullptr;
    uint32_t value = self->callback(arg);
    uint32_t flag = (value == self->expected) ? 1U : 0U;
    return flag;
}
}   // namespace f4m_14115ad60

// @f4 0x14115ada0
namespace f4m_14115ada0 {
class __multiple_inheritance FUN_14115ada0_Target;
typedef bool (FUN_14115ada0_Target::*FUN_14115ada0_Method)();

struct FUN_14115ada0_Call;
FUN_14115ada0_Target* FUN_1410c0ca0(FUN_14115ada0_Call* call);

// Reasoned: a bound member call; invokes the method on the resolved target.
struct FUN_14115ada0_Call
{
    uint32_t FUN_14115ada0();

    uint8_t unk00[0x30];
    FUN_14115ada0_Method method; // 0x30
};

uint32_t FUN_14115ada0_Call::FUN_14115ada0()
{
    return (FUN_1410c0ca0(this)->*method)();
}
}   // namespace f4m_14115ada0

// @f4 0x14115add0
namespace f4m_14115add0 {
uint64_t FUN_1410c0ca0();
typedef uint64_t (*MemberCallback14115add0_28)(uint32_t);
typedef uint64_t (*MemberCallback14115add0_1a)(uint64_t);

uint32_t FUN_14115add0(uint64_t arg1)
{
    const uint64_t callResult91 = FUN_1410c0ca0();
    if (!(callResult91 == 0)) {
        const uint64_t callResult261 = (*reinterpret_cast<const MemberCallback14115add0_1a*>(arg1 + 0x30))(callResult91 + 0x128);
        return static_cast<uint32_t>(static_cast<uint8_t>(callResult261));
    } else {
        const uint64_t callResult401 = (*reinterpret_cast<const MemberCallback14115add0_28*>(arg1 + 0x30))(0);
        return static_cast<uint32_t>(static_cast<uint8_t>(callResult401));
    }
}
}   // namespace f4m_14115add0

// @f4 0x14115ae10
namespace f4m_14115ae10 {
extern "C" void FUN_1410c3dc0(void* self);
extern "C" void FUN_140d06e20(void* dst, void* src, uint32_t size, uint32_t count);

extern "C" void FUN_14115ae10(void* self, void* dst)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_1410c3dc0(p + 4);
    FUN_140d06e20(dst, p + 8, 4, 4);
}
}   // namespace f4m_14115ae10

// @f4 0x14115ae50
namespace f4m_14115ae50 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_1410c3dc0(void* dst, void* src);
extern "C" void FUN_140d06e20(void* dst, void* src, uint32_t size, uint32_t align);

struct Buffer_14115ae50 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_14115ae50(Buffer_14115ae50* self, Buffer_14115ae50* src, void* value)
{
    uint32_t newSize = src->size + 0xc;
    FUN_14086c050(src, newSize);
    uint32_t oldSize = src->size;
    src->size = newSize;
    uint8_t* slot = src->data + oldSize;
    if (slot != nullptr) {
        *(uint32_t*)(slot + 4) = 0;
        *(uint32_t*)(slot + 8) = 0xFFFFFFFF;
    }
    uint8_t* entry = src->data + src->unk120;
    FUN_1410c3dc0(entry + 4, value);
    FUN_140d06e20(value, entry + 8, 4, 4);
}
}   // namespace f4m_14115ae50

// @f4 0x14115aed0
namespace f4m_14115aed0 {
extern "C" {
    void FUN_14086c050(void* aStack, unsigned int aNewSize);
    void* FUN_14108b190(void* apLoadGameBuffer);
}

struct CombatBehaviorStack {
    unsigned char* pBuffer;   // 0x00
    unsigned int uiCapacity;  // 0x08
    unsigned int uiSize;      // 0x0C
};

class CombatBehaviorThread {
public:
    CombatBehaviorStack Stack;  // 0x00
    char pad[0x110];            // 0x10
    unsigned int uiStackPosition; // 0x120
};

struct CombatObject;

struct CombatObjectVTable {
    void* reserved;
    void (*DeleteThis)(CombatObject* self);
};

struct CombatObject {
    CombatObjectVTable* vtable;   // 0x00
    volatile long m_uiRefCount;   // 0x08
};

class CombatBehaviorDiveBomb;
class BGSLoadFormBuffer;

template <class T>
struct CombatBehaviorTreeNodeObjectBase {
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::LoadGame  // src: PC_PDB_2019 0x14115aed0
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    unsigned int newSize = apThread->Stack.uiSize + 8;
    FUN_14086c050(&apThread->Stack, newSize);

    unsigned int oldSize = apThread->Stack.uiSize;
    apThread->Stack.uiSize = newSize;
    unsigned char* newSlot = apThread->Stack.pBuffer + oldSize;
    if (newSlot != nullptr)
        *(unsigned __int64*)newSlot = 0;

    CombatObject** frameSlot = (CombatObject**)(apThread->Stack.pBuffer + apThread->uiStackPosition);
    CombatObject* loaded = (CombatObject*)FUN_14108b190(apLoadGameBuffer);
    CombatObject* previous = *frameSlot;
    if (previous != loaded) {
        if (loaded != nullptr)
            _InterlockedIncrement(&loaded->m_uiRefCount);
        *frameSlot = loaded;
        if (previous != nullptr) {
            long oldRefCount = _InterlockedDecrement(&previous->m_uiRefCount);
            if (oldRefCount == 0)
                previous->vtable->DeleteThis(previous);
        }
    }
}
}   // namespace f4m_14115aed0

// @f4 0x14115af50
namespace f4m_14115af50 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Range_14115af50
{
    float lo;
    float hi;
    Range_14115af50() throw() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {}
};

struct Block_14115af50
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
    float x;
    float y;
    float z;
    Range_14115af50 range;
    float pad;
    Block_14115af50() throw() : a(0), b(0), c(0), x(DAT_145c08da0), y(DAT_145c08da4), z(DAT_145c08da8) {}
};

struct Buffer_14115af50
{
    char* data;
    char pad08[4];
    uint32_t used;
    char pad10[0x120 - 0x10];
    uint32_t offset;
};

void FUN_14086c050(Buffer_14115af50* buffer, uint32_t size);
void FUN_141152610(void* where, void* arg);

class CombatBehaviorFlyingAttack_14115af50
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void FUN_14115af50(Buffer_14115af50* buffer, void* arg);
};

void CombatBehaviorFlyingAttack_14115af50::FUN_14115af50(Buffer_14115af50* buffer, void* arg)
{
    uint32_t newUsed = buffer->used + sizeof(Block_14115af50);
    FUN_14086c050(buffer, newUsed);
    uint32_t oldUsed = buffer->used;
    buffer->used = newUsed;
    Block_14115af50* block = (Block_14115af50*)(buffer->data + oldUsed);
    if (block)
        new (block) Block_14115af50();
    FUN_141152610(buffer->data + buffer->offset, arg);
}
}   // namespace f4m_14115af50

// @f4 0x14115aff0
namespace f4m_14115aff0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        FUN_14086c050(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A buffer a saved game is read from.  src: RTTI
class BGSLoadFormBuffer;

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7fd0(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7c40(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7be0();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// How many ground attack behaviors exist.  src: reasoned (counted up by the constructor)
extern uint32_t DAT_145ad9784;

// A behavior that attacks from the ground.  src: RTTI (name); layout src: reasoned
// Counts the objects of a behavior type.  src: reasoned (the count goes up before the fields are set)
struct CombatBehaviorGroundAttackCounter {
    CombatBehaviorGroundAttackCounter() { ++DAT_145ad9784; }
};

class CombatBehaviorGroundAttack : public CombatBehaviorGroundAttackCounter {
public:
    CombatBehaviorGroundAttack() : time1(-FLT_MAX), time2(-FLT_MAX) {}

    // CombatBehaviorGroundAttack::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1411503c0();
    void Enter() { FUN_1411503c0(); }
    // CombatBehaviorGroundAttack::LoadGame(BGSLoadFormBuffer*)  // src: modding community (Buffout 4 PDB)
    void FUN_141150c60(BGSLoadFormBuffer* buffer);
    void LoadGame(BGSLoadFormBuffer* buffer) { FUN_141150c60(buffer); }

    CombatPointer first;
    CombatPointer second;
    float time1;
    float time2;
};

// The part of a behavior tree node that keeps its behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Loads the node: makes its behavior object on top of the thread's stack and lets it read its saved state.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorGroundAttack))) CombatBehaviorGroundAttack;
    thread->GetObject<CombatBehaviorGroundAttack>()->LoadGame(buffer);
}
}   // namespace f4m_14115aff0
