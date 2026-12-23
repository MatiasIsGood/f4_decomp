// src/f4staging/f4blk_141320000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x14132d220
namespace f4m_14132d220 {
extern "C" long _InterlockedIncrement(volatile long* addend);

namespace BSScript { struct Object; }

namespace GameScript { namespace Internal {
// InventoryFilter ref-count word at offset zero. // src: PDB 1.10.155
struct InventoryFilter
{
    long refCount;
};
}}

// BSScript::Object::IncRef // src: PDB 1.10.155
void FUN_1426ed160(BSScript::Object* aObject);

// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object>,
// BSTSmartPointer<GameScript::Internal::InventoryFilter> > // src: PDB 1.10.155
struct ScatterTableKVStorage
{
    BSScript::Object* key;
    GameScript::Internal::InventoryFilter* value;
};

// BSTScatterTableDefaultKVStorage<...>::BSTScatterTableDefaultKVStorage // src: PDB 1.10.155
ScatterTableKVStorage* FUN_14132d220(ScatterTableKVStorage* thisPtr,
                                     BSScript::Object* const* aKey,
                                     GameScript::Internal::InventoryFilter* const* aValue)
{
    thisPtr->key = *aKey;
    if (*aKey != nullptr)
        FUN_1426ed160(*aKey);
    thisPtr->value = *aValue;
    if (*aValue != nullptr)
        _InterlockedIncrement(&(*aValue)->refCount);
    return thisPtr;
}
}   // namespace f4m_14132d220

// @f4 0x14132d270
namespace f4m_14132d270 {
void FUN_1426ed160(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_14132d270(char* arg0, char* arg1, char* arg2, char* arg3)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg2);
    if (value2 != 0) {
        FUN_1426ed160(value2);
    }
    char* value5 = *reinterpret_cast<char**>(arg3);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value5;
    char* value6 = *reinterpret_cast<char**>(arg3);
    if (value6 != 0) {
        long value7 = _InterlockedIncrement(reinterpret_cast<long*>(value6));
    }
    *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    return arg0;
}
}   // namespace f4m_14132d270

