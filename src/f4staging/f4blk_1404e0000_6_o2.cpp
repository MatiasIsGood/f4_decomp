// src/f4staging/f4blk_1404e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x1404e6040
namespace f4m_1404e6040 {
struct MemoryManager;
struct ConditionList;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);
void FUN_1404e6cb0(ConditionList* object, void (*cleanup)(void*, void*), void* context);

ConditionList* FUN_1404e6040(ConditionList* object, uint32_t deletionFlags)
{
    FUN_1404e6cb0(object, nullptr, nullptr);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404e6040

// @f4 0x1404e60a0
namespace f4m_1404e60a0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_1404e6d80(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1404e60a0 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls1404e60a0* FUN_1404e60a0(int flags);
};

Cls1404e60a0* Cls1404e60a0::FUN_1404e60a0(int flags)
{
    FUN_1404e6d80(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1404e60a0

// @f4 0x1404e6100
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404e6100 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class Script;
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

ConcreteFormFactory<Script, 22>* FUN_1404e6100(ConcreteFormFactory<Script, 22>* object, unsigned int flags)
{
    object->ConcreteFormFactory<Script, 22>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404e6100
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404e6170
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404e6170 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class Script;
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

ConcreteFormFactory<Script, 22>* FUN_1404e6170(ConcreteFormFactory<Script, 22>* object, unsigned int flags)
{
    object->ConcreteFormFactory<Script, 22>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404e6170
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404e61e0
namespace f4m_1404e61e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

Object* FUN_1404e61e0(Object* apArg1, int apArg2)
{
    void* value3 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        void* value2 = apArg1->m0;
        if (DAT_1438cce00 != 2)
        {
            void* value = apArg1->m0;
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            value2 = value;
        }
        FUN_141b0f2e0(DAT_1438cc980, value2, 0);
        apArg1->m0 = 0;
        value3 = value2;
    }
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
}   // namespace f4m_1404e61e0

// @f4 0x1404e6280
namespace f4m_1404e6280 {
extern const void* DAT_142c97c48[];
extern unsigned int DAT_1438cce00;
extern unsigned char DAT_1438cc980;
extern void FUN_1404e1780(void* script);
extern void FUN_1404e5d90(void* member);
extern void FUN_1404e5cf0(void* member);
extern void FUN_140152030(void* script);
extern void FUN_141b0f450(void* allocator, unsigned int* state);
extern void FUN_141b0f2e0(void* allocator, void* memory, bool aligned);

// src: RTTI Script; reasoned deleting-destructor name.
void* DestroyScriptAndOptionallyFree(void* script, unsigned int flags)
{
    *static_cast<const void**>(script) = DAT_142c97c48;
    FUN_1404e1780(script);
    FUN_1404e5d90(static_cast<char*>(script) + 0x70);
    FUN_1404e5cf0(static_cast<char*>(script) + 0x60);
    FUN_140152030(script);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, script, false);
    }
    return script;
}
}   // namespace f4m_1404e6280

// @f4 0x1404e6300
namespace f4m_1404e6300 {
class HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(HeapManager* manager, int* state);
void FUN_141b0f2e0(HeapManager* manager, void* memory, bool alignedBlock);

struct BufferOwner {
    uint64_t unk00;
    uint64_t unk08;
    void* buffer;

    BufferOwner* FUN_1404e6300(uint32_t flags);
};

// Deleting destructor: frees the owned buffer, then the object itself when bit 0 of flags is set.
BufferOwner* BufferOwner::FUN_1404e6300(uint32_t flags)
{
    void* memory = buffer;
    if (memory) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
        buffer = 0;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1404e6300

// @f4 0x1404e63a0
namespace f4m_1404e63a0 {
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
void FUN_1404e63a0(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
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
}   // namespace f4m_1404e63a0

// @f4 0x1404e6440
namespace f4m_1404e6440 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode1404e6440 {
    explicit ListNode1404e6440(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode1404e6440* next;  // 08

    void FUN_1404e6440(void* const& value, ListNode1404e6440* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode1404e6440::FUN_1404e6440(void* const& value, ListNode1404e6440* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode1404e6440* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(ListNode1404e6440), 0, false);
        node->next = memory ? new (memory) ListNode1404e6440(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_1404e6440

// @f4 0x1404e6510
namespace f4m_1404e6510 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode1404e6510 {
    explicit ListNode1404e6510(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode1404e6510* next;  // 08

    void FUN_1404e6510(void* const& value, ListNode1404e6510* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode1404e6510::FUN_1404e6510(void* const& value, ListNode1404e6510* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode1404e6510* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(ListNode1404e6510), 0, false);
        node->next = memory ? new (memory) ListNode1404e6510(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_1404e6510

// @f4 0x1404e65e0
namespace f4m_1404e65e0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode1404e65e0 {
    explicit ListNode1404e65e0(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode1404e65e0* next;  // 08

    void FUN_1404e65e0(void* const& value, ListNode1404e65e0* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode1404e65e0::FUN_1404e65e0(void* const& value, ListNode1404e65e0* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode1404e65e0* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(ListNode1404e65e0), 0, false);
        node->next = memory ? new (memory) ListNode1404e65e0(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_1404e65e0

// @f4 0x1404e66b0
namespace f4m_1404e66b0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode1404e66b0 {
    explicit ListNode1404e66b0(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode1404e66b0* next;  // 08

    void FUN_1404e66b0(void* const& value, ListNode1404e66b0* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode1404e66b0::FUN_1404e66b0(void* const& value, ListNode1404e66b0* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode1404e66b0* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(ListNode1404e66b0), 0, false);
        node->next = memory ? new (memory) ListNode1404e66b0(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_1404e66b0

// @f4 0x1404e6790
namespace f4m_1404e6790 {
class MemoryManager;
class Script;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern Script* FUN_1404e1670(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<Script, static_cast<ENUM_FORM_ID>(22)> {
public:
    virtual ~ConcreteFormFactory();
    virtual Script* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
Script* ConcreteFormFactory<Script, static_cast<ENUM_FORM_ID>(22)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x80;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1404e1670(storage);
    }
    return nullptr;
}
}   // namespace f4m_1404e6790

// @f4 0x1404e6810
namespace f4m_1404e6810 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: Script factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetScriptFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x16);
}
}   // namespace f4m_1404e6810

// @f4 0x1404e6820
namespace f4m_1404e6820 {
class ScriptFactory
{
public:
    virtual ~ScriptFactory();
    virtual const char* FUN_1404e6820() const;

private:
    const char* formName;
};

const char* ScriptFactory::FUN_1404e6820() const
{
    return formName;
}
}   // namespace f4m_1404e6820

// @f4 0x1404e6830
namespace f4m_1404e6830 {
// Returns the object itself.
void* FUN_1404e6830(void* self) { return self; }
}   // namespace f4m_1404e6830

// @f4 0x1404e6840
namespace f4m_1404e6840 {
// Returns the object itself.
void* FUN_1404e6840(void* self) { return self; }
}   // namespace f4m_1404e6840

// @f4 0x1404e6850
namespace f4m_1404e6850 {
// Returns the object itself.
void* FUN_1404e6850(void* self) { return self; }
}   // namespace f4m_1404e6850

// @f4 0x1404e6860
namespace f4m_1404e6860 {
// Returns the object itself.
void* FUN_1404e6860(void* self) { return self; }
}   // namespace f4m_1404e6860

// @f4 0x1404e6870
namespace f4m_1404e6870 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_1404e6870(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_1404e6870

// @f4 0x1404e6880
namespace f4m_1404e6880 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_1404e6880(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_1404e6880

// @f4 0x1404e6890
namespace f4m_1404e6890 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404e6890(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404e6890

// @f4 0x1404e68a0
namespace f4m_1404e68a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404e68a0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404e68a0

// @f4 0x1404e68b0
namespace f4m_1404e68b0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404e68b0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404e68b0

// @f4 0x1404e68c0
namespace f4m_1404e68c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404e68c0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404e68c0

// @f4 0x1404e68d0
namespace f4m_1404e68d0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: Script factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetScriptFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x9);
}
}   // namespace f4m_1404e68d0

// @f4 0x1404e68e0
namespace f4m_1404e68e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404e68e0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404e68e0

// @f4 0x1404e68f0
namespace f4m_1404e68f0 {
class Script;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<Script, 22, 66, 9> {
public:
    virtual unsigned FUN_1404e68f0() const;
};

unsigned ConcreteObjectFormFactory<Script, 22, 66, 9>::FUN_1404e68f0() const
{
    return 66;
}
}   // namespace f4m_1404e68f0

// @f4 0x1404e6900
namespace f4m_1404e6900 {
struct UnkObject {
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
    uint8_t unk60;
};

void* FUN_1404e6900(UnkObject* self) {
    return &self->unk60;
}
}   // namespace f4m_1404e6900

// @f4 0x1404e6910
namespace f4m_1404e6910 {
struct UnkObject {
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
    uint8_t unk60;
};

void* FUN_1404e6910(UnkObject* self) {
    return &self->unk60;
}
}   // namespace f4m_1404e6910

// @f4 0x1404e6920
namespace f4m_1404e6920 {
// FUN_1404e6920: returns the float at +0xF0.
// src: reasoned (name unknown)
struct Object_1404e6920 {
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
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    float    value;  // F0

    float FUN_1404e6920();
};

float Object_1404e6920::FUN_1404e6920()
{
    return value;
}
}   // namespace f4m_1404e6920

// @f4 0x1404e6930
namespace f4m_1404e6930 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* FUN_1404e6930(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_1404e6930

// @f4 0x1404e6940
namespace f4m_1404e6940 {
struct UnkObject {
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
    uint8_t unk70;
};

void* FUN_1404e6940(UnkObject* self) {
    return &self->unk70;
}
}   // namespace f4m_1404e6940

// @f4 0x1404e6950
namespace f4m_1404e6950 {
struct UnkObject {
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
    uint8_t unk70;
};

void* FUN_1404e6950(UnkObject* self) {
    return &self->unk70;
}
}   // namespace f4m_1404e6950

// @f4 0x1404e6960
namespace f4m_1404e6960 {
struct UnkObject {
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
    uint8_t unk50;
};

void* FUN_1404e6960(UnkObject* self) {
    return &self->unk50;
}
}   // namespace f4m_1404e6960

// @f4 0x1404e6970
namespace f4m_1404e6970 {
class StandInClass {
public:
    bool FUN_1404e6970();
    void* ptr1;
    void* ptr2;
};

bool StandInClass::FUN_1404e6970()
{
    return ptr2 == nullptr && ptr1 == nullptr;
}
}   // namespace f4m_1404e6970

// @f4 0x1404e6990
namespace f4m_1404e6990 {
class StandInClass {
public:
    bool IsEmpty();
    void* ptr1;
    void* ptr2;
};

bool StandInClass::IsEmpty()
{
    return ptr2 == nullptr && ptr1 == nullptr;
}
}   // namespace f4m_1404e6990

// @f4 0x1404e69b0
namespace f4m_1404e69b0 {
class StandInClass {
public:
    bool FUN_1404e69b0();
    void* ptr1;
    void* ptr2;
};

bool StandInClass::FUN_1404e69b0()
{
    return ptr2 == nullptr && ptr1 == nullptr;
}
}   // namespace f4m_1404e69b0

// @f4 0x1404e69d0
namespace f4m_1404e69d0 {
struct Pair1404e69d0 {
    void* first;
    void* second;
};

// True when both pointers are empty.
bool FUN_1404e69d0(Pair1404e69d0* pair)
{
    return pair->second == nullptr && pair->first == nullptr;
}
}   // namespace f4m_1404e69d0

// @f4 0x1404e69f0
namespace f4m_1404e69f0 {
struct ListEntry {
    void* data;
    ListEntry* next;
};

int FUN_1404e69f0(ListEntry* entry)
{
    int count = 0;
    while (entry != nullptr)
    {
        if (entry->data != nullptr)
        {
            count++;
        }
        entry = entry->next;
    }
    return count;
}
}   // namespace f4m_1404e69f0

// @f4 0x1404e6a10
namespace f4m_1404e6a10 {
struct ListEntry {
    void* data;
    ListEntry* next;
};

int FUN_1404e6a10(ListEntry* entry)
{
    int count = 0;
    while (entry != nullptr)
    {
        if (entry->data != nullptr)
        {
            count++;
        }
        entry = entry->next;
    }
    return count;
}
}   // namespace f4m_1404e6a10

// @f4 0x1404e6a30
namespace f4m_1404e6a30 {
extern void (*DAT_142c17530)(void);

void FUN_1404e6a30(void)
{
    DAT_142c17530();
    return;
}
}   // namespace f4m_1404e6a30

// @f4 0x1404e6a40
namespace f4m_1404e6a40 {
struct UnkObject {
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
    void* unk58;
};

void* FUN_1404e6a40(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_1404e6a40

// @f4 0x1404e6a50
namespace f4m_1404e6a50 {
struct Obj {
    char m_pad_0x0[0x2c8];
    void* m_value;
};

void* FUN_1404e6a50(Obj* self) { return self->m_value; }
}   // namespace f4m_1404e6a50

// @f4 0x1404e6a60
namespace f4m_1404e6a60 {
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

void FUN_1404e6cb0(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void FUN_1404e6a60(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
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
                FUN_1404e6cb0(second, 0);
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
            FUN_1404e6cb0(node, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_1404e6a60

// @f4 0x1404e6b90
namespace f4m_1404e6b90 {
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

void* FUN_1404e5f80(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void FUN_1404e6b90(ItemList* list, NodeCallback callback, void* context)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (callback != NULL)
            callback(list->head, context);
        else if (list->head != NULL)
            FUN_1404e5f80(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace f4m_1404e6b90

// @f4 0x1404e6c20
namespace f4m_1404e6c20 {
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

void* FUN_1404e5fe0(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void FUN_1404e6c20(ItemList* list, NodeCallback callback, void* context)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (callback != NULL)
            callback(list->head, context);
        else if (list->head != NULL)
            FUN_1404e5fe0(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace f4m_1404e6c20

// @f4 0x1404e6cb0
namespace f4m_1404e6cb0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int32_t* a_state);

struct ListNode_1404e6cb0
{
    void* item;      // 00
    ListNode_1404e6cb0* next;  // 08

    void FUN_1404e6cb0(void (*a_func)(ListNode_1404e6cb0*, void*), void* a_context);
};

void ListNode_1404e6cb0::FUN_1404e6cb0(void (*a_func)(ListNode_1404e6cb0*, void*), void* a_context)
{
    while (next) {
        ListNode_1404e6cb0* node = next;
        ListNode_1404e6cb0* following = node->next;
        node->next = 0;
        if (a_func) {
            a_func(next, a_context);
        } else if (ListNode_1404e6cb0* doomed = next) {
            doomed->FUN_1404e6cb0(0, 0);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(doomed, false);
        }
        next = following;
    }
    item = 0;
}
}   // namespace f4m_1404e6cb0

// @f4 0x1404e6d80
namespace f4m_1404e6d80 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int32_t* a_state);

struct ListNode_1404e6d80
{
    void* item;      // 00
    ListNode_1404e6d80* next;  // 08

    void FUN_1404e6d80(void (*a_func)(ListNode_1404e6d80*, void*), void* a_context);
};

void ListNode_1404e6d80::FUN_1404e6d80(void (*a_func)(ListNode_1404e6d80*, void*), void* a_context)
{
    while (next) {
        ListNode_1404e6d80* node = next;
        ListNode_1404e6d80* following = node->next;
        node->next = 0;
        if (a_func) {
            a_func(next, a_context);
        } else if (ListNode_1404e6d80* doomed = next) {
            doomed->FUN_1404e6d80(0, 0);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(doomed, false);
        }
        next = following;
    }
    item = 0;
}
}   // namespace f4m_1404e6d80

// @f4 0x1404e6e50
namespace f4m_1404e6e50 {
// FUN_1404e6e50: removes the first item of a simple list whose head node is kept in place: the second node's item and
// link move into the head, and that node is handed to the given deleter (with its context) or, without one, destroyed
// (FUN_1404e5bb0) and its memory returned to the heap. An empty list just clears the head's item. The list and its
// nodes are private stand-ins in own words; MemoryManager::Deallocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void FUN_1404e5bb0(ListNode* node);   // the node's destructor

struct SimpleList
{
    void FUN_1404e6e50(NodeDeleter deleter, void* context);

    ListNode head;
};

void SimpleList::FUN_1404e6e50(NodeDeleter deleter, void* context)
{
    ListNode* second = head.next;
    if (second)
    {
        head.next = second->next;
        head.item = second->item;
        second->next = 0;
        if (deleter)
        {
            deleter(second, context);
        }
        else
        {
            FUN_1404e5bb0(second);
            GetMemoryManager().Deallocate(second, false);
        }
    }
    else
    {
        head.item = 0;
    }
}
}   // namespace f4m_1404e6e50

// @f4 0x1404e6ed0
namespace f4m_1404e6ed0 {
struct ListNode
{
    void* item;
    ListNode* next;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_1404e5c50(ListNode* node);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

typedef void (*ReleaseNode)(ListNode* node, void* context);

void FUN_1404e6ed0(ListNode* head, ReleaseNode release, void* context)
{
    ListNode* next = head->next;
    if (next)
    {
        head->next = next->next;
        head->item = next->item;
        next->next = 0;
        if (release)
        {
            return release(next, context);
        }
        FUN_1404e5c50(next);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b0f2e0(&DAT_1438cc980, next, false);
    }
    head->item = 0;
}
}   // namespace f4m_1404e6ed0

// @f4 0x1404e6f50
namespace f4m_1404e6f50 {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void FUN_1404e6cb0(ListNode* node, int arg1, int arg2);
void FUN_141b0f450(NodePool* pool, int* initState);
void FUN_141b0f2e0(NodePool* pool, void* memory, int flags);

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_1404e6f50(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            FUN_1404e6cb0(node, 0, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace f4m_1404e6f50

// @f4 0x1404e6fe0
namespace f4m_1404e6fe0 {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void FUN_1404e6d80(ListNode* node, int arg1, int arg2);
void FUN_141b0f450(NodePool* pool, int* initState);
void FUN_141b0f2e0(NodePool* pool, void* memory, int flags);

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_1404e6fe0(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            FUN_1404e6d80(node, 0, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace f4m_1404e6fe0
