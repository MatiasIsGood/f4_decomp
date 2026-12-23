// src/f4staging/f4blk_141350000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141350010
namespace f4m_141350010 {
// FUN_141350010: assigns one counted pointer to another: the new object gains a reference first; when the old one loses
// its last reference it is deleted (its destructor destroys its member at +8 with FUN_14134f6d0; the memory goes back
// to the heap). The pointer and the object are private stand-ins (the count at +0); MemoryManager::Deallocate is bound
// by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct ObjectMember
{
    uint8_t unknown000[0x8];
};

void FUN_14134f6d0(ObjectMember* member);   // the member's destructor

struct CountedObject
{
    ~CountedObject() { FUN_14134f6d0(&member); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long refCount;
    uint8_t unknown004[0x4];
    ObjectMember member;
};

class CountedPointer
{
public:
    CountedPointer& FUN_141350010(const CountedPointer& other);

    CountedObject* _ptr;
};

CountedPointer& CountedPointer::FUN_141350010(const CountedPointer& other)
{
    CountedObject* ptr = other._ptr;
    CountedObject* old = _ptr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
        _ptr = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace f4m_141350010

// @f4 0x141350090
namespace f4m_141350090 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// The value held by a shared block, torn down by FUN_14134f6d0.
struct SharedValue350090
{
	void* unk00;  // 00
};

void FUN_14134f6d0(SharedValue350090* a_value);

// A shared block from the memory manager: its reference count first, the value at +8.
struct SharedBlock350090
{
	volatile long       m_refCount;  // 00
	uint32_t            unk04;       // 04
	SharedValue350090   m_value;     // 08
};

// A counted pointer to a shared block.
struct SharedPtr350090
{
	SharedBlock350090* m_block;  // 00

	SharedPtr350090* FUN_141350090(SharedBlock350090* a_block);
};

// Assignment: takes a reference to the new block, then drops the old one; the last reference tears the value down
// and gives the block back to the memory manager (set up first if needed). Returns this.
SharedPtr350090* SharedPtr350090::FUN_141350090(SharedBlock350090* a_block)
{
	SharedBlock350090* old = m_block;
	if (a_block != old) {
		if (a_block) {
			_InterlockedIncrement(&a_block->m_refCount);
		}
		m_block = a_block;
		if (old && _InterlockedDecrement(&old->m_refCount) == 0) {
			FUN_14134f6d0(&old->m_value);
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			DAT_1438cc980.Deallocate(old, false);
		}
	}
	return this;
}
}   // namespace f4m_141350090

// @f4 0x141350120
namespace f4m_141350120 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

struct SharedList {
    uint64_t unk00;
};

struct SharedName {
    uint64_t unk00;
};

void FUN_14134f750(SharedList* list);
void FUN_1401249a0(SharedName* name);

// A counted block with its count at the start.
struct SharedBlock {
    volatile long refCount;
    uint32_t unk04;
    SharedList list;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    SharedName name;
};

// A counted pointer to a SharedBlock that frees the block on the last release.
struct SharedBlockPointer {
    SharedBlockPointer& FUN_141350120(const SharedBlockPointer& other);

    SharedBlock* block;
};

SharedBlockPointer& SharedBlockPointer::FUN_141350120(const SharedBlockPointer& other) {
    SharedBlock* incoming = other.block;
    SharedBlock* old = block;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        block = incoming;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            FUN_1401249a0(&old->name);
            FUN_14134f750(&old->list);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(old, false);
        }
    }
    return *this;
}
}   // namespace f4m_141350120

// @f4 0x1413501a0
namespace f4m_1413501a0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// Stand-ins for the shared object's members; their destructors are FUN_14134f750 and FUN_1401249a0.
class Members_FUN_14134f750
{
public:
    ~Members_FUN_14134f750() throw();

    void* data[4];
};

class Name_FUN_1401249a0
{
public:
    ~Name_FUN_1401249a0() throw();

    void* data;
};

class Shared_1413501a0
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    volatile long refCount;           // 0x00
    uint32_t pad04;
    Members_FUN_14134f750 members;    // 0x08
    Name_FUN_1401249a0 name;          // 0x28
};

struct SharedPtr_1413501a0
{
    SharedPtr_1413501a0& FUN_1413501a0(Shared_1413501a0* object);

    Shared_1413501a0* pointer;
};

