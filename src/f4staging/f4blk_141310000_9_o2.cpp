// src/f4staging/f4blk_141310000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <stdint.h>

// @f4 0x141319000
namespace f4m_141319000 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_141319000();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_141319000()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_141319000

// @f4 0x141319020
namespace f4m_141319020 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_141319020();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_141319020()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_141319020

// @f4 0x141319040
namespace f4m_141319040 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_141319040();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_141319040()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_141319040

// @f4 0x141319060
namespace f4m_141319060 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_141319060();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_141319060()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_141319060

// @f4 0x141319080
namespace f4m_141319080 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_141319080();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_141319080()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_141319080

// @f4 0x141319130
namespace f4m_141319130 {
struct HeadPart
{
    uint64_t data;
};

struct BodyPart
{
    uint64_t data;
};

struct Composite;

void FUN_1412d07d0(Composite* target, const Composite* source);
void FUN_1413191d0(BodyPart* target, const BodyPart* source);

// Three-part value copied part by part.
struct Composite
{
    HeadPart head;    // 0x00
    BodyPart body;    // 0x08
    uint64_t extra;   // 0x10

    Composite& FUN_141319130(const Composite& other);
};

// Copy assignment: copies the head and body through their own copy routines, then the trailing word.
Composite& Composite::FUN_141319130(const Composite& other)
{
    FUN_1412d07d0(this, &other);
    FUN_1413191d0(&body, &other.body);
    extra = other.extra;
    return *this;
}
}   // namespace f4m_141319130

// @f4 0x141319170
namespace f4m_141319170 {
extern "C" void FUN_141b41ed0(void* self);
extern "C" void FUN_141319270(void* self, void* other);

extern "C" void* FUN_141319170(void* self, void* other)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(self);
    uint8_t* src = reinterpret_cast<uint8_t*>(other);
    FUN_141b41ed0(self);
    FUN_141319270(dst + 8, src + 8);
    *reinterpret_cast<uint64_t*>(dst + 0x10) = *reinterpret_cast<uint64_t*>(src + 0x10);
    return self;
}
}   // namespace f4m_141319170

// @f4 0x1413191d0
namespace f4m_1413191d0 {
// FUN_1413191d0: assignment of a shared map handle. Takes a reference to the new block and
// drops the old one; the last reference clears the old block's map and returns the block to
// the pool.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

struct SharedMapData
{
    unsigned char pad00[0x28];
};

typedef void (*EntryVisitor)(void* a_entry, void* a_key);

void FUN_14131a7d0(void* a_entry, void* a_key);
void FUN_141317470(SharedMapData* a_map, EntryVisitor a_visitor, bool a_release);

struct SharedMapBlock
{
    volatile long refCount;
    unsigned int pad04;
    void* unk08;
    SharedMapData map;
};

struct SharedMapHandle
{
    SharedMapHandle& FUN_1413191d0(const SharedMapHandle& a_rhs);

    SharedMapBlock* block;
};

SharedMapHandle& SharedMapHandle::FUN_1413191d0(const SharedMapHandle& a_rhs)
{
    SharedMapBlock* newBlock = a_rhs.block;
    SharedMapBlock* oldBlock = block;
    if (newBlock != oldBlock) {
        if (newBlock) {
            _InterlockedIncrement(&newBlock->refCount);
        }
        block = newBlock;
        if (oldBlock && _InterlockedDecrement(&oldBlock->refCount) == 0) {
            FUN_141317470(&oldBlock->map, FUN_14131a7d0, true);
            if (DAT_1438cce00.state != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, oldBlock, 0);
        }
    }
    return *this;
}
}   // namespace f4m_1413191d0

