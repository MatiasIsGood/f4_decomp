// src/f4staging/f4blk_1411d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1411d1060
namespace f4m_1411d1060 {
class CombatBehaviorChangeCoverDirection;

// Stand-in for the behavior tree node base template (RTTI); only virtual slot 3 is needed here.
template <typename T>
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void AdjustChildCount(void* node);
};

// Node data adjusted by AdjustChildCount; the child counter sits at +0x0C.
struct CombatBehaviorNodeData
{
    int unk00;
    int unk04;
    int unk08;
    int childCount;
};

static_assert(offsetof(CombatBehaviorNodeData, childCount) == 0x0C, "child counter offset");

// src: RTTI
// Virtual slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>:
// shrinks the child counter of the given node data by 8.
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>::AdjustChildCount(void* node)
{
    static_cast<CombatBehaviorNodeData*>(node)->childCount -= 8;
}
}   // namespace f4m_1411d1060

// @f4 0x1411d1070
namespace f4m_1411d1070 {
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

struct CombatBehaviorChangeCoverPosition {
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

extern void FUN_1411c08d0(CombatBehaviorChangeCoverPosition*);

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
// src: PC_PDB_2019 0x1411d1070
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>::Exit(CombatBehaviorThread* apThread) const
{
    FUN_1411c08d0(reinterpret_cast<CombatBehaviorChangeCoverPosition*>(apThread->stack + apThread->frameOffset));
    const unsigned size = sizeof(CombatBehaviorChangeCoverPosition);
    CombatBehaviorChangeCoverPosition* frame = reinterpret_cast<CombatBehaviorChangeCoverPosition*>(apThread->stack + (apThread->size - size));
    frame->~CombatBehaviorChangeCoverPosition();
    apThread->size -= size;
}
}   // namespace f4m_1411d1070

// @f4 0x1411d10e0
namespace f4m_1411d10e0 {
// add dword ptr [rdx + 0xc], -4. // src: reasoned name

void FUN_1411d10e0(void* self, void* a2, void* a3, void* a4)
{
    *(int*)((char*)a2 + 0xc) += -4;
}
}   // namespace f4m_1411d10e0

// @f4 0x1411d10f0
namespace f4m_1411d10f0 {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120)
struct FramePopStack {
    uint8_t* data;          // 00
    uint32_t capacity;      // 08
    uint32_t size;          // 0C
    uint8_t unk10[0x110];
    uint32_t frame;         // 120
};

void FUN_1411bd3b0(void* frame);     // finishes the current frame
void FUN_1411cbd00(void* entry);     // destroys the 0x38-byte top element

// src: the function's name is not known. Finishes the current frame, then destroys and pops the stack's top 0x38-byte
// element.
void FUN_1411d10f0(void* owner, FramePopStack* stack)
{
    FUN_1411bd3b0(stack->data + stack->frame);
    FUN_1411cbd00(stack->data + static_cast<uint32_t>(stack->size - 0x38));
    stack->size -= 0x38;
}
}   // namespace f4m_1411d10f0

// @f4 0x1411d1120
namespace f4m_1411d1120 {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120)
struct FramePopStack {
    uint8_t* data;          // 00
    uint32_t capacity;      // 08
    uint32_t size;          // 0C
    uint8_t unk10[0x110];
    uint32_t frame;         // 120
};

void FUN_1411bd3b0(void* frame);     // finishes the current frame
void FUN_1411cbd00(void* entry);     // destroys the 0x38-byte top element

// src: the function's name is not known. Finishes the current frame, then destroys and pops the stack's top 0x38-byte
// element.
void FUN_1411d1120(void* owner, FramePopStack* stack)
{
    FUN_1411bd3b0(stack->data + stack->frame);
    FUN_1411cbd00(stack->data + static_cast<uint32_t>(stack->size - 0x38));
    stack->size -= 0x38;
}
}   // namespace f4m_1411d1120

