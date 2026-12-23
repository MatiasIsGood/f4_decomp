// src/f4staging/f4blk_140f50000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "TESForm.h"
#include "MemoryManager.h"

// @f4 0x140f53000
namespace f4m_140f53000 {
// FUN_140f53000: returns the 32-bit handle at +0xD4 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140f53000 {
    Handle_140f53000(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140f53000 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint32_t unkD0;  // D0
    uint32_t handle;  // D4

    Handle_140f53000 FUN_140f53000();
};

Handle_140f53000 Object_140f53000::FUN_140f53000()
{
    return Handle_140f53000(handle);
}
}   // namespace f4m_140f53000

// @f4 0x140f53020
namespace f4m_140f53020 {
// FUN_140f53020: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self140f53020 { int value; };
Self140f53020* FUN_140f53020(Self140f53020* self, Self140f53020* other) {
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f53020

// @f4 0x140f53030
namespace f4m_140f53030 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f53030(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f53030

// @f4 0x140f530b0
namespace f4m_140f530b0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f530b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f530b0

// @f4 0x140f53140
namespace f4m_140f53140 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f53140(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f53140

// @f4 0x140f53160
namespace f4m_140f53160 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f53160(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f53160

// @f4 0x140f531b0
namespace f4m_140f531b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f531b0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f531b0

// @f4 0x140f53200
namespace f4m_140f53200 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f53200(ManagedObject* const& object)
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
}   // namespace f4m_140f53200

// @f4 0x140f532e0
namespace f4m_140f532e0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f532e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f532e0

// @f4 0x140f53330
namespace f4m_140f53330 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f53330 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f53330 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f53330* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140f53330* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140f53330(void* context, Entry140f53330** item)
{
    EntryManager140f53330* manager = DAT_1458cd0a0;
    Entry140f53330* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f53330

// @f4 0x140f53380
namespace f4m_140f53380 {
struct ObjectRefHandle
{
    uint32_t handle;
    ObjectRefHandle() : handle(0) {}
    ObjectRefHandle& operator=(const ObjectRefHandle& other) { handle = other.handle; return *this; }
};

extern ObjectRefHandle DAT_1438cce04;

class ActorPackageData
{
public:
    ActorPackageData() {}
    virtual ~ActorPackageData();
};

struct ZeroDword
{
    uint32_t value;
    ZeroDword() : value(0) {}
};

struct ZeroQword
{
    uint64_t value;
    ZeroQword() : value(0) {}
};

// src: RTTI
class EscortActorPackageData : public ActorPackageData
{
public:
    EscortActorPackageData();
    virtual ~EscortActorPackageData();

    ObjectRefHandle target;
    uint64_t unk10;
    uint64_t unk18;
    ZeroDword unk20;
    ZeroQword unk28;
};

EscortActorPackageData::EscortActorPackageData()
{
    target = DAT_1438cce04;
    unk10 = 0;
    unk18 = 0;
}
}   // namespace f4m_140f53380

// @f4 0x140f533c0
namespace f4m_140f533c0 {
struct MemoryManager;
struct ActorPackageData;
struct EscortActorLink;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140f187e0(EscortActorLink* link) throw();
void FUN_140e228d0(ActorPackageData* data) throw();
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned) throw();

struct EscortActorLink
{
    uint32_t actorHandle;
    EscortActorLink* next;

    ~EscortActorLink() throw() { FUN_140f187e0(this); }
};

inline void ReleaseActorLink(EscortActorLink* link) throw()
{
    if (link)
    {
        link->~EscortActorLink();
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, link, false);
    }
}

struct EscortActorList
{
    EscortActorLink head;

    __forceinline ~EscortActorList() throw()
    {
        EscortActorLink* const empty = 0;
        if (head.next != empty)
        {
            EscortActorLink* next;
            do
            {
                next = head.next->next;
                head.next->next = empty;
                ReleaseActorLink(head.next);
                head.next = next;
            }
            while (next != empty);
        }
        head.actorHandle = 0;
    }
};

struct __declspec(novtable) ActorPackageData
{
    virtual ~ActorPackageData() throw() { FUN_140e228d0(this); }

    void* package;
    void* owner;
    uint64_t runtimeState;
};

struct EscortActorPackageData : ActorPackageData
{
    EscortActorList actors;

    __forceinline ~EscortActorPackageData() throw() {}
    void FUN_140f533c0();
};

void EscortActorPackageData::FUN_140f533c0()
{
    this->EscortActorPackageData::~EscortActorPackageData();
}
}   // namespace f4m_140f533c0

// @f4 0x140f53480
namespace f4m_140f53480 {
struct SourceForm;
void* FUN_14071b6d0(SourceForm* source);

struct LinkId {
    __forceinline LinkId(const uint32_t& value) : value(value) {}

    uint32_t value;
};

struct LinkData {
    __forceinline LinkData(const uint32_t& id, SourceForm* source) : id(id), source(source) {}

    LinkId id;
    SourceForm* source;
};

struct FormLink {
    void FUN_140f53480(const uint32_t& id, SourceForm* source);

    uint64_t unk00;
    LinkData data;
    void* resolved;
};

// Initialises the link and resolves its source.
void FormLink::FUN_140f53480(const uint32_t& id, SourceForm* source) {
    data.LinkData::LinkData(id, source);
    resolved = FUN_14071b6d0(source);
}
}   // namespace f4m_140f53480

// @f4 0x140f534b0
namespace f4m_140f534b0 {
// src: PC_PDB_2019 0x140f534b0

class Actor;
class EscortedActorNode;

// The engine's heap: Allocate is the instance entry point the game's objects use.
class MemoryManager
{
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abUnknown);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);

    friend class EscortedActorNode;
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    unsigned int m_uiHandle;

    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRHS) : m_uiHandle(arRHS.m_uiHandle) {}
};

template <class T, class TUntyped>
class BSPointerHandle : public TUntyped
{
public:
    BSPointerHandle() : TUntyped() {}
    BSPointerHandle(const BSPointerHandle& arRHS) : TUntyped(arRHS) {}
};

class ActorPackageData
{
public:
    unsigned int m_uiFormID;
    unsigned int m_uiFlags;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSSimpleList<ActorHandle> ActorHandleList;

// A node of the escorted list: the item it carries, then the link.
class EscortedActorNode
{
public:
    ActorHandle m_item;
    ActorHandleList* m_pkNext;

