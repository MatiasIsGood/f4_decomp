// src/f4staging/f4blk_1403a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSSimpleList.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1403ab460
namespace f4m_1403ab460 {
struct FUN_1403ab460_Object;
void FUN_1404c3d90(FUN_1403ab460_Object* object, void* a, void* b, bool flag);

// Reasoned: forwards to the object at 0x20 (with the flag set) when there is one.
struct FUN_1403ab460_Owner
{
    void FUN_1403ab460(void* a, void* b);

    uint8_t               unk00[0x20];
    FUN_1403ab460_Object* object; // 0x20
};

void FUN_1403ab460_Owner::FUN_1403ab460(void* a, void* b)
{
    if (object)
        FUN_1404c3d90(object, a, b, true);
}
}   // namespace f4m_1403ab460

// @f4 0x1403ab480
namespace f4m_1403ab480 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* FUN_1403ab480(UnkObject* self) {
    return &self->unk40;
}
}   // namespace f4m_1403ab480

// @f4 0x1403ab490
namespace f4m_1403ab490 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_1403ab490
{
    explicit ScopedMemoryContext_1403ab490(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1403ab490() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct Node_1403ab490 : public BSSimpleList<void*>
{
    explicit Node_1403ab490(const BSSimpleList<void*>* o) throw() { m_item = o->m_item; m_pkNext = 0; }
};

struct Owner_1403ab490
{
    char pad00[0x40];
    BSSimpleList<void*> list;       // 0x40

    void FUN_1403ab490(void* item);
};

void Owner_1403ab490::FUN_1403ab490(void* item)
{
    ScopedMemoryContext_1403ab490 scope(0x62);
    if (item)
    {
        BSSimpleList<void*>* head = &list;
        for (BSSimpleList<void*>* it = head; it; it = it->m_pkNext)
        {
            if (it->m_item == item)
                return;
        }
        if (head->m_item)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x10, 0, false);
            BSSimpleList<void*>* node = memory ? new (memory) Node_1403ab490(head) : 0;
            node->m_pkNext = head->m_pkNext;
            head->m_pkNext = node;
        }
        head->m_item = item;
    }
}
}   // namespace f4m_1403ab490

// @f4 0x1403ab590
namespace f4m_1403ab590 {
// Inside the thread's memory context 0x62: when a key is given, the part at +0x40 handles it (FUN_1403abe50,
// key by reference). Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope1403ab590
{
    MemoryContextScope1403ab590(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope1403ab590() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Key1403ab590;

struct Part1403ab590
{
    void FUN_1403abe50(Key1403ab590* const& key, void* second, void* third) throw();
};

struct Owner1403ab590
{
    void Run(Key1403ab590* key);

    char unk00[0x40];
    Part1403ab590 part;   // 40
};

void Owner1403ab590::Run(Key1403ab590* key)
{
    MemoryContextScope1403ab590 scope(0x62);
    if (key)
        part.FUN_1403abe50(key, 0, 0);
}
}   // namespace f4m_1403ab590

// @f4 0x1403ab5f0
namespace f4m_1403ab5f0 {
typedef uint32_t code_t(...);

struct TESLandTexture
{
    uint8_t pad0[0x20];
    int64_t* pTextureSet;
};

void FUN_1403ab5f0(TESLandTexture* self, int64_t** a2)
{
    int64_t* h10 = 0;
    int64_t* tex = self->pTextureSet;
    if (tex)
    {
        (**(code_t**)(*(int64_t*)((uint8_t*)tex + 0x68) + 0x158))((uint8_t*)tex + 0x68, 0, &h10, 0);
    }
    int64_t* old = *a2;
    if (old != h10)
    {
        int64_t* pNew = h10;
        if (h10)
        {
            _InterlockedIncrement((long*)(h10 + 1));
        }
        *a2 = pNew;
        if (old)
        {
            long n = _InterlockedDecrement((long*)(old + 1));
            if (n == 0)
            {
                (**(code_t**)(*old + 8))();
            }
        }
    }
    if (h10)
    {
        int64_t* q = h10;
        long n = _InterlockedDecrement((long*)(q + 1));
        if (n == 0)
        {
            (**(code_t**)(*q + 8))(q);
        }
    }
}
}   // namespace f4m_1403ab5f0

// @f4 0x1403ab690
namespace f4m_1403ab690 {
struct Data_1403ab690
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60;
    unsigned int value;
};
struct Record_1403ab690
{
    unsigned __int64 field00, field08, field10, field18, field20, field28;
    Data_1403ab690* data;
};

// src: reasoned - reads an optional data object's integer value, returning zero when absent.
unsigned int GetOptionalDataValue(const Record_1403ab690* record)
{
    if (record->data)
        return record->data->value;
    return 0;
}
}   // namespace f4m_1403ab690

// @f4 0x1403ab6b0
namespace f4m_1403ab6b0 {
extern float DAT_142c48d60;
extern float DAT_142c4b198;

// Reasoned: the byte level (0x28) scaled, capped at the limit.
struct FUN_1403ab6b0_Object
{
    float FUN_1403ab6b0() const;