// Smart-pointer assignment: takes a reference to the new object and releases the old one.
SharedPtr_1413501a0& SharedPtr_1413501a0::FUN_1413501a0(Shared_1413501a0* object)
{
    Shared_1413501a0* old = pointer;
    if (object != old)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
        pointer = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace f4m_1413501a0

// @f4 0x141350240
namespace f4m_141350240 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t FUN_141352550;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void FUN_14134e1b0(void* payload, void* info, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** FUN_141350240(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_14134e1b0(previous->payload, &FUN_141352550, true);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_141350240

// @f4 0x1413502c0
namespace f4m_1413502c0 {
// FUN_1413502c0: assigns a raw pointer to a counted pointer: the new object gains a reference first; when the old one
// loses its last reference it is deleted (its destructor empties its table, handing each entry to FUN_141352550 and
// releasing the entry block; the memory goes back to the heap). The pointer, the object and its table are private
// stand-ins (the count at +0); MemoryManager::Deallocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

typedef void (*EntryCallback)(void* key, void* value);

void FUN_141352550(void* key, void* value);   // destroys one entry

struct EntryTable
{
    void FUN_14134e1b0(EntryCallback callback, bool release);   // empties the table

    uint8_t unknown000[0x8];
};

struct CountedObject
{
    ~CountedObject() { table.FUN_14134e1b0(FUN_141352550, true); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long refCount;
    uint8_t unknown004[0xc];
    EntryTable table;
};

class CountedPointer
{
public:
    CountedPointer& FUN_1413502c0(CountedObject* ptr);

    CountedObject* _ptr;
};

CountedPointer& CountedPointer::FUN_1413502c0(CountedObject* ptr)
{
    CountedObject* old = _ptr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
        _ptr = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace f4m_1413502c0

// @f4 0x141350360
namespace f4m_141350360 {
// FUN_141350360: assigns one counted pointer to another: the new object gains a reference first; when the old one loses
// its last reference it is deleted (its destructor destroys its member at +8 with FUN_14134f6d0; the memory goes back
// to the heap). The pointer and the object are private stand-ins (the count at +0); MemoryManager::Deallocate is bound
// by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct ObjectMember
{
    uint8_t unknown000[0x8];
};

void FUN_14134f6d0(ObjectMember* member);   // the member's destructor

struct CountedObject
{
    ~CountedObject() { FUN_14134f6d0(&member); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long refCount;
    uint8_t unknown004[0x4];
    ObjectMember member;
};

class CountedPointer
{
public:
    CountedPointer& FUN_141350360(const CountedPointer& other);

    CountedObject* _ptr;
};

CountedPointer& CountedPointer::FUN_141350360(const CountedPointer& other)
{
    CountedObject* ptr = other._ptr;
    CountedObject* old = _ptr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
        _ptr = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace f4m_141350360

// @f4 0x1413503e0
namespace f4m_1413503e0 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// The value held by a shared block, torn down by FUN_14134f6d0.
struct SharedValue3503e0
{
	void* unk00;  // 00
};

void FUN_14134f6d0(SharedValue3503e0* a_value);

// A shared block from the memory manager: its reference count first, the value at +8.
struct SharedBlock3503e0
{
	volatile long       m_refCount;  // 00
	uint32_t            unk04;       // 04
	SharedValue3503e0   m_value;     // 08
};

// A counted pointer to a shared block.
struct SharedPtr3503e0
{
	SharedBlock3503e0* m_block;  // 00

	SharedPtr3503e0* FUN_1413503e0(SharedBlock3503e0* a_block);
};

// Assignment: takes a reference to the new block, then drops the old one; the last reference tears the value down
// and gives the block back to the memory manager (set up first if needed). Returns this.
SharedPtr3503e0* SharedPtr3503e0::FUN_1413503e0(SharedBlock3503e0* a_block)
{
	SharedBlock3503e0* old = m_block;
	if (a_block != old) {
		if (a_block) {
			_InterlockedIncrement(&a_block->m_refCount);
		}
		m_block = a_block;
		if (old && _InterlockedDecrement(&old->m_refCount) == 0) {
			FUN_14134f6d0(&old->m_value);
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			DAT_1438cc980.Deallocate(old, false);
		}
	}
	return this;
}
}   // namespace f4m_1413503e0

// @f4 0x141350a10
namespace f4m_141350a10 {
namespace BSStorageDefs
{
enum ErrorCode
{
    kSuccess = 0
};

// src: PC_PDB_2019 (BSStorageDefs::StreamBuffer)
struct StreamBuffer
{
    char* pStart;
    char* pEnd;
    char* pCurrent;
};
} // namespace BSStorageDefs

// src: PC_PDB_2019 (BSStorage)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const void* apData);

    template <class T> BSStorageDefs::ErrorCode Write(T aValue)
    {
        if (UseStreamBuffer && upStreamBuffer)
        {
            BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult != BSStorageDefs::kSuccess)
                return eResult;
            BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
            const T kValue = aValue;
            *reinterpret_cast<T*>(pBuffer->pCurrent) = kValue;
            pBuffer->pCurrent += sizeof(T);
            return BSStorageDefs::kSuccess;
        }
        return Write(sizeof(T), &aValue);
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiNumBytes);

public:
    void* pUnknown08;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
} // namespace BSContainer

namespace GameScript
{
// Saves each completed quest stage.  src: PC_PDB_2019 (`anonymous namespace'::SaveItemsDoneFunctor)
struct SaveItemsDoneFunctor
{
    BSContainer::ForEachResult operator()(unsigned int auiStageID, bool abDoneFlag);

    bool bSuccess;
    BSStorage* pStorage;
};

// src: PC_PDB_2019 0x141350a10
BSContainer::ForEachResult SaveItemsDoneFunctor::operator()(unsigned int auiStageID, bool abDoneFlag)
{
    bSuccess = bSuccess && pStorage->Write(auiStageID) == BSStorageDefs::kSuccess;
    bSuccess = bSuccess && pStorage->Write(abDoneFlag != false) == BSStorageDefs::kSuccess;
    return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
} // namespace GameScript
}   // namespace f4m_141350a10

// @f4 0x141350b10
namespace f4m_141350b10 {
void FUN_141372be0(char*, char*);
extern char* DAT_1458d3308;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141350b10(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        char* value2 = *reinterpret_cast<char**>(value1);
        char* result3 = (*reinterpret_cast<char* (***)(char*, uint32_t, char*)>(value1))[7](value1, 0xA0, arg1);
        char* value4 = DAT_1458d3308;
        FUN_141372be0(value4, result3);
    }
    return 1;
}
}   // namespace f4m_141350b10

// @f4 0x141350b50
namespace f4m_141350b50 {
bool FUN_14134b5e0(void* argument, void* item);

struct Condition {
    uint32_t FUN_141350b50(void* argument);

    bool enabled;
    void* item;
};

// Re-evaluates the condition: it stays enabled only while it already was and the probe of its item still holds.
// Returns the new state as an integer.
uint32_t Condition::FUN_141350b50(void* argument)
{
    enabled = enabled && FUN_14134b5e0(argument, item);
    return enabled != false;
}
}   // namespace f4m_141350b50

// @f4 0x141350bb0
namespace f4m_141350bb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESQuestStartStopEvent;

// src: RTTI (BSTEventSink<TESQuestStartStopEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_141350bb0(unsigned int flags);
};

template <>
void* BSTEventSink<TESQuestStartStopEvent>::FUN_141350bb0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141350bb0

// @f4 0x141350c00
namespace f4m_141350c00 {
class MemoryManager;

struct SharedValueArray141350c00 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

struct SharedValueArrayControl141350c00 {
    volatile long referenceCount;
    SharedValueArray141350c00 array;
};

struct SharedValueArrayOwner141350c00 {
    void* unknown00;
    SharedValueArrayControl141350c00* control;
    void* value;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_14134f6d0(SharedValueArray141350c00* array);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from releasing the shared array before optionally freeing its owner.
SharedValueArrayOwner141350c00* DestroySharedValueArrayOwner_141350c00(SharedValueArrayOwner141350c00* owner, uint32_t flags)
{
    SharedValueArrayControl141350c00* control = owner->control;
    owner->value = nullptr;
    if (control && _InterlockedDecrement(&control->referenceCount) == 0) {
        FUN_14134f6d0(&control->array);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, control, false);
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, owner, false);
    }
    return owner;
}
}   // namespace f4m_141350c00

// @f4 0x141350cb0
namespace f4m_141350cb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14134fb90(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141350cb0(void* apArg1, int apArg2)
{
    FUN_14134fb90(apArg1, apArg2);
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
}   // namespace f4m_141350cb0

// @f4 0x141350d10
namespace f4m_141350d10 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct ValueHandle
{
    void FUN_14134fc00();
    ValueHandle* FUN_141350d10(uint32_t flags);
};

ValueHandle* ValueHandle::FUN_141350d10(uint32_t flags)
{
    FUN_14134fc00();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141350d10

// @f4 0x141350d70
namespace f4m_141350d70 {
class MemoryManager;

struct SharedValueArray141350d70 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

struct SharedValueArrayControl141350d70 {
    volatile long referenceCount;
    SharedValueArray141350d70 array;
};

struct SharedValueArrayOwner141350d70 {
    void* unknown00;
    SharedValueArrayControl141350d70* control;
    void* value;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_14134f6d0(SharedValueArray141350d70* array);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from releasing the shared array before optionally freeing its owner.
SharedValueArrayOwner141350d70* DestroySharedValueArrayOwner_141350d70(SharedValueArrayOwner141350d70* owner, uint32_t flags)
{
    SharedValueArrayControl141350d70* control = owner->control;
    owner->value = nullptr;
    if (control && _InterlockedDecrement(&control->referenceCount) == 0) {
        FUN_14134f6d0(&control->array);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, control, false);
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, owner, false);
    }
    return owner;
}
}   // namespace f4m_141350d70

// @f4 0x141350e20
namespace f4m_141350e20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141349820(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141350e20(void* apArg1, int apArg2)
{
    FUN_141349820(apArg1, apArg2);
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
}   // namespace f4m_141350e20

// @f4 0x141350e80
namespace f4m_141350e80 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_14037c8b0 {
    void** vtable;
    volatile long refCount;
};

struct Cls_14037c8b0 {
    uint8_t unk00[0x10];
    RefCounted_14037c8b0* ref;
};

extern "C" Cls_14037c8b0* FUN_141350e80(Cls_14037c8b0* self, uint32_t flags)
{
    RefCounted_14037c8b0* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->vtable[0];
            reinterpret_cast<void(*)(RefCounted_14037c8b0*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141350e80

// @f4 0x141350ef0
namespace f4m_141350ef0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" void FUN_141b0f450(void* buffer, unsigned* fence);   // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void FUN_141b0f2e0(void* buffer, void* object, bool release); // MemoryManager::Deallocate  // src: PDB 1.10.155

// Reference-counted script VM a suspended script keeps alive.  src: PDB 1.10.155
struct ScriptVMHandle
{
    virtual void Release(int releaseKind) = 0;  // vtable slot 0
    volatile long refCount;                     // offset 8
};

// GameScript::SuspendedScript: stack id and the smart pointer to its VM.  src: PDB 1.10.155
struct SuspendedScript
{
    uint32_t uiStackID;      // offset 0
    ScriptVMHandle* pVM;     // offset 8
};

// GameScript::SuspendedScript::`scalar deleting destructor'  // src: PDB 1.10.155
SuspendedScript* FUN_141350ef0(SuspendedScript* self, int flags)
{
    ScriptVMHandle* vm = self->pVM;
    if (vm && _InterlockedDecrement(&vm->refCount) == 0)
        vm->Release(1);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141350ef0

// @f4 0x141350f60
namespace f4m_141350f60 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* heap, int* state);
void FUN_141b0f2e0(HeapManager* heap, void* block, bool aligned);

struct Member08
{
    void FUN_14134f6d0();
};

struct Owner
{
    uint64_t unk00;
    Member08 member;

    Owner* FUN_141350f60(uint32_t flags);
};

// Scalar deleting destructor: destroys the member at +0x08, then frees the object when bit 0 is set.
Owner* Owner::FUN_141350f60(uint32_t flags)
{
    member.FUN_14134f6d0();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141350f60

// @f4 0x141350fc0
namespace f4m_141350fc0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x20];
};

struct Member28
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	Member28 k28;
};
void FUN_1401249a0(void* apThis);
void FUN_14134f750(void* apThis);

Object* FUN_141350fc0(Object* apThis, unsigned int auiFlags)
{
	FUN_1401249a0(&apThis->k28);
	FUN_14134f750(&apThis->k8);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141350fc0