// @f4 0x1411d1150
namespace f4m_1411d1150 {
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
void FUN_1411d1150(void* owner, PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace f4m_1411d1150

// @f4 0x1411d11f0
namespace f4m_1411d11f0 {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120)
struct FramePopStack {
    uint8_t* data;          // 00
    uint32_t capacity;      // 08
    uint32_t size;          // 0C
    uint8_t unk10[0x110];
    uint32_t frame;         // 120
};

void FUN_1411bd3b0(void* frame);     // finishes the current frame
void FUN_1411cbd00(void* entry);     // destroys the 0x38-byte top element

// src: the function's name is not known. Finishes the current frame, then destroys and pops the stack's top 0x38-byte
// element.
void FUN_1411d11f0(void* owner, FramePopStack* stack)
{
    FUN_1411bd3b0(stack->data + stack->frame);
    FUN_1411cbd00(stack->data + static_cast<uint32_t>(stack->size - 0x38));
    stack->size -= 0x38;
}
}   // namespace f4m_1411d11f0

// @f4 0x1411d1220
namespace f4m_1411d1220 {
class CombatBehaviorIgnoreFailure;

// Stand-in for the behavior tree node base template (RTTI); only virtual slot 3 is needed here.
template <typename T>
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void AdjustChildCount(void* node);
};

// Node data adjusted by AdjustChildCount; the child counter sits at +0x0C.
struct CombatBehaviorNodeData
{
    int unk00;
    int unk04;
    int unk08;
    int childCount;
};

static_assert(offsetof(CombatBehaviorNodeData, childCount) == 0x0C, "child counter offset");

// src: RTTI
// Virtual slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>:
// shrinks the child counter of the given node data by four.
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::AdjustChildCount(void* node)
{
    static_cast<CombatBehaviorNodeData*>(node)->childCount -= 4;
}
}   // namespace f4m_1411d1220

// @f4 0x1411d1230
namespace f4m_1411d1230 {
// Virtual function slot 3 of CombatBehaviorTreeNodeObjectBase<VCombatBehaviorLoop> (RTTI):
// decreases the signed 32-bit counter at +0x0C of the node it is given by 4.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void FUN_1411d1230(void* node);
};

void CombatBehaviorTreeNodeObjectBase::FUN_1411d1230(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_1411d1230

// @f4 0x1411d1240
namespace f4m_1411d1240 {
extern "C" {
    void FUN_1411cbda0(void* param1);
}

void FUN_1411d1240(void* param_self, void* param_arg1) {
    uint32_t* arg1_uint32 = (uint32_t*)param_arg1;
    uint32_t val = arg1_uint32[3]; 
    
    uint64_t* base_ptr = (uint64_t*)param_arg1;
    void* target_ptr = (void*)(base_ptr[0] + (val - 0x20));
    
    FUN_1411cbda0(target_ptr);
    
    arg1_uint32[3] -= 0x20;
}
}   // namespace f4m_1411d1240

// @f4 0x1411d1270
namespace f4m_1411d1270 {
struct ScrapStackEntry_1411d1270
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_1411d1270
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_1411d1270* heap;
        ScrapStackEntry_1411d1270 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_1411d1270* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_1411d1270& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_1411d1270
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_1411d1270 entries; // 010
};

__declspec(thread) extern ScrapStack_1411d1270* DAT_146a8c8f0;

void FUN_1410c7fd0(ScrapStack_1411d1270* stack, bool flag);
void FUN_1410c7be0(ScrapStack_1411d1270* stack);
void FUN_1410c7e40(ScrapStack_1411d1270* stack);

void FUN_1411d1270(void* address)
{
    ScrapStack_1411d1270* stack = DAT_146a8c8f0;
    unsigned int index = stack->entries.size - 1;
    if (stack->base + stack->entries[index].offset == address)
    {
        FUN_1410c7fd0(stack, true);
        FUN_1410c7be0(stack);
    }
    else
    {
        FUN_1410c7e40(stack);
    }
}
}   // namespace f4m_1411d1270

// @f4 0x1411d12e0
namespace f4m_1411d12e0 {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FUN_140885ea0(Entry* entry, void* key);

Entry* FUN_1411d12e0(EntryArray* array, void* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FUN_140885ea0(entries[i], key)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace f4m_1411d12e0

// @f4 0x1411d1360
namespace f4m_1411d1360 {
struct Handler_1411d1360 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual bool check(void* state);
};

struct ComponentState_1411d1360 {
    char unk00[0x170];
    Handler_1411d1360* handler;
    char unk178[0x50];
    int state;
    char unk1cc[0xc];
    void* result;
};

void FUN_14100add0(void* result);

void FUN_1411d1360(ComponentState_1411d1360* state)
{
    if (!state->handler->check(state)) {
        state->state = 2;
    }
    FUN_14100add0(state->result);
}
}   // namespace f4m_1411d1360

// @f4 0x1411d13a0
namespace f4m_1411d13a0 {
struct Handler_1411d13a0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual bool check(void* state);
};

struct ComponentState_1411d13a0 {
    char unk00[0x170];
    Handler_1411d13a0* handler;
    char unk178[0x50];
    int state;
    char unk1cc[0xc];
    void* result;
};

void FUN_14100add0(void* result);

void FUN_1411d13a0(ComponentState_1411d13a0* state)
{
    if (!state->handler->check(state)) {
        state->state = 2;
    }
    FUN_14100add0(state->result);
}
}   // namespace f4m_1411d13a0

