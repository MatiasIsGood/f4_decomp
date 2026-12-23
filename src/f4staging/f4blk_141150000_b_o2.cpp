// src/f4staging/f4blk_141150000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <float.h>
#include <string.h>
#include <stdint.h>

// @f4 0x14115b0e0
namespace f4m_14115b0e0 {
extern uint32_t DAT_145ad9788;   // live behavior count

struct CombatBehaviorCounted_14115b0e0
{
    CombatBehaviorCounted_14115b0e0() throw() { ++DAT_145ad9788; }
};

// src: RTTI (CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>, virtual slot 7)
class CombatBehaviorLand : public CombatBehaviorCounted_14115b0e0
{
public:
    CombatBehaviorLand() throw() : target(0), path(0), distance(3.402823466e+38F) {}

    void* target;          // 0x00
    void* path;            // 0x08
    float distance;        // 0x10
};

struct BehaviorStack_14115b0e0
{
    char* data;            // 0x000
    uint32_t pad08;
    uint32_t top;          // 0x00C
    char pad010[0x120 - 0x10];
    uint32_t frame;        // 0x120
};

void FUN_14086c050(BehaviorStack_14115b0e0* stack, uint32_t size);
void FUN_141151270(void* frame, void* argument);

// Pushes a new CombatBehaviorLand onto the behavior stack and continues with FUN_141151270 on the current frame.
void FUN_14115b0e0(void* node, BehaviorStack_14115b0e0* stack, void* argument)
{
    uint32_t top = stack->top + sizeof(CombatBehaviorLand);
    FUN_14086c050(stack, top);
    uint32_t offset = stack->top;
    stack->top = top;
    new (stack->data + offset) CombatBehaviorLand;
    FUN_141151270(stack->data + stack->frame, argument);
}
}   // namespace f4m_14115b0e0

// @f4 0x14115b150
namespace f4m_14115b150 {
void FUN_14086c050(void* object, int value);
void FUN_141151270(void* pointer, void* context);

extern uint32_t DAT_145ad9788;

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void FUN_14115b150(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 0x18;
    FUN_14086c050(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        ++DAT_145ad9788;
        element->unknown010 = 0x7f7fffff;
        element->unknown000 = 0;
        element->unknown008 = 0;
    }
    FUN_141151270(object->base + object->unknown120, source);
}
}   // namespace f4m_14115b150

// @f4 0x14115b1c0
namespace f4m_14115b1c0 {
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

extern "C" void FUN_14115b1c0(Cls_14115b1c0* self, void* a2, void* a3)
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
}   // namespace f4m_14115b1c0

// @f4 0x14115b2e0
namespace f4m_14115b2e0 {
struct BehaviorArena;
void FUN_14086c050(BehaviorArena* arena, uint32_t requiredSize);

struct BehaviorArena
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t usedSize;

    void* Reserve(uint32_t size)
    {
        const uint32_t newSize = usedSize + size;
        FUN_14086c050(this, newSize);
        const uint32_t offset = usedSize;
        usedSize = newSize;
        return data + offset;
    }

    void* GetPerchAttackState() const
    {
        const size_t perchAttackOffsetSlot = 0x120;
        const uint8_t* fields = reinterpret_cast<const uint8_t*>(this);
        return data + *reinterpret_cast<const uint32_t*>(fields + perchAttackOffsetSlot);
    }
};

struct PerchAttackData
{
    void* candidate;
    void* target;
    float candidateScore;
    float candidateDistance;
    float targetScore;
    float targetDistance;

    PerchAttackData() throw()
    {
        candidateScore = -FLT_MAX;
        candidateDistance = -FLT_MAX;
        memset(&candidate, 0, sizeof(candidate));
        targetScore = -FLT_MAX;
        targetDistance = -FLT_MAX;
        memset(&target, 0, sizeof(target));
    }
};

struct PerchAttackNode
{
    void FUN_14115b2e0(BehaviorArena* arena, const void* context);
};

void FUN_141151ee0(void* state, const void* context);

