// src/f4staging/f4blk_141350000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x141351030
namespace f4m_141351030 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141352550(void* member);
void FUN_14134e1b0(void* members, void (*destroy)(void*), bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

void* FUN_141351030(ManagedObject* object, uint32_t flags)
{
    FUN_14134e1b0(object->members, FUN_141352550, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141351030

// @f4 0x1413510a0
namespace f4m_1413510a0 {
struct MemoryManager;
struct ScriptEntry;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

struct ScriptEntryArray
{
    ScriptEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
};

void FUN_14134f6d0(ScriptEntryArray* entries);

struct ScriptEntryOwner
{
    const void* dispatch;
    ScriptEntryArray entries;

    ScriptEntryOwner* FUN_1413510a0(uint32_t deleteFlags);
};

ScriptEntryOwner* ScriptEntryOwner::FUN_1413510a0(uint32_t deleteFlags)
{
    FUN_14134f6d0(&entries);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1413510a0

// @f4 0x141351140
namespace f4m_141351140 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_10;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned char u0;
	char pad01[0x3];
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x4];
	Type3_10* p10;
};

struct Elem2_0
{
	unsigned char u0;
	char pad01[0x3];
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x4];
	Type3_10* p10;
};

struct Type3_10
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int FUN_141351140(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x18);
	unsigned int v1 = (unsigned int)r0;
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)(v1)];
	if (v2)
	{
	v2->u0 = (unsigned char)apArg1->u0;
	v2->u4 = apArg1->u4;
	v2->u8 = apArg1->u8;
	v2->p10 = apArg1->p10;
	Type3_10* v3 = (Type3_10*)apArg1->p10;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	}
	return v1;
}
}   // namespace f4m_141351140

// @f4 0x1413511c0
namespace f4m_1413511c0 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_10;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned char u0;
	char pad01[0x3];
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x4];
	Type3_10* p10;
};

struct Elem2_0
{
	unsigned char u0;
	char pad01[0x3];
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x4];
	Type3_10* p10;
};

struct Type3_10
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int FUN_1413511c0(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x18);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = (unsigned char)apArg1->u0;
	v2->u4 = apArg1->u4;
	v2->u8 = apArg1->u8;
	v2->p10 = apArg1->p10;
	Type3_10* v3 = (Type3_10*)apArg1->p10;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	}
	}
	return v1;
}
}   // namespace f4m_1413511c0

// @f4 0x141351250
namespace f4m_141351250 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_8;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Type3_8* p8;
};

struct Elem2_0
{
	unsigned int u0;
	char pad04[0x4];
	Type3_8* p8;
};

struct Type3_8
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int FUN_141351250(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = apArg1->u0;
	v1->p8 = apArg1->p8;
	Type3_8* v2 = (Type3_8*)apArg1->p8;
	if (v2)
	{
	_InterlockedIncrement(&v2->u8);
	}
	}
	return r0;
}
}   // namespace f4m_141351250

// @f4 0x1413512c0
namespace f4m_1413512c0 {
struct GameScript_Anonymous_namespace_ScriptWithStage;  // GameScript::`anonymous_namespace'::ScriptWithStage

// BSTArray<GameScript::`anonymous_namespace'::ScriptWithStage, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_ScriptWithStageArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GameScript_Anonymous_namespace_ScriptWithStageArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(GameScript::`anonymous_namespace'::ScriptWithStage) */);
}
}   // namespace f4m_1413512c0

// @f4 0x141351300
namespace f4m_141351300 {
struct GameScript_SuspendedScript;  // GameScript::SuspendedScript

// BSTArray<GameScript::SuspendedScript, BSTArrayHeapAllocator>
struct GameScript_SuspendedScriptArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GameScript_SuspendedScriptArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(GameScript::SuspendedScript) */);
}
}   // namespace f4m_141351300