// @f4 0x141319270
namespace f4m_141319270 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t FUN_1413033a0;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void FUN_1412f9a60(void* payload, void* info, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** FUN_141319270(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_1412f9a60(previous->payload, &FUN_1413033a0, true);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_141319270

// @f4 0x141319510
namespace f4m_141319510 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141318cf0(void*, int);

void* FUN_141319510(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141318cf0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141319510

// @f4 0x141319570
namespace f4m_141319570 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141318db0(void*, int);

void* FUN_141319570(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141318db0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141319570

// @f4 0x1413195d0
namespace f4m_1413195d0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1413195d0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1413195d0* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl1413195d0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1413195d0* CachedErrorMessageImpl1413195d0::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413195d0

// @f4 0x141319640
namespace f4m_141319640 {
struct MemoryManager;
struct CachedErrorMessage;

struct InternedString
{
    const char* text;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b41e60(InternedString* text);
void FUN_14270a140(CachedErrorMessage* message);

struct CachedErrorMessage
{
    const void* vtable;
    const void* formatterContext;
    InternedString cachedText;

    CachedErrorMessage* FUN_141319640(uint32_t flags);
};

CachedErrorMessage* CachedErrorMessage::FUN_141319640(uint32_t flags)
{
    FUN_141b41e60(&cachedText);
    FUN_14270a140(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141319640

// @f4 0x1413196b0
namespace f4m_1413196b0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1413196b0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1413196b0* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl1413196b0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1413196b0* CachedErrorMessageImpl1413196b0::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413196b0

// @f4 0x141319720
namespace f4m_141319720 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141319720 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141319720* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl141319720* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141319720* CachedErrorMessageImpl141319720::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141319720

// @f4 0x141319790
namespace f4m_141319790 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141319790 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141319790* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl141319790* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141319790* CachedErrorMessageImpl141319790::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141319790

// @f4 0x141319800
namespace f4m_141319800 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141319800 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141319800* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl141319800* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141319800* CachedErrorMessageImpl141319800::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141319800

// @f4 0x141319870
namespace f4m_141319870 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141319870(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141319870

// @f4 0x1413198c0
namespace f4m_1413198c0 {
struct MemoryManager;
struct ScriptType;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* object, bool aligned);
void FUN_142718050(ScriptType* function);

struct ScriptType
{
    ScriptType* FUN_1413198c0(uint32_t deleteFlags);
};

ScriptType* ScriptType::FUN_1413198c0(uint32_t deleteFlags)
{
    FUN_142718050(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }

    return this;
}
}   // namespace f4m_1413198c0

// @f4 0x141319920
namespace f4m_141319920 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
    uint8_t pad18[0x10];
    unsigned char m28; // +0x28
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d8f520[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145adccc0;
void* FUN_141318c10(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_141319920(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d8f520;
    FUN_141318c10(&apArg1->m28, apArg2);
    if (apArg1->m10 != 0)
    {
        Object2* value2 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    DAT_145adccc0 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141319920

// @f4 0x1413199b0
namespace f4m_1413199b0 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14131a7d0(void* member);
void FUN_141317470(void* members, void (*destroy)(void*), bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

void* FUN_1413199b0(ManagedObject* object, uint32_t flags)
{
    FUN_141317470(object->members, FUN_14131a7d0, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1413199b0

// @f4 0x141319a20
namespace f4m_141319a20 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1413033a0(void* member);
void FUN_1412f9a60(void* members, void (*destroy)(void*), bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

void* FUN_141319a20(ManagedObject* object, uint32_t flags)
{
    FUN_1412f9a60(object->members, FUN_1413033a0, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141319a20

// @f4 0x141319ab0
namespace f4m_141319ab0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141319ab0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141319ab0

// @f4 0x141319b00
namespace f4m_141319b00 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141319b00(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141319b00

// @f4 0x141319c80
namespace f4m_141319c80 {
// Initializes a handle object that keeps two reference-counted resources alive.
struct ResourceHandle {
    void* first;   // offset 0
    void* second;  // offset 8
    void* third;   // offset 0x10
};

extern "C" void FUN_1426ed160(void* resource);

void FUN_141319c80(ResourceHandle* handle, void* value, void** first, void** second)
{
    if (!handle)
        return;
    handle->first = *first;
    if (*first)
        FUN_1426ed160(*first);
    handle->second = *second;
    if (*second)
        _InterlockedIncrement((long*)*second);
    handle->third = value;
}
}   // namespace f4m_141319c80

// @f4 0x141319ce0
namespace f4m_141319ce0 {
struct BSTSmartPointer_CustomEventTargets {
    void *pPtr;
};

struct BSTScatterTableEntry_CustomEventTargets {
    BSFixedString Key;
    BSTSmartPointer_CustomEventTargets Value;
    BSTScatterTableEntry_CustomEventTargets *pNext;
};

void __fastcall FUN_141b41d70(BSFixedString *dst, const BSFixedString *src);

void __fastcall FUN_141319ce0(
    BSTScatterTableEntry_CustomEventTargets *apEntry,
    BSTScatterTableEntry_CustomEventTargets *apNext,
    const BSFixedString *aKey,
    const BSTSmartPointer_CustomEventTargets *aValue)
{
    if (apEntry != nullptr) {
        FUN_141b41d70(&apEntry->Key, aKey);
        apEntry->Value.pPtr = aValue->pPtr;
        if (aValue->pPtr != nullptr) {
            _InterlockedIncrement((long *)aValue->pPtr);
        }
        apEntry->pNext = apNext;
    }
}
}   // namespace f4m_141319ce0

// @f4 0x141319d30
namespace f4m_141319d30 {
uint64_t FUN_1426f0fb0();
uint64_t FUN_1426f0960(uint64_t);

uint64_t FUN_141319d30(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    FUN_1426f0fb0();
    FUN_1426f0960(arg2);
    return arg1;
}
}   // namespace f4m_141319d30

// @f4 0x141319e40
namespace f4m_141319e40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141319e40(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141319e40

// @f4 0x141319e80
namespace f4m_141319e80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141319e80(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141319e80

// @f4 0x141319fd0
namespace f4m_141319fd0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_141319fd0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141319fd0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_141319fd0
