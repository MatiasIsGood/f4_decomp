// src/f4staging/f4blk_141330000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14133d0b0
namespace f4m_14133d0b0 {
extern char DAT_142d90b40;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_14133d0b0(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d90b40;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14133d0b0

// @f4 0x14133d0f0
namespace f4m_14133d0f0 {
extern char DAT_142d90b58;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_14133d0f0(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d90b58;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14133d0f0

// @f4 0x14133d130
namespace f4m_14133d130 {
extern char DAT_142d90b88;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_14133d130(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d90b88;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14133d130

// @f4 0x14133d170
namespace f4m_14133d170 {
extern char DAT_142d90b70;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_14133d170(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d90b70;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14133d170

// @f4 0x14133d3b0
namespace f4m_14133d3b0 {
// Detached reference-counted payload released by its owning handle.
struct RefPayload
{
    volatile long refCount; // +0x00
    int unk04;
    int unk08;
    int unk0C;
    int unk10; // +0x10: argument passed to the destroy helper
};

struct OwnerHandle
{
    void* unk00;
    RefPayload* payload; // +0x08
};

extern "C"
{
    void FUN_1412f9a60(void* object, void (*destroy)(), bool flag);
    void FUN_141b0f2e0(void* pool, void* object, bool flag);
    void FUN_141b0f450(void* pool, void* target);
    void FUN_141b41e60(void* owner);
    void FUN_1413033a0();
    extern int DAT_1438cce00;
    extern char DAT_1438cc980;
}

// FUN_14133d3b0: 110 bytes.
void FUN_14133d3b0(OwnerHandle* owner)
{
    RefPayload* payload = owner->payload;
    if (payload)
    {
        if (_InterlockedDecrement(&payload->refCount) == 0)
        {
            FUN_1412f9a60(&payload->unk10, &FUN_1413033a0, true);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, payload, false);
        }
    }
    FUN_141b41e60(owner);
}
}   // namespace f4m_14133d3b0

// @f4 0x14133d480
namespace f4m_14133d480 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1413033a0[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void FUN_1412f9a60(uint8_t* object, unsigned char* info, bool flag);
void FUN_141b0f450(MemoryManager* pool, int* state);
void FUN_141b0f2e0(MemoryManager* pool, void* object, int flags);

void FUN_14133d480(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    FUN_1412f9a60(&object->unknown010, DAT_1413033a0, true);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_14133d480

// @f4 0x14133d510
namespace f4m_14133d510 {
void FUN_141b41e60(void* object);
void FUN_14270a140(void* object);

// src: REASONED; Destroys the embedded member before the base.
void FUN_14133d510(void* object) {
    FUN_141b41e60(static_cast<unsigned char*>(object) + 0x10);
    FUN_14270a140(object);
}
}   // namespace f4m_14133d510

// @f4 0x14133d530
namespace f4m_14133d530 {
void FUN_141b41e60(void* object);
void FUN_14270a140(void* object);

// src: REASONED; Destroys the embedded member before the base.
void FUN_14133d530(void* object) {
    FUN_141b41e60(static_cast<unsigned char*>(object) + 0x10);
    FUN_14270a140(object);
}
}   // namespace f4m_14133d530

// @f4 0x14133d550
namespace f4m_14133d550 {
void FUN_141b41e60(void* object);
void FUN_14270a140(void* object);

// src: REASONED; Destroys the embedded member before the base.
void FUN_14133d550(void* object) {
    FUN_141b41e60(static_cast<unsigned char*>(object) + 0x10);
    FUN_14270a140(object);
}
}   // namespace f4m_14133d550

// @f4 0x14133d570
namespace f4m_14133d570 {
void FUN_141b41e60(void* object);
void FUN_14270a140(void* object);

// src: REASONED; Destroys the embedded member before the base.
void FUN_14133d570(void* object) {
    FUN_141b41e60(static_cast<unsigned char*>(object) + 0x10);
    FUN_14270a140(object);
}
}   // namespace f4m_14133d570

// @f4 0x14133d600
namespace f4m_14133d600 {
void FUN_14133d640(char*, char*);
void FUN_141b41ed0(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_14133d600(char* p0, char* p1)
{
    FUN_141b41ed0(p0);
    FUN_14133d640((p0 + 0x8), (p1 + 0x8));
    char* v3 = *reinterpret_cast<char**>((p1 + 0x10));
    *reinterpret_cast<char**>((p0 + 0x10)) = v3;
    return p0;
}
}   // namespace f4m_14133d600

// @f4 0x14133d640
namespace f4m_14133d640 {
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
SharedBlock** FUN_14133d640(SharedBlock** self, SharedBlock** source)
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
}   // namespace f4m_14133d640

// @f4 0x14133d6c0
namespace f4m_14133d6c0 {
struct MemoryManager;
struct ScriptValue;
struct ScriptValueArray
{
    ScriptValue* values;
    uint32_t capacity;
    uint32_t size;
};

struct SharedScriptValues
{
    long references;
    uint32_t flags;
    void* owner;
    ScriptValueArray elements;
};

struct ScriptValueHandle
{
    SharedScriptValues* values;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1413033a0(ScriptValue*);
void FUN_1412f9a60(ScriptValueArray* array, void (*destroy)(ScriptValue*), bool releaseStorage);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

ScriptValueHandle& FUN_14133d6c0(ScriptValueHandle& handle, SharedScriptValues* replacement)
{
    SharedScriptValues* old = handle.values;
    if (replacement != old)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->references);

        handle.values = replacement;
        if (old && !_InterlockedDecrement(&old->references))
        {
            FUN_1412f9a60(&old->elements, FUN_1413033a0, true);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, old, false);
        }
    }
    return handle;
}
}   // namespace f4m_14133d6c0

// @f4 0x14133d870
namespace f4m_14133d870 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class LooksMenuEvent;

// src: RTTI (BSTEventSink<LooksMenuEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_14133d870(unsigned int flags);
};

template <>
void* BSTEventSink<LooksMenuEvent>::FUN_14133d870(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14133d870

// @f4 0x14133d8c0
namespace f4m_14133d8c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class TutorialEvent;

// src: RTTI (BSTEventSink<TutorialEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_14133d8c0(unsigned int flags);
};

template <>
void* BSTEventSink<TutorialEvent>::FUN_14133d8c0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14133d8c0

// @f4 0x14133d910
namespace f4m_14133d910 {
struct ScriptRegistryEntry {
    void** dispatch;
    void* owner;
    void* registration;
    ScriptRegistryEntry* FUN_14133d910(unsigned int deleteFlags);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

extern void FUN_14133d3b0(ScriptRegistryEntry* entry);
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

ScriptRegistryEntry* ScriptRegistryEntry::FUN_14133d910(unsigned int deleteFlags)
{
    registration = nullptr;
    FUN_14133d3b0(this);
    if (deleteFlags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14133d910

// @f4 0x14133d970
namespace f4m_14133d970 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_4cddb4c3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_4cddb4c3* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_4cddb4c3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_4cddb4c3* CachedErrorMessageImpl_4cddb4c3::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_14133d970

// @f4 0x14133d9e0
namespace f4m_14133d9e0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_87334e7a {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_87334e7a* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_87334e7a* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_87334e7a* CachedErrorMessageImpl_87334e7a::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_14133d9e0

// @f4 0x14133da50
namespace f4m_14133da50 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_911f8ecd {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_911f8ecd* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_911f8ecd* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_911f8ecd* CachedErrorMessageImpl_911f8ecd::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_14133da50

// @f4 0x14133dac0
namespace f4m_14133dac0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_cf9010ab {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_cf9010ab* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_cf9010ab* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_cf9010ab* CachedErrorMessageImpl_cf9010ab::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_14133dac0

// @f4 0x14133db30
namespace f4m_14133db30 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142ca2068[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink14133db30 {
    const void* const* vftable;

    EventSink14133db30* FUN_14133db30(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14133db30* EventSink14133db30::FUN_14133db30(uint32_t flags)
{
    vftable = DAT_142ca2068;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14133db30

// @f4 0x14133db80
namespace f4m_14133db80 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142ca2068[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink14133db80 {
    const void* const* vftable;

    EventSink14133db80* FUN_14133db80(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14133db80* EventSink14133db80::FUN_14133db80(uint32_t flags)
{
    vftable = DAT_142ca2068;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14133db80

// @f4 0x14133dbd0
namespace f4m_14133dbd0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142ca2068[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink14133dbd0 {
    const void* const* vftable;

    EventSink14133dbd0* FUN_14133dbd0(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14133dbd0* EventSink14133dbd0::FUN_14133dbd0(uint32_t flags)
{
    vftable = DAT_142ca2068;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14133dbd0

// @f4 0x14133dc20
namespace f4m_14133dc20 {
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

void* FUN_14133dc20(ManagedObject* object, uint32_t flags)
{
    FUN_1412f9a60(object->members, FUN_1413033a0, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14133dc20

// @f4 0x14133dc90
namespace f4m_14133dc90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141336740(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14133dc90(void* apArg1, int apArg2)
{
    FUN_141336740(apArg1, apArg2);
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
}   // namespace f4m_14133dc90

// @f4 0x14133dd00
namespace f4m_14133dd00 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14133dd00(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14133dd00

// @f4 0x14133de00
namespace f4m_14133de00 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void FUN_141b41d70(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void FUN_14133de00(TargetObject* object, void* value, void* context, void** source)
{
    if (object == NULL)
        return;
    FUN_141b41d70(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    object->unknown010 = value;
}
}   // namespace f4m_14133de00

// @f4 0x14133de50
namespace f4m_14133de50 {
void FUN_141339590(void* apThis);

void* FUN_14133de50(void* apThis)
{
	FUN_141339590(apThis);
	return apThis;
}
}   // namespace f4m_14133de50

// @f4 0x14133de70
namespace f4m_14133de70 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14133de70(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14133de70

// @f4 0x14133df30
namespace f4m_14133df30 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_14133df30(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_14133df30

// @f4 0x14133df90
namespace f4m_14133df90 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_14133d640(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool FUN_14133df90(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        FUN_14133d640(destination, &found->value);
    return result;
}
}   // namespace f4m_14133df90
