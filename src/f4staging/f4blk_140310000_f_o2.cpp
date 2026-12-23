// src/f4staging/f4blk_140310000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x14031f030
namespace f4m_14031f030 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14031f030(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14031f030

// @f4 0x14031f0b0
namespace f4m_14031f0b0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14031f0b0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14031f0b0

// @f4 0x14031f130
namespace f4m_14031f130 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14031f130(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14031f130

// @f4 0x14031f1c0
namespace f4m_14031f1c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14031f1c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14031f1c0

// @f4 0x14031f210
namespace f4m_14031f210 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14031f210(ManagedObject* const& object)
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
}   // namespace f4m_14031f210

// @f4 0x14031f290
namespace f4m_14031f290 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14031f290(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14031f290

// @f4 0x14031f2b0
namespace f4m_14031f2b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14031f2b0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14031f2b0

// @f4 0x14031f2e0
namespace f4m_14031f2e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14031f2e0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14031f2e0

// @f4 0x14031f330
namespace f4m_14031f330 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14031f330(ManagedObject* const& object)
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
}   // namespace f4m_14031f330

// @f4 0x14031f3c0
namespace f4m_14031f3c0 {
class TESForm;
class TESLevSpell;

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
ConcreteFormFactory<TESLevSpell, 85>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(85, this);
}
}   // namespace f4m_14031f3c0

// @f4 0x14031f430
namespace f4m_14031f430 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_14031f430(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_14031f430(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_14031f430

// @f4 0x14031f4d0
namespace f4m_14031f4d0 {
class TESForm;
class TESLevSpell;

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
ConcreteFormFactory<TESLevSpell, 85>::~ConcreteFormFactory()
{
    FUN_140151c30(85);
    FUN_140151af0(this);
}
}   // namespace f4m_14031f4d0

// @f4 0x14031f540
namespace f4m_14031f540 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14031f430(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14031f540(void* object, uint32_t flags)
{
    FUN_14031f430(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14031f540

// @f4 0x14031f5a0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14031f5a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESLevSpell;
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

ConcreteFormFactory<TESLevSpell, 85>* FUN_14031f5a0(ConcreteFormFactory<TESLevSpell, 85>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLevSpell, 85>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14031f5a0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031f610
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14031f610 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESLevSpell;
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

ConcreteFormFactory<TESLevSpell, 85>* FUN_14031f610(ConcreteFormFactory<TESLevSpell, 85>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLevSpell, 85>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14031f610
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031f680
namespace f4m_14031f680 {
extern "C" void* DAT_142c78b28;
extern "C" void* DAT_142c78e68;
extern "C" void FUN_140152220(void* self);
extern "C" void FUN_14015b640(void* self);
extern "C" void FUN_140324400(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void* FUN_14031f680(void* self, uint32_t flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142c78b28;
    *reinterpret_cast<void**>(p + 0x68) = &DAT_142c78e68;
    FUN_140152220(p);
    FUN_14015b640(p + 0x68);
    FUN_140324400(p);
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, false);
    }
    return p;
}
}   // namespace f4m_14031f680

// @f4 0x14031f710
namespace f4m_14031f710 {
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
void FUN_14031f710(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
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
}   // namespace f4m_14031f710

// @f4 0x14031f7b0
namespace f4m_14031f7b0 {
void* FUN_141b0efd0(void* pool, size_t size, size_t alignment, int flags);
void FUN_141b0f450(void* pool, void* flag);
void FUN_140324310(void* form) throw();
void FUN_14015b610(void* member) throw();
void FUN_140153d70(void* form, bool flag) throw();

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142c78e68;

class __declspec(novtable) TESLevSpellBase {
public:
    TESLevSpellBase() throw()
    {
        FUN_140324310(this);
    }

    virtual void Slot0();

    char unknown8[0x12];
    uint8_t formType;
    char unknown1B[0x4d];
};

struct TESLevSpellList {
    TESLevSpellList() throw()
    {
        FUN_14015b610(this);
    }

    const void* vtable;
    char unknown8[0x28];
};

class TESLevSpell : public TESLevSpellBase, public TESLevSpellList {
public:
    TESLevSpell() throw()
    {
        vtable = &DAT_142c78e68;
        formType = 0x55;
        FUN_140153d70(this, true);
    }

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, 0);
    }

    virtual void Slot0();
};

// src: RTTI (TESLevSpell vtable)
// Creates a leveled spell form from the pool, or returns null when the allocation fails.
TESLevSpell* FUN_14031f7b0()
{
    return new TESLevSpell;
}
}   // namespace f4m_14031f7b0

// @f4 0x14031f840
namespace f4m_14031f840 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESLevSpell factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESLevSpellFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x55);
}
}   // namespace f4m_14031f840

// @f4 0x14031f850
namespace f4m_14031f850 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14031f850(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14031f850

// @f4 0x14031f860
namespace f4m_14031f860 {
// Returns the object itself.
void* FUN_14031f860(void* self) { return self; }
}   // namespace f4m_14031f860

// @f4 0x14031f870
namespace f4m_14031f870 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14031f870(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14031f870

// @f4 0x14031f880
namespace f4m_14031f880 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESLevSpell factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESLevSpellFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x2);
}
}   // namespace f4m_14031f880

// @f4 0x14031f890
namespace f4m_14031f890 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14031f890(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14031f890

// @f4 0x14031f8a0
namespace f4m_14031f8a0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESLevSpell factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESLevSpellFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x1b);
}
}   // namespace f4m_14031f8a0

