// src/f4staging/f4blk_141190000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "ActorState.h"
#include <intrin.h>
#include "BSTArray.h"
#include <windows.h>
#include <emmintrin.h>

// @f4 0x141195030
namespace f4m_141195030 {
extern int DAT_145ad9ee8;
extern unsigned char DAT_145ad9ee0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed110();

void* FUN_141195030()
{
    if ((DAT_145ad9ee8 & 1) == 0)
    {
        DAT_145ad9ee8 = DAT_145ad9ee8 | 1;
        FUN_141b41d40(DAT_145ad9ee0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed110);
    }
    return DAT_145ad9ee0;
}
}   // namespace f4m_141195030

// @f4 0x141195090
namespace f4m_141195090 {
// The first part of the actor.
class ActorFirstPart {
public:
    virtual ~ActorFirstPart();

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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
};

// The state part of the actor.  src: RTTI (the member-function type in the owning node's name)
class ActorState {
public:
    virtual ~ActorState();
};

class Actor : public ActorFirstPart, public ActorState {};

// The actor the behavior tree is running for.
Actor* FUN_1410c0ca0();

// A behavior tree node whose value is the opposite of what a state question answers.
// src: RTTI (CombatBehaviorTreeValueNodeT over a negated ActorState member function)
struct NegatedStateNode {
    typedef bool (ActorState::*StateQuestion)() const;

    uint32_t FUN_141195090();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    StateQuestion question;
};

// Asks the running actor's state the question and answers 1 when it says no, 0 when it says yes.
uint32_t NegatedStateNode::FUN_141195090()
{
    return !(FUN_1410c0ca0()->*question)();
}
}   // namespace f4m_141195090

// @f4 0x1411950d0
namespace f4m_1411950d0 {
uint64_t FUN_1410c9860(uint64_t);
uint64_t FUN_1410c97a0(uint64_t);
typedef uint64_t (*HelperCallback1411950d0_36)(uint64_t, uint64_t);

void FUN_1411950d0(uint64_t arg1)
{
    const uint64_t callResult1 = FUN_1410c9860((arg1 + 0x39));
    const uint64_t callResult2 = FUN_1410c97a0(arg1 + 0x38);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    reinterpret_cast<HelperCallback1411950d0_36>(value3)(callResult2, callResult1);
    return;
}
}   // namespace f4m_1411950d0

// @f4 0x141195110
namespace f4m_141195110 {
// Selector of the "Wait To Draw Weapon" node: the weapon state is 1 or 2 (the weapon is not drawn yet).
bool FUN_141195110(const ActorState* actorState)
{
    return actorState->nWeaponState == 1 || actorState->nWeaponState == 2;
}
}   // namespace f4m_141195110

// @f4 0x141195130
namespace f4m_141195130 {
class NiObject {
public:
    void* vtable;
    uint64_t refCount;
};

void FUN_140e8f110(NiObject* object, void* arg);

void FUN_141195130(NiObject* object, void* arg)
{
    FUN_140e8f110(object, arg);
    FUN_140e8f110(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object) + 8), arg);
}
}   // namespace f4m_141195130

// @f4 0x141195160
namespace f4m_141195160 {
extern "C" {
    void FUN_1410c50e0(void* param);
    void FUN_140e8f110(void* param1, void* param2);
}

void FUN_141195160(void* param, void* param2) {
    FUN_1410c50e0(param);
    FUN_140e8f110((uint8_t*)param + 8, param2);
}
}   // namespace f4m_141195160

// @f4 0x1411952a0
namespace f4m_1411952a0 {
void FUN_14086c050(void* object, int value);
void FUN_140e8f110(uint8_t* destination, void* source);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void FUN_1411952a0(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 0x10;
    FUN_14086c050(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0xff7fffff;
        element->unknown004 = 0xff7fffff;
        element->unknown008 = 0xff7fffff;
        element->unknown00c = 0xff7fffff;
    }
    uint32_t finalOffset = object->unknown120;
    uint8_t* destination = object->base + finalOffset;
    FUN_140e8f110(destination, source);
    FUN_140e8f110(destination + 8, source);
}
}   // namespace f4m_1411952a0