    uint8_t unk00[0x28];
    uint8_t level; // 0x28
};

float FUN_1403ab6b0_Object::FUN_1403ab6b0() const
{
    float v = level * DAT_142c4b198;
    if (v > DAT_142c48d60)
        v = DAT_142c48d60;
    return v;
}
}   // namespace f4m_1403ab6b0

// @f4 0x1403ab6e0
namespace f4m_1403ab6e0 {
struct Object1403ab6e0 {
    uint8_t unk00[0x29];
    uint8_t level;
};

extern const float DAT_142c868e4;
extern const float DAT_142c4b198;

// The level scaled by a constant, capped at the maximum.
float FUN_1403ab6e0(Object1403ab6e0* object)
{
    float maximum = DAT_142c868e4;
    float value = object->level * DAT_142c4b198;
    if (value > maximum)
        return maximum;
    return value;
}
}   // namespace f4m_1403ab6e0

// @f4 0x1403ab710
namespace f4m_1403ab710 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

unsigned int FUN_1403ab710(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_1403ab710

// @f4 0x1403ab720
namespace f4m_1403ab720 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1403ab720 {
    uint8_t unknown0[56];
    bool value;
};

// Stores the incoming value into the object's field.
void FUN_1403ab720(Owner_1403ab720* p, bool value) { p->value = value; }
}   // namespace f4m_1403ab720

// @f4 0x1403ab730
namespace f4m_1403ab730 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1403ab730(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1403ab730

// @f4 0x1403ab740
namespace f4m_1403ab740 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403ab740(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403ab740

// @f4 0x1403ab7d0
namespace f4m_1403ab7d0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1403ab7d0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403ab7d0

// @f4 0x1403ab820
namespace f4m_1403ab820 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1403ab820(ManagedObject* const& object)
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
}   // namespace f4m_1403ab820

// @f4 0x1403ab8b0
namespace f4m_1403ab8b0 {
class TESForm;
class TESLandTexture;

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
ConcreteFormFactory<TESLandTexture, 23>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(23, this);
}
}   // namespace f4m_1403ab8b0

// @f4 0x1403ab920
namespace f4m_1403ab920 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_1403ab920(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_1403ab920(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_1403ab920

// @f4 0x1403ab9c0
namespace f4m_1403ab9c0 {
class TESForm;
class TESLandTexture;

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
ConcreteFormFactory<TESLandTexture, 23>::~ConcreteFormFactory()
{
    FUN_140151c30(23);
    FUN_140151af0(this);
}
}   // namespace f4m_1403ab9c0

// @f4 0x1403aba20
namespace f4m_1403aba20 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_1403abf80(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1403aba20 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls1403aba20* FUN_1403aba20(int flags);
};

Cls1403aba20* Cls1403aba20::FUN_1403aba20(int flags)
{
    FUN_1403abf80(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1403aba20

// @f4 0x1403aba80
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1403aba80 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESLandTexture;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESLandTexture, 23>* FUN_1403aba80(ConcreteFormFactory<TESLandTexture, 23>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLandTexture, 23>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403aba80
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403abaf0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1403abaf0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESLandTexture;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESLandTexture, 23>* FUN_1403abaf0(ConcreteFormFactory<TESLandTexture, 23>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLandTexture, 23>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403abaf0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403abb60
namespace f4m_1403abb60 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member40
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x38];
	Member40 k40;
};
extern void* DAT_142c865e8[];
void FUN_1403aad80(Object* apThis);
void FUN_1403ab920(void* apThis);
void FUN_140152030(Object* apThis);

Object* FUN_1403abb60(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142c865e8;
	FUN_1403aad80(apThis);
	FUN_1403ab920(&apThis->k40);
	FUN_140152030(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1403abb60

// @f4 0x1403abbd0
namespace f4m_1403abbd0 {
struct ListEntry
{
    void* item;
    ListEntry* next;

    explicit ListEntry(void* value) : item(value), next(0) {}
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

inline void* AllocateListEntry()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, sizeof(ListEntry), 0, false);
}

typedef ListEntry* (*CreateEntry)(void* item, void* context);

void FUN_1403abbd0(ListEntry* head, void* const& item, CreateEntry create, void* context)
{
    void* value = item;
    if (value)
    {
        if (head->item)
        {
            ListEntry* previous;
            if (create)
                previous = create(head->item, context);
            else
                previous = new (AllocateListEntry()) ListEntry(head->item);
            previous->next = head->next;
            head->next = previous;
            value = item;
        }
        head->item = value;
    }
}
}   // namespace f4m_1403abbd0

// @f4 0x1403abc70
namespace f4m_1403abc70 {
struct ListItem;

struct ListNode
{
    ListItem* item;
    ListNode* next;

    explicit ListNode(ListItem* value) : item(value), next(0) {}
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

typedef ListNode* (*CreateListNode)(ListItem* item, void* context);

void FUN_1403abc70(ListNode* head, ListItem* const& item, CreateListNode createNode, void* context)
{
    if (item)
    {
        ListNode* tail = head;
        while (tail->next)
        {
            tail = tail->next;
        }
        if (tail->item)
        {
            if (createNode)
            {
                tail->next = createNode(item, context);
                return;
            }
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(ListNode), 0, false);
            tail->next = storage ? new (storage) ListNode(item) : 0;
        }
        else
        {
            tail->item = item;
        }
    }
}
}   // namespace f4m_1403abc70

// @f4 0x1403abd40
namespace f4m_1403abd40 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

class TESGrass;
class BGSTextureSet;
class BGSMaterialType;

class TESForm
{
public:
    TESForm() throw();
    virtual void FormSlot0();
    void SetInitialized(bool initialized) throw();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x1A - 0x8];
    uint8_t formType;           // 0x1A
    char pad1B[0x20 - 0x1B];
};

void SetDwordBitAt10Mask8(uint32_t* object, bool value) throw();

struct TEXTURE_HAVOK_DATA
{
    uint8_t friction;
    uint8_t restitution;
};

// BSSimpleList<TESGrass*> with the engine's inline default ctor (empty list)
struct GrassList_1403abd40 : BSSimpleList<TESGrass*>
{
    GrassList_1403abd40() throw() { m_item = 0; m_pkNext = 0; }
};

// src: RTTI (class name)
class TESLandTexture : public TESForm
{
public:
    TESLandTexture() throw()
    {
        formType = 0x17;
        SetInitialized(true);
        pTextureSet = 0;
        HavokData.friction = 0x1e;
        HavokData.restitution = 0x1e;
        pMaterialType = 0;
        cSpecularExponent = 0x1e;
        iShaderTextureIndex = -1;
    }
    virtual void FormSlot0();

    BGSTextureSet* pTextureSet;                  // 0x20
    TEXTURE_HAVOK_DATA HavokData;                // 0x28
    BGSMaterialType* pMaterialType;              // 0x30
    uint8_t cSpecularExponent;                   // 0x38
    int iShaderTextureIndex;                     // 0x3c
    GrassList_1403abd40 TextureGrassList;        // 0x40
};

template <class T, int TypeID>
class ConcreteFormFactory
{
public:
    virtual TESForm* Create();
};

// src: PC_PDB_2019 0x1403abd40
template <>
TESForm* ConcreteFormFactory<TESLandTexture, 23>::Create()
{
    return new TESLandTexture;
}
}   // namespace f4m_1403abd40

// @f4 0x1403abde0
namespace f4m_1403abde0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESLandTexture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESLandTextureFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x17);
}
}   // namespace f4m_1403abde0

// @f4 0x1403abdf0
namespace f4m_1403abdf0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1403abdf0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403abdf0

// @f4 0x1403abe00
namespace f4m_1403abe00 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESLandTexture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESLandTextureFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1403abe00

// @f4 0x1403abe10
namespace f4m_1403abe10 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1403abe10(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403abe10

// @f4 0x1403abe20
namespace f4m_1403abe20 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESLandTexture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESLandTextureFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x18);
}
}   // namespace f4m_1403abe20

// @f4 0x1403abe30
namespace f4m_1403abe30 {
struct ListNode
{
    uint64_t value;
    ListNode* next;
};

bool FUN_1403abe30(ListNode* node, const uint64_t& value)
{
    while (node != NULL && node->value != value)
        node = node->next;
    return node != NULL;
}
}   // namespace f4m_1403abe30

// @f4 0x1403abe50
namespace f4m_1403abe50 {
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

void FUN_1403abf80(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void FUN_1403abe50(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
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
                FUN_1403abf80(second, 0);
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
            FUN_1403abf80(node, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_1403abe50

// @f4 0x1403abf80
namespace f4m_1403abf80 {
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

void FUN_1403abf80(void** self, void (*fn)(void*, void*), void* ctx) {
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
                    FUN_1403abf80(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_1403abf80
