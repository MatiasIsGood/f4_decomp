// src/f4staging/f4blk_140870000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstring>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14087b090
namespace f4m_14087b090 {
struct Object;

struct Object
{
	char pad00[0x14];
	unsigned int u14;
	char pad18[0x10];
	float f28;
	float f2c;
	char pad30[0x50];
	unsigned int u80;
};

extern float DAT_145ac7a08;
unsigned char FUN_1411dbe20();
void FUN_1411dc520(Object*, unsigned int);
unsigned char FUN_1411dbea0(Object*);
void FUN_1411d99c0(Object*);

void FUN_14087b090(Object* apThis)
{
	if (apThis->u80 != 9)
	{
	unsigned char r0 = FUN_1411dbe20();
	if (!(unsigned char)r0)
	{
	FUN_1411dc520(apThis, 6);
	apThis->u80 = 6;
	return;
	}
	}
	if (apThis->u80 == 7)
	{
	unsigned char r2 = FUN_1411dbea0(apThis);
	unsigned int v0 = (unsigned char)r2 ? 9 : 6;
	unsigned int v1;
	v1 = 6;
	if ((v0) != 6)
	{
	v1 = apThis->u14;
	}
	FUN_1411dc520(apThis, v1);
	apThis->u80 = v0;
	return;
	}
	float v2 = DAT_145ac7a08 - apThis->f28;
	if ((v2) >= apThis->f2c)
	{
	FUN_1411d99c0(apThis);
	}
}
}   // namespace f4m_14087b090

// @f4 0x14087b190
namespace f4m_14087b190 {
struct ByteBuffer {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t position;
};

struct SubRecord {
    uint64_t unk00;
};

struct Record {
    uint64_t unk00;
    void* link;
    uint32_t id;
    float value;
    SubRecord sub;

    void FUN_14087b190(ByteBuffer* buffer);
};

void FUN_140d0a110(ByteBuffer* buffer, uint32_t size);
void FUN_140e8f060(SubRecord* sub, ByteBuffer* buffer);
void FUN_1410c8050(ByteBuffer* buffer, void* link);

static inline void WriteDword(ByteBuffer* b, uint32_t v)
{
    uint32_t end = b->position + 4;
    if (end > b->capacity)
        FUN_140d0a110(b, end);
    *(uint32_t*)(b->data + b->position) = v;
    b->position = end;
}

static inline void WriteFloat(ByteBuffer* b, float v)
{
    uint32_t end = b->position + 4;
    if (end > b->capacity)
        FUN_140d0a110(b, end);
    *(float*)(b->data + b->position) = v;
    b->position = end;
}

void Record::FUN_14087b190(ByteBuffer* buffer)
{
    WriteDword(buffer, id);
    WriteFloat(buffer, value);
    FUN_140e8f060(&sub, buffer);
    FUN_1410c8050(buffer, link);
}
}   // namespace f4m_14087b190

// @f4 0x14087b230
namespace f4m_14087b230 {
extern "C" void FUN_140d0a110(void* self, uint32_t newCapacity);

// A growable byte buffer: element size four, capacity and length both in bytes.
// src: reasoned name
struct GrowBuffer {
    void* unknown0;     // +0x00
    uint8_t* data;      // +0x08
    uint32_t capacity;  // +0x10
    uint32_t length;    // +0x14
};

// Appends the four-byte value stored after the source's first field.
// src: reasoned name
void AppendValue(uint32_t* source, GrowBuffer* buffer)
{
    uint32_t value = source[1];
    uint32_t newLength = buffer->length + 4;
    if (newLength > buffer->capacity)
        FUN_140d0a110(buffer, newLength);
    *reinterpret_cast<uint32_t*>(buffer->data + buffer->length) = value;
    buffer->length = newLength;
}
}   // namespace f4m_14087b230