// @f4 0x14132d450
namespace f4m_14132d450 {
extern char DAT_142d901b8;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_14132d450(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d901b8;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14132d450

// @f4 0x14132d490
namespace f4m_14132d490 {
extern char DAT_142d90188;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_14132d490(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d90188;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14132d490

// @f4 0x14132d4d0
namespace f4m_14132d4d0 {
extern char DAT_142d901d0;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_14132d4d0(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d901d0;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14132d4d0

// @f4 0x14132d510
namespace f4m_14132d510 {
extern char DAT_142d901a0;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_14132d510(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d901a0;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14132d510

// @f4 0x14132d880
namespace f4m_14132d880 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_14132e9f0(TableEntry* entry, void** value);
void FUN_14132d950(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_14132d880(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_14132e9f0(entry, &entry->value);
                entry->next = NULL;
                FUN_14132d950(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_14132d880

// @f4 0x14132d950
namespace f4m_14132d950 {
// Releases the two references held by a small holder: a shared block at +08, then an object at +00.

// A reference-counted object; the class is not identified yet.
class Unknown14132d950Object;

int FUN_1426ed210(Unknown14132d950Object* object);
void FUN_1426ebfa0(Unknown14132d950Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// The payload of the shared block; the class is not identified yet.
struct Unknown14132d950Payload;
void FUN_1400ab2d0(Unknown14132d950Payload* payload);

// A shared block: a reference count followed by its payload at +10.
struct Unknown14132d950Shared
{
    long refCount;
    uint32_t unk04;
    uint64_t unk08;
};

struct Unknown14132d950Holder
{
    Unknown14132d950Object* object;
    Unknown14132d950Shared* shared;
};

void FUN_14132d950(Unknown14132d950Holder* holder)
{
    Unknown14132d950Shared* shared = holder->shared;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
        FUN_1400ab2d0(reinterpret_cast<Unknown14132d950Payload*>(shared + 1));
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(shared, false);
    }

    Unknown14132d950Object* object = holder->object;
    if (object && !FUN_1426ed210(object)) {
        FUN_1426ebfa0(object);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
}
}   // namespace f4m_14132d950

// @f4 0x14132da60
namespace f4m_14132da60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_1400ab2d0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14132da60(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_1400ab2d0((value1 + 0x10));
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_14132da60

// @f4 0x14132db10
namespace f4m_14132db10 {
void FUN_141b41e60(void* object);
void FUN_14270a140(void* object);

// src: REASONED; Destroys the embedded member before the base.
void FUN_14132db10(void* object) {
    FUN_141b41e60(static_cast<unsigned char*>(object) + 0x10);
    FUN_14270a140(object);
}
}   // namespace f4m_14132db10

// @f4 0x14132db30
namespace f4m_14132db30 {
void FUN_141b41e60(void* object);
void FUN_14270a140(void* object);

// src: REASONED; Destroys the embedded member before the base.
void FUN_14132db30(void* object) {
    FUN_141b41e60(static_cast<unsigned char*>(object) + 0x10);
    FUN_14270a140(object);
}
}   // namespace f4m_14132db30

// @f4 0x14132db50
namespace f4m_14132db50 {
void FUN_141b41e60(void* object);
void FUN_14270a140(void* object);

// src: REASONED; Destroys the embedded member before the base.
void FUN_14132db50(void* object) {
    FUN_141b41e60(static_cast<unsigned char*>(object) + 0x10);
    FUN_14270a140(object);
}
}   // namespace f4m_14132db50

// @f4 0x14132db70
namespace f4m_14132db70 {
void FUN_141b41e60(void* object);
void FUN_14270a140(void* object);

// src: REASONED; Destroys the embedded member before the base.
void FUN_14132db70(void* object) {
    FUN_141b41e60(static_cast<unsigned char*>(object) + 0x10);
    FUN_14270a140(object);
}
}   // namespace f4m_14132db70

// @f4 0x14132dc30
namespace f4m_14132dc30 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct SharedPayload {
    void FUN_1400ab2d0();
};

struct SharedData {
    volatile long refCount;
    uint32_t pad04;
    uint64_t unk08;
    SharedPayload payload;
};

struct SharedPointer {
    SharedPointer& FUN_14132dc30(const SharedPointer& other);

    SharedData* data;
};

// Assigns other, releasing the old data.
SharedPointer& SharedPointer::FUN_14132dc30(const SharedPointer& other) {
    SharedData* incoming = other.data;
    SharedData* old = data;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        data = incoming;
        if (old && !_InterlockedDecrement(&old->refCount)) {
            old->payload.FUN_1400ab2d0();
            GetMemoryManager()->Deallocate(old, false);
        }
    }
    return *this;
}
}   // namespace f4m_14132dc30

// @f4 0x14132dd70
namespace f4m_14132dd70 {
class BSStorage;

namespace GameScript {
    bool WriteFormIDToSave(BSStorage& storage, uint32_t formId);
}

struct SaveContext {
    bool* ok;
    BSStorage* storage;
};

struct SaveFunctor {
    SaveContext* ctx;
};

extern "C" uint32_t FUN_14132dd70(SaveFunctor* self, const uint32_t* formId) {
    SaveContext* ctx = self->ctx;
    *ctx->ok = *ctx->ok && GameScript::WriteFormIDToSave(*ctx->storage, *formId);
    return *ctx->ok ? 1 : 0;
}
}   // namespace f4m_14132dd70

// @f4 0x14132ddc4
namespace f4m_14132ddc4 {
namespace GameScript {

struct InventoryEventHandlerPrimaryBase_14132ddc4 {
    virtual ~InventoryEventHandlerPrimaryBase_14132ddc4();
};

struct InventoryEventHandlerSecondaryBase_14132ddc4 {
    virtual ~InventoryEventHandlerSecondaryBase_14132ddc4();
};

class InventoryEventHandler : public InventoryEventHandlerPrimaryBase_14132ddc4, public InventoryEventHandlerSecondaryBase_14132ddc4 {
public:
    // src: RTTI 0x14132ddc4
    virtual ~InventoryEventHandler();
};

} // namespace GameScript

template <class T>
void InstantiateVtable_14132ddc4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14132ddc4<GameScript::InventoryEventHandler>();
}   // namespace f4m_14132ddc4

// @f4 0x14132ddd0
namespace f4m_14132ddd0 {
namespace GameScript {

struct InventoryEventHandlerPrimaryBase_14132ddd0 {
    virtual ~InventoryEventHandlerPrimaryBase_14132ddd0();
    char pad[0x8];
};

struct InventoryEventHandlerSecondaryBase_14132ddd0 {
    virtual ~InventoryEventHandlerSecondaryBase_14132ddd0();
};

class InventoryEventHandler : public InventoryEventHandlerPrimaryBase_14132ddd0, public InventoryEventHandlerSecondaryBase_14132ddd0 {
public:
    // src: RTTI 0x14132ddd0
    virtual ~InventoryEventHandler();
};

} // namespace GameScript

template <class T>
void InstantiateVtable_14132ddd0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14132ddd0<GameScript::InventoryEventHandler>();
}   // namespace f4m_14132ddd0

// @f4 0x14132dddc
namespace f4m_14132dddc {
namespace GameScript {

struct InventoryEventHandlerPrimaryBase_14132dddc {
    virtual ~InventoryEventHandlerPrimaryBase_14132dddc();
    char pad[0x10];
};

struct InventoryEventHandlerSecondaryBase_14132dddc {
    virtual ~InventoryEventHandlerSecondaryBase_14132dddc();
};

class InventoryEventHandler : public InventoryEventHandlerPrimaryBase_14132dddc, public InventoryEventHandlerSecondaryBase_14132dddc {
public:
    // src: RTTI 0x14132dddc
    virtual ~InventoryEventHandler();
};

} // namespace GameScript

template <class T>
void InstantiateVtable_14132dddc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14132dddc<GameScript::InventoryEventHandler>();
}   // namespace f4m_14132dddc

// @f4 0x14132ddf0
namespace f4m_14132ddf0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct HolotapeChatterEvent;

// src: RTTI (BSTEventSink<HolotapeChatterEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_14132ddf0(unsigned int flags);
};

template <>
void* BSTEventSink<HolotapeChatterEvent>::FUN_14132ddf0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14132ddf0

// @f4 0x14132de40
namespace f4m_14132de40 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct HolotapePlayEvent;

// src: RTTI (BSTEventSink<HolotapePlayEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_14132de40(unsigned int flags);
};

template <>
void* BSTEventSink<HolotapePlayEvent>::FUN_14132de40(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14132de40

// @f4 0x14132de90
namespace f4m_14132de90 {
struct TESEquipEvent;
struct MemoryManager;

template<class Event>
struct BSTEventSink {
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event*, void*);
};

extern "C" {
    extern int32_t DAT_1438cce00;
    extern MemoryManager DAT_1438cc980;
    void FUN_141b0f450(MemoryManager*, int32_t*);
    void FUN_141b0f2e0(MemoryManager*, void*, bool);
}

typedef BSTEventSink<TESEquipEvent> EquipEventSink;

EquipEventSink* FUN_14132de90(EquipEventSink* sink, unsigned flags)
{
    sink->EquipEventSink::~EquipEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, sink, false);
    }
    return sink;
}
}   // namespace f4m_14132de90

// @f4 0x14132dee0
namespace f4m_14132dee0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14132d950(void*, int);

void* FUN_14132dee0(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_14132d950(apArg1, apArg2);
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
}   // namespace f4m_14132dee0

// @f4 0x14132df40
namespace f4m_14132df40 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl14132df40 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl14132df40* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl14132df40* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl14132df40* CachedErrorMessageImpl14132df40::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_14132df40

// @f4 0x14132dfb0
namespace f4m_14132dfb0 {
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

    CachedErrorMessage* FUN_14132dfb0(uint32_t destructionFlags);
};

CachedErrorMessage* CachedErrorMessage::FUN_14132dfb0(uint32_t destructionFlags)
{
    FUN_141b41e60(&cachedText);
    FUN_14270a140(this);
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14132dfb0