    explicit EscortedActorNode(const ActorHandle& arItem) : m_item(arItem), m_pkNext(0) {}

    static void* operator new(size_t auiSize)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);

        return DAT_1438cc980.Allocate(auiSize, 0, false);
    }
};

class EscortActorPackageData : public ActorPackageData
{
public:
    ActorHandle hActor;
    void* pPackage;
    const void* pPackageData;
    ActorHandleList EscortedActors;

    void AddEscortedActor(ActorHandle ahActor);
};

void EscortActorPackageData::AddEscortedActor(ActorHandle ahActor)
{
    ActorHandleList* const pHead = &EscortedActors;
    ActorHandleList* pList = pHead;
    while (pList)
    {
        if (pList->m_item.m_uiHandle == ahActor.m_uiHandle)
            return;

        pList = pList->m_pkNext;
    }

    if (!ahActor.m_uiHandle)
        return;

    if (!pHead->m_item.m_uiHandle)
    {
        pHead->m_item = ahActor;
        return;
    }

    EscortedActorNode* pNode = new EscortedActorNode(pHead->m_item);
    pNode->m_pkNext = pHead->m_pkNext;
    pHead->m_pkNext = reinterpret_cast<ActorHandleList*>(pNode);
    pHead->m_item = ahActor;
}
}   // namespace f4m_140f534b0

// @f4 0x140f53580
namespace f4m_140f53580 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void FUN_140d09aa0(unsigned __int64, unsigned __int64, unsigned int);

void FUN_140f53580(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140d09aa0(auiArg1, apThis->u10, 0);
}
}   // namespace f4m_140f53580