// @f4 0x141351340
namespace f4m_141351340 {
// The virtual machine handle retains a reference while it is queued.  src: PDB 1.10.155
namespace BSScript
{
    struct IVirtualMachine
    {
        virtual void Release(int flags) = 0;
        long refCount;
    };
}

// One queued script: a completion flag, a stage, the stack id and the VM.  src: PDB 1.10.155
struct ScriptWithStage
{
    uint8_t flag;
    uint32_t reserved;
    uint32_t stackID;
    BSScript::IVirtualMachine* vm;
};

// The block an array grows: its allocator followed by the shared array base.  src: PDB 1.10.155
struct ArrayBlock
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

// Callback value passed to AddUninitialized; points back at the array.  src: PDB 1.10.155
struct ArrayFunctor
{
    const void* vftable;
    BSTArrayHeapAllocator* allocator;
};

// vftable of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>.  src: RTTI
extern const unsigned char DAT_142c4a948[];

namespace GameScript
{
    namespace QuestMgrInternal
    {
        struct WaitingOnProcessEventScripts // src: PC_PDB_2019 0x141351340
        {
            uint64_t refCountStorage;
            ArrayBlock kScripts;

            void AddWaitingScript(unsigned int auiStackID, BSScript::IVirtualMachine* apVM); // src: PC_PDB_2019 0x141351340
        };

        void WaitingOnProcessEventScripts::AddWaitingScript(unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
        {
            if (apVM)
                _InterlockedIncrement(&apVM->refCount);

            ArrayBlock* block = &kScripts;
            uint32_t iAllocSize = block->allocator.capacity;

            ArrayFunctor functor;
            functor.vftable = DAT_142c4a948;
            functor.allocator = &block->allocator;

            uint32_t index = block->array.AddUninitialized(
                reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), iAllocSize, 0x18);

            ScriptWithStage* entry = reinterpret_cast<ScriptWithStage*>(block->allocator.data) + index;
            if (entry)
            {
                entry->flag = 0;
                entry->reserved = 0;
                entry->stackID = auiStackID;
                entry->vm = apVM;

                if (apVM)
                    _InterlockedIncrement(&apVM->refCount);
            }

            if (apVM && _InterlockedDecrement(&apVM->refCount) == 0)
                apVM->Release(1);
        }
    }
}
}   // namespace f4m_141351340

// @f4 0x1413513e0
namespace f4m_1413513e0 {
// A reference-counted object (count at 0x08, deleting destructor first in the vtable).
class FUN_1413513e0_RefObject
{
public:
    virtual void DeleteThis(uint32_t flags) throw();
    volatile long refCount; // 0x08
};

// src: Gamebryo NiPointer
struct NiPointer_1413513e0
{
    NiPointer_1413513e0(FUN_1413513e0_RefObject* object) : object(object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    NiPointer_1413513e0(const NiPointer_1413513e0& other) : object(other.object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~NiPointer_1413513e0()
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    FUN_1413513e0_RefObject* object;
};

// An id with the object it names (16 bytes).
struct FUN_1413513e0_Entry
{
    FUN_1413513e0_Entry(uint32_t id, const NiPointer_1413513e0& object) throw() : id(id), object(object) {}
    uint32_t            id;     // 0x00
    NiPointer_1413513e0 object; // 0x08
};

// src: Bethesda's BSTArray of entries
class FUN_1413513e0_Array : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Add(uint32_t id, const NiPointer_1413513e0& object) throw()
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(FUN_1413513e0_Entry));
        new (&static_cast<FUN_1413513e0_Entry*>(data)[index]) FUN_1413513e0_Entry(id, object);
    }
};

// Reasoned: a list of objects by id (the array at 0x08).
struct FUN_1413513e0_Registry
{
    void FUN_1413513e0(uint32_t id, FUN_1413513e0_RefObject* object);

    uint64_t            unk00;
    FUN_1413513e0_Array entries; // 0x08
};

void FUN_1413513e0_Registry::FUN_1413513e0(uint32_t id, FUN_1413513e0_RefObject* object)
{
    NiPointer_1413513e0 held(object);
    entries.Add(id, held);
}
}   // namespace f4m_1413513e0