void PerchAttackNode::FUN_14115b2e0(BehaviorArena* arena, const void* context)
{
    new (arena->Reserve(sizeof(PerchAttackData))) PerchAttackData;
    FUN_141151ee0(arena->GetPerchAttackState(), context);
}
}   // namespace f4m_14115b2e0

// @f4 0x14115b360
namespace f4m_14115b360 {
void FUN_14086c050(void*, int);

void FUN_14115b360(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    FUN_14086c050(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_14115b360

// @f4 0x14115b3f0
namespace f4m_14115b3f0 {
class ByteWriter_14115b3f0
{
public:
    char pad00[8];
    uint8_t* data;              // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
};

struct Entry_14115b3f0
{
    char pad00[4];
    char base[4];               // 0x04
    uint32_t value;             // 0x08

    void FUN_14115b3f0(ByteWriter_14115b3f0* writer);
};

void FUN_140d0a110(ByteWriter_14115b3f0* writer, uint32_t newCapacity);
void FUN_1410c3d70(void* base, ByteWriter_14115b3f0* writer);

// Serializes the embedded base, then appends the value dword.
void Entry_14115b3f0::FUN_14115b3f0(ByteWriter_14115b3f0* writer)
{
    FUN_1410c3d70(base, writer);
    uint32_t v = value;
    uint32_t newSize = writer->size + 4;
    if (newSize > writer->capacity)
        FUN_140d0a110(writer, newSize);
    *(uint32_t*)(writer->data + writer->size) = v;
    writer->size = newSize;
}
}   // namespace f4m_14115b3f0

// @f4 0x14115b450
namespace f4m_14115b450 {
extern "C" void FUN_1410c3d70(void* self, void* src);
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Cls_14115b450 {
    uint8_t unk00[0x08];
    void* data;
    uint32_t unk10;
    uint32_t size;
};

extern "C" void FUN_14115b450(void* self, Cls_14115b450* src, Cls_14115b450* dst)
{
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 0x120);
    uint8_t* base = static_cast<uint8_t*>(*reinterpret_cast<void**>(src)) + offset;
    FUN_1410c3d70(base + 4, dst);
    uint32_t value = *reinterpret_cast<uint32_t*>(base + 8);
    uint32_t newSize = dst->size + 4;
    if (newSize > dst->unk10) {
        FUN_140d0a110(dst, newSize);
    }
    uint32_t pos = dst->size;
    *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(dst->data) + pos) = value;
    dst->size = newSize;
}
}   // namespace f4m_14115b450

// @f4 0x14115b4b0
namespace f4m_14115b4b0 {
void FUN_14108bbf0(void* apA, void* apB);

void FUN_14115b4b0(void* apUnused, char* apThis, void* apArg)
{
	FUN_14108bbf0(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace f4m_14115b4b0

// @f4 0x14115b4d0
namespace f4m_14115b4d0 {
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
void FUN_141152560(void* element, void* arg);

// Resolves the source's element and forwards it.
void FUN_14115b4d0(void* unused, LookupSource* source, void* arg)
{
    FUN_141152560(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_14115b4d0

// @f4 0x14115b4f0
namespace f4m_14115b4f0 {
extern "C" void FUN_14108bbf0(void* self, void* value);
extern "C" void FUN_140e8f060(void* self, void* value);

extern "C" void FUN_14115b4f0(uint8_t* param_rcx, uint8_t* param_rdx, void* param_r8)
{
    uint64_t offset = *reinterpret_cast<uint32_t*>(param_rdx + 0x120);
    uint8_t* base = reinterpret_cast<uint8_t*>(offset + *reinterpret_cast<uint64_t*>(param_rdx));
    void* value = *reinterpret_cast<void**>(base);
    FUN_14108bbf0(param_r8, value);
    void* value2 = *reinterpret_cast<void**>(base + 8);
    FUN_14108bbf0(param_r8, value2);
    FUN_140e8f060(base + 0x10, param_r8);
}
}   // namespace f4m_14115b4f0

// @f4 0x14115b540
namespace f4m_14115b540 {
struct SaveBuffer;
struct SavedObject;

// Saved timer state.
struct SavedTimer
{
    uint64_t data;
};

void FUN_14108bbf0(SaveBuffer* buffer, SavedObject* object);
void FUN_140e8f060(SavedTimer* timer, SaveBuffer* buffer);

// Per-node data of the hover behavior.
struct HoverBehaviorData
{
    SavedObject* first;
    SavedObject* second;  // 0x08
    SavedTimer timer0;    // 0x10
    SavedTimer timer1;    // 0x18
};

// Behavior tree execution stack: node data lives at base + offset.
struct BehaviorTreeStack
{
    uint8_t* base;
    uint8_t pad08[0x118];
    uint32_t dataOffset;  // 0x120
};

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>.
struct HoverNodeObject
{
    void FUN_14115b540(BehaviorTreeStack* stack, SaveBuffer* buffer);
};

// Saves the node's data from the stack.
void HoverNodeObject::FUN_14115b540(BehaviorTreeStack* stack, SaveBuffer* buffer)
{
    HoverBehaviorData* data = (HoverBehaviorData*)(stack->base + stack->dataOffset);
    FUN_14108bbf0(buffer, data->first);
    FUN_14108bbf0(buffer, data->second);
    FUN_140e8f060(&data->timer0, buffer);
    FUN_140e8f060(&data->timer1, buffer);
}
}   // namespace f4m_14115b540

// @f4 0x14115b590
namespace f4m_14115b590 {
// FUN_14115b590: writes a record of the owner's data block (at the offset the owner keeps at +0x120) to a byte writer:
// its two 8-byte values through FUN_14108bbf0, then its float, growing the writer (FUN_140d0a110) when it is full. The
// first argument is not used. The owner, the record and the writer are private stand-ins in own words.

struct ByteWriter
{
    void FUN_140d0a110(uint32_t size);   // makes room for the given size

    void WriteFloat(float value)
    {
        uint32_t newSize = size + sizeof(float);
        if (newSize > capacity)
            FUN_140d0a110(newSize);
        *reinterpret_cast<float*>(data + size) = value;
        size = newSize;
    }

    uint8_t unknown000[0x8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

void FUN_14108bbf0(ByteWriter* writer, void* value);   // writes an 8-byte value

struct SavedRecord
{
    void* first;
    void* second;
    float value;
};

struct RecordOwner
{
    uint8_t* block;
    uint8_t unknown008[0x118];
    uint32_t recordOffset;
};

void FUN_14115b590(void* context, RecordOwner* owner, ByteWriter* writer)
{
    SavedRecord* record = reinterpret_cast<SavedRecord*>(owner->block + owner->recordOffset);
    FUN_14108bbf0(writer, record->first);
    FUN_14108bbf0(writer, record->second);
    writer->WriteFloat(record->value);
}
}   // namespace f4m_14115b590

// @f4 0x14115b600
namespace f4m_14115b600 {
// FUN_14115b600: writes a record of the owner's data block (at the offset the owner keeps at +0x120) to a byte writer:
// its two 8-byte values through FUN_14108bbf0, then its float, growing the writer (FUN_140d0a110) when it is full. The
// first argument is not used. The owner, the record and the writer are private stand-ins in own words.

struct ByteWriter
{
    void FUN_140d0a110(uint32_t size);   // makes room for the given size

    void WriteFloat(float value)
    {
        uint32_t newSize = size + sizeof(float);
        if (newSize > capacity)
            FUN_140d0a110(newSize);
        *reinterpret_cast<float*>(data + size) = value;
        size = newSize;
    }

    uint8_t unknown000[0x8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

void FUN_14108bbf0(ByteWriter* writer, void* value);   // writes an 8-byte value

struct SavedRecord
{
    void* first;
    void* second;
    float value;
};

struct RecordOwner
{
    uint8_t* block;
    uint8_t unknown008[0x118];
    uint32_t recordOffset;
};

void FUN_14115b600(void* context, RecordOwner* owner, ByteWriter* writer)
{
    SavedRecord* record = reinterpret_cast<SavedRecord*>(owner->block + owner->recordOffset);
    FUN_14108bbf0(writer, record->first);
    FUN_14108bbf0(writer, record->second);
    writer->WriteFloat(record->value);
}
}   // namespace f4m_14115b600

// @f4 0x14115b670
namespace f4m_14115b670 {
struct ByteWriter_14115b670;

struct Context_14115b670
{
    char* base;                 // 0x00
    char pad08[0x118];
    uint32_t offset;            // 0x120
};

struct Member_14115b670
{
    void* ref;                  // 0x00
    char data[8];               // 0x08
};

void FUN_14108bbf0(ByteWriter_14115b670* writer, void* ptr);
void FUN_140e8f060(void* data, ByteWriter_14115b670* writer);

class CombatBehaviorOrbit
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void FUN_14115b670(Context_14115b670* ctx, ByteWriter_14115b670* writer);   // slot 6
};

void CombatBehaviorOrbit::FUN_14115b670(Context_14115b670* ctx, ByteWriter_14115b670* writer)
{
    Member_14115b670* m = (Member_14115b670*)(ctx->base + ctx->offset);
    FUN_14108bbf0(writer, m->ref);
    FUN_140e8f060(m->data, writer);
}
}   // namespace f4m_14115b670

// @f4 0x14115b6b0
namespace f4m_14115b6b0 {
void FUN_14108bbf0(void* apA, void* apB);

void FUN_14115b6b0(void* apUnused, char* apThis, void* apArg)
{
	FUN_14108bbf0(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace f4m_14115b6b0

// @f4 0x14115b6d0
namespace f4m_14115b6d0 {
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
class CombatBehaviorPerchAttack {
public:
    CombatObject* combatObject00;
    CombatObject* combatObject08;
    AITimer aiTimer10;
    AITimer aiTimer18;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorPerchAttack's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorPerchAttack* object = thread->GetObject<CombatBehaviorPerchAttack>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::FUN_14108bbf0(buffer, object->combatObject00);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::FUN_14108bbf0(buffer, object->combatObject08);
    object->aiTimer10.FUN_140e8f060(buffer);
    object->aiTimer18.FUN_140e8f060(buffer);
}
}   // namespace f4m_14115b6d0

// @f4 0x14115b720
namespace f4m_14115b720 {
// Does nothing (an empty override or callback).
void FUN_14115b720()
{
}
}   // namespace f4m_14115b720

// @f4 0x14115b730
namespace f4m_14115b730 {
struct PointerArray {
    void* unk00;
    void** data;
};

void FUN_14115b730(PointerArray* array, uint32_t firstIndex, uint32_t secondIndex)
{
    void** items = array->data;

    void** firstSlot = &items[firstIndex];
    void** secondSlot = &items[secondIndex];

    void* firstValue = *firstSlot;
    void* secondValue = *secondSlot;

    *firstSlot = secondValue;
    *secondSlot = firstValue;
}
}   // namespace f4m_14115b730

// @f4 0x14115b750
namespace f4m_14115b750 {
extern "C" void FUN_141b11260(void* dest, void* src, void* tmp, uint32_t size);

extern "C" void FUN_14115b750(void* self, uint32_t destIndex, uint32_t srcIndex)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self) + 8);
    uint8_t tmp[12];
    uint8_t* src = base + static_cast<uint64_t>(srcIndex) * 12;
    uint8_t* dest = base + static_cast<uint64_t>(destIndex) * 12;
    FUN_141b11260(dest, src, tmp, 12);
}
}   // namespace f4m_14115b750

// @f4 0x14115b7a0
namespace f4m_14115b7a0 {
struct ThreadCtx_14115b7a0
{
    char pad[0x148];
    int mode;           // 0x148
};

extern __declspec(thread) ThreadCtx_14115b7a0* DAT_146a8c8f0;

struct Object_14115b7a0;

void FUN_1410c7be0(ThreadCtx_14115b7a0* context);
void FUN_1410c7fd0(ThreadCtx_14115b7a0* context, uint32_t flag);
void FUN_141159880(Object_14115b7a0* object);

void FUN_14115b7a0(Object_14115b7a0* object)
{
    ThreadCtx_14115b7a0* context = DAT_146a8c8f0;
    if (context->mode != 1)
    {
        FUN_1410c7be0(context);
    }
    else
    {
        FUN_1410c7fd0(context, 0);
        FUN_141159880(object);
    }
}
}   // namespace f4m_14115b7a0

// @f4 0x14115b7f0
namespace f4m_14115b7f0 {
// FUN_14115b7f0: looks at the record at a byte buffer's current offset: when the thread's current context is in state
// 1 it runs FUN_1410c7fd0 on the context and hands the record to FUN_141159880, otherwise it runs FUN_1410c7be0 on
// the context. The context is a thread-local placeholder global; the buffer, the context and the caller are private
// stand-ins in own words.

struct ThreadContext
{
    uint8_t unknown000[0x148];
    int32_t state;
};

extern __declspec(thread) ThreadContext* DAT_146a8c8f0;

struct RecordBuffer
{
    uint8_t* data;
    uint8_t unknown008[0x118];
    uint32_t offset;
};

void FUN_1410c7fd0(ThreadContext* context, bool flag);
void FUN_1410c7be0(ThreadContext* context);
void FUN_141159880(void* record);

struct RecordVisitor
{
    void FUN_14115b7f0(RecordBuffer* buffer);
};

void RecordVisitor::FUN_14115b7f0(RecordBuffer* buffer)
{
    void* record = buffer->data + buffer->offset;
    ThreadContext* context = DAT_146a8c8f0;
    if (context->state != 1)
    {
        FUN_1410c7be0(context);
    }
    else
    {
        FUN_1410c7fd0(context, false);
        FUN_141159880(record);
    }
}
}   // namespace f4m_14115b7f0

// @f4 0x14115b850
namespace f4m_14115b850 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14115b850 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14114efc0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14115b850 {
    void FUN_14115b850(BehaviorThread14115b850* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14115b850::FUN_14115b850(BehaviorThread14115b850* thread)
{
    FUN_14114efc0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14115b850

// @f4 0x14115b860
namespace f4m_14115b860 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14115b860 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1411522f0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14115b860 {
    void FUN_14115b860(BehaviorThread14115b860* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14115b860::FUN_14115b860(BehaviorThread14115b860* thread)
{
    FUN_1411522f0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14115b860

// @f4 0x14115b870
namespace f4m_14115b870 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14115b870 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_141150870(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14115b870 {
    void FUN_14115b870(BehaviorThread14115b870* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14115b870::FUN_14115b870(BehaviorThread14115b870* thread)
{
    FUN_141150870(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14115b870

// @f4 0x14115b880
namespace f4m_14115b880 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14115b880 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14114f7a0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14115b880 {
    void FUN_14115b880(BehaviorThread14115b880* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14115b880::FUN_14115b880(BehaviorThread14115b880* thread)
{
    FUN_14114f7a0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14115b880

// @f4 0x14115b890
namespace f4m_14115b890 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14115b890 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1411510a0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14115b890 {
    void FUN_14115b890(BehaviorThread14115b890* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14115b890::FUN_14115b890(BehaviorThread14115b890* thread)
{
    FUN_1411510a0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14115b890

// @f4 0x14115b8a0
namespace f4m_14115b8a0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14115b8a0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1411510a0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14115b8a0 {
    void FUN_14115b8a0(BehaviorThread14115b8a0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14115b8a0::FUN_14115b8a0(BehaviorThread14115b8a0* thread)
{
    FUN_1411510a0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14115b8a0

// @f4 0x14115b8b0
namespace f4m_14115b8b0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14115b8b0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1411501e0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14115b8b0 {
    void FUN_14115b8b0(BehaviorThread14115b8b0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14115b8b0::FUN_14115b8b0(BehaviorThread14115b8b0* thread)
{
    FUN_1411501e0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14115b8b0

// @f4 0x14115b8c0
namespace f4m_14115b8c0 {
class CombatBehaviorPursueTarget {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Update();

    uint8_t unknown08[0xc];
    uint32_t state;
};

// The behavior thread's node-object storage: each running node's object lives at an offset from the base.
struct CombatBehaviorThread {
    char* objectBase;
    uint8_t unknown008[0x118];
    uint32_t objectOffset;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0; // current combat behavior thread

void FUN_1410c7be0(CombatBehaviorThread* thread);

class CombatBehaviorPursueTargetNode {
public:
    void UpdateObject_14115b8c0(CombatBehaviorThread* thread);
};

// src: RTTI (CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget> vtable slot 4); reasoned name
void CombatBehaviorPursueTargetNode::UpdateObject_14115b8c0(CombatBehaviorThread* thread)
{
    CombatBehaviorPursueTarget** slot =
        reinterpret_cast<CombatBehaviorPursueTarget**>(thread->objectBase + thread->objectOffset);
    (*slot)->Update();
    if ((*slot)->state - 1 > 3)
        FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_14115b8c0

// @f4 0x14115b920
namespace f4m_14115b920 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14115b920 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1411519f0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14115b920 {
    void FUN_14115b920(BehaviorThread14115b920* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14115b920::FUN_14115b920(BehaviorThread14115b920* thread)
{
    FUN_1411519f0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14115b920

// @f4 0x14115b930
namespace f4m_14115b930 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14115b930 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14114eb10(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14115b930 {
    void FUN_14115b930(BehaviorThread14115b930* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14115b930::FUN_14115b930(BehaviorThread14115b930* thread)
{
    FUN_14114eb10(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14115b930

// @f4 0x14115b940
namespace f4m_14115b940 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;  // 20
};

struct RefPointer
{
    TESObjectREFR* object;
    uint64_t unk08;
};

void FUN_140023740(const uint32_t& handle, RefPointer& out);

// src: PDB 1.10.155
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* from, const TESObjectREFR* to);
};

extern float DAT_143721998;

class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void SetState(uint32_t state);

    uint64_t unk08;
    uint32_t actorHandle;   // 10
};

// src: PDB 1.10.155
class DiveBombPathController
{
public:
    virtual ~DiveBombPathController();

    uint64_t unk08;
    uint64_t unk10;
    uint32_t targetHandle;  // 18

    virtual void Update(CombatPath* path);
};

// src: PDB 1.10.155
void DiveBombPathController::Update(CombatPath* path)
{
    uint32_t actorHandle = path->actorHandle;
    RefPointer actor;
    actor.object = 0;
    FUN_140023740(actorHandle, actor);
    uint32_t target = targetHandle;
    RefPointer targetRef;
    targetRef.object = 0;
    FUN_140023740(target, targetRef);
    TESObjectREFR* actorObject = actor.object;
    TESObjectREFR* targetObject = targetRef.object;
    if (actorObject && targetObject)
    {
        uint32_t state = 5;
        float distance = CombatUtilities::CalculateDistanceSquared(actorObject, targetObject);
        if (DAT_143721998 * DAT_143721998 > distance)
            state = 1;
        path->SetState(state);
    }
    if (targetObject)
    {
        targetObject->handleRefObject.DecRefHandle();
        actorObject = actor.object;
    }
    if (actorObject)
        actorObject->handleRefObject.DecRefHandle();
}
}   // namespace f4m_14115b940

// @f4 0x14115ba30
namespace f4m_14115ba30 {
bool FUN_1410bf200(void* apThis);
bool FUN_1410c3de0(void* apThis);

bool FUN_14115ba30(void* apThis)
{
	bool bA = FUN_1410bf200(apThis);
	if (!FUN_1410c3de0(apThis))
		bA = false;
	return bA;
}
}   // namespace f4m_14115ba30

// @f4 0x14115ba70
namespace f4m_14115ba70 {
bool FUN_1410bf200(void* apThis);
bool FUN_1410c3de0(void* apThis);

bool FUN_14115ba70(void* apThis)
{
	bool bA = FUN_1410bf200(apThis);
	if (!FUN_1410c3de0(apThis))
		bA = false;
	return bA;
}
}   // namespace f4m_14115ba70

// @f4 0x14115bab0
namespace f4m_14115bab0 {
// FUN_14115bab0: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_14115bab0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_14115bab0 {
    uint64_t unk00;  // 00

    bool FUN_14115bab0(const Other_14115bab0* a_other);
};

bool Object_14115bab0::FUN_14115bab0(const Other_14115bab0* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_14115bab0

// @f4 0x14115bac0
namespace f4m_14115bac0 {
struct Other_14115bac0
{
    uint8_t unk00[0x20];
    uint32_t state; // 0x20
};

struct Object_14115bac0
{
    bool FUN_14115bac0(const Other_14115bac0* other) const;
};

// Whether the other object is in state 1.
bool Object_14115bac0::FUN_14115bac0(const Other_14115bac0* other) const
{
    return other->state == 1;
}
}   // namespace f4m_14115bac0

// @f4 0x14115bad0
namespace f4m_14115bad0 {
// FUN_14115bad0: a filter's test of an object: true when both FUN_1410bf200 and FUN_1410c3de0 accept it (both are
// always asked). The filter's own fields are not used. The filter and the object are private stand-ins in own words.

struct TestedObject;

bool FUN_1410bf200(TestedObject* object);
bool FUN_1410c3de0(TestedObject* object);

struct ObjectFilter
{
    bool FUN_14115bad0(TestedObject* object);
};

bool ObjectFilter::FUN_14115bad0(TestedObject* object)
{
    bool accepted = FUN_1410bf200(object);
    if (!FUN_1410c3de0(object))
        accepted = false;
    return accepted;
}
}   // namespace f4m_14115bad0

// @f4 0x14115bb10
namespace f4m_14115bb10 {
class CombatBehaviorDiveBomb;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14115bb10(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14115bb10

// @f4 0x14115bb20
namespace f4m_14115bb20 {
class CombatBehaviorFlyingAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14115bb20(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14115bb20

// @f4 0x14115bb30
namespace f4m_14115bb30 {
class CombatBehaviorGroundAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14115bb30(CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14115bb30

// @f4 0x14115bb40
namespace f4m_14115bb40 {
class CombatBehaviorHover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14115bb40(CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14115bb40

// @f4 0x14115bb50
namespace f4m_14115bb50 {
class CombatBehaviorLand;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14115bb50(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14115bb50

// @f4 0x14115bb60
namespace f4m_14115bb60 {
class CombatBehaviorLandNearby;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14115bb60(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14115bb60

// @f4 0x14115bb70
namespace f4m_14115bb70 {
class CombatBehaviorOrbit;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14115bb70(CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14115bb70

// @f4 0x14115bb80
namespace f4m_14115bb80 {
class CombatBehaviorOrbitDistant;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14115bb80(CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14115bb80

// @f4 0x14115bb90
namespace f4m_14115bb90 {
class CombatBehaviorPerchAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14115bb90(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14115bb90

// @f4 0x14115bba0
namespace f4m_14115bba0 {
class CombatBehaviorTakeoff;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14115bba0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14115bba0

// @f4 0x14115bbb0
namespace f4m_14115bbb0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14115bbb0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14115bbb0

// @f4 0x14115bbd0
namespace f4m_14115bbd0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14115bbd0(void **item);
};

bool HolderStub::FUN_14115bbd0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14115bbd0

// @f4 0x14115bc10
namespace f4m_14115bc10 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14115bc10(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14115bc10

// @f4 0x14115bc20
namespace f4m_14115bc20 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14115bc20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14115bc20

// @f4 0x14115bc70
namespace f4m_14115bc70 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14115bc70 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14115bc70 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14115bc70* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry14115bc70* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_14115bc70(void* context, Entry14115bc70** item)
{
    EntryManager14115bc70* manager = DAT_1458cd0a0;
    Entry14115bc70* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14115bc70