// @f4 0x1411953a0
namespace f4m_1411953a0 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void* FUN_14108b190(void* self);
extern "C" void FUN_140e8f110(void* self, void* other);

struct Cls_14115b1c0 {
    uint8_t unk00[0xc];
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

struct RefCounted_14115b1c0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_1411953a0(Cls_14115b1c0* self, void* a2, void* a3)
{
    uint32_t ebx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(a2) + 0xc);
    void* rdi = a2;
    void* rsi = a3;
    ebx += 0x10;
    FUN_14086c050(rdi, ebx);
    uint32_t ecx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdi) + 0xc);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdi) + 0xc) = ebx;
    uint8_t* rcx = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(rdi)) + ecx;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
        *reinterpret_cast<uint32_t*>(rcx + 8) = 0xff7fffffU;
        *reinterpret_cast<uint32_t*>(rcx + 0xc) = 0xff7fffffU;
    }
    uint32_t ebx2 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdi) + 0x120);
    void* rbx = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(rdi)) + ebx2;
    void* rax = FUN_14108b190(rsi);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_14115b1c0*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted_14115b1c0*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
    FUN_140e8f110(reinterpret_cast<uint8_t*>(rbx) + 8, rsi);
}
}   // namespace f4m_1411953a0

// @f4 0x141195440
namespace f4m_141195440 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void* FUN_14108b190(void* self);

struct Cls_14115e580 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

struct RefCounted_14115e580 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_141195440(Cls_14115e580* self, Cls_14115e580* obj, void* arg)
{
    uint32_t ebx = obj->unk0c + 8;
    FUN_14086c050(obj, ebx);
    uint32_t old = obj->unk0c;
    obj->unk0c = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(obj->unk00) + old;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
    }
    uint8_t* rbx = static_cast<uint8_t*>(obj->unk00) + obj->unk120;
    void* rax = FUN_14108b190(arg);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_14115e580*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted_14115e580*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
}
}   // namespace f4m_141195440

// @f4 0x141195520
namespace f4m_141195520 {
struct CountedObject
{
    virtual void Slot00();
    virtual void Destroy();
    uint32_t refCount;
};

// Record appended to the block's data area.
struct Record
{
    void* link;
    float low;
    float high;
};

// Entry reached through an offset held in the block.
struct Entry
{
    CountedObject* object;
    uint64_t unk08;
    uint64_t unk10;
};

struct Block
{
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint32_t entryOffset;
};

struct Source;

void FUN_14086c050(Block* block, uint32_t size);
void FUN_140e8f110(void* target, Source* source);
CountedObject* FUN_14108b190(Source* source);
void FUN_140d06e20(Source* source, void* target, uint32_t size, uint32_t count);

void FUN_141195520(void* unused, Block* block, Source* source)
{
    uint32_t newSize = block->size + 0x20;
    FUN_14086c050(block, newSize);
    uint32_t oldSize = block->size;
    block->size = newSize;
    Record* record = (Record*)(block->data + oldSize);
    if (record)
    {
        record->link = 0;
        record->low = -3.402823466e+38f;
        record->high = -3.402823466e+38f;
    }
    Entry* entry = (Entry*)(block->data + block->entryOffset);
    FUN_140e8f110(&entry->unk08, source);
    CountedObject* object = FUN_14108b190(source);
    CountedObject* old = entry->object;
    if (old != object)
    {
        if (object)
            _InterlockedIncrement((long*)&object->refCount);
        entry->object = object;
        if (old)
        {
            uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
            if (remaining == 0)
                old->Destroy();
        }
    }
    FUN_140d06e20(source, &entry->unk10, 12, 4);
}
}   // namespace f4m_141195520

// @f4 0x1411955d0
namespace f4m_1411955d0 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void* FUN_14108b190(void* self);

