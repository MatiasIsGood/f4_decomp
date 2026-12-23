// src/f4staging/f4blk_141150000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <float.h>
#include "TESObjectREFR.h"
#include "BSTArray.h"

// @f4 0x1411551a0
namespace f4m_1411551a0 {
void FUN_141155200(void* apThis);

void* FUN_1411551a0(void* apThis)
{
	FUN_141155200(apThis);
	return apThis;
}
}   // namespace f4m_1411551a0

// @f4 0x1411551c0
namespace f4m_1411551c0 {
void FUN_141155300(void* apThis);

void* FUN_1411551c0(void* apThis)
{
	FUN_141155300(apThis);
	return apThis;
}
}   // namespace f4m_1411551c0

// @f4 0x1411551e0
namespace f4m_1411551e0 {
void FUN_141155400(void* apThis);

void* FUN_1411551e0(void* apThis)
{
	FUN_141155400(apThis);
	return apThis;
}
}   // namespace f4m_1411551e0

// @f4 0x141155400
namespace f4m_141155400 {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d706e8;

void FUN_141b0f450(Allocator* allocator, int* guard);
void* FUN_141b0efd0(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void FUN_1410cb900(Node* node);
FixedString* FUN_141b41d40(FixedString* string, const char* text);
void FUN_141b41fc0(FixedString* target, FixedString* source);
void FUN_141b41e60(FixedString* string);
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
void FUN_1410c95a0(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* FUN_141155400(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        FUN_1410cb900(memory);
        memory->vtable = &DAT_142d706e8;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    FUN_141b41fc0(&owner->field_08, FUN_141b41d40(&string, name));
    FUN_141b41e60(&string);
    char buffer[0x104];
    FUN_1400431d0(buffer, 0x104, "ValueNode - %s", name);
    FUN_1410c95a0(result, buffer, node);
    return result;
}
}   // namespace f4m_141155400

// @f4 0x1411554f0
namespace f4m_1411554f0 {
struct Object;
struct Arg1;
struct Blob2;

struct Arg1;

struct Object
{
	Arg1 FUN_1411554f0();
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
};

struct Arg1
{
	Arg1(Object* apStack, unsigned int auiOffset) : p0(apStack), u8(auiOffset) {}
	Object* p0;
	unsigned int u8;
};

struct Blob2
{
	char pad00[0x4];
	unsigned int u4;
	unsigned int u8;
};

void FUN_14086c050(Object*, unsigned int);

Arg1 Object::FUN_1411554f0()
{
	unsigned int v0 = this->uc + 0xc;
	FUN_14086c050(this, v0);
	unsigned int v1 = this->uc;
	Arg1 kResult(this, v1);
	this->uc = (unsigned int)v0;
	Blob2* v2 = (Blob2*)((char*)this->u0 + (unsigned __int64)v1);
	if (v2)
	{
	v2->u4 = 0;
	v2->u8 = 0xffffffff;
	}
	return kResult;
}
}   // namespace f4m_1411554f0

// @f4 0x141155550
namespace f4m_141155550 {
struct Elem8_141155550 { uint64_t unk00_64; };

struct Iter_141155550 {
    void* arr;
    uint32_t off;
    Iter_141155550(void* a, uint32_t o) : arr(a), off(o) {}
};

struct Arr_141155550 {
    uint8_t* data;
    uint32_t cap;
    uint32_t sizeBytes;

    void FUN_14086c050(uint32_t newSize);
    Iter_141155550 FUN_141155550();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter_141155550 Arr_141155550::FUN_141155550() {
    uint32_t newSize = sizeBytes + 8;
    FUN_14086c050(newSize);
    uint32_t oldSize = sizeBytes;
    Iter_141155550 it(this, oldSize);
    sizeBytes = newSize;
    Elem8_141155550* p = reinterpret_cast<Elem8_141155550*>(data + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace f4m_141155550

// @f4 0x1411555a0
namespace f4m_1411555a0 {
// Appends a 0x30-byte record to the byte buffer: makes room (FUN_14086c050), returns a reference (buffer, offset) to
// the new record and constructs it in place (no pointers, the point from the global DAT_145c08da0, both limits at
// the lowest float). Real names unknown.

// src: modding community (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

extern NiPoint3 DAT_145c08da0;


struct Record1411555a0
{
    Record1411555a0() : first(0), second(0), third(0), point(DAT_145c08da0), lower(-3.402823466e+38f),
                        upper(-3.402823466e+38f)
    {
    }

    void* first;      // 00
    void* second;     // 08
    void* third;      // 10
    NiPoint3 point;   // 18
    float lower;      // 24
    float upper;      // 28
};

struct ByteBuffer1411555a0;

struct RecordRef1411555a0
{
    ByteBuffer1411555a0* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer1411555a0
{
    RecordRef1411555a0 Append();
    void FUN_14086c050(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef1411555a0 ByteBuffer1411555a0::Append()
{
    uint32_t newSize = size + sizeof(Record1411555a0);
    FUN_14086c050(newSize);
    RecordRef1411555a0 ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) Record1411555a0();
    return ref;
}
}   // namespace f4m_1411555a0

// @f4 0x141155630
namespace f4m_141155630 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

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

    CombatPointer first;
    CombatPointer second;
    float time1;
    float time2;
};

// Makes room for a CombatBehaviorGroundAttack on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorGroundAttack>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorGroundAttack) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorGroundAttack;
    return object;
}
}   // namespace f4m_141155630

// @f4 0x1411556a0
namespace f4m_1411556a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
    void* FUN_1411556a0(Object2* apArg2);
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned int m10; // +0x10
    unsigned int m14; // +0x14
    unsigned int m18; // +0x18
    unsigned int m1c; // +0x1c
};

extern int DAT_145ad9780;
void FUN_14086c050(Object*, int);

void* Object::FUN_1411556a0(Object2* __restrict apArg2)
{
    int value = this->mc + 0x20;
    FUN_14086c050(this, this->mc + 0x20);
    int value2 = this->mc;
    apArg2->m0 = this;
    apArg2->m8 = value2;
    this->mc = value;
    if (((uint8_t*)this->m0 + ((unsigned __int64)(unsigned int)value2)) != 0)
    {
        Object3* value3 = (Object3*)((uint8_t*)this->m0 + ((unsigned __int64)(unsigned int)value2));
        ++DAT_145ad9780;
        value3->m10 = 0xff7fffff;
        value3->m14 = 0xff7fffff;
        (&value3->m0)[0] = 0;
        value3->m18 = 0xff7fffff;
        value3->m8 = 0;
        value3->m1c = 0xff7fffff;
    }
    return apArg2;
}
}   // namespace f4m_1411556a0

// @f4 0x141155720
namespace f4m_141155720 {
extern uint32_t DAT_145ad9788;

// A 24-byte block: two cleared pointers and a distance starting at FLT_MAX; counts how many were built.
struct DistanceBlock {
    DistanceBlock() {
        ++DAT_145ad9788;
        distance = 3.402823466e+38F;
        first = 0;
        second = 0;
    }

    void* first;
    void* second;
    float distance;
    uint32_t unk14;
};

struct BlockBuffer;

struct BlockRef {
    BlockBuffer* buffer;
    uint32_t offset;
};

struct BlockBuffer {
    char* data;
    uint32_t capacity;
    uint32_t used;

    BlockRef FUN_141155720();
};

void FUN_14086c050(BlockBuffer* buffer, uint32_t size);

// Appends a fresh 24-byte block and returns a reference to it.
BlockRef BlockBuffer::FUN_141155720() {
    uint32_t newUsed = used + sizeof(DistanceBlock);
    FUN_14086c050(this, newUsed);
    BlockRef ref;
    ref.buffer = this;
    ref.offset = used;
    used = newUsed;
    new (data + ref.offset) DistanceBlock();
    return ref;
}
}   // namespace f4m_141155720

// @f4 0x141155780
namespace f4m_141155780 {
struct Object;
struct Arg1;
struct Arg2;
struct Blob3;

struct Arg1;

struct Object
{
	Arg1 FUN_141155780(Arg2* apArg2);
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
};

struct Arg1
{
	Arg1(Object* apStack, unsigned int auiOffset) : p0(apStack), u8(auiOffset) {}
	Object* p0;
	unsigned int u8;
};

struct Arg2
{
	float f0;
};


extern unsigned int DAT_145ad9788;
void FUN_14086c050(Object*, unsigned int);

inline void* operator new(unsigned __int64, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) {}

struct Inner_Blob3
{
	Inner_Blob3() { ++DAT_145ad9788; u0 = 0; }
	unsigned __int64 u0;
};

struct Blob3
{
	Blob3(float a2) { u8 = 0; f10 = a2; }
	Inner_Blob3 kInner;
	unsigned __int64 u8;
	float f10;
};

Arg1 Object::FUN_141155780(Arg2* apArg2)
{
	unsigned int v0 = this->uc + 0x18;
	FUN_14086c050(this, v0);
	unsigned int v1 = this->uc;
	Arg1 kResult(this, v1);
	this->uc = (unsigned int)v0;
	Blob3* v2 = (Blob3*)((char*)this->u0 + (unsigned __int64)v1);
	if (v2)
	{
		float v3 = apArg2->f0;
		new (v2) Blob3(v3);
	}
	return kResult;
}
}   // namespace f4m_141155780

// @f4 0x1411557f0
namespace f4m_1411557f0 {
// Number of entries created so far.
extern int32_t DAT_145ad9788;

// 24-byte buffer entry: two empty pointers and an unset (maximum) distance.
struct BufferEntry {
    void* first;
    void* second;
    float distance;

    BufferEntry() {
        ++DAT_145ad9788;
        first = 0;
        second = 0;
        distance = FLT_MAX;
    }
};

struct ByteBuffer;

// Position of an entry inside a byte buffer.
struct BufferRef {
    ByteBuffer* buffer;
    uint32_t offset;
};

// Growable byte buffer.
struct ByteBuffer {
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;

    void FUN_14086c050(uint32_t newSize);
    BufferRef FUN_1411557f0();
};

// Appends a default-constructed entry and returns where it lives.
BufferRef ByteBuffer::FUN_1411557f0() {
    uint32_t newSize = size + sizeof(BufferEntry);
    FUN_14086c050(newSize);
    BufferRef ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) BufferEntry();
    return ref;
}
}   // namespace f4m_1411557f0

// @f4 0x141155850
namespace f4m_141155850 {
extern uint32_t DAT_145ad9788;

struct CombatBehaviorStack;

extern void FUN_14086c050(CombatBehaviorStack* stack, uint32_t requiredSize);

struct CombatBehaviorBase {
    CombatBehaviorBase() {
        ++DAT_145ad9788;
        memset(this, 0, sizeof(*this));
    }

    uint64_t unk00;
    uint64_t unk08;
};

struct CombatBehaviorFloatEntry : CombatBehaviorBase {
    CombatBehaviorFloatEntry(float inValue) {
        value = inValue;
    }

    float value;
};

struct CombatBehaviorStackObjectPtr {
    CombatBehaviorStack* stack;
    uint32_t offset;
};

struct CombatBehaviorStack {
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;

    CombatBehaviorStackObjectPtr PushFloatEntry(const float& value);
};

// src: reasoned
CombatBehaviorStackObjectPtr CombatBehaviorStack::PushFloatEntry(const float& value) {
    uint32_t newSize = size + static_cast<uint32_t>(sizeof(CombatBehaviorFloatEntry));
    FUN_14086c050(this, newSize);

    uint32_t oldOffset = size;
    CombatBehaviorStackObjectPtr result;
    result.stack = this;
    result.offset = oldOffset;
    size = newSize;

    new (data + oldOffset) CombatBehaviorFloatEntry(value);
    return result;
}
}   // namespace f4m_141155850

// @f4 0x1411558c0
namespace f4m_1411558c0 {
// An offset into a RangeStream.
struct RangeStreamRef {
    struct RangeStream* stream;
    uint32_t offset;
};

// A float range initialised to an empty (inverted) interval.
struct RangeStreamEntry {
    RangeStreamEntry() : link(0), min(-3.402823466e+38f), max(-3.402823466e+38f) {}

    void* link;
    float min;
    float max;
};

// A growable byte stream that hands out offsets into its storage.
struct RangeStream {
    void FUN_14086c050(uint32_t newSize);
    RangeStreamRef AppendEntry_1411558c0();

    char* data;
    uint32_t capacity;
    uint32_t size;
};

// src: reasoned name (appends a 16-byte range entry to the stream and returns a reference to it)
RangeStreamRef RangeStream::AppendEntry_1411558c0()
{
    uint32_t newSize = size + sizeof(RangeStreamEntry);
    FUN_14086c050(newSize);
    RangeStreamRef ref;
    ref.stream = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) RangeStreamEntry;
    return ref;
}
}   // namespace f4m_1411558c0

// @f4 0x141155920
namespace f4m_141155920 {
struct Elem8_141155920 { uint64_t unk00_64; };

struct Iter_141155920 {
    void* arr;
    uint32_t off;
    Iter_141155920(void* a, uint32_t o) : arr(a), off(o) {}
};

struct Arr_141155920 {
    uint8_t* data;
    uint32_t cap;
    uint32_t sizeBytes;

