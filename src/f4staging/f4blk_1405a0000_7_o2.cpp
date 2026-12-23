// src/f4staging/f4blk_1405a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>

// @f4 0x1405a7020
namespace f4m_1405a7020 {
class TESForm;
class TESFaction;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESFaction, 14>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(14, this);
}
}   // namespace f4m_1405a7020

// @f4 0x1405a7090
namespace f4m_1405a7090 {
// The object with two 8-byte members and a trailing 8-byte member.  src: reasoned name
struct Object
{
    uint8_t pad000[8];
    uint8_t field08[8];   // +0x08
    uint8_t field10[8];   // +0x10
};

// Initialises one 8-byte member.  src: reasoned name
extern "C" void FUN_1401b2cf0(void* member);
// Initialises the trailing member.  src: reasoned name
extern "C" void FUN_140169080(void* member);

// Constructs the object's three members.  src: reasoned name
Object* FUN_1405a7090(Object* self)
{
    FUN_1401b2cf0(self);
    FUN_1401b2cf0(self->field08);
    FUN_140169080(self->field10);
    return self;
}
}   // namespace f4m_1405a7090

// @f4 0x1405a70d0
namespace f4m_1405a70d0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_1405a70d0(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_1405a70d0(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_1405a70d0

// @f4 0x1405a71b0
namespace f4m_1405a71b0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_1405a7c30(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1405a71b0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1405a7c30(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1405a71b0

// @f4 0x1405a72b0
namespace f4m_1405a72b0 {
class TESForm;
class TESFaction;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESFaction, 14>::~ConcreteFormFactory()
{
    FUN_140151c30(14);
    FUN_140151af0(this);
}
}   // namespace f4m_1405a72b0

// @f4 0x1405a7310
namespace f4m_1405a7310 {
struct Member8
{
	char data[0x8];
};

struct Member10
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	Member10 k10;
};
void FUN_1401690c0(void* apThis);
void FUN_141b427e0(void* apThis);

void FUN_1405a7310(Object* apThis)
{
	FUN_1401690c0(&apThis->k10);
	FUN_141b427e0(&apThis->k8);
	FUN_141b427e0(apThis);
}
}   // namespace f4m_1405a7310

// @f4 0x1405a7360
namespace f4m_1405a7360 {
// src: RTTI
class BGSOutfit : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSOutfit.
BGSOutfit* FUN_1405a7360(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSOutfit*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1405a7360

// @f4 0x1405a73a0
namespace f4m_1405a73a0 {
struct StateKey;
struct TrackedForm;
struct FormStates;

struct FormDispatch
{
    const void* inheritedSlots[13];
    void (*markChanged)(TrackedForm* form, uint32_t changeFlags);
};

struct TrackedForm
{
    const FormDispatch* dispatch;
    const void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t editorFlags;
    uint8_t type;
    uintptr_t componentState;
    uintptr_t ownerState;
    FormStates* states;
};

struct FormEvent
{
    TrackedForm* form;
    uint32_t previousState;
    uint32_t newState;
};

struct FormStateListener
{
    StateKey* key;
};

uint32_t FUN_140165ba0(FormStates* states, const StateKey* key);
void FUN_140165be0(FormStates* states, const StateKey* key, uint32_t state);

uint32_t FUN_1405a73a0(const FormStateListener* listener, const FormEvent* event)
{
    if (event)
    {
        TrackedForm* form = event->form;
        if (form && form->type == 0x0e && event->newState - 2 <= 1)
        {
            FormStates* states = reinterpret_cast<FormStates*>(&form->states);
            const uint32_t state = FUN_140165ba0(states, listener->key);
            if (state != 2 && state != 3)
            {
                FUN_140165be0(states, listener->key, 3);
                form->dispatch->markChanged(form, 4);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1405a73a0

// @f4 0x1405a7438
namespace f4m_1405a7438 {
struct TESFactionPrimaryBase_1405a7438 {
    virtual ~TESFactionPrimaryBase_1405a7438();
    char pad[0x18];
};

struct TESFactionSecondaryBase_1405a7438 {
    virtual ~TESFactionSecondaryBase_1405a7438();
};

class TESFaction : public TESFactionPrimaryBase_1405a7438, public TESFactionSecondaryBase_1405a7438 {
public:
    // src: RTTI 0x1405a7438
    virtual ~TESFaction();
};

template <class T>
void InstantiateVtable_1405a7438() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1405a7438<TESFaction>();
}   // namespace f4m_1405a7438

// @f4 0x1405a7444
namespace f4m_1405a7444 {
// src: RTTI for the three TESFaction bases, modding community for fullName
class TESFullName : public BaseFormComponent
{
public:
    BSFixedString fullName;
};

class TESReactionForm : public BaseFormComponent
{};

// src: reasoned layout of the components preceding TESReactionForm
struct FactionFormPrefix : TESForm
{
    TESFullName name;
};

class TESFaction : public FactionFormPrefix, public TESReactionForm
{
public:
    TESFaction();
    virtual ~TESFaction();
};

// src: PC_PDB_2019 0x1405a7444
// src: RTTI TESFaction destructor adjustment for the TESReactionForm base
TESFaction::TESFaction()
{}
}   // namespace f4m_1405a7444

// @f4 0x1405a7450
namespace f4m_1405a7450 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_1405a7fd0(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1405a7450 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls1405a7450* FUN_1405a7450(int flags);
};

Cls1405a7450* Cls1405a7450::FUN_1405a7450(int flags)
{
    FUN_1405a7fd0(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1405a7450

// @f4 0x1405a74b0
namespace f4m_1405a74b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1405a71b0(void*, int);

void* FUN_1405a74b0(void* apArg1, int apArg2)
{
    FUN_1405a71b0((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1405a74b0

// @f4 0x1405a7510
namespace f4m_1405a7510 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1405a7510(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1405a7510

// @f4 0x1405a7560
namespace f4m_1405a7560 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142cb8ee8[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfTESFaction; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfTESFaction(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb8ee8;
    FUN_140151c30(14);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405a7560

// @f4 0x1405a75d0
namespace f4m_1405a75d0 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142cb8ee8[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESFaction; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESFaction(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb8ee8;
    FUN_140151c30(14);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405a75d0

// @f4 0x1405a7640
namespace f4m_1405a7640 {
extern "C" void FUN_1401690c0(void* self);
extern "C" void FUN_141b427e0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void* FUN_1405a7640(void* self, int flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_1401690c0(p + 0x10);
    FUN_141b427e0(p + 0x8);
    FUN_141b427e0(p);
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, false);
    }
    return p;
}
}   // namespace f4m_1405a7640

// @f4 0x1405a76b0
namespace f4m_1405a76b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1405a45b0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1405a76b0(void* object, uint32_t flags)
{
    FUN_1405a45b0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405a76b0

// @f4 0x1405a7710
namespace f4m_1405a7710 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_1405a7710(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_1405a7710

// @f4 0x1405a77b0
namespace f4m_1405a77b0 {
struct MemoryManager;
struct ListNode;

typedef ListNode* (*NodeFactory)(void* item, void* context);

// A singly linked list whose first node is the list object itself.
struct ListNode
{
    void* item;
    ListNode* next;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateNode(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

inline ListNode* ConstructNode(void* memory, void* item)
{
    ListNode* node = static_cast<ListNode*>(memory);
    node->next = 0;
    node->item = item;
    return node;
}

// Appends the item to the end of the list; an empty first node is filled instead of linking a new one.
void FUN_1405a77b0(ListNode* list, void** itemSlot, NodeFactory factory, void* context)
{
    if (!*itemSlot)
    {
        return;
    }
    ListNode* last = list;
    while (last->next)
    {
        last = last->next;
    }
    if (last->item)
    {
        if (factory)
        {
            last->next = factory(*itemSlot, context);
        }
        else
        {
            void* memory = AllocateNode(sizeof(ListNode));
            last->next = memory ? ConstructNode(memory, *itemSlot) : 0;
        }
    }
    else
    {
        last->item = *itemSlot;
    }
}
}   // namespace f4m_1405a77b0

// @f4 0x1405a7880
namespace f4m_1405a7880 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1405a7880(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1405a7880

// @f4 0x1405a78f0
namespace f4m_1405a78f0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

class TESForm;

// TESFaction: a form class (0x100 bytes).
class TESFaction {
public:
    // TESFaction::TESFaction  // src: modding community (Buffout 4 PDB)
    TESForm* FUN_1405a4520();
};

// ConcreteFormFactory<TESFaction, 14>: makes the forms of type 14.
class TESFactionFormFactory {
public:
    // ConcreteFormFactory::Create  // src: modding community (Buffout 4 PDB)
    TESForm* Create();
};

// Allocates and constructs a new TESFaction.
TESForm* TESFactionFormFactory::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x100, 0, false);  // sizeof(TESFaction)
    if (memory) {
        return static_cast<TESFaction*>(memory)->FUN_1405a4520();
    }
    return nullptr;
}
}   // namespace f4m_1405a78f0

// @f4 0x1405a7940
namespace f4m_1405a7940 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1405a7940(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405a7940

// @f4 0x1405a79a0
namespace f4m_1405a79a0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* FUN_1405a79a0(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1405a79a0

// @f4 0x1405a7a00
namespace f4m_1405a7a00 {
extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool FUN_1405a7a00(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_1405a7a00

// @f4 0x1405a7aa0
namespace f4m_1405a7aa0 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESFaction;

const ENUM_FORM_ID kFACT = static_cast<ENUM_FORM_ID>(0x0E);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESFaction, kFACT>*)
{
    return kFACT;
}
}   // namespace f4m_1405a7aa0

// @f4 0x1405a7ab0
namespace f4m_1405a7ab0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1405a7ab0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405a7ab0

// @f4 0x1405a7ac0
namespace f4m_1405a7ac0 {
// Returns the object itself.
void* FUN_1405a7ac0(void* self) { return self; }
}   // namespace f4m_1405a7ac0

// @f4 0x1405a7ad0
namespace f4m_1405a7ad0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_1405a7ad0(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1405a7ad0

// @f4 0x1405a7b40
namespace f4m_1405a7b40 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESFaction;

const OBJECT_CATEGORY_TYPE kTESFactionObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    TESFaction, static_cast<ENUM_FORM_ID>(0x0E),
    static_cast<OBJECT_TYPE>(53), kTESFactionObjectCategory> TESFactionObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESFactionObjectFactory*)
{
    return kTESFactionObjectCategory;
}
}   // namespace f4m_1405a7b40

// @f4 0x1405a7b50
namespace f4m_1405a7b50 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1405a7b50(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405a7b50

// @f4 0x1405a7b60
namespace f4m_1405a7b60 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESFaction;

const OBJECT_TYPE kTESFactionObjectType = static_cast<OBJECT_TYPE>(53);
typedef ConcreteObjectFormFactory<
    TESFaction, static_cast<ENUM_FORM_ID>(0x0E),
    kTESFactionObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> TESFactionObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESFactionObjectFactory*)
{
    return kTESFactionObjectType;
}
}   // namespace f4m_1405a7b60

// @f4 0x1405a7b70
namespace f4m_1405a7b70 {
struct Obj { char m_pad[1]; };
Obj* FUN_1405a7b70(Obj* self) { return (Obj*)((char*)self + 0xe0); }
}   // namespace f4m_1405a7b70

// @f4 0x1405a7b80
namespace f4m_1405a7b80 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_1405a7b80(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1405a7b80

// @f4 0x1405a7c30
namespace f4m_1405a7c30 {
// Does nothing (an empty override or callback).
void FUN_1405a7c30()
{
}
}   // namespace f4m_1405a7c30

// @f4 0x1405a7c40
namespace f4m_1405a7c40 {
struct Object_1405a7c40
{
    uint32_t FUN_1405a7c40() const;

    uint8_t unk00[0x58];
    uint32_t unkBits : 12; // 0x58
    uint32_t flag : 1;    // bit 12
};

// Returns flag bit 12.
uint32_t Object_1405a7c40::FUN_1405a7c40() const
{
    return flag;
}
}   // namespace f4m_1405a7c40

// @f4 0x1405a7c50
namespace f4m_1405a7c50 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* FUN_1405a7c50(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1405a7c50

// @f4 0x1405a7c60
namespace f4m_1405a7c60 {
struct Record_1405a7c60
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned int flags;
};
unsigned char FUN_1405a7c60(const Record_1405a7c60* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 8);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1405a7c60

// @f4 0x1405a7c70
namespace f4m_1405a7c70 {
struct Record_1405a7c70
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned int flags;
};
unsigned char FUN_1405a7c70(const Record_1405a7c70* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 7);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1405a7c70

// @f4 0x1405a7c80
namespace f4m_1405a7c80 {
struct Record_1405a7c80
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned int flags;
};
unsigned char FUN_1405a7c80(const Record_1405a7c80* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 13);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1405a7c80

// @f4 0x1405a7c90
namespace f4m_1405a7c90 {
struct FlagsHolder1405a7c90 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    uint32_t flags;
};

bool FUN_1405a7c90(const FlagsHolder1405a7c90* self)
{
    if ((self->flags >> 9) & 1) return true;
    return false;
}
}   // namespace f4m_1405a7c90

// @f4 0x1405a7ca0
namespace f4m_1405a7ca0 {
struct Record_1405a7ca0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned int flags;
};
unsigned char FUN_1405a7ca0(const Record_1405a7ca0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 10);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1405a7ca0

// @f4 0x1405a7cb0
namespace f4m_1405a7cb0 {
// Returns the object itself.
void* FUN_1405a7cb0(void* self) { return self; }
}   // namespace f4m_1405a7cb0

// @f4 0x1405a7cc0
namespace f4m_1405a7cc0 {
// Returns the object itself.
void* FUN_1405a7cc0(void* self) { return self; }
}   // namespace f4m_1405a7cc0

// @f4 0x1405a7cd0
namespace f4m_1405a7cd0 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_1405a7cd0(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1405a7cd0

// @f4 0x1405a7ce0
namespace f4m_1405a7ce0 {
struct Record_1405a7ce0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1405a7ce0(const Record_1405a7ce0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1405a7ce0

// @f4 0x1405a7cf0
namespace f4m_1405a7cf0 {
extern void* DAT_143714fe0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143714fe0.
void* FUN_1405a7cf0()
{
    return &DAT_143714fe0;
}
}   // namespace f4m_1405a7cf0

// @f4 0x1405a7d00
namespace f4m_1405a7d00 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1405a7d00(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405a7d00

// @f4 0x1405a7d10
namespace f4m_1405a7d10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1405a7d10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405a7d10

// @f4 0x1405a7d20
namespace f4m_1405a7d20 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// src: reasoned
struct ActorProcessDataMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, ActorProcessDataMapTag> ActorProcessDataScatterTable;

// src: reasoned
extern "C" void FUN_1405a8190(
    ActorProcessDataScatterTable* table,
    ActorProcessDataScatterTable::Entry* entries,
    uint32_t hash,
    ActorProcessDataScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, ActorProcessDataMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, ActorProcessDataMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_1405a8190(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1405a7d20

// @f4 0x1405a7e30
namespace f4m_1405a7e30 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void FUN_1405a7fd0(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void FUN_1405a7e30(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                FUN_1405a7fd0(second, 0);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            FUN_1405a7fd0(node, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_1405a7e30

// @f4 0x1405a7f60
namespace f4m_1405a7f60 {
struct UnkTable_1405a7f60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1405a7f60
{
    uint64_t unk00;
    UnkTable_1405a7f60 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1405a6910(UnkTable_1405a7f60* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1405a7f60(UnkOwner_1405a7f60* owner, uint64_t* key)
{
    UnkTable_1405a7f60* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1405a6910(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1405a7f60

// @f4 0x1405a7fb0
namespace f4m_1405a7fb0 {
uintptr_t FUN_1405a6910(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1405a7fb0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1405a6910(self, a, b, c, scratch);
}
}   // namespace f4m_1405a7fb0

// @f4 0x1405a7fd0
namespace f4m_1405a7fd0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_1405a7fd0(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    FUN_1405a7fd0(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_1405a7fd0