struct Cls_14115e580 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

struct RefCounted_14115e580 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_1411955d0(Cls_14115e580* self, Cls_14115e580* obj, void* arg)
{
    uint32_t ebx = obj->unk0c + 8;
    FUN_14086c050(obj, ebx);
    uint32_t old = obj->unk0c;
    obj->unk0c = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(obj->unk00) + old;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
    }
    uint8_t* rbx = static_cast<uint8_t*>(obj->unk00) + obj->unk120;
    void* rax = FUN_14108b190(arg);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_14115e580*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted_14115e580*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
}
}   // namespace f4m_1411955d0

// @f4 0x141195650
namespace f4m_141195650 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* FUN_141195790(void*);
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
    void FUN_141195650(void* arg2);
};

void Context140886780::FUN_141195650(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)FUN_141195790(arg1);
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
}   // namespace f4m_141195650

// @f4 0x141195790
namespace f4m_141195790 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());
void FUN_142bed040();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray_141195790 {
    SingletonArray_141195790() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long DAT_145ad9e90;
extern uint32_t DAT_145ad9eb8;
extern SingletonArray_141195790 DAT_145ad9e98;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray_141195790* GetSingletonArray_141195790()
{
    long state = DAT_145ad9e90;
    if (state != 2) {
        state = _InterlockedCompareExchange(&DAT_145ad9e90, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = DAT_145ad9e90;
            } while (state == 1);
        }
    }
    if (!(DAT_145ad9eb8 & 1)) {
        DAT_145ad9eb8 |= 1;
        DAT_145ad9e98.SingletonArray_141195790::SingletonArray_141195790();
        FUN_142936bcc(FUN_142bed040);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145ad9e90 = 2;
    }
    return &DAT_145ad9e98;
}
}   // namespace f4m_141195790

// @f4 0x1411958c0
namespace f4m_1411958c0 {
// Forwards to FUN_141b11a60 with the fixed size 0x50 as the last argument.

void* FUN_141b11a60(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, uint32_t a_arg5, uint32_t a_arg6,
                    uint32_t a_size);

void* FUN_1411958c0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, uint32_t a_arg5, uint32_t a_arg6)
{
	return FUN_141b11a60(a_arg1, a_arg2, a_arg3, a_arg4, a_arg5, a_arg6, 0x50);
}
}   // namespace f4m_1411958c0

// @f4 0x1411958f0
namespace f4m_1411958f0 {
struct BGSSaveFormBuffer;

// src: PDB 1.10.155
struct AITimer
{
    float fStartTime;
    float fTargetTime;
};

// The two timers a combat behavior composite saves.  // src: PDB 1.10.155
struct CombatBehaviorTimers
{
    AITimer CrouchTimer;
    AITimer UpdateTimer;
};

void FUN_140e8f060(AITimer* apTimer, BGSSaveFormBuffer* apSaveGameBuffer);

// SaveGame of CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>.  // src: PDB 1.10.155
void FUN_1411958f0(CombatBehaviorTimers* apThis, BGSSaveFormBuffer* apSaveGameBuffer)
{
    FUN_140e8f060(&apThis->CrouchTimer, apSaveGameBuffer);
    FUN_140e8f060(&apThis->UpdateTimer, apSaveGameBuffer);
}
}   // namespace f4m_1411958f0

// @f4 0x141195920
namespace f4m_141195920 {
extern "C" {
    void FUN_1410c50d0(void* param);
    void FUN_140e8f060(void* param1, void* param2);
}

void FUN_141195920(void* param, void* param2) {
    FUN_1410c50d0(param);
    FUN_140e8f060((uint8_t*)param + 8, param2);
}
}   // namespace f4m_141195920