// @f4 0x141351470
namespace f4m_141351470 {
namespace BSScript {
class IVirtualMachine {
public:
    void** vtbl;              // +0
    volatile long refCount;   // +8
};
} // namespace BSScript

namespace GameScript {
namespace QuestMgrInternal {

namespace {
struct ScriptWithStage {
    bool        bSetStageOnStart;  // +0x00
    uint32_t    uiStageToSet;      // +0x04
    uint32_t    uiStackID;         // +0x08
    void*       pVM;               // +0x10
};
struct BSIntrusiveRefCounted {
    uint32_t owningThread;
    volatile uint32_t refCount;
};
}

class WaitingOnQuestStartScripts {
    BSIntrusiveRefCounted refCountBase;  // +0x00
public:
    void AddWaitingScript(bool abSetStageOnStart, unsigned int auiStageToSet,
                          unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

    BSTArrayHeapAllocator kScriptsAlloc;  // +0x08
    BSTArrayBase kScriptsBase;            // +0x18
};

} // namespace QuestMgrInternal
} // namespace GameScript

// src: PC_PDB_2019 0x141351470
void GameScript::QuestMgrInternal::WaitingOnQuestStartScripts::AddWaitingScript(
    bool abSetStageOnStart, unsigned int auiStageToSet,
    unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
{
    if (apVM) _InterlockedIncrement(&apVM->refCount);

    BSTArrayHeapAllocator* alloc = (BSTArrayHeapAllocator*)((char*)this + 8);
    BSTArrayBase* base = (BSTArrayBase*)((char*)alloc + 0x10);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(alloc);
    uint32_t index = base->AddUninitialized(functor, alloc->capacity, sizeof(ScriptWithStage));
    ScriptWithStage* item = (ScriptWithStage*)alloc->data + index;
    if (item) {
        item->bSetStageOnStart = abSetStageOnStart;
        item->uiStageToSet = auiStageToSet;
        item->uiStackID = auiStackID;
        item->pVM = apVM;
        if (apVM) _InterlockedIncrement(&apVM->refCount);
    }
    if (apVM) {
        BSScript::IVirtualMachine* p = apVM;
        if (_InterlockedDecrement(&p->refCount) == 0)
            ((void (*)(BSScript::IVirtualMachine*, int))p->vtbl[0])(p, 1);
    }
}
}   // namespace f4m_141351470

// @f4 0x141351530
namespace f4m_141351530 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141351530(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141351530

// @f4 0x141351580
namespace f4m_141351580 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141351580(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141351580

// @f4 0x1413515d0
namespace f4m_1413515d0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1413515d0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1413515d0

// @f4 0x141351620
namespace f4m_141351620 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141351620(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141351620

// @f4 0x1413517b0
namespace f4m_1413517b0 {
// src: reasoned name (BSTArray<T>::Clear(bool freeMemory) shape): releases the smart pointer (+0x10) of every 24-byte
// entry, optionally frees the block, and empties the array.

class SharedObject1413517b0
{
public:
    virtual ~SharedObject1413517b0();

    volatile long refCount;   // 08
};

template <class T>
struct SmartPtr1413517b0
{
    ~SmartPtr1413517b0()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    T* ptr;
};

struct Entry1413517b0
{
    void* unk00;                                     // 00
    void* unk08;                                     // 08
    SmartPtr1413517b0<SharedObject1413517b0> object; // 10
};

class EntryArray1413517b0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

void EntryArray1413517b0::Clear(bool freeMemory)
{
    Entry1413517b0* items = (Entry1413517b0*)data;
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items->~Entry1413517b0();
            ++items;
        }
        if (freeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1413517b0

// @f4 0x141351830
namespace f4m_141351830 {
// A reference-counted object whose first virtual slot releases it when the count
// reaches zero.  src: reasoned name from the lock-decrement / virtual-release pattern
struct RefCountedObject {
    virtual void release(int freeStorage) = 0;
    volatile long refCount;             // +0x08
};

// One managed element: the reference sits at offset 0x08 of a 16-byte element.
// src: reasoned name from the array stride and pointer offset
struct RefCountedElement {
    void* reserved;                     // +0x00
    RefCountedObject* object;           // +0x08
};

// A BSTArray-like container: allocator block at 0x00 and element count at 0x10.
// src: RTTI (BSTArrayHeapAllocator) and the layout used by its allocator
struct RefCountedArray : BSTArrayHeapAllocator {
    uint32_t count;                     // +0x10
};

void FUN_141351830(RefCountedArray* self, bool freeMemory)
{
    char* data = (char*)self->data;
    if (!data)
        return;

    uint32_t available = self->count;
    if (available) {
        size_t n = available;
        RefCountedElement* elem = (RefCountedElement*)data;
        do {
            RefCountedObject* object = elem->object;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
                object->release(1);
            ++elem;
        } while (--n);
    }

    if (freeMemory)
        self->Deallocate();
    self->count = 0;
}
}   // namespace f4m_141351830

// @f4 0x141351a00
namespace f4m_141351a00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141351a00(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141351a00

// @f4 0x141351a40
namespace f4m_141351a40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141351a40(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141351a40

// @f4 0x141351a80
namespace f4m_141351a80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141351a80(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141351a80

// @f4 0x141351ac0
namespace f4m_141351ac0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141351ac0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141351ac0

// @f4 0x141351b40
namespace f4m_141351b40 {
namespace GameScript {
namespace {
struct QuestScript {
    virtual ~QuestScript();
    long refCount;

};

struct ScriptWithStage {
    unsigned __int64 scriptHandle;
    unsigned stage;
    QuestScript* script;

    ~ScriptWithStage() {
        QuestScript* owned = script;
        if (owned && _InterlockedDecrement(&owned->refCount) == 0)
            delete owned;
    }
};
}
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

// src: PC_PDB_2019 0x141351b40
template <>
void BSTArray<GameScript::ScriptWithStage, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    GameScript::ScriptWithStage* item = static_cast<GameScript::ScriptWithStage*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~ScriptWithStage();
}
}   // namespace f4m_141351b40

// @f4 0x141351ba0
namespace f4m_141351ba0 {
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

struct Entry
{
    uint64_t key;
    RefCountedObject* object;
};

struct EntryArray
{
    Entry* data;
};

void FUN_141351ba0(EntryArray* array, uint32_t start, uint32_t count)
{
    Entry* entries = array->data + start;
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedObject* object = entries[i].object;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
}
}   // namespace f4m_141351ba0

// @f4 0x141351d20
namespace f4m_141351d20 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_141351d20(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141351d20(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_141351d20

// @f4 0x141351d80
namespace f4m_141351d80 {
// One entry of the hash map: key, value, chain link.
struct Entry141351d80 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry141351d80* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable141351d80 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry141351d80* sentinel;   // 10 (end of chain)

    Entry141351d80* FUN_141351d80(Entry141351d80* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry141351d80* ScatterTable141351d80::FUN_141351d80(Entry141351d80* entries, uint32_t hash, const uint32_t& key)
{
    Entry141351d80* result = NULL;
    if (entries != NULL)
    {
        Entry141351d80* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_141351d80

// @f4 0x141351de0
namespace f4m_141351de0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_141351de0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141351de0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_141351de0

// @f4 0x141351e40
namespace f4m_141351e40 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_141351e40(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141351e40(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_141351e40

// @f4 0x141351ea0
namespace f4m_141351ea0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);
extern void FUN_141350010(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool FUN_141351ea0(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        FUN_141350010(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_141351ea0

// @f4 0x141351f40
namespace f4m_141351f40 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);
extern void FUN_141350120(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool FUN_141351f40(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        FUN_141350120(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_141351f40

// @f4 0x141351fe0
namespace f4m_141351fe0 {
struct RegistryObject;
struct RegistryPointer
{
    RegistryObject* object;
};

struct RegistryEntry
{
    uint32_t id;
    RegistryPointer value;
    RegistryEntry* next;
};

struct Registry
{
    uint32_t resizePolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t firstFree;
    RegistryEntry* chainEnd;
    void* allocator;
    RegistryEntry* entries;
};

void FUN_141b107a0(uint32_t* hash, uint32_t id, uint32_t seed);
RegistryPointer* FUN_141350240(RegistryPointer* destination, const RegistryPointer* source);

inline RegistryEntry* FindEntry(const Registry* registry, const uint32_t& id, uint32_t hash)
{
    RegistryEntry* found = 0;
    if (registry->entries)
    {
        RegistryEntry* entry = registry->entries + (size_t(registry->capacity - 1) & size_t(hash));
        if (entry && entry->next)
        {
            do
            {
                if (entry->id == id)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry && entry != registry->chainEnd);
        }
    }
    return found;
}

bool FUN_141351fe0(const Registry* registry, const uint32_t& id, RegistryPointer* result)
{
    uint32_t hash;
    FUN_141b107a0(&hash, id, 0);
    const RegistryEntry* entry = FindEntry(registry, id, hash);
    const bool found = entry != 0;
    if (found)
    {
        FUN_141350240(result, &entry->value);
    }
    return found;
}
}   // namespace f4m_141351fe0
