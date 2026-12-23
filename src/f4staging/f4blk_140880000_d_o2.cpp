// src/f4staging/f4blk_140880000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include "BSFixedString.h"
#include <new>
#include <string.h>

// @f4 0x14088d010
namespace f4m_14088d010 {
struct FixedString;
extern FixedString DAT_145a5ca20;
extern uint32_t DAT_145a5ca28;
extern void DAT_142bc53a0();

void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*cleanup)());

const FixedString* FUN_14088d010()
{
    const FixedString* result;
    if ((DAT_145a5ca28 & 1) == 0)
    {
        DAT_145a5ca28 |= 1;
        FixedString* typeName = &DAT_145a5ca20;
        FUN_141b41d40(typeName, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(DAT_142bc53a0);
        result = typeName;
    }
    else
        result = &DAT_145a5ca20;
    return result;
}
}   // namespace f4m_14088d010

// @f4 0x14088d070
namespace f4m_14088d070 {
extern int DAT_145a5ca48;
extern unsigned char DAT_145a5ca40[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc53b0();

void* FUN_14088d070()
{
    if ((DAT_145a5ca48 & 1) == 0)
    {
        DAT_145a5ca48 = DAT_145a5ca48 | 1;
        FUN_141b41d40(DAT_145a5ca40, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc53b0);
    }
    return DAT_145a5ca40;
}
}   // namespace f4m_14088d070

// @f4 0x14088d1c0
namespace f4m_14088d1c0 {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* FUN_14088d920();

int FUN_14088d1c0()
{
    Object* obj = FUN_14088d920();
    return obj->field;
}
}   // namespace f4m_14088d1c0

// @f4 0x14088d1e0
namespace f4m_14088d1e0 {
// BSTScatterTableEntry<CombatBlackboardMemberBase*, uint>: one slot of the hash table.
struct CombatBlackboardMemberBaseUintEntry {
    void* key;
    uint32_t value;
    CombatBlackboardMemberBaseUintEntry* next;
};

// BSTScatterTableKernel for keys CombatBlackboardMemberBase* and values uint: the counts of a hash table.
struct CombatBlackboardMemberBaseUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    CombatBlackboardMemberBaseUintEntry* GetNewEntry(CombatBlackboardMemberBaseUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
CombatBlackboardMemberBaseUintEntry* CombatBlackboardMemberBaseUintEntryKernel::GetNewEntry(CombatBlackboardMemberBaseUintEntry* entries)
{
    CombatBlackboardMemberBaseUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14088d1e0

// @f4 0x14088d240
namespace f4m_14088d240 {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* FUN_14088d920(SizedSource* source);  // the description of the source

// src: reasoned name (one instance of a size getter template). Returns the source's size rounded up to a multiple
// of 4.
uint32_t FUN_14088d240(SizedSource* source)
{
    return (FUN_14088d920(source)->size + 3) & ~3u;
}
}   // namespace f4m_14088d240

// @f4 0x14088d260
namespace f4m_14088d260 {
// src: reasoned — constant 4
int FUN_14088d260()
{
    return 4;
}
}   // namespace f4m_14088d260

// @f4 0x14088d270
namespace f4m_14088d270 {
struct NodeName
{
    uint64_t storage;
};

extern NodeName DAT_145a5ca50;
extern uint32_t DAT_145a5ca58; // initialisation flags of the function-local name object

void FUN_141b41d40(NodeName* name, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142bc5370();

NodeName* FUN_14088d270()
{
    if (!(DAT_145a5ca58 & 1))
    {
        DAT_145a5ca58 |= 1;
        FUN_141b41d40(&DAT_145a5ca50, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(DAT_142bc5370);
    }
    return &DAT_145a5ca50;
}
}   // namespace f4m_14088d270

// @f4 0x14088d2d0
namespace f4m_14088d2d0 {
extern int DAT_145a5ca68;
extern unsigned char DAT_145a5ca60[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5380();

void* FUN_14088d2d0()
{
    if ((DAT_145a5ca68 & 1) == 0)
    {
        DAT_145a5ca68 = DAT_145a5ca68 | 1;
        FUN_141b41d40(DAT_145a5ca60, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bc5380);
    }
    return DAT_145a5ca60;
}
}   // namespace f4m_14088d2d0

// @f4 0x14088d330
namespace f4m_14088d330 {
extern int DAT_145a5ca38;
extern unsigned char DAT_145a5ca30[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5390();

void* FUN_14088d330()
{
    if ((DAT_145a5ca38 & 1) == 0)
    {
        DAT_145a5ca38 = DAT_145a5ca38 | 1;
        FUN_141b41d40(DAT_145a5ca30, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5390);
    }
    return DAT_145a5ca30;
}
}   // namespace f4m_14088d330

// @f4 0x14088d390
namespace f4m_14088d390 {
extern int DAT_145a5ca28;
extern unsigned char DAT_145a5ca20[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc53a0();

void* FUN_14088d390()
{
    if ((DAT_145a5ca28 & 1) == 0)
    {
        DAT_145a5ca28 = DAT_145a5ca28 | 1;
        FUN_141b41d40(DAT_145a5ca20, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc53a0);
    }
    return DAT_145a5ca20;
}
}   // namespace f4m_14088d390

// @f4 0x14088d3f0
namespace f4m_14088d3f0 {
extern int DAT_145a5ca48;
extern unsigned char DAT_145a5ca40[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc53b0();

void* FUN_14088d3f0()
{
    if ((DAT_145a5ca48 & 1) == 0)
    {
        DAT_145a5ca48 = DAT_145a5ca48 | 1;
        FUN_141b41d40(DAT_145a5ca40, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc53b0);
    }
    return DAT_145a5ca40;
}
}   // namespace f4m_14088d3f0

// @f4 0x14088d450
namespace f4m_14088d450 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_14088d450(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_14088d450

// @f4 0x14088d4c0
namespace f4m_14088d4c0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_14088d4c0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_14088d4c0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 24);
}
}   // namespace f4m_14088d4c0

// @f4 0x14088d520
namespace f4m_14088d520 {
struct Record_14088d520 { unsigned char unknown[12]; unsigned flags; };

bool FUN_14088d520(const Record_14088d520* self)
{
    unsigned char kind = (self->flags >> 11) & 7;
    return kind - 2u <= 3u;
}
}   // namespace f4m_14088d520

// @f4 0x14088d560
namespace f4m_14088d560 {
// src: PC_PDB_2019 0x14088d560

class BGSLoadFormBuffer;
class CombatBehaviorThread;
class CombatBehaviorContextGrenade;

// The per-type static blackboard storage: a BSTArray of member descriptions
// (count at 0x10) and the byte size of one context's per-instance data (0x18).
struct SingletonArray_14088d920
{
    void*    pData;          // 0x00
    uint32_t uiCapacity;     // 0x08
    uint32_t uiReserved;     // 0x0C
    uint32_t uiMemberCount;  // 0x10
    uint32_t uiUnk14;        // 0x14
    uint32_t uiDataSize;     // 0x18
};

SingletonArray_14088d920* GetSingletonArray_14088d920();

// Constructors of the context's parts; the context's own constructor is inline
// in Game/AI/Combat/CombatBehaviorRangedGrenade.cpp and expands to these.
extern "C" void FUN_14088b260(void* apBlackboard);  // CombatStaticBlackboard<...>::CombatStaticBlackboard()
extern "C" void FUN_14088ade0(void* apSink);        // CombatBehaviorEventSink<...>::CombatBehaviorEventSink()
extern "C" void FUN_1402f7b50(void* apInstance, void* apForm, void* apInstanceData);  // BGSObjectInstance::BGSObjectInstance(TESForm*, TBO_InstanceData*)

class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    void*    pData;       // 0x00
    uint32_t uiCapacity;  // 0x08
    uint32_t uiPosition;  // 0x0C
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStack Stack;          // 0x000
    uint8_t            aucFrames[0x108];// 0x010  StackFrameArray
    uint32_t           uiFrameCount;    // 0x118
    uint8_t            aucUnk11C[0x0C]; // 0x11C
    uint64_t           auiContext[2];   // 0x128  ContextPtr
};

class CombatBehaviorContextGrenade
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Unk00(CombatBehaviorThread* apThread) const;
    virtual void Unk01(CombatBehaviorThread* apThread) const;
    virtual void Unk02(CombatBehaviorThread* apThread) const;
    virtual void Unk03(CombatBehaviorThread* apThread) const;
    virtual void Unk04(CombatBehaviorThread* apThread) const;
    virtual void Unk05(CombatBehaviorThread* apThread) const;
    virtual void Unk06(CombatBehaviorThread* apThread) const;
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    CombatBehaviorStack& rStack = apThread->Stack;

    // One record is the context header plus the static blackboard's per-instance data.
    uint32_t uiSize = (GetSingletonArray_14088d920()->uiDataSize + 3) & ~3u;
    uiSize = (uiSize + 0x30) & ~3u;

    uint32_t uiNewPosition = uiSize + rStack.uiPosition;
    rStack.CheckBuffer(uiNewPosition);
    uint32_t uiOffset = rStack.uiPosition;
    rStack.uiPosition = uiNewPosition;

    char* pRecord = (char*)rStack.pData + uiOffset;
    if (pRecord)
    {
        // Build the context in place: its blackboard, the suppressive-fire sink,
        // the combat object slot, the instance, the source form and the timestamp.
        FUN_14088b260(pRecord);
        FUN_14088ade0(pRecord + 1);
        *(uint64_t*)(pRecord + 8) = 0;
        FUN_1402f7b50(pRecord + 0x10, 0, 0);
        *(uint32_t*)(pRecord + 0x20) = 0xFFFFFFFF;
        *(float*)(pRecord + 0x28) = -3.402823466e+38F;
    }
    ((CombatBehaviorContextGrenade*)((char*)rStack.pData + uiOffset))->LoadGame(apLoadGameBuffer);

    // Save the thread's current context in the stack, then make this context current.
    uint32_t uiNewPosition2 = rStack.uiPosition + 0x10;
    rStack.CheckBuffer(uiNewPosition2);
    uint32_t* pStackPosition = &rStack.uiPosition;
    uint32_t uiSavedOffset = *pStackPosition;
    *pStackPosition = uiNewPosition2;
    uint64_t* pSavedContext = (uint64_t*)((char*)rStack.pData + uiSavedOffset);
    pSavedContext[0] = apThread->auiContext[0];
    pSavedContext[1] = apThread->auiContext[1];

    // The new context slot records the owning thread and the frame being loaded.
    uint64_t auiContextValue[2];
    auiContextValue[0] = (uint64_t)apThread;
    *(uint32_t*)&auiContextValue[1] = apThread->uiFrameCount - 1;
    apThread->auiContext[0] = auiContextValue[0];
    apThread->auiContext[1] = auiContextValue[1];
}
}   // namespace f4m_14088d560

// @f4 0x14088d650
namespace f4m_14088d650 {
void FUN_14086c050(void*, int);

void FUN_14088d650(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    FUN_14086c050(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_14088d650

// @f4 0x14088d680
namespace f4m_14088d680 {
void FUN_14086c050(void*, int);

void FUN_14088d680(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    FUN_14086c050(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_14088d680

// @f4 0x14088d6b0
namespace f4m_14088d6b0 {
void FUN_14086c050(void*, int);

void FUN_14088d6b0(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    FUN_14086c050(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_14088d6b0

// @f4 0x14088d6e0
namespace f4m_14088d6e0 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* FUN_14088d920(void*);
uint32_t FUN_140d06dc0(void*);
void FUN_141b41ca0(void*);
void FUN_140d06d40(void*, void*);
bool FUN_140885ea0(void*, void*);
void FUN_141b41e60(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FUN_140885ea0(*(void**)((char*)data+off), local); }
struct ShapeList140886780 {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner140886780 {
    char pad[0x24];
    uint32_t value;
};

struct Context140886780 {
    void FUN_14088d6e0(void* arg2);
};

void Context140886780::FUN_14088d6e0(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)FUN_14088d920(arg1);
    uint32_t num = FUN_140d06dc0(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        FUN_141b41ca0(&local);
        FUN_140d06d40(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = FUN_140d06dc0(arg2);
        uint32_t oldVal = ((ShapeOwner140886780*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner140886780*)arg2)->value < total)
            ((ShapeOwner140886780*)arg2)->value = total;

        FUN_141b41e60(&local);
    } while (--count != 0);
}
}   // namespace f4m_14088d6e0

// @f4 0x14088d7f0
namespace f4m_14088d7f0 {
void FUN_140e8f200(void*, void*, void*);

void FUN_14088d7f0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140e8f200(apArg3, apArg2, apArg3);
}
}   // namespace f4m_14088d7f0

// @f4 0x14088d820
namespace f4m_14088d820 {
// Does nothing (an empty override or callback).
void FUN_14088d820()
{
}
}   // namespace f4m_14088d820

// @f4 0x14088d830
namespace f4m_14088d830 {
// Does nothing (an empty override or callback).
void FUN_14088d830()
{
}
}   // namespace f4m_14088d830

// @f4 0x14088d840
namespace f4m_14088d840 {
// src: reasoned name. An owner with an embedded member at +0x8.
struct MemberOwner8 {
    char unk00[0x8];
    char member[1];  // 8
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_14088d840(MemberOwner8* owner)
{
    return owner->member;
}
}   // namespace f4m_14088d840

// @f4 0x14088d850
namespace f4m_14088d850 {
// src: reasoned name. An object with a void* field at +0x78.
struct FieldHolder_ptr_78 {
    char unk00[0x78];
    void* field;  // 78
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_14088d850(const FieldHolder_ptr_78* holder)
{
    return holder->field;
}
}   // namespace f4m_14088d850

// @f4 0x14088d860
namespace f4m_14088d860 {
// FUN_14088d860: returns the 32-bit handle at +0x88 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_14088d860 {
    Handle_14088d860(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_14088d860 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint32_t handle;  // 88

    Handle_14088d860 FUN_14088d860();
};

Handle_14088d860 Object_14088d860::FUN_14088d860()
{
    return Handle_14088d860(handle);
}
}   // namespace f4m_14088d860

// @f4 0x14088d870
namespace f4m_14088d870 {
// src: reasoned name. An object with a float field at +0x1c4.
struct FieldHolder_f32_1c4 {
    char unk00[0x1c4];
    float field;  // 1c4
};

// src: reasoned name (one instance of a field getter). Returns the field.
float FUN_14088d870(const FieldHolder_f32_1c4* holder)
{
    return holder->field;
}
}   // namespace f4m_14088d870

// @f4 0x14088d880
namespace f4m_14088d880 {
// src: reasoned name. An object with a flags word at +0x34.
struct FlagsAt34 {
    char unk00[0x34];
    uint32_t flags;  // 34
};

// src: reasoned name (one instance of a flag-test template). 1 when bit 1 of the flags is clear.
uint32_t FUN_14088d880(const FlagsAt34* object)
{
    return (uint8_t)~(object->flags >> 1) & 1;
}
}   // namespace f4m_14088d880

// @f4 0x14088d890
namespace f4m_14088d890 {
// FUN_14088d890: returns the 32-bit handle at +0x20 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_14088d890 {
    Handle_14088d890(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_14088d890 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t handle;  // 20

    Handle_14088d890 FUN_14088d890();
};

Handle_14088d890 Object_14088d890::FUN_14088d890()
{
    return Handle_14088d890(handle);
}
}   // namespace f4m_14088d890

// @f4 0x14088d8a0
namespace f4m_14088d8a0 {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_14088d8a0(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace f4m_14088d8a0

// @f4 0x14088d8b0
namespace f4m_14088d8b0 {
// src: reasoned name. An owner with an embedded member at +0x8.
struct MemberOwner8 {
    char unk00[0x8];
    char member[1];  // 8
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_14088d8b0(MemberOwner8* owner)
{
    return owner->member;
}
}   // namespace f4m_14088d8b0

// @f4 0x14088d8c0
namespace f4m_14088d8c0 {
extern uint32_t DAT_145a5c970;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t FUN_14088d8c0()
{
    return DAT_145a5c970;
}
}   // namespace f4m_14088d8c0

// @f4 0x14088d8d0
namespace f4m_14088d8d0 {
// src: reasoned name. An object with a float field at +0x24.
struct FieldHolder_f32_24 {
    char unk00[0x24];
    float field;  // 24
};

// src: reasoned name (one instance of a field getter). Returns the field.
float FUN_14088d8d0(const FieldHolder_f32_24* holder)
{
    return holder->field;
}
}   // namespace f4m_14088d8d0

// @f4 0x14088d8e0
namespace f4m_14088d8e0 {
// Stand-in for the object whose flag word at 0x34 is tested against a mask.
struct MaskedFlags_14088d8e0
{
    uint8_t unk00[0x34];
    uint32_t unk34;                 // 0x34
};

// Reports whether any of the masked flag bits is set.
bool FUN_14088d8e0(const MaskedFlags_14088d8e0* self, uint32_t mask)
{
    return (self->unk34 & mask) != 0;
}
}   // namespace f4m_14088d8e0

// @f4 0x14088d8f0
namespace f4m_14088d8f0 {
// Stand-in for the object whose flag word at 0x4c is tested against a mask.
struct MaskedFlags_14088d8f0
{
    uint8_t unk00[0x4c];
    uint32_t unk4c;                 // 0x4c
};

// Reports whether any of the masked flag bits is set.
bool FUN_14088d8f0(const MaskedFlags_14088d8f0* self, uint32_t mask)
{
    return (self->unk4c & mask) != 0;
}
}   // namespace f4m_14088d8f0

// @f4 0x14088d900
namespace f4m_14088d900 {
// src: reasoned name. An owner with an embedded member at +0x80.
struct MemberOwner80 {
    char unk00[0x80];
    char member[1];  // 80
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_14088d900(MemberOwner80* owner)
{
    return owner->member;
}
}   // namespace f4m_14088d900

// @f4 0x14088d910
namespace f4m_14088d910 {
// src: reasoned name. An object with a float field at +0xa4.
struct FieldHolder_f32_a4 {
    char unk00[0xa4];
    float field;  // a4
};

// src: reasoned name (one instance of a field getter). Returns the field.
float FUN_14088d910(const FieldHolder_f32_a4* holder)
{
    return holder->field;
}
}   // namespace f4m_14088d910

// @f4 0x14088d920
namespace f4m_14088d920 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());
void FUN_142bc52f0();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray_14088d920 {
    SingletonArray_14088d920() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long DAT_145a5c9f4;
extern uint32_t DAT_145a5ca18;
extern SingletonArray_14088d920 DAT_145a5c9f8;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray_14088d920* GetSingletonArray_14088d920()
{
    long state = DAT_145a5c9f4;
    if (state != 2) {
        state = _InterlockedCompareExchange(&DAT_145a5c9f4, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = DAT_145a5c9f4;
            } while (state == 1);
        }
    }
    if (!(DAT_145a5ca18 & 1)) {
        DAT_145a5ca18 |= 1;
        DAT_145a5c9f8.SingletonArray_14088d920::SingletonArray_14088d920();
        FUN_142936bcc(FUN_142bc52f0);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145a5c9f4 = 2;
    }
    return &DAT_145a5c9f8;
}
}   // namespace f4m_14088d920

// @f4 0x14088d9d0
namespace f4m_14088d9d0 {
class CombatBlackboardMemberBase;
class CombatBlackboardFlag;

// The game's hash map: its allocator block, then the indexed table (counts, the end of the entry chain, the entries).
template <class K, class V>
class BSTHashMap
{
public:
    BSTHashMap(const void* a_pEndOfChain)
        : m_size(0), m_freeCount(0), m_growThreshold(0), m_chainEnd(a_pEndOfChain), m_table(0)
    {
    }

    void* m_pAllocator;             // 0x00  (the constructor leaves it alone)
    unsigned int m_pad08;           // 0x08
    unsigned int m_size;            // 0x0C
    unsigned int m_freeCount;       // 0x10
    unsigned int m_growThreshold;   // 0x14
    const void* m_chainEnd;         // 0x18  (the marker that ends a full chain)
    void* m_pad20;                  // 0x20
    void* m_table;                  // 0x28  (the entries)
};

extern unsigned int DAT_143754490;                 // deadbeef: the member map's end-of-chain marker
extern unsigned int DAT_143754494;                 // deadbeef: the flag map's end-of-chain marker

// Something only one of exists: the first caller constructs it, other threads wait for it.
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// Keeps the combat data that scripts and combat styles can read.
class CombatBlackboardManager : public BSTSingletonImplicit<CombatBlackboardManager>
{
public:
    CombatBlackboardManager()
        : MemberMap(&DAT_143754490), FlagMap(&DAT_143754494)
    {
    }

    BSTHashMap<BSFixedString, const CombatBlackboardMemberBase*> MemberMap;   // 0x00
    BSTHashMap<unsigned int, const CombatBlackboardFlag*> FlagMap;            // 0x30
};

extern long DAT_145a5c980;                         // initBarrier: 0 not built, 1 being built, 2 built
extern CombatBlackboardManager DAT_145a5c990;      // instance
extern unsigned int DAT_145a5c9f0;                 // instance's constructed flag
extern void FUN_142bc5350();                       // destroys the instance at exit

// src: PC_PDB_2019 0x14088d9d0
template <class T>
T& BSTSingletonImplicit<T>::QInstance()
{
    long state = DAT_145a5c980;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(&DAT_145a5c980, 1, 0);
        if (state == 1)
        {
            // Another thread is still constructing the instance: let it run.
            unsigned int spin = 0;
            for (;;)
            {
                if (spin < 10000)
                {
                    ++spin;
                    Sleep(0);
                }
                else
                    Sleep(1);
                const long newState = DAT_145a5c980;
                state = newState;
                if (newState != 1)
                    break;
            }
        }
    }

    // Q14: the construction flag and the exit registration are written out here in the order the bytes need.
    unsigned int flags = DAT_145a5c9f0;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        DAT_145a5c9f0 = flags;
        new (&DAT_145a5c990) CombatBlackboardManager();
        atexit(FUN_142bc5350);
    }

    if (state == 0)
    {
        _mm_mfence();
        DAT_145a5c980 = 2;
    }
    return DAT_145a5c990;
}

template class BSTSingletonImplicit<CombatBlackboardManager>;
}   // namespace f4m_14088d9d0

// @f4 0x14088db00
namespace f4m_14088db00 {
extern "C" {
    void FUN_1402f7bf0(void* param1, void* param2);
}

void* FUN_14088db00(void* param1, void* param2) {
    FUN_1402f7bf0(param2, (uint8_t*)param1 + 0x10);
    return param2;
}
}   // namespace f4m_14088db00

// @f4 0x14088dca0
namespace f4m_14088dca0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_14088df10(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_14088dca0();
};

void BSTScatterTable::FUN_14088dca0() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_14088df10(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14088dca0

// @f4 0x14088dde0
namespace f4m_14088dde0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_140887b70(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_14088dde0(Context* context, Blob* blob, Arg* arg)
{
    FUN_140887b70(blob->base + blob->offset, arg);
}
}   // namespace f4m_14088dde0

// @f4 0x14088de00
namespace f4m_14088de00 {
// Does nothing (an empty override or callback).
void FUN_14088de00()
{
}
}   // namespace f4m_14088de00

// @f4 0x14088de10
namespace f4m_14088de10 {
// Does nothing (an empty override or callback).
void FUN_14088de10()
{
}
}   // namespace f4m_14088de10

// @f4 0x14088de20
namespace f4m_14088de20 {
// Does nothing (an empty override or callback).
void FUN_14088de20()
{
}
}   // namespace f4m_14088de20

// @f4 0x14088de30
namespace f4m_14088de30 {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* FUN_14088d920(Owner* owner);
void* FUN_141b41fe0(void* object);
void FUN_140d09b30(Stream* stream, void* value, int flag);
uint32_t FUN_140d09c10(Stream* stream);
void FUN_140d09c70(Stream* stream, uint32_t count);
void FUN_140d09d80(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void FUN_14088de30(Owner* owner, Stream* stream)
{
    EntryList* list = FUN_14088d920(owner);
    FUN_140d09c70(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        FUN_140d09b30(stream, FUN_141b41fe0(&entry->field_08), 0);
        uint32_t mark = FUN_140d09c10(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        FUN_140d09d80(stream, stream->position - start, mark);
    }
}
}   // namespace f4m_14088de30

// @f4 0x14088def0
namespace f4m_14088def0 {
void FUN_140e8f180(void*, void*, void*);

void FUN_14088def0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140e8f180(apArg3, apArg2, apArg3);
}
}   // namespace f4m_14088def0

// @f4 0x14088df00
namespace f4m_14088df00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14088e060(void*);

void FUN_14088df00(Object* apArg1)
{
    FUN_14088e060(&apArg1->m8);
}
}   // namespace f4m_14088df00

// @f4 0x14088df10
namespace f4m_14088df10 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool FUN_14088df10(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_14088d1e0(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_14088df10(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_14088d1e0(this, entries);
            uint32_t existingHash;
            FUN_141b10830(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_14088df10