// @f4 0x141195960
namespace f4m_141195960 {
struct CombatObject;
struct ArchiveWriter;
struct ObjectSerializer;

struct SerializedEntry
{
    CombatObject* object;
};

struct SerializationContext
{
    unsigned char* objectData;
    unsigned char contextState[0x118];
    uint32_t entryOffset;
};

void FUN_141195ae0(SerializedEntry* entry, ArchiveWriter* archive);
void FUN_14108bbf0(ArchiveWriter* archive, CombatObject* object);

void FUN_141195960(ObjectSerializer*, const SerializationContext* context, ArchiveWriter* archive)
{
    SerializedEntry* entry = reinterpret_cast<SerializedEntry*>(context->objectData + context->entryOffset);
    FUN_141195ae0(entry, archive);
    return FUN_14108bbf0(archive, entry->object);
}
}   // namespace f4m_141195960

// @f4 0x1411959a0
namespace f4m_1411959a0 {
void FUN_140e8f060(void* apThis, void* apArg);

void FUN_1411959a0(void* apThis, char* apStack, void* apArg)
{
	char* pValue = *reinterpret_cast<char**>(apStack) + *reinterpret_cast<unsigned int*>(apStack + 0x120);
	FUN_140e8f060(pValue, apArg);
	FUN_140e8f060(pValue + 8, apArg);
}
}   // namespace f4m_1411959a0

// @f4 0x1411959e0
namespace f4m_1411959e0 {
uint64_t FUN_1410c50d0(uint64_t, uint64_t);
uint64_t FUN_140e8f060(uint64_t, uint64_t);

uint64_t FUN_1411959e0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x120);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    FUN_1410c50d0((static_cast<uint64_t>(value1) + value2), arg3);
    return FUN_140e8f060((static_cast<uint64_t>(value1) + value2) + 0x8, arg3);
}
}   // namespace f4m_1411959e0

