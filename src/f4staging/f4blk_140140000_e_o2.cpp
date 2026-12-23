// src/f4staging/f4blk_140140000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BaseFormComponent.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14014e010
namespace f4m_14014e010 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14014e010(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14014e010

// @f4 0x14014e070
namespace f4m_14014e070 {
extern char DAT_142c58df8;

struct VtableObject {
    void* vtable;
};

void FUN_14015fd20(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_14014e070(VtableObject* object)
{
    FUN_14015fd20(object);
    object->vtable = &DAT_142c58df8;
    return object;
}
}   // namespace f4m_14014e070

// @f4 0x14014e0b0
namespace f4m_14014e0b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14014d570(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14014e0b0(void* object, uint32_t flags)
{
    FUN_14014d570(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14014e0b0

// @f4 0x14014e110
namespace f4m_14014e110 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14015fd60(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14014e110(void* object, uint32_t flags)
{
    FUN_14015fd60(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14014e110

// @f4 0x14014e170
namespace f4m_14014e170 {
class TESModelRDT;
class BGSModelMaterialSwap;

// src: RTTI and CommonLibF4, TESModel::GetAsModelMaterialSwap, slot 9.
extern "C" BGSModelMaterialSwap* FUN_14014e170(TESModelRDT*)
{
    return nullptr;
}
}   // namespace f4m_14014e170

// @f4 0x14014e180
namespace f4m_14014e180 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

int FUN_141b42170(void*);

void FUN_14014e180(Object* apArg1)
{
    FUN_141b42170(&apArg1->m10);
}
}   // namespace f4m_14014e180

// @f4 0x14014e190
namespace f4m_14014e190 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

int FUN_141b42170(void*);

void FUN_14014e190(Object* apArg1)
{
    FUN_141b42170(&apArg1->m8);
}
}   // namespace f4m_14014e190

// @f4 0x14014e1a0
namespace f4m_14014e1a0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14014e1a0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14014e1a0

// @f4 0x14014e1c0
namespace f4m_14014e1c0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14014e1c0(void **item);
};

bool HolderStub::FUN_14014e1c0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14014e1c0

// @f4 0x14014e200
namespace f4m_14014e200 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14014e200(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14014e200

// @f4 0x14014e210
namespace f4m_14014e210 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14014e210(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14014e210

// @f4 0x14014e260
namespace f4m_14014e260 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14014e260(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14014e260

// @f4 0x14014e2b0
namespace f4m_14014e2b0 {
struct MemoryManager;
struct OwnedRecord;

struct RecordHolder
{
    void* owner;
    void* context;
    OwnedRecord* record;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14007e940(OwnedRecord* record);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

void FUN_14014e2b0(RecordHolder* holder)
{
    OwnedRecord* record = holder->record;
    if (record)
    {
        FUN_14007e940(record);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, record, false);
    }
}
}   // namespace f4m_14014e2b0

// @f4 0x14014e310
namespace f4m_14014e310 {
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401549f0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t FUN_14007e9c0(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback14014e310_6c)(uint64_t);

extern unsigned char DAT_1436cecb8[];
extern unsigned char DAT_1436cb140[];

void FUN_14014e310(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    outputValue1 = value101;
    const uint64_t callResult291 = FUN_140153690(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
    FUN_1401549f0(reinterpret_cast<uintptr_t>(&outputValue1), callResult291);
    const uint32_t value471 = outputValue1;
    const uint64_t callResult511 = FUN_140152c90(value471);
    const uint64_t callResult831 = FUN_142936c62(callResult511, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cecb8), 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult831;
    if (!(callResult831 != 0)) {
        if (!(arg2 == 0)) {
            const uint64_t value1021 = *reinterpret_cast<const uint64_t*>(arg2);
            (*reinterpret_cast<const MemberCallback14014e310_6c*>(value1021 + 0x1c8))(arg2);
        }
    }
    const uint64_t value1141 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1141 == 0)) {
        FUN_14007e9c0(value1141, arg2);
    }
}
}   // namespace f4m_14014e310

// @f4 0x14014e3b0
namespace f4m_14014e3b0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

unsigned char FUN_14007eaf0(unsigned __int64);
unsigned char FUN_14007ea90(unsigned __int64, unsigned __int64);

unsigned char FUN_14014e3b0(Object* apThis, Arg1* apArg1)
{
	if (!apArg1)
	{
	return 1;
	}
	if (apThis->u0 != apArg1->u0)
	{
	return 1;
	}
	if (apThis->u8 != apArg1->u8)
	{
	return 1;
	}
	unsigned __int64 v0 = apThis->u10;
	if (v0)
	{
	unsigned char r0 = FUN_14007eaf0(v0);
	if (!(unsigned char)r0)
	{
	if (!apArg1->u10)
	{
	return 1;
	}
	}
	}
	if (!apThis->u10)
	{
	unsigned __int64 v1 = apArg1->u10;
	if (v1)
	{
	unsigned char r1 = FUN_14007eaf0(v1);
	if (!(unsigned char)r1)
	{
	return 1;
	}
	}
	}
	unsigned __int64 v2 = apThis->u10;
	if (v2)
	{
	unsigned __int64 v3 = apArg1->u10;
	if (v3)
	{
	unsigned char r2 = FUN_14007ea90(v2, v3);
	if ((unsigned char)r2)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_14014e3b0

// @f4 0x14014e520
namespace f4m_14014e520 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
};
extern void* DAT_142c58fc8[];

Object* FUN_14014e520(Object* apThis)
{
	apThis->pVtable = DAT_142c58fc8;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_14014e520

// @f4 0x14014e540
namespace f4m_14014e540 {
// TESContainer destructor: 40 bytes.
// Class and base names are the game's own (src: RTTI): the destructor
// installs this class's vtable, runs its cleanup call, and the base
// destructor then installs BaseFormComponent's vtable. The shared
// headers do not define either class yet, so only what this function
// needs is declared here.

struct TESContainer;

void FUN_14014e890(TESContainer* self) throw();

struct BaseFormComponent
{
    virtual ~BaseFormComponent() {}
};

struct TESContainer : BaseFormComponent
{
    ~TESContainer();
};

TESContainer::~TESContainer()
{
    FUN_14014e890(this);
}
}   // namespace f4m_14014e540

// @f4 0x14014e570
namespace f4m_14014e570 {
// Does nothing (an empty override or callback).
void FUN_14014e570()
{
}
}   // namespace f4m_14014e570

// @f4 0x14014e580
namespace f4m_14014e580 {
// src: PC_PDB_2019 0x14014e580
class TESContainer : public BaseFormComponent
{
public:
    virtual void ClearDataComponent() override;
    void FreeObjectList();
};

// src: PC_PDB_2019 0x14014e580
void TESContainer::ClearDataComponent()
{
    FreeObjectList();
}
}   // namespace f4m_14014e580

// @f4 0x14014e700
namespace f4m_14014e700 {
// TESContainer::InitComponent  // src: PDB 1.10.155

extern unsigned DAT_1467347b4;                     // _tls_index
extern "C" __declspec(thread) int DAT_146a8c9c0;   // dynamic-initialization guard
extern "C" unsigned char DAT_1438cc980[];          // MemoryManager cbuffer
extern "C" unsigned DAT_1438cce00;                 // MemoryManager initFence

extern "C" void FUN_14014e310(void* object, void* owner);                  // ContainerObject::InitItem  // src: PDB 1.10.155
extern "C" void FUN_14007e940(void* extra);                                // ContainerItemExtra destructor  // src: PDB 1.10.155
extern "C" void FUN_141b0f450(void* cbuffer, void* fence);                  // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void FUN_141b0f2e0(void* cbuffer, void* object, int zero);       // MemoryManager::Deallocate  // src: PDB 1.10.155

struct ContainerObject {       // src: PDB 1.10.155
    void* vtable;
    void* pObj;                 // 0x8
    void* pItemExtra;           // 0x10
};

// Saves the thread-local allocation tag when constructed.
struct AllocationTagScope {
    int saved;
    AllocationTagScope(int tag) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = tag; }
};

struct __declspec(align(8)) TESContainer { // src: PDB 1.10.155
    void* vtable;
    ContainerObject** pContainerObjectsA;  // 0x8
    unsigned int uiNumContainerObjects;    // 0x10
    void FUN_14014e700(void* apOwner);     // TESContainer::InitComponent  // src: PDB 1.10.155
};

void TESContainer::FUN_14014e700(void* apOwner)
{
    AllocationTagScope scope(98);

    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* item = pContainerObjectsA[i];
        if (item != nullptr)
        {
            FUN_14014e310(item, apOwner);
            if (item->pObj != nullptr)
                continue;
        }

        unsigned int slot = i;
        if (i < uiNumContainerObjects - 1)
        {
            do
            {
                unsigned int next = slot + 1;
                pContainerObjectsA[slot] = pContainerObjectsA[next];
                slot = next;
            } while (slot < uiNumContainerObjects - 1);
        }
        --uiNumContainerObjects;
        --i;

        if (item != nullptr)
        {
            void* extra = item->pItemExtra;
            if (extra != nullptr)
            {
                FUN_14007e940(extra);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, extra, 0);
            }
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, item, 0);
        }
    }

    if (uiNumContainerObjects == 0)
    {
        ContainerObject** objects = pContainerObjectsA;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, objects, 0);
    }

    DAT_146a8c9c0 = scope.saved;
}
}   // namespace f4m_14014e700

// @f4 0x14014ee70
namespace f4m_14014ee70 {
extern "C" uint32_t _tls_index;
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t DAT_146a8c9c0;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* initState);

// Returns the heap, setting it up on first use.
inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// Sets the thread's allocation context until it is restored.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = saved; }

    int32_t saved;
};



class ContainerItemExtra;
void FUN_14007e940(ContainerItemExtra* extra);

struct ContainerObject {
    int i_count;
    void* pObj;
    ContainerItemExtra* pItemExtra;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
    void RemoveContainerObject(ContainerObject* apCObj);
};

// src: PC_PDB_2019 0x14014ee70
void TESContainer::RemoveContainerObject(ContainerObject* apCObj)
{
    MemoryContextScope scope(0x62);
    if (apCObj) {
        for (unsigned int i = 0; i < uiNumContainerObjects; i++) {
            if (pContainerObjectsA[i] == apCObj) {
                for (; i < uiNumContainerObjects - 1; i++) {
                    pContainerObjectsA[i] = pContainerObjectsA[i + 1];
                }
                unsigned int c = uiNumContainerObjects;
                uiNumContainerObjects = c - 1;
                i = c;
            }
        }
        ContainerItemExtra* extra = apCObj->pItemExtra;
        if (extra) {
            FUN_14007e940(extra);
            GetMemoryManager().Deallocate(extra, false);
        }
        GetMemoryManager().Deallocate(apCObj, false);
    }
    scope.Restore();
}
}   // namespace f4m_14014ee70

// @f4 0x14014eff0
namespace f4m_14014eff0 {
struct Entry
{
    uint8_t unknown000[0x14];
    uint32_t unknown014;
};

struct Wrapper
{
    uint8_t unknown000[0x8];
    Entry* entry;
};

struct Object
{
    uint8_t unknown000[0x8];
    Wrapper** wrappers;
    uint32_t count;
};

bool FUN_14014eff0(Object* object, Entry* target)
{
    if (target != 0)
    {
        uint32_t count = object->count;
        uint32_t wanted = target->unknown014;
        bool found = false;
        for (uint32_t index = 0; index < count; ++index)
        {
            Wrapper* wrapper = object->wrappers[index];
            if (wrapper->entry->unknown014 == wanted)
            {
                found = true;
                index = count;
            }
        }
        return found;
    }
    return false;
}
}   // namespace f4m_14014eff0