// @f4 0x14031f8b0
namespace f4m_14031f8b0 {
struct ListNode
{
    uint64_t value;
    ListNode* next;
};

bool FUN_14031f8b0(ListNode* node, const uint64_t& value)
{
    while (node != NULL && node->value != value)
        node = node->next;
    return node != NULL;
}
}   // namespace f4m_14031f8b0

// @f4 0x14031f8d0
namespace f4m_14031f8d0 {
struct ListNode
{
    void* item;
    ListNode* next;
};

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* FUN_14031f540(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void FUN_14031f8d0(ItemList* list, NodeCallback callback, void* context)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (callback != NULL)
            callback(list->head, context);
        else if (list->head != NULL)
            FUN_14031f540(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace f4m_14031f8d0

// @f4 0x14031f9d0
namespace f4m_14031f9d0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14031f9d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14031f9d0

// @f4 0x14031fa20
namespace f4m_14031fa20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14031fa20(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14031fa20

// @f4 0x14031fca0
namespace f4m_14031fca0 {
struct Base{void** vtable;unsigned long long unk08;unsigned long long unk10;unsigned long long unk18;unsigned long long unk20;unsigned long long unk28;unsigned long long unk30;unsigned long long unk38;unsigned long long unk40;unsigned long long unk48;unsigned long long unk50;unsigned long long unk58;unsigned long long unk60;void FUN_140326ca0();};
struct Model{void** vtable;unsigned long long unk08;unsigned long long unk10;unsigned long long unk18;unsigned long long unk20;unsigned long long unk28;unsigned long long unk30;unsigned long long unk38;void FUN_140052c90();};
struct Texture{void** vtable;unsigned long long unk08;void FUN_1401690c0();};
struct Message{void** vtable;unsigned long long unk08;unsigned long long unk10;void FUN_140142580();};
struct Weight{void** vtable;unsigned long long unk08;void FUN_14016a200();};
struct Value{void** vtable;unsigned long long unk08;void FUN_140169a50();};
struct Destructible{void** vtable;unsigned long long unk08;void FUN_140139580();};
struct Equip{void** vtable;unsigned long long unk08;};
struct Property{void** vtable;unsigned long long unk08;void FUN_140054d30();};
struct OpenClose{void** vtable;};
struct Keyword{void** vtable;unsigned long long unk08;unsigned long long unk10;unsigned long long unk18;void FUN_140140f30();};
extern void* DAT_142c790f8[];
extern void* DAT_142c79438[];
extern void* DAT_142c79498[];
extern void* DAT_142c794f8[];
extern void* DAT_142c79538[];
extern void* DAT_142c79578[];
extern void* DAT_142c795b8[];
extern void* DAT_142c795f8[];
extern void* DAT_142c79648[];
extern void* DAT_142c79688[];
extern void* DAT_142c796b8[];
extern void* DAT_142c79700[];
extern void* DAT_142c790c8[];
extern void* DAT_142c4bf38[];
struct Object{Base p0;Model p68;Texture pa8;Message pb8;Weight pd0;Value pe0;Destructible pf0;Equip p100;Property p110;OpenClose p120;Keyword p128;unsigned long long unk148;unsigned long long unk150;unsigned long long unk158;unsigned long long unk160;unsigned long long unk168;unsigned long long unk170;unsigned long long unk178;unsigned long long unk180;unsigned long long unk188;Texture gobo;void FUN_14031fca0();};
// src: PC_PDB_2019 0x14031fca0
void Object::FUN_14031fca0(){
p0.vtable=DAT_142c790f8;
p68.vtable=DAT_142c79438;
pa8.vtable=DAT_142c79498;
pb8.vtable=DAT_142c794f8;
pd0.vtable=DAT_142c79538;
pe0.vtable=DAT_142c79578;
pf0.vtable=DAT_142c795b8;
p100.vtable=DAT_142c795f8;
p110.vtable=DAT_142c79648;
p120.vtable=DAT_142c79688;
p128.vtable=DAT_142c796b8;
*reinterpret_cast<void***>(&p128.unk08)=DAT_142c79700;gobo.FUN_1401690c0();p128.FUN_140140f30();p120.vtable=DAT_142c790c8;p110.FUN_140054d30();p100.vtable=DAT_142c4bf38;pf0.FUN_140139580();pe0.FUN_140169a50();pd0.FUN_14016a200();pb8.FUN_140142580();pa8.FUN_1401690c0();p68.FUN_140052c90();p0.FUN_140326ca0();}
}   // namespace f4m_14031fca0

// @f4 0x14031fe20
namespace f4m_14031fe20 {
struct Object_14031fe20
{
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    uint64_t unk18;    
    uint64_t unk20;    
    uint64_t unk28;    
    uint64_t unk30;    
    uint64_t unk38;    
    uint64_t unk40;    
    uint64_t unk48;    
    uint64_t unk50;    
    uint64_t unk58;    
    uint64_t unk60;    
    uint64_t unk68;    
    uint64_t unk70;    
    uint64_t unk78;    
    uint64_t unk80;    
    uint64_t unk88;    
    uint64_t unk90;    
    uint64_t unk98;    
    uint64_t unka0;    
    uint64_t unka8;    
    uint64_t unkb0;    
    uint64_t unkb8;    
    uint64_t unkc0;    
    uint64_t unkc8;    
    uint64_t unkd0;    
    uint64_t unkd8;    
    uint64_t unke0;    
    uint64_t unke8;    
    uint64_t unkf0;    
    uint64_t unkf8;    
    uint64_t unk100;   
    uint64_t unk108;   
    uint64_t unk110;   
    uint64_t unk118;   
    uint64_t unk120;   
    uint64_t unk128;   
    uint64_t unk130;   
    uint64_t unk138;   
    uint64_t unk140;   
    uint64_t unk148;   
    uint64_t unk150;   
    uint32_t unk158;   
    float unk15c;      
    float unk160;      
    uint64_t unk168;   
    uint32_t unk170;   
    float unk174;      
    float unk178;      
    float unk17c;      
    float unk180;      
    uint64_t unk188;   
    uint64_t unk190;   
    uint64_t unk198;   
    uint64_t unk1a0;   
    uint64_t unk1a8;   
    uint64_t unk1b0;   
    uint64_t unk1b8;   
};

void FUN_14031fe20(Object_14031fe20* object)
{
    object->unk188 = 0;
    memset(&object->unk148, 0, 0x38);
    object->unk160 = 0.001f;
    object->unk180 = 1.0f;
    object->unk15c = 90.0f;
    object->unk170 = 0;
    object->unk174 = 1.0f;
    object->unk178 = 2.0f;
    object->unk17c = 10.0f;
    object->unk1b0 = 0;
    object->unk1b8 = 0;
}
}   // namespace f4m_14031fe20