    void FUN_14086c050(uint32_t newSize);
    Iter_141155920 FUN_141155920();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter_141155920 Arr_141155920::FUN_141155920() {
    uint32_t newSize = sizeBytes + 8;
    FUN_14086c050(newSize);
    uint32_t oldSize = sizeBytes;
    Iter_141155920 it(this, oldSize);
    sizeBytes = newSize;
    Elem8_141155920* p = reinterpret_cast<Elem8_141155920*>(data + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace f4m_141155920

// @f4 0x141155970
namespace f4m_141155970 {
// Appends a 32-byte record to the byte buffer: makes room (FUN_14086c050), returns a reference (buffer, offset) to
// the new record and constructs it in place (no pointers, all four values at the lowest float; skipped for a null
// address like a placement new). Real names unknown.


struct Record141155970
{
    Record141155970()
    {
        for (int i = 0; i < 2; ++i) {
            values[i][0] = -3.402823466e+38f;
            values[i][1] = -3.402823466e+38f;
            pointers[i] = 0;
        }
    }

    void* pointers[2];    // 00
    float values[2][2];   // 10
};

struct ByteBuffer141155970;

struct RecordRef141155970
{
    ByteBuffer141155970* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer141155970
{
    RecordRef141155970 Append();
    void FUN_14086c050(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef141155970 ByteBuffer141155970::Append()
{
    uint32_t newSize = size + sizeof(Record141155970);
    FUN_14086c050(newSize);
    RecordRef141155970 ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) Record141155970();
    return ref;
}
}   // namespace f4m_141155970

// @f4 0x1411559e0
namespace f4m_1411559e0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    template <class T, class A1>
    ObjectPtr Allocate(A1& a1);

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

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

// A set of flags.  src: reasoned
struct CombatFlags {
    CombatFlags(uint32_t value) : value(value) {}

    uint32_t value;
};

// A behavior that repeats its child.  src: RTTI (name); layout src: reasoned
class CombatBehaviorRepeat {
public:
    // How a repeat behavior repeats.  src: modding community (Buffout 4 PDB, name)
    enum FLAGS {
    };

    CombatBehaviorRepeat(FLAGS flags) : flags(flags), delay(0.001f), startTime(-FLT_MAX), endTime(-FLT_MAX) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    CombatFlags flags;
    float delay;
    float startTime;
    float endTime;
};

// Makes room for a CombatBehaviorRepeat on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorRepeat, CombatBehaviorRepeat::FLAGS>(CombatBehaviorRepeat::FLAGS& a1)
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorRepeat) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorRepeat(a1);
    return object;
}
}   // namespace f4m_1411559e0

// @f4 0x141155a60
namespace f4m_141155a60 {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void FUN_14086c050(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* FUN_141155a60(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    FUN_14086c050(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_141155a60

// @f4 0x141155ab0
namespace f4m_141155ab0 {
class MagicTarget {
public:
    virtual ~MagicTarget();

private:
    char magicTargetData[0x10];
};

struct IMovementInterface {
    virtual ~IMovementInterface();
};

struct IMovementState : IMovementInterface {};

class ActorState : public IMovementState {
    uint32_t stateFlags[2];
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {};
enum FLY_STATE : int;

template <class Object, class Member>
class CombatBehaviorMemberFunc;

class CombatBehaviorController {
protected:
    static Actor* GetCurrentAttacker();

    template <class Object, class Member>
    friend class CombatBehaviorMemberFunc;
};

template <class Object, class Member>
class CombatBehaviorMemberFunc {
public:
    FLY_STATE operator()() const
    {
        const Object* object = CombatBehaviorController::GetCurrentAttacker();
        return (object->*function)();
    }

private:
    Member function;
};

struct OpEquals {
    template <class Result, class Left, class Right>
    static bool Apply(const Left& left, const Right& right);
};

typedef CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const> FlyMember;

// src: PC_PDB_2019 0x141155ab0
template <>
bool OpEquals::Apply<unsigned, FlyMember, FLY_STATE>(const FlyMember& left, const FLY_STATE& right)
{
    return left() == right;
}
}   // namespace f4m_141155ab0

// @f4 0x141155b00
namespace f4m_141155b00 {
struct Data_141155b00
{
    uint8_t unk000[0x128];
    uint8_t value[8]; // 0x128
};

struct Object_141155b00;
Data_141155b00* FUN_1410c0ca0(Object_141155b00* object, const int32_t* key);

// A predicate: compares a computed value against the key.
struct Object_141155b00
{
    bool FUN_141155b00(const int32_t* key);

    int32_t (*compute)(void* value); // 0x00
};

bool Object_141155b00::FUN_141155b00(const int32_t* key)
{
    Data_141155b00* data = FUN_1410c0ca0(this, key);
    return compute(data ? data->value : NULL) == *key;
}
}   // namespace f4m_141155b00

// @f4 0x141155b50
namespace f4m_141155b50 {
// src: reasoned layout from this function: the returned value (a float and a cleared dword)
struct FloatResult {
    float value;      // 00
    uint32_t extra;   // 04

    FloatResult(float v) throw() : value(v), extra(0) {}
};

// src: reasoned layout from this function: the second argument (the queried object at +8)
struct FloatResultSubject {
    uint8_t unk00[8];
    void* object;   // 08
};

float FUN_1410b6b10(void* object, void* key);   // the value

// src: the function's name is not known. Returns FUN_1410b6b10(the subject's +8 object, key) with a cleared second dword.
FloatResult FUN_141155b50(FloatResultSubject* subject, void* key)
{
    return FloatResult(FUN_1410b6b10(subject->object, key));
}
}   // namespace f4m_141155b50

// @f4 0x141155b80
namespace f4m_141155b80 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

class BSPathingLocation;
extern void FUN_142488de0(BSPathingLocation* destination, const BSPathingLocation& source) throw();

class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& other) { FUN_142488de0(this, other); }
private:
    float position[3];
    void* world;
    void* cell;
    void* navmesh;
    unsigned short triangle;
    unsigned char locationType, flags;
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

class BSPathingGoal {
    NiPoint3 position;
    float radius;
    BSPathingLocation Location;
    float tangent, tolerance, weight;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x141155b80
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<BSPathingGoal, BSScrapArrayAllocator>::ConstructItems<const BSPathingGoal&>(
    unsigned, unsigned, const BSPathingGoal&);
}   // namespace f4m_141155b80

// @f4 0x141155cc0
namespace f4m_141155cc0 {
// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The condition a node tests: a function and its target.  src: reasoned name
struct NodeExpression {
    void* function;
    void* target;
};

// The behaviour tree's node base.  src: reasoned name
struct NodeBase {
    void** vtable;
    char unknown008[0x20];
};

void FUN_1410cb900(NodeBase* node) throw();

// The conditional node's vtable.  src: RTTI CombatBehaviorTreeConditionalNode
extern void* DAT_142d70628[];

// A node that runs when its expression holds (or fails, when negated).  src: RTTI CombatBehaviorTreeConditionalNode
struct ConditionalNode : NodeBase {
    ConditionalNode(const NodeExpression& condition, bool negated)
    {
        FUN_1410cb900(this);
        vtable = DAT_142d70628;
        expression = condition;
        negate = negated;
    }

    NodeExpression expression;
    bool negate;
};

// Creates a conditional node for the expression.
ConditionalNode* FUN_141155cc0(const NodeExpression* condition, bool negated)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ConditionalNode), 0, false);
    return memory ? new (memory) ConditionalNode(*condition, negated) : nullptr;
}
}   // namespace f4m_141155cc0

// @f4 0x141155d60
namespace f4m_141155d60 {
class HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* heap, int* state);
void* FUN_141b0efd0(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);

extern const void* DAT_142d705c8[];

// Unary NOT over a two-actor predicate (attacker, target).
struct CombatBehaviorExpression
{
    const void* function;
    const void* argument;
};

struct CombatBehaviorTreeConditionalNode
{
    const void* const* vtable;
    const void* name;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    CombatBehaviorExpression expression;
    bool negate;
};

void* FUN_1410cb900(CombatBehaviorTreeConditionalNode* node);

CombatBehaviorTreeConditionalNode* FUN_141155d60(const CombatBehaviorExpression& expression, bool negate)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CombatBehaviorTreeConditionalNode* node =
        static_cast<CombatBehaviorTreeConditionalNode*>(FUN_141b0efd0(&DAT_1438cc980, 0x40, 0, false));
    if (node)
    {
        FUN_1410cb900(node);
        node->vtable = DAT_142d705c8;
        node->expression = expression;
        node->negate = negate;
        return node;
    }
    return 0;
}
}   // namespace f4m_141155d60

// @f4 0x141155e00
namespace f4m_141155e00 {
struct Pair {
    void* first;
    uint64_t second;
};

// FUN_141155e00: returns a pair holding the given pointer, copied from a local.  src: reasoned name (placeholder kept)
Pair* FUN_141155e00(Pair* result, void* first)
{
    Pair local;
    local.first = first;
    *result = local;
    return result;
}
}   // namespace f4m_141155e00

// @f4 0x141155e40
namespace f4m_141155e40 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

// src: RTTI
class WeightedRandomChildSelector;
// src: RTTI
template <class Selector>
class CombatBehaviorFallbackSelector;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector> >::Create();
}   // namespace f4m_141155e40

// @f4 0x141155eb0
namespace f4m_141155eb0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorDiveBomb;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorDiveBomb>::Create();
}   // namespace f4m_141155eb0

// @f4 0x141155f20
namespace f4m_141155f20 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorFlyingAttack;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFlyingAttack>::Create();
}   // namespace f4m_141155f20

// @f4 0x141155f90
namespace f4m_141155f90 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorGroundAttack;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGroundAttack>::Create();
}   // namespace f4m_141155f90