// @f4 0x141195a20
namespace f4m_141195a20 {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void FUN_140e8f060(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void FUN_14108bbf0(BGSSaveGameBuffer* buffer, CombatObject* object);
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorAcquireOptimalRange {
public:
    CombatObject* combatObject00;
    AITimer aiTimer08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorAcquireOptimalRange's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorAcquireOptimalRange* object = thread->GetObject<CombatBehaviorAcquireOptimalRange>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::FUN_14108bbf0(buffer, object->combatObject00);
    object->aiTimer08.FUN_140e8f060(buffer);
}
}   // namespace f4m_141195a20

// @f4 0x141195a60
namespace f4m_141195a60 {
void FUN_14108bbf0(void* apA, void* apB);

void FUN_141195a60(void* apUnused, char* apThis, void* apArg)
{
	FUN_14108bbf0(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace f4m_141195a60

// @f4 0x141195a80
namespace f4m_141195a80 {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void FUN_1410c6b20(void* element, void* arg);

// Resolves the source's element and forwards it.
void FUN_141195a80(void* unused, LookupSource* source, void* arg)
{
    FUN_1410c6b20(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_141195a80

// @f4 0x141195aa0
namespace f4m_141195aa0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_14118cc40(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_141195aa0(Context* context, Blob* blob, Arg* arg)
{
    FUN_14118cc40(blob->base + blob->offset, arg);
}
}   // namespace f4m_141195aa0

// @f4 0x141195ac0
namespace f4m_141195ac0 {
void FUN_14108bbf0(void* apA, void* apB);

void FUN_141195ac0(void* apUnused, char* apThis, void* apArg)
{
	FUN_14108bbf0(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace f4m_141195ac0

// @f4 0x141195ae0
namespace f4m_141195ae0 {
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

EntryList* FUN_141195790(Owner* owner);
void* FUN_141b41fe0(void* object);
void FUN_140d09b30(Stream* stream, void* value, int flag);
uint32_t FUN_140d09c10(Stream* stream);
void FUN_140d09c70(Stream* stream, uint32_t count);
void FUN_140d09d80(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void FUN_141195ae0(Owner* owner, Stream* stream)
{
    EntryList* list = FUN_141195790(owner);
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
}   // namespace f4m_141195ae0

// @f4 0x141195ba0
namespace f4m_141195ba0 {
// 16-byte element of the small array.
struct PairEntry {
    void* first;
    void* second;
};

void FUN_141b11260(void* a, void* b, void* temp, uint32_t size);

// Small array whose first element lives inline while bit 31 of capacity is set.
struct SmallPairArray {
    uint32_t capacity;   // 0x00
    uint32_t pad04;
    union {
        PairEntry* heap;
        PairEntry local[1];
    };   // 0x08

    uint32_t IsLocal() const { return capacity >> 31; }
    PairEntry* GetData() { return IsLocal() ? local : heap; }

    void FUN_141195ba0(uint32_t a, uint32_t b);
};

// Swaps two elements through a temporary.
void SmallPairArray::FUN_141195ba0(uint32_t a, uint32_t b)
{
    PairEntry temp;
    FUN_141b11260(&GetData()[a], &GetData()[b], &temp, sizeof(PairEntry));
}
}   // namespace f4m_141195ba0

// @f4 0x141195bf0
namespace f4m_141195bf0 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void FUN_141b11260(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void FUN_141195bf0(Arg* a, Arg* b)
{
    Scratch scratch;
    FUN_141b11260(a, b, &scratch, 16);
}
}   // namespace f4m_141195bf0

// @f4 0x141195c10
namespace f4m_141195c10 {
extern "C" float DAT_145ac7a08; // AITimer::fTimer // src: PDB 1.10.155

struct CombatBehaviorCheckRangedTarget // src: PDB 1.10.155
{
    char _data; // incomplete type, at least 1 byte
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    char pad0[0x14C];
    unsigned int stateFlag; // offset 0x14C
};

// The per-thread combat behavior thread pointer.  // src: PDB 1.10.155
extern "C" __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

extern "C" void __fastcall FUN_1410c7be0(CombatBehaviorThread* pThread); // Ascend // src: PDB 1.10.155
extern "C" void __fastcall FUN_14118c450(CombatBehaviorCheckRangedTarget* pCheckRangedTarget); // Update // src: PDB 1.10.155

// CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget> // src: PDB 1.10.155
struct CombatBehaviorComposite_Crouch_CheckRangedTarget
{
    float fStartTime; // offset 0x0 // src: PDB 1.10.155 (CrouchTimer.fStartTime)
    float fTargetTime; // offset 0x4 // src: PDB 1.10.155 (CrouchTimer.fTargetTime)
    CombatBehaviorCheckRangedTarget CombatBehaviorCheckRangedTarget; // offset 0x8 // src: PDB 1.10.155
};

void __fastcall FUN_141195c10(CombatBehaviorComposite_Crouch_CheckRangedTarget* pComposite) // src: PDB 1.10.155
{
    if ((DAT_145ac7a08 - pComposite->fStartTime) >= pComposite->fTargetTime)
    {
        FUN_1410c7be0(DAT_146a8c8f0);
    }
    if (DAT_146a8c8f0->stateFlag == 1)
    {
        FUN_14118c450(&pComposite->CombatBehaviorCheckRangedTarget);
    }
}
}   // namespace f4m_141195c10

// @f4 0x141195c90
namespace f4m_141195c90 {
extern __declspec(thread) uint32_t DAT_146a8c8f0;
extern void FUN_1410c5090(void);
extern void FUN_14118c450(uint64_t);

void FUN_141195c90(int64_t argument1)
{

  FUN_1410c5090();
  if (*(int *)(*(int64_t *)
                &DAT_146a8c8f0 + 0x14c) == 1) {
    FUN_14118c450((uint64_t)(argument1 + 8));
    return;
  }
  return;
}
}   // namespace f4m_141195c90

// @f4 0x141195cf0
namespace f4m_141195cf0 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void FUN_141195c10(unsigned __int64, Ptr*);
void FUN_141195cf0(int, Ptr* p) { FUN_141195c10(p->m_off + p->m_base, p); }
}   // namespace f4m_141195cf0

// @f4 0x141195d00
namespace f4m_141195d00 {
// FUN_141195d00: 80 bytes, ?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorComposite@VCombatBehaviorMovementIdle@@VCombatBehaviorCheckRangedTarget@@, virtual function slot 4.
// src: RTTI

// Stand-in for the combat behavior context passed in the second argument.
// Its fields are only known by offset here; the shared headers do not define it yet.
struct CombatBehaviorContext
{
    char* nodeBase;                 // +0x000
    __int64 field008;               // +0x008
    __int64 field010;               // +0x010
    __int64 field018;               // +0x018
    __int64 field020;               // +0x020
    __int64 field028;               // +0x028
    __int64 field030;               // +0x030
    __int64 field038;               // +0x038
    __int64 field040;               // +0x040
    __int64 field048;               // +0x048
    __int64 field050;               // +0x050
    __int64 field058;               // +0x058
    __int64 field060;               // +0x060
    __int64 field068;               // +0x068
    __int64 field070;               // +0x070
    __int64 field078;               // +0x078
    __int64 field080;               // +0x080
    __int64 field088;               // +0x088
    __int64 field090;               // +0x090
    __int64 field098;               // +0x098
    __int64 field0a0;               // +0x0a0
    __int64 field0a8;               // +0x0a8
    __int64 field0b0;               // +0x0b0
    __int64 field0b8;               // +0x0b8
    __int64 field0c0;               // +0x0c0
    __int64 field0c8;               // +0x0c8
    __int64 field0d0;               // +0x0d0
    __int64 field0d8;               // +0x0d8
    __int64 field0e0;               // +0x0e0
    __int64 field0e8;               // +0x0e8
    __int64 field0f0;               // +0x0f0
    __int64 field0f8;               // +0x0f8
    __int64 field100;               // +0x100
    __int64 field108;               // +0x108
    __int64 field110;               // +0x110
    __int64 field118;               // +0x118
    unsigned int nodeOffset;        // +0x120
};

// Stand-in for the thread-local combat data referenced by this node.
struct CombatThreadData
{
    __int64 field000;               // +0x000
    __int64 field008;               // +0x008
    __int64 field010;               // +0x010
    __int64 field018;               // +0x018
    __int64 field020;               // +0x020
    __int64 field028;               // +0x028
    __int64 field030;               // +0x030
    __int64 field038;               // +0x038
    __int64 field040;               // +0x040
    __int64 field048;               // +0x048
    __int64 field050;               // +0x050
    __int64 field058;               // +0x058
    __int64 field060;               // +0x060
    __int64 field068;               // +0x068
    __int64 field070;               // +0x070
    __int64 field078;               // +0x078
    __int64 field080;               // +0x080
    __int64 field088;               // +0x088
    __int64 field090;               // +0x090
    __int64 field098;               // +0x098
    __int64 field0a0;               // +0x0a0
    __int64 field0a8;               // +0x0a8
    __int64 field0b0;               // +0x0b0
    __int64 field0b8;               // +0x0b8
    __int64 field0c0;               // +0x0c0
    __int64 field0c8;               // +0x0c8
    __int64 field0d0;               // +0x0d0
    __int64 field0d8;               // +0x0d8
    __int64 field0e0;               // +0x0e0
    __int64 field0e8;               // +0x0e8
    __int64 field0f0;               // +0x0f0
    __int64 field0f8;               // +0x0f8
    __int64 field100;               // +0x100
    __int64 field108;               // +0x108
    __int64 field110;               // +0x110
    __int64 field118;               // +0x118
    __int64 field120;               // +0x120
    __int64 field128;               // +0x128
    __int64 field130;               // +0x130
    __int64 field138;               // +0x138
    __int64 field140;               // +0x140
    unsigned int field148;          // +0x148
    unsigned int combatPhase;       // +0x14c
};

void FUN_1410c5090(char* node);
void FUN_14118c450(char* child);

extern __declspec(thread) CombatThreadData* DAT_146a8c8f0;

void FUN_141195d00(void* /* self */, CombatBehaviorContext* context)
{
    char* node = context->nodeBase + context->nodeOffset;
    FUN_1410c5090(node);
    if (DAT_146a8c8f0->combatPhase == 1)
        FUN_14118c450(node + 8);
}
}   // namespace f4m_141195d00

// @f4 0x141195d50
namespace f4m_141195d50 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141195d50 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14118e1e0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141195d50 {
    void FUN_141195d50(BehaviorThread141195d50* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141195d50::FUN_141195d50(BehaviorThread141195d50* thread)
{
    FUN_14118e1e0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141195d50

// @f4 0x141195d60
namespace f4m_141195d60 {
struct CombatBehaviorThread;

// The behavior thread that is running on this system thread.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// What the range behavior drives.
class RangeTarget {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Update();

    uint64_t unk08;
    uint32_t unk10;
    int32_t state;
};

// The state of the adjust-range behavior on a thread's stack.  src: RTTI (name of the owning node's object)
struct CombatBehaviorAdjustRange {
    bool FUN_1410bf000();

    // Updates the target; the behavior ends once the target has left its four working states or the check passes.
    void Update()
    {
        target->Update();
        switch (target->state) {
        case 1:
        case 2:
        case 3:
        case 4:
            if (!FUN_1410bf000()) {
                return;
            }
            break;
        }
        FUN_1410c7be0(DAT_146a8c8f0);
    }

    RangeTarget* target;
};

// A behavior thread: a byte stack of behavior objects and the offset of the current one.
struct CombatBehaviorThread {
    template <class Type>
    Type* GetCurrentObject()
    {
        return reinterpret_cast<Type*>(buffer + current);
    }

    char* buffer;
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint32_t current;
};

// The tree node that runs the adjust-range behavior.
struct CombatBehaviorTreeNodeObjectBase {
    void FUN_141195d60(CombatBehaviorThread* thread);
};

// Updates the behavior object that is current on the thread.
void CombatBehaviorTreeNodeObjectBase::FUN_141195d60(CombatBehaviorThread* thread)
{
    thread->GetCurrentObject<CombatBehaviorAdjustRange>()->Update();
}
}   // namespace f4m_141195d60

// @f4 0x141195dc0
namespace f4m_141195dc0 {
struct CombatBehaviorThread;

class CombatBehaviorSequenceNode;

// src: reasoned name. The behavior thread this OS thread is running, a thread
// local whose slot sits at 0x8f0.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// Moves a behavior thread to the current node's parent node.
void FUN_1410c7be0(CombatBehaviorThread* thread);

// Slot 5 of the node's vtable: the node is done, so the running behavior thread
// goes back to its parent node.
void FUN_141195dc0(CombatBehaviorSequenceNode* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_141195dc0

// @f4 0x141195df0
namespace f4m_141195df0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141195df0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14118c740(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141195df0 {
    void FUN_141195df0(BehaviorThread141195df0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141195df0::FUN_141195df0(BehaviorThread141195df0* thread)
{
    FUN_14118c740(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141195df0

// @f4 0x141195e00
namespace f4m_141195e00 {
// src: PC_PDB_2019 0x141195e00
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::Update: runs the strafe behaviour that sits on top of the
// thread's object stack. The behaviour updates its movement request and ascends the current thread when the request
// is no longer in one of its running states (1-4) or the combat target changed.

class CombatBehaviorThread;
class CombatBehaviorTreeNode;

// the movement request a strafe behaviour drives (reasoned name; only what this function needs)
class CombatMovementRequest
{
public:
    virtual ~CombatMovementRequest();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Update();   // 28

    char unk08[0x14 - 0x08];
    int eStatus;   // 14
};

class CombatBehavior
{
protected:
    bool CheckTargetChanged();
};

class CombatBehaviorStrafe : public CombatBehavior
{
public:
    void Update();

    CombatMovementRequest* pRequest;   // 00
};

class CombatBehaviorStack
{
public:
    char* pBuffer;   // 00
    char unk08[0x10 - 0x08];
};

class CombatBehaviorThread
{
public:
    void Ascend();

    template <class T>
    T* GetCurrentObject() { return (T*)(Stack.pBuffer + uiStackPosition); }

    CombatBehaviorStack Stack;   // 000
    char unk010[0x120 - 0x10];
    unsigned int uiStackPosition;   // 120
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;   // the thread being run

inline void CombatBehaviorStrafe::Update()
{
    pRequest->Update();
    int status = pRequest->eStatus;
    if (status < 1 || status > 4 || CheckTargetChanged()) {
        DAT_146a8c8f0->Ascend();
    }
}

class CombatBehaviorTreeNode
{
public:
    char unk00[0x28];
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode
{
public:
    virtual void Update(CombatBehaviorThread* apThread) const;
};

template <class T>
void CombatBehaviorTreeNodeObjectBase<T>::Update(CombatBehaviorThread* apThread) const
{
    apThread->GetCurrentObject<T>()->Update();
}

template class CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>;
}   // namespace f4m_141195e00

// @f4 0x141195e60
namespace f4m_141195e60 {
extern __declspec(thread) void* volatile DAT_146a8c8f0;
void CreateContextNode_RangedMovement_SyncThreadSlot() { DAT_146a8c8f0 = DAT_146a8c8f0; }
}   // namespace f4m_141195e60

// @f4 0x141195e90
namespace f4m_141195e90 {
// FUN_141195e90: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_141195e90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_141195e90 {
    uint64_t unk00;  // 00

    bool FUN_141195e90(const Other_141195e90* a_other);
};

bool Object_141195e90::FUN_141195e90(const Other_141195e90* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_141195e90

// @f4 0x141195ea0
namespace f4m_141195ea0 {
// FUN_141195ea0: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_141195ea0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_141195ea0 {
    uint64_t unk00;  // 00

    bool FUN_141195ea0(const Other_141195ea0* a_other);
};

bool Object_141195ea0::FUN_141195ea0(const Other_141195ea0* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_141195ea0

// @f4 0x141195eb0
namespace f4m_141195eb0 {
class CombatBehaviorCheckRangedTarget;

class CombatBehaviorCrouch;

template <class T0, class T1> class CombatBehaviorComposite;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_141195eb0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_141195eb0

// @f4 0x141195ec0
namespace f4m_141195ec0 {
class CombatBehaviorCheckRangedTarget;

class CombatBehaviorMovementIdle;

template <class T0, class T1> class CombatBehaviorComposite;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_141195ec0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_141195ec0

// @f4 0x141195ed0
namespace f4m_141195ed0 {
class CombatBehaviorAcquireOptimalRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_141195ed0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_141195ed0

// @f4 0x141195ee0
namespace f4m_141195ee0 {
class CombatBehaviorAdjustRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_141195ee0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_141195ee0

// @f4 0x141195ef0
namespace f4m_141195ef0 {
class CombatBehaviorChangeResourcePriority;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf210(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool FUN_141195ef0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf210(thread);
}
}   // namespace f4m_141195ef0

// @f4 0x141195f00
namespace f4m_141195f00 {
class CombatBehaviorMaintainOptimalRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_141195f00(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_141195f00

// @f4 0x141195f10
namespace f4m_141195f10 {
class CombatBehaviorStrafe;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_141195f10(CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_141195f10

// @f4 0x141195f20
namespace f4m_141195f20 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_141195f20(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141195f20

// @f4 0x141195f40
namespace f4m_141195f40 {
void FUN_141b45660();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &FUN_141b45660;
}

bool FUN_141195f40(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace f4m_141195f40

// @f4 0x141195f80
namespace f4m_141195f80 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_141195f80(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_141195f80

// @f4 0x141195f90
namespace f4m_141195f90 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141195f90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141195f90

// @f4 0x141195fe0
namespace f4m_141195fe0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141195fe0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141195fe0