// @f4 0x1411d13e0
namespace f4m_1411d13e0 {
struct Object;

struct Object
{
	char pad00[0x170];
	unsigned __int64 u170;
};

void FUN_1411edae0();
void FUN_14100ade0(unsigned __int64);

void FUN_1411d13e0(Object* apThis)
{
	FUN_1411edae0();
	FUN_14100ade0(apThis->u170);
}
}   // namespace f4m_1411d13e0

// @f4 0x1411d1440
namespace f4m_1411d1440 {
void FUN_1411c83c0();

void FUN_1411d1440(void)
{
    FUN_1411c83c0();
    return;
}
}   // namespace f4m_1411d1440

// @f4 0x1411d1450
namespace f4m_1411d1450 {
// src: reasoned layout from this function: a 16-byte table entry (an offset at +8)
struct OffsetTableEntry {
    uint64_t unk00;    // 00
    uint32_t offset;   // 08
    uint32_t unk0C;    // 0C
};

// src: reasoned layout from this function: the table (a base, flags with 0x80000000 = entries stored in place at
// +0x18, else a pointer to them there)
struct OffsetTable {
    uint8_t* base;              // 00
    uint64_t unk08;             // 08
    uint32_t flags;             // 10
    uint32_t unk14;             // 14
    OffsetTableEntry* entries;  // 18
};

// src: reasoned layout from this function: the owner (the table at +0x128, the index at +0x130)
struct OffsetTableOwner {
    uint8_t unk000[0x128];
    OffsetTable* table;   // 128
    uint64_t index;       // 130
};

// src: the function's name is not known. Returns the table's base plus the offset of the owner's entry.
uint8_t* FUN_1411d1450(OffsetTableOwner* owner)
{
    OffsetTable* table = owner->table;
    uint64_t index = owner->index;
    OffsetTableEntry* entries = (table->flags & 0x80000000) ? reinterpret_cast<OffsetTableEntry*>(&table->entries)
                                                            : table->entries;
    return table->base + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace f4m_1411d1450

// @f4 0x1411d1480
namespace f4m_1411d1480 {
struct FixedString
{
    const char* entry;
};

extern FixedString DAT_145ada458;
extern uint32_t DAT_145ada460;
void DAT_142bed580();
FixedString* FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*cleanup)());

const FixedString* FUN_1411d1480()
{
    if (!(DAT_145ada460 & 1))
    {
        DAT_145ada460 |= 1;
        FixedString* typeName = &DAT_145ada458;
        FUN_141b41d40(typeName, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(DAT_142bed580);
    }
    return &DAT_145ada458;
}
}   // namespace f4m_1411d1480

// @f4 0x1411d14e0
namespace f4m_1411d14e0 {
extern int DAT_145ada470;
extern unsigned char DAT_145ada468[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed590();

void* FUN_1411d14e0()
{
    if ((DAT_145ada470 & 1) == 0)
    {
        DAT_145ada470 = DAT_145ada470 | 1;
        FUN_141b41d40(DAT_145ada468, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bed590);
    }
    return DAT_145ada468;
}
}   // namespace f4m_1411d14e0

// @f4 0x1411d1540
namespace f4m_1411d1540 {
extern int DAT_145ada450;
extern unsigned char DAT_145ada448[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed5a0();

void* FUN_1411d1540()
{
    if ((DAT_145ada450 & 1) == 0)
    {
        DAT_145ada450 = DAT_145ada450 | 1;
        FUN_141b41d40(DAT_145ada448, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bed5a0);
    }
    return DAT_145ada448;
}
}   // namespace f4m_1411d1540

// @f4 0x1411d15a0
namespace f4m_1411d15a0 {
extern int DAT_145ada3b0;
extern unsigned char DAT_145ada3a8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed5b0();

void* FUN_1411d15a0()
{
    if ((DAT_145ada3b0 & 1) == 0)
    {
        DAT_145ada3b0 = DAT_145ada3b0 | 1;
        FUN_141b41d40(DAT_145ada3a8, "CombatBehaviorTreeNodeEvaluateFunction");
        FUN_142936bcc(FUN_142bed5b0);
    }
    return DAT_145ada3a8;
}
}   // namespace f4m_1411d15a0

// @f4 0x1411d1600
namespace f4m_1411d1600 {
extern int DAT_145ada380;
extern unsigned char DAT_145ada378[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed5c0();

void* FUN_1411d1600()
{
    if ((DAT_145ada380 & 1) == 0)
    {
        DAT_145ada380 = DAT_145ada380 | 1;
        FUN_141b41d40(DAT_145ada378, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed5c0);
    }
    return DAT_145ada378;
}
}   // namespace f4m_1411d1600

// @f4 0x1411d1660
namespace f4m_1411d1660 {
extern int DAT_145ada3e0;
extern unsigned char DAT_145ada3d8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed5d0();

void* FUN_1411d1660()
{
    if ((DAT_145ada3e0 & 1) == 0)
    {
        DAT_145ada3e0 = DAT_145ada3e0 | 1;
        FUN_141b41d40(DAT_145ada3d8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed5d0);
    }
    return DAT_145ada3d8;
}
}   // namespace f4m_1411d1660

// @f4 0x1411d16c0
namespace f4m_1411d16c0 {
extern int DAT_145ada390;
extern unsigned char DAT_145ada388[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed5e0();

void* FUN_1411d16c0()
{
    if ((DAT_145ada390 & 1) == 0)
    {
        DAT_145ada390 = DAT_145ada390 | 1;
        FUN_141b41d40(DAT_145ada388, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed5e0);
    }
    return DAT_145ada388;
}
}   // namespace f4m_1411d16c0

// @f4 0x1411d1720
namespace f4m_1411d1720 {
extern int DAT_145ada3a0;
extern unsigned char DAT_145ada398[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed5f0();

void* FUN_1411d1720()
{
    if ((DAT_145ada3a0 & 1) == 0)
    {
        DAT_145ada3a0 = DAT_145ada3a0 | 1;
        FUN_141b41d40(DAT_145ada398, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed5f0);
    }
    return DAT_145ada398;
}
}   // namespace f4m_1411d1720

// @f4 0x1411d1780
namespace f4m_1411d1780 {
extern int DAT_145ada3d0;
extern unsigned char DAT_145ada3c8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed600();

void* FUN_1411d1780()
{
    if ((DAT_145ada3d0 & 1) == 0)
    {
        DAT_145ada3d0 = DAT_145ada3d0 | 1;
        FUN_141b41d40(DAT_145ada3c8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed600);
    }
    return DAT_145ada3c8;
}
}   // namespace f4m_1411d1780

// @f4 0x1411d17e0
namespace f4m_1411d17e0 {
struct NodeName
{
    uint64_t storage;
};

extern NodeName DAT_145ada438;
extern uint32_t DAT_145ada440; // initialisation flags of the function-local name object

void FUN_141b41d40(NodeName* name, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142bed610();

NodeName* FUN_1411d17e0()
{
    if (!(DAT_145ada440 & 1))
    {
        DAT_145ada440 |= 1;
        FUN_141b41d40(&DAT_145ada438, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(DAT_142bed610);
    }
    return &DAT_145ada438;
}
}   // namespace f4m_1411d17e0

// @f4 0x1411d1840
namespace f4m_1411d1840 {
struct InternedText
{
    const char* text;
};

extern InternedText DAT_145ada428;
extern uint32_t DAT_145ada430;

void DAT_142bed620();

InternedText* FUN_141b41d40(InternedText* text, const char* value);
int FUN_142936bcc(void (*cleanup)());

const InternedText* FUN_1411d1840()
{
    if (!(DAT_145ada430 & 1))
    {
        DAT_145ada430 |= 1;
        InternedText* name = &DAT_145ada428;
        FUN_141b41d40(name, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(DAT_142bed620);

    }
    return &DAT_145ada428;
}
}   // namespace f4m_1411d1840

// @f4 0x1411d18a0
namespace f4m_1411d18a0 {
extern int DAT_145ada410;
extern unsigned char DAT_145ada408[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed630();

void* FUN_1411d18a0()
{
    if ((DAT_145ada410 & 1) == 0)
    {
        DAT_145ada410 = DAT_145ada410 | 1;
        FUN_141b41d40(DAT_145ada408, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed630);
    }
    return DAT_145ada408;
}
}   // namespace f4m_1411d18a0

// @f4 0x1411d1900
namespace f4m_1411d1900 {
extern int DAT_145ada400;
extern unsigned char DAT_145ada3f8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed640();

void* FUN_1411d1900()
{
    if ((DAT_145ada400 & 1) == 0)
    {
        DAT_145ada400 = DAT_145ada400 | 1;
        FUN_141b41d40(DAT_145ada3f8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed640);
    }
    return DAT_145ada3f8;
}
}   // namespace f4m_1411d1900

// @f4 0x1411d1960
namespace f4m_1411d1960 {
extern int DAT_145ada3f0;
extern unsigned char DAT_145ada3e8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed650();

void* FUN_1411d1960()
{
    if ((DAT_145ada3f0 & 1) == 0)
    {
        DAT_145ada3f0 = DAT_145ada3f0 | 1;
        FUN_141b41d40(DAT_145ada3e8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed650);
    }
    return DAT_145ada3e8;
}
}   // namespace f4m_1411d1960

// @f4 0x1411d19c0
namespace f4m_1411d19c0 {
extern int DAT_145ada420;
extern unsigned char DAT_145ada418[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed660();

void* FUN_1411d19c0()
{
    if ((DAT_145ada420 & 1) == 0)
    {
        DAT_145ada420 = DAT_145ada420 | 1;
        FUN_141b41d40(DAT_145ada418, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed660);
    }
    return DAT_145ada418;
}
}   // namespace f4m_1411d19c0

// @f4 0x1411d1a20
namespace f4m_1411d1a20 {
extern int DAT_145ada350;
extern unsigned char DAT_145ada348[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed670();

void* FUN_1411d1a20()
{
    if ((DAT_145ada350 & 1) == 0)
    {
        DAT_145ada350 = DAT_145ada350 | 1;
        FUN_141b41d40(DAT_145ada348, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed670);
    }
    return DAT_145ada348;
}
}   // namespace f4m_1411d1a20

// @f4 0x1411d1a80
namespace f4m_1411d1a80 {
extern int DAT_145ada3c0;
extern unsigned char DAT_145ada3b8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed680();

void* FUN_1411d1a80()
{
    if ((DAT_145ada3c0 & 1) == 0)
    {
        DAT_145ada3c0 = DAT_145ada3c0 | 1;
        FUN_141b41d40(DAT_145ada3b8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed680);
    }
    return DAT_145ada3b8;
}
}   // namespace f4m_1411d1a80

// @f4 0x1411d1ae0
namespace f4m_1411d1ae0 {
extern int DAT_145ada360;
extern unsigned char DAT_145ada358[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed690();

void* FUN_1411d1ae0()
{
    if ((DAT_145ada360 & 1) == 0)
    {
        DAT_145ada360 = DAT_145ada360 | 1;
        FUN_141b41d40(DAT_145ada358, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed690);
    }
    return DAT_145ada358;
}
}   // namespace f4m_1411d1ae0

// @f4 0x1411d1b40
namespace f4m_1411d1b40 {
extern int DAT_145ada370;
extern unsigned char DAT_145ada368[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed6a0();

void* FUN_1411d1b40()
{
    if ((DAT_145ada370 & 1) == 0)
    {
        DAT_145ada370 = DAT_145ada370 | 1;
        FUN_141b41d40(DAT_145ada368, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed6a0);
    }
    return DAT_145ada368;
}
}   // namespace f4m_1411d1b40

// @f4 0x1411d1ba0
namespace f4m_1411d1ba0 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t FUN_14108a550(const char* name);
extern uint32_t DAT_145ada2fc;
extern uint32_t DAT_145ada2f8;
extern uint32_t DAT_145ada2dc;
extern uint32_t DAT_145ada2d8;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard)
uint32_t GetCombatPathRequestGenericTypeId_1411d1ba0()
{
    if (!(DAT_145ada2fc & 1)) {
        DAT_145ada2fc |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(DAT_145ada2dc & 1)) {
            DAT_145ada2dc |= 1;
            goalHash = 0;
            FUN_141b10470(&goalHash, "CombatPathingGoalPolicyFindFlankCover", 0, 0);
            DAT_145ada2d8 = goalHash;
        }
        uint32_t goalPolicy = DAT_145ada2d8;
        if (!(DAT_145a5ce5c & 1)) {
            DAT_145a5ce5c |= 1;
            searchHash = 0;
            FUN_141b10470(&searchHash, "CombatPathingSearchPolicyStandard", 0, 0);
            DAT_145a5ce58 = searchHash;
        }
        uint32_t searchPolicy = DAT_145a5ce58;
        DAT_145ada2f8 = FUN_14108a550("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return DAT_145ada2f8;
}
}   // namespace f4m_1411d1ba0

// @f4 0x1411d1c80
namespace f4m_1411d1c80 {
extern uint32_t DAT_145ada314;
extern uint32_t DAT_145ada310;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_1411d1ba0();
uint32_t FUN_140872020();

// Lazily computes and caches a combined identifier.
uint32_t FUN_1411d1c80()
{
    if ((DAT_145ada314 & 1) == 0) {
        DAT_145ada314 |= 1;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t base = DAT_145a5ce30;
        uint32_t id = FUN_1411d1ba0() ^ FUN_140872020() ^ base;
        DAT_145ada310 = id;
        return id;
    }
    return DAT_145ada310;
}
}   // namespace f4m_1411d1c80

// @f4 0x1411d1d10
namespace f4m_1411d1d10 {
extern uint32_t DAT_145ada30c;
extern uint32_t DAT_145ada308;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_1411d1ba0();
uint32_t FUN_1408720a0();

// Lazily computes and caches a combined identifier.
uint32_t FUN_1411d1d10()
{
    if ((DAT_145ada30c & 1) == 0) {
        DAT_145ada30c |= 1;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t base = DAT_145a5ce30;
        uint32_t id = FUN_1411d1ba0() ^ FUN_1408720a0() ^ base;
        DAT_145ada308 = id;
        return id;
    }
    return DAT_145ada308;
}
}   // namespace f4m_1411d1d10

// @f4 0x1411d1da0
namespace f4m_1411d1da0 {
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145ada300;
extern uint32_t DAT_145ada304;

uint32_t FUN_1411d1ba0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_1411d1da0()
{
    if ((DAT_145ada304 & 1) == 0) {
        DAT_145ada304 |= 1;
        if ((DAT_145a59528 & 1) == 0) {
            DAT_145a59528 |= 1;
            DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
        }
        uint32_t value = DAT_145a59524;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t value2 = DAT_145a5ce30;
        DAT_145ada300 = FUN_1411d1ba0() ^ value2 ^ value;
    }
    return DAT_145ada300;
}
}   // namespace f4m_1411d1da0

// @f4 0x1411d1e50
namespace f4m_1411d1e50 {
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a594f0;
extern uint32_t DAT_145a594f4;
extern uint32_t DAT_145ada2f0;
extern uint32_t DAT_145ada2f4;

uint32_t FUN_1411d1ba0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_1411d1e50()
{
    if ((DAT_145ada2f4 & 1) == 0) {
        DAT_145ada2f4 |= 1;
        if ((DAT_145a594f4 & 1) == 0) {
            DAT_145a594f4 |= 1;
            DAT_145a594f0 = FUN_14108a550("CombatPath");
        }
        uint32_t value = DAT_145a594f0;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t value2 = DAT_145a5ce30;
        DAT_145ada2f0 = FUN_1411d1ba0() ^ value2 ^ value;
    }
    return DAT_145ada2f0;
}
}   // namespace f4m_1411d1e50

// @f4 0x1411d1f00
namespace f4m_1411d1f00 {
void FUN_141b10470(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t DAT_145ada2ec;
extern uint32_t DAT_145ada2e8;
extern uint32_t DAT_145ada2dc;
extern uint32_t DAT_145ada2d8;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
extern "C" const char DAT_142d77be8[];
extern "C" const char DAT_142d0ebb0[];
extern "C" const char DAT_142d0aaf8[];

inline uint32_t StringHash(const char* text)
{
    uint32_t hash = 0;
    FUN_141b10470(&hash, text, 0, 0);
    return hash;
}

inline uint32_t KeyHash(uint64_t key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

inline uint32_t GoalPolicy()
{
    if (!(DAT_145ada2dc & 1)) {
        DAT_145ada2dc |= 1;
        DAT_145ada2d8 = StringHash(DAT_142d77be8);
    }
    return DAT_145ada2d8;
}

inline uint32_t SearchPolicy()
{
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        DAT_145a5ce58 = StringHash(DAT_142d0ebb0);
    }
    return DAT_145a5ce58;
}

uint32_t FUN_1411d1f00()
{
    if (!(DAT_145ada2ec & 1)) {
        DAT_145ada2ec |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        DAT_145ada2e8 = StringHash(DAT_142d0aaf8) ^ KeyHash(key);
    }
    return DAT_145ada2e8;
}
}   // namespace f4m_1411d1f00