// @f4 0x140f535a0
namespace f4m_140f535a0 {
class EscortPackageBuffer;

class TESPackage : public TESForm {
};

// src: modding community (TESObjectREFR: its BSHandleRefObject count, low 10 bits, at +0x28)
struct EscortReference {
    uint8_t unk00[0x28];
    uint32_t handleRefCount;   // 28
};

// src: modding community (ObjectRefHandle: a 32-bit handle; a reference with no handle count gets the null handle)
struct EscortRefHandle {
    uint32_t value;
};

// src: reasoned layout from this function: the load context, the buffer first; the buffer's +0x28 holds the reference
struct EscortPackageContext {
    EscortPackageBuffer* buffer;
};

void FUN_140d06bc0(EscortPackageBuffer* buffer, uint32_t* formID);                       // reads a form ID
void* FUN_140152c90(uint32_t formID);                                                    // TESForm::GetFormByID (modding-community name)
void* FUN_14071b6d0(TESPackage* package);                                                // the package's value kept at +0x18
EscortReference* FUN_140d064c0(void* value);                                             // the reference the buffer holds
void FUN_1400229c0(EscortRefHandle* handle, EscortReference* reference);                 // makes a handle for the reference
extern uint32_t DAT_1438cce04;                                                           // the null reference handle

// src: RTTI (.?AVEscortActorPackageData@@); fields from this function
struct EscortActorPackageDataView {
    void* vtable;
    uint32_t handle;         // 08
    uint32_t unk0C;
    TESPackage* package;     // 10
    void* unk18;             // 18
};

// src: RTTI (slot 6 of EscortActorPackageData's vtable); the function's name is not known. Reads the package (as a
// form ID, cast to TESPackage), keeps FUN_14071b6d0's value for it at +0x18, and stores the handle of the reference
// the buffer holds at +0x08 (the null handle when it has none).
void FUN_140f535a0(EscortActorPackageDataView* data, EscortPackageContext* context)
{
    EscortPackageBuffer* buffer = context->buffer;
    {
        uint32_t formID = 0;
        FUN_140d06bc0(buffer, &formID);
        data->package = dynamic_cast<TESPackage*>(static_cast<TESForm*>(FUN_140152c90(formID)));
    }
    data->unk18 = data->package ? FUN_14071b6d0(data->package) : 0;
    EscortReference* reference = FUN_140d064c0(reinterpret_cast<char*>(buffer) + 0x28);
    if (reference && !(reference->handleRefCount & 0x3FF)) {
        data->handle = DAT_1438cce04;
    } else {
        EscortRefHandle handle;
        FUN_1400229c0(&handle, reference);
        data->handle = handle.value;
    }
}
}   // namespace f4m_140f535a0

// @f4 0x140f53890
namespace f4m_140f53890 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f53890(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f53890

// @f4 0x140f53910
namespace f4m_140f53910 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f53910(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f53910

// @f4 0x140f539a0
namespace f4m_140f539a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f539a0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f539a0

// @f4 0x140f539f0
namespace f4m_140f539f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f539f0(ManagedObject* const& object)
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
}   // namespace f4m_140f539f0

// @f4 0x140f53a70
namespace f4m_140f53a70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f53a70(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f53a70

// @f4 0x140f53a90
namespace f4m_140f53a90 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f53a90(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f53a90

// @f4 0x140f53ac0
namespace f4m_140f53ac0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class EscortActorPackageData;

void FUN_140f533c0(EscortActorPackageData* object);  // EscortActorPackageData's destructor

// src: RTTI (slot 0 of EscortActorPackageData's vtable, .?AVEscortActorPackageData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(EscortActorPackageData* object, unsigned int flags)
{
    FUN_140f533c0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f53ac0

// @f4 0x140f53b20
namespace f4m_140f53b20 {
class EscortActorPackageData;

unsigned int FUN_140f53b20(const EscortActorPackageData*)
{
    return 0x2u;
}
}   // namespace f4m_140f53b20

// @f4 0x140f53b30
namespace f4m_140f53b30 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_140f53b30(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140f53b30

// @f4 0x140f53b50
namespace f4m_140f53b50 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140f53b50(void **item);
};

bool HolderStub::FUN_140f53b50(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140f53b50

// @f4 0x140f53b90
namespace f4m_140f53b90 {
// FUN_140f53b90: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self140f53b90 { int value; };
Self140f53b90* FUN_140f53b90(Self140f53b90* self, Self140f53b90* other) {
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f53b90

// @f4 0x140f53ba0
namespace f4m_140f53ba0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f53ba0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f53ba0

// @f4 0x140f53bf0
namespace f4m_140f53bf0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f53bf0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f53bf0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f53bf0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140f53bf0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140f53bf0(void* context, Entry140f53bf0** item)
{
    EntryManager140f53bf0* manager = DAT_1458cd0a0;
    Entry140f53bf0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f53bf0