// @f4 0x14087b280
namespace f4m_14087b280 {
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextChargingMovement>::SaveGame  // src: PDB 1.10.155
// Saves the active movement context on top of the behavior thread's stack.

extern "C" void FUN_1408483a0(unsigned char* apContext, void* apSaveGameBuffer); // src: PDB 1.10.155 : CombatBehaviorContextChargingMovement::SaveGame

struct CombatBehaviorThread // src: PDB 1.10.155 (private: not in shared headers)
{
    unsigned char* pBuffer;          // +0x000
    unsigned char pad08[0x118];      // +0x008
    unsigned int   uiStackPosition;  // +0x120
};

void FUN_14087b280(void* apThis, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    (void)apThis;
    FUN_1408483a0(&apThread->pBuffer[apThread->uiStackPosition], apSaveGameBuffer);
}
}   // namespace f4m_14087b280

// @f4 0x14087b2a0
namespace f4m_14087b2a0 {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void FUN_1410c3af0(void* entry, void* argument);  // works on the entry with the argument

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Passes the 4 bytes
// after the marked entry's start and the argument to 0x1410c3af0.
void FUN_14087b2a0(void* owner, EntryByteStack* stack, void* argument)
{
    FUN_1410c3af0(stack->data + (static_cast<uint64_t>(stack->markOffset) + 4), argument);
}
}   // namespace f4m_14087b2a0

// @f4 0x14087b2c0
namespace f4m_14087b2c0 {
void FUN_14087b190(uint64_t address, void* context);

struct Data
{
    uint64_t base;
    uint8_t unknown008[0x118];
    uint32_t offset;
};

void FUN_14087b2c0(void* object, Data* data, void* context)
{
    FUN_14087b190(data->offset + data->base, context);
}
}   // namespace f4m_14087b2c0

// @f4 0x14087b2e0
namespace f4m_14087b2e0 {
struct RecordInput
{
    const uint8_t* bytes;
    uint8_t readerState[0x118];
    uint32_t offset;
};

struct RecordOutput
{
    void* allocator;
    uint8_t* bytes;
    uint32_t capacity;
    uint32_t size;
};

void FUN_140d0a110(RecordOutput* output, uint32_t capacity);

struct RecordCopier
{
    void FUN_14087b2e0(const RecordInput& input, RecordOutput& output);
};

void RecordCopier::FUN_14087b2e0(const RecordInput& input, RecordOutput& output)
{
    const uint32_t newSize = output.size + sizeof(uint32_t);
    uint32_t value;
    memcpy(&value, input.bytes + input.offset + 4, sizeof(value));
    if (newSize > output.capacity)
    {
        FUN_140d0a110(&output, newSize);
    }
    memcpy(output.bytes + output.size, &value, sizeof(value));
    output.size = newSize;
}
}   // namespace f4m_14087b2e0

// @f4 0x14087b340
namespace f4m_14087b340 {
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
class CombatBehaviorAOEAttack {
public:
    CombatObject* combatObject00;
    CombatObject* combatObject08;
    AITimer aiTimer10;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorAOEAttack's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAOEAttack>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorAOEAttack* object = thread->GetObject<CombatBehaviorAOEAttack>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::FUN_14108bbf0(buffer, object->combatObject00);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::FUN_14108bbf0(buffer, object->combatObject08);
    object->aiTimer10.FUN_140e8f060(buffer);
}
}   // namespace f4m_14087b340

// @f4 0x14087b390
namespace f4m_14087b390 {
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
void FUN_1410f8440(void* element, void* arg);

// Resolves the source's element and forwards it.
void FUN_14087b390(void* unused, LookupSource* source, void* arg)
{
    FUN_1410f8440(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_14087b390

// @f4 0x14087b3b0
namespace f4m_14087b3b0 {
void FUN_14084bb70(void* apA, void* apB);

void FUN_14087b3b0(void* apUnused, char* apThis, void* apArg)
{
	FUN_14084bb70(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}
}   // namespace f4m_14087b3b0

// @f4 0x14087b3d0
namespace f4m_14087b3d0 {
void FUN_1410fad60(void* apA, void* apB);

void FUN_14087b3d0(void* apUnused, char* apThis, void* apArg)
{
	FUN_1410fad60(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}
}   // namespace f4m_14087b3d0

// @f4 0x14087b3f0
namespace f4m_14087b3f0 {
void FUN_14084ad10(void* apA, void* apB);

void FUN_14087b3f0(void* apUnused, char* apThis, void* apArg)
{
	FUN_14084ad10(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}
}   // namespace f4m_14087b3f0

// @f4 0x14087b410
namespace f4m_14087b410 {
void FUN_1410fa670(void* apA, void* apB);

void FUN_14087b410(void* apUnused, char* apThis, void* apArg)
{
	FUN_1410fa670(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}
}   // namespace f4m_14087b410

// @f4 0x14087b430
namespace f4m_14087b430 {
void FUN_1410f9550(void* apA, void* apB);

void FUN_14087b430(void* apUnused, char* apThis, void* apArg)
{
	FUN_1410f9550(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}
}   // namespace f4m_14087b430

// @f4 0x14087b450
namespace f4m_14087b450 {
void FUN_14084e160(void* apA, void* apB);

void FUN_14087b450(void* apUnused, char* apThis, void* apArg)
{
	FUN_14084e160(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}
}   // namespace f4m_14087b450

// @f4 0x14087b470
namespace f4m_14087b470 {
// Does nothing (an empty override or callback).
void FUN_14087b470()
{
}
}   // namespace f4m_14087b470

// @f4 0x14087b480
namespace f4m_14087b480 {
void FUN_1410c50d0(void* apA, void* apB);

void FUN_14087b480(void* apUnused, char* apThis, void* apArg)
{
	FUN_1410c50d0(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}
}   // namespace f4m_14087b480

// @f4 0x14087b4a0
namespace f4m_14087b4a0 {
void FUN_1410c4f10(void* apA, void* apB);

void FUN_14087b4a0(void* apUnused, char* apThis, void* apArg)
{
	FUN_1410c4f10(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}
}   // namespace f4m_14087b4a0

// @f4 0x14087b4c0
namespace f4m_14087b4c0 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void FUN_1410f8440(unsigned __int64, void*);
void FUN_14087b4c0(int, Ptr* p, void* v) { FUN_1410f8440(p->m_off + p->m_base, v); }
}   // namespace f4m_14087b4c0

// @f4 0x14087b4e0
namespace f4m_14087b4e0 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void FUN_1410c3700(unsigned __int64, void*);
void FUN_14087b4e0(int, Ptr* p, void* v) { FUN_1410c3700(p->m_off + p->m_base, v); }
}   // namespace f4m_14087b4e0

// @f4 0x14087b500
namespace f4m_14087b500 {
// Does nothing (an empty override or callback).
void FUN_14087b500()
{
}
}   // namespace f4m_14087b500

// @f4 0x14087b510
namespace f4m_14087b510 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void FUN_140849260(unsigned __int64, void*);
void FUN_14087b510(int, Ptr* p, void* v) { FUN_140849260(p->m_off + p->m_base, v); }
}   // namespace f4m_14087b510

// @f4 0x14087b530
namespace f4m_14087b530 {
class SaveWriter;

// src: reasoned name. The marked entry of the stack: two references at +8 and +0x10.
struct MarkedRefEntry {
    void* unk00;   // 00
    void* first;   // 08
    void* second;  // 10
};

// src: reasoned name. A byte stack of entries with the offset of a marked entry at +0x120.
struct MarkedEntryStack {
    char* data;           // 000
    char pad008[0x118];   // 008
    uint32_t markOffset;  // 120
};

void FUN_14108bbf0(SaveWriter* writer, void* reference);  // writes a reference

// src: reasoned name (one instance of a save template; the first parameter is unused). Writes both references of
// the marked entry.
void FUN_14087b530(void* owner, MarkedEntryStack* stack, SaveWriter* writer)
{
    MarkedRefEntry* entry = reinterpret_cast<MarkedRefEntry*>(stack->data + stack->markOffset);
    FUN_14108bbf0(writer, entry->first);
    FUN_14108bbf0(writer, entry->second);
}
}   // namespace f4m_14087b530

// @f4 0x14087b570
namespace f4m_14087b570 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void FUN_1410f8ce0(unsigned __int64, void*);
void FUN_14087b570(int, Ptr* p, void* v) { FUN_1410f8ce0(p->m_off + p->m_base, v); }
}   // namespace f4m_14087b570

// @f4 0x14087b590
namespace f4m_14087b590 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void FUN_140849ee0(unsigned __int64, void*);
void FUN_14087b590(int, Ptr* p, void* v) { FUN_140849ee0(p->m_off + p->m_base, v); }
}   // namespace f4m_14087b590

// @f4 0x14087b5b0
namespace f4m_14087b5b0 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void FUN_140f3fe10(Handler* handler);
void FUN_140f3fe30(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void FUN_14087b5b0(Holder* holder)
{
    Handler handler;
    FUN_140f3fe10(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    FUN_140f3fe30(&handler);
}
}   // namespace f4m_14087b5b0

// @f4 0x14087b610
namespace f4m_14087b610 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void FUN_140f3fe10(Handler* handler);
void FUN_140f3fe30(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void FUN_14087b610(Holder* holder)
{
    Handler handler;
    FUN_140f3fe10(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    FUN_140f3fe30(&handler);
}
}   // namespace f4m_14087b610

// @f4 0x14087beb0
namespace f4m_14087beb0 {
struct Stream_14087beb0;
void FUN_14108bbf0(Stream_14087beb0* stream, void* value) throw();

class CombatPathingGoalPolicy_14087beb0
{
public:
    void FUN_141096310(Stream_14087beb0* stream) throw();
    char data[0x30];
};

class CombatPathingSearchPolicy_14087beb0
{
public:
    void FUN_1411ece80(Stream_14087beb0* stream) throw();
    char data[0x18];
};

class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicy_14087beb0
{
public:
    void Save(Stream_14087beb0* stream)
    {
        FUN_141096310(stream);
        FUN_14108bbf0(stream, target);
    }
    void* target;               // +0x30
};

class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicy_14087beb0
{
public:
    void Save(Stream_14087beb0* stream)
    {
        FUN_1411ece80(stream);
        FUN_14108bbf0(stream, a);
        FUN_14108bbf0(stream, b);
    }
    void* a;                    // +0x18
    void* b;                    // +0x20
};

class CombatPathingRequest_14087beb0
{
public:
    void FUN_1411ee360(Stream_14087beb0* stream) throw();
    char pad000[0x168];
};

template <class G, class S>
class CombatPathingRequestGeneric : public CombatPathingRequest_14087beb0
{
public:
    void FUN_14087beb0(Stream_14087beb0* stream);

    G goalPolicy;       // 0x168
    S searchPolicy;     // 0x1a0
};

template <>
void CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::FUN_14087beb0(Stream_14087beb0* stream)
{
    CombatPathingRequest_14087beb0::FUN_1411ee360(stream);
    goalPolicy.Save(stream);
    searchPolicy.Save(stream);
}
}   // namespace f4m_14087beb0

// @f4 0x14087bf30
namespace f4m_14087bf30 {
uint64_t FUN_1411ee360();
uint64_t FUN_140853800(uint64_t, uint64_t);
uint64_t FUN_1411ece80(uint64_t, uint64_t);
uint64_t FUN_140d0a110(uint64_t, uint32_t);

uint64_t FUN_14087bf30(uint64_t arg1, uint64_t arg2)
{
    FUN_1411ee360();
    FUN_140853800(arg1 + 0x168, arg2);
    FUN_1411ece80(arg1 + 0x190, arg2);
    const float value561 = *reinterpret_cast<const float*>(arg1 + 0x1a8);
    const uint32_t value641 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint32_t value701 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if (!((value641 + 4) <= value701)) {
        FUN_140d0a110(arg2, (value641 + 4));
    }
    const uint32_t value851 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint64_t value881 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<float*>(static_cast<uint64_t>(value851) + value881) = value561;
    *reinterpret_cast<uint32_t*>(arg2 + 0x14) = (value641 + 4);
    return value881;
}
}   // namespace f4m_14087bf30

// @f4 0x14087bfb0
namespace f4m_14087bfb0 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool FUN_140023740(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    FUN_140023740(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool FUN_14000ab60(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    FUN_14000ab60(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void vf01();
    virtual void vf02();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatSharedObject)
class CombatSharedObject : public CombatObject
{
};

class CombatObjectSaveLoadManager;
class CombatObjectSharedSaveLoadManager;
class BGSLoadGameBuffer;

// src: symbol map (CombatObjectT<T, Manager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    static void Save(SaveBuffer* apSaveGameBuffer, T* apObject);
    static void SavePointer(SaveBuffer* apSaveGameBuffer, T* apObject);
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaved;
typedef CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatSharedObjectSaved;

// src: symbol map (NiPointer<T>)
template <class T>
struct NiPointer
{
    T* m_pObject;
};

class BSTSmartPointerIntrusiveRefCount;

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_pointer;
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

class BSPathingSolution;

// src: PC_PDB_2019 (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    // src: reasoned name (slot 13, writes a pathing solution)
    virtual void WritePathingSolution(const BSTSmartPointer<BSPathingSolution>& arPath);
};

// src: PC_PDB_2019 (PathingStreamSaveGame)
class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    // src: symbol map (PathingStreamSaveGame::~PathingStreamSaveGame); out of line, called explicitly
    void FUN_140f3fe30();

    BGSSaveGameBuffer* pBuffer;
};

// src: PC_PDB_2019 (AITimer)
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fStartTime;
    float fTargetTime;
};

// src: symbol map (CombatFlagsT<int>)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T iFlags;
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObjectSaved
{
public:
    enum STATE
    {
    };

    uint8_t pad10[0x70 - 0x10];
};

// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t pad70[0x78 - 0x70];
};

class CombatMovementRequest : public CombatSharedObjectSaved
{
};

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveGameBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefHandle();
    }

    BSTSmartPointer<BSPathingSolution> spPath;              // 78
    NiPointer<CombatPath> spMeetPartnerPath;                // 80
    NiPointer<CombatPath> spPartnerPath;                    // 88
    NiPointer<CombatPath> spPartnerFollowPath;              // 90
    NiPointer<CombatMovementRequest> spMovementRequest;     // 98
    BSTArray<ActorHandle> PartnerArray;                     // a0
    CombatPath::STATE eInternalState;                       // b8
    CombatFlagsT<int> InternalFlags;                        // bc
    AITimer UpdateTimer;                                    // c0
    float fPathLength;                                      // c8
    float fFollowPathLength;                                // cc
};

// src: PC_PDB_2019 0x14087bfb0
template <>
void CombatSharedPathT<CombatCoveredPath>::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatCoveredPath::SaveGame(apSaveGameBuffer);
    PathingStreamSaveGame stream(apSaveGameBuffer);
    BSPathingStreamWrite& writer = stream;
    writer.WritePathingSolution(spPath);
    CombatObjectSaved::Save(apSaveGameBuffer, spMeetPartnerPath.m_pObject);
    CombatObjectSaved::Save(apSaveGameBuffer, spPartnerPath.m_pObject);
    CombatObjectSaved::Save(apSaveGameBuffer, spPartnerFollowPath.m_pObject);
    CombatSharedObjectSaved::SavePointer(apSaveGameBuffer, spMovementRequest.m_pObject);
    const BSTArray<ActorHandle>* partners = &PartnerArray;
    const uint32_t count = partners ? PartnerArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        SaveActor(apSaveGameBuffer, (*partners)[i]);
    apSaveGameBuffer->SaveDataEndian(&eInternalState, 4, 4, 0);
    InternalFlags.SaveGame(apSaveGameBuffer);
    UpdateTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fPathLength);
    apSaveGameBuffer->Write(fFollowPathLength);
    stream.FUN_140f3fe30();
}
}   // namespace f4m_14087bfb0
