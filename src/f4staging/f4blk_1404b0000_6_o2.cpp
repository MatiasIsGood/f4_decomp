// src/f4staging/f4blk_1404b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <new>
#include "BSTArray.h"
#include <Windows.h>
#include <windows.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x1404b6000
namespace f4m_1404b6000 {
// FUN_1404b6000: runs FUN_1401b2cf0 on itself and FUN_14072aa00 on its part at +0x08; returns itself.
// src: reasoned (name unknown)
struct Part_1404b6000 {
    uint64_t unk00;  // 00

    void FUN_14072aa00();
};

struct Object_1404b6000 {
    uint64_t unk00;  // 00
    Part_1404b6000 part;  // 08

    void FUN_1401b2cf0();
    Object_1404b6000* FUN_1404b6000();
};

Object_1404b6000* Object_1404b6000::FUN_1404b6000()
{
    FUN_1401b2cf0();
    part.FUN_14072aa00();
    return this;
}
}   // namespace f4m_1404b6000

// @f4 0x1404b6020
namespace f4m_1404b6020 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_1404b6020(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_1404b6020(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_1404b6020

// @f4 0x1404b60c0
namespace f4m_1404b60c0 {
class TESForm;
class BGSMessage;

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
ConcreteFormFactory<BGSMessage, 108>::~ConcreteFormFactory()
{
    FUN_140151c30(108);
    FUN_140151af0(this);
}
}   // namespace f4m_1404b60c0

// @f4 0x1404b6120
namespace f4m_1404b6120 {
struct FixedString1404b6120 {
    const char* data;
};
// BSFixedString destructor.
void FUN_141b427e0(FixedString1404b6120* string);
// Destructor of the member at +8.
void FUN_14072aa20(void* member);

// A named entry: the name, then its data.
struct NamedEntry1404b6120 {
    FixedString1404b6120 name;  // 00
    char data[8];               // 08

    void FUN_1404b6120();
};

// Destructor: destroy the data, then the name.
void NamedEntry1404b6120::FUN_1404b6120()
{
    FUN_14072aa20(data);
    FUN_141b427e0(&name);
}
}   // namespace f4m_1404b6120

// @f4 0x1404b6140
namespace f4m_1404b6140 {
// src: RTTI
class BGSMenuIcon : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSMenuIcon.
BGSMenuIcon* FUN_1404b6140(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSMenuIcon*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1404b6140

// @f4 0x1404b6190
namespace f4m_1404b6190 {
typedef struct BSSimpleList_MESSAGEBOX_BUTTON BSSimpleList_MESSAGEBOX_BUTTON;

void FUN_1404b6770(BSSimpleList_MESSAGEBOX_BUTTON *thisPtr, int64_t arg2, int64_t arg3);
void FUN_141b0f450(unsigned char *initFlag, unsigned int *fence);
void FUN_141b0f2e0(unsigned char *cbuffer, void *ptr, int64_t isVirtual);

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

BSSimpleList_MESSAGEBOX_BUTTON * FUN_1404b6190(BSSimpleList_MESSAGEBOX_BUTTON *thisPtr, int shouldDeallocate)
{
	FUN_1404b6770(thisPtr, 0, 0);
	if (shouldDeallocate & 1)
	{
		if (DAT_1438cce00 != 2)
		{
			FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
		}
		FUN_141b0f2e0(DAT_1438cc980, thisPtr, 0);
	}
	return thisPtr;
}
}   // namespace f4m_1404b6190

// @f4 0x1404b61f0
namespace f4m_1404b61f0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for BGSMessage (form type 0x6c).
struct BGSMessageFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c90ba8; // ConcreteFormFactory<BGSMessage, 108> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(BGSMessageFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSMessage,108> (scalar deleting destructor)
BGSMessageFormFactory* BGSMessageFormFactory_DeletingDestructor(BGSMessageFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c90ba8;
    FUN_140151c30(0x6c);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1404b61f0

// @f4 0x1404b6260
namespace f4m_1404b6260 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142c90ba8[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSMessage; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSMessage(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c90ba8;
    FUN_140151c30(108);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404b6260

// @f4 0x1404b62d0
namespace f4m_1404b62d0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1404b4e90(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1404b62d0(void* object, uint32_t flags)
{
    FUN_1404b4e90(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404b62d0

// @f4 0x1404b6330
namespace f4m_1404b6330 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14072aa20(void*, int);
void FUN_141b427e0(void*);

void* FUN_1404b6330(void* apArg1, int apArg2)
{
    FUN_14072aa20((char*)apArg1 + 8, apArg2);
    FUN_141b427e0(apArg1);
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
}   // namespace f4m_1404b6330

// @f4 0x1404b63a0
namespace f4m_1404b63a0 {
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
void FUN_1404b63a0(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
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
}   // namespace f4m_1404b63a0

// @f4 0x1404b6440
namespace f4m_1404b6440 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode1404b6440 {
    explicit ListNode1404b6440(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode1404b6440* next;  // 08

    void FUN_1404b6440(void* const& value, ListNode1404b6440* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode1404b6440::FUN_1404b6440(void* const& value, ListNode1404b6440* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode1404b6440* node = this;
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
        void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(ListNode1404b6440), 0, false);
        node->next = memory ? new (memory) ListNode1404b6440(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_1404b6440

// @f4 0x1404b6510
namespace f4m_1404b6510 {
class MemoryManager;
class BGSMessage;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSMessage* FUN_1404b4df0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSMessage, static_cast<ENUM_FORM_ID>(108)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSMessage* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSMessage* ConcreteFormFactory<BGSMessage, static_cast<ENUM_FORM_ID>(108)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x80;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_1404b4df0(storage);
    }
    return nullptr;
}
}   // namespace f4m_1404b6510

// @f4 0x1404b6570
namespace f4m_1404b6570 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMessage factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMessageFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x6c);
}
}   // namespace f4m_1404b6570

// @f4 0x1404b6580
namespace f4m_1404b6580 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404b6580(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404b6580

// @f4 0x1404b6590
namespace f4m_1404b6590 {
// Returns the object itself.
void* FUN_1404b6590(void* self) { return self; }
}   // namespace f4m_1404b6590

// @f4 0x1404b65a0
namespace f4m_1404b65a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404b65a0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404b65a0

// @f4 0x1404b65b0
namespace f4m_1404b65b0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMessage factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMessageFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1404b65b0

// @f4 0x1404b65c0
namespace f4m_1404b65c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404b65c0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404b65c0

// @f4 0x1404b65d0
namespace f4m_1404b65d0 {
class BGSMessage;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSMessage, 108, 62, 4> {
public:
    virtual unsigned FUN_1404b65d0() const;
};

unsigned ConcreteObjectFormFactory<BGSMessage, 108, 62, 4>::FUN_1404b65d0() const
{
    return 62;
}
}   // namespace f4m_1404b65d0

// @f4 0x1404b65e0
namespace f4m_1404b65e0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" bool FUN_1404b65e0(TargetStruct* self)
{
    if (self->unk08 != 0 || self->unk00 != 0)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_1404b65e0

// @f4 0x1404b6600
namespace f4m_1404b6600 {
class DynamicMemoryManagementPol {
};

template <class T, int N, class Alloc>
class BSStringT {
public:
    size_t QByteLengthWithNull() const;
private:
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// src: PC_PDB_2019 0x1404b6600
size_t BSStringT<char, -1, DynamicMemoryManagementPol>::QByteLengthWithNull() const
{
    unsigned int len;
    if (sLen == 0xffff) {
        size_t n = (size_t)-1;
        do { ++n; } while (pString[n] != 0);
        len = (unsigned int)n;
    } else {
        len = sLen;
    }
    return (size_t)len + 1;
}
}   // namespace f4m_1404b6600

// @f4 0x1404b6630
namespace f4m_1404b6630 {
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
    void* unk50;
};

void* FUN_1404b6630(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_1404b6630

// @f4 0x1404b6640
namespace f4m_1404b6640 {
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

void FUN_1404b6770(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void FUN_1404b6640(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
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
                FUN_1404b6770(second, 0);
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
            FUN_1404b6770(node, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_1404b6640

// @f4 0x1404b6770
namespace f4m_1404b6770 {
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

void FUN_1404b6770(void** self, void (*fn)(void*, void*), void* ctx) {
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
                    FUN_1404b6770(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_1404b6770

// @f4 0x1404b6840
namespace f4m_1404b6840 {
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

void FUN_1404b6770(ListNode* node, int arg1, int arg2);
void FUN_141b0f450(NodePool* pool, int* initState);
void FUN_141b0f2e0(NodePool* pool, void* memory, int flags);

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_1404b6840(ItemList* list, NodeCallback callback, void* context)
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
            FUN_1404b6770(node, 0, 0);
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
}   // namespace f4m_1404b6840

// @f4 0x1404b68f0
namespace f4m_1404b68f0 {
extern int DAT_1459d9a60;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1404b68f0()
{
    if (DAT_1459d9a60 == 0)
    {
        FUN_141b10470(&DAT_1459d9a60, "BGSMusicPaletteTrack", 0, 0);
    }
    return DAT_1459d9a60;
}
}   // namespace f4m_1404b68f0

// @f4 0x1404b6930
namespace f4m_1404b6930 {
struct TrackArray_1404b6930
{
    BSTArrayHeapAllocator storage;             
    BSTArrayBase count;                        
};

struct Object_1404b6930
{
    void* vtable;                              
    uint64_t unk08;                            
    uint64_t unk10;                            
    TrackArray_1404b6930 arrays[3];            
    uint32_t field60;                          
    uint32_t field64;                          
    uint32_t field68;                          
    uint32_t field6c;                          
    uint32_t field70;                          
    uint64_t field78;                          
    uint64_t field80;                          
};

extern void* DAT_142c90c58[];

extern "C" void FUN_1404ba1d0(Object_1404b6930* object);
void FUN_141b10fd0(BSTArrayHeapAllocator* storage);
void FUN_141b10d00(BSTArrayBase* count);

Object_1404b6930* FUN_1404b6930(Object_1404b6930* object)
{
    FUN_1404ba1d0(object);
    object->vtable = DAT_142c90c58;
    TrackArray_1404b6930* array = object->arrays;
    int index = 2;
    do {
        FUN_141b10fd0(&array->storage);
        FUN_141b10d00(&array->count);
        ++array;
    } while (--index >= 0);
    object->field6c = 0;
    object->field70 = 0;
    object->field78 = 0;
    object->field80 = 0;
    (&object->field60)[0] = (uint32_t)-1;
    object->field64 = (uint32_t)-1;
    Object_1404b6930* result = object;
    object->field68 = (uint32_t)-1;
    return result;
}
}   // namespace f4m_1404b6930

// @f4 0x1404b6ca0
namespace f4m_1404b6ca0 {
namespace BSAudioUtil {
unsigned int SecondsToMilliseconds(float seconds);
}

class BSIMusicTrack
{
protected:
    enum PlaybackState { Playing = 1, Paused, Finishing, Finished };

    virtual ~BSIMusicTrack();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool immediate, float fadeOut);
    virtual void DoSetDucking(float ducking);
    virtual void DoClearDucking();
    virtual float GetDuration() const;
    virtual PlaybackState GetPlaybackState() const;

    PlaybackState m_playbackState;

public:
    void Update() { DoUpdate(); }
    void Play() { DoPlay(); }
    void Finish(bool immediate, float fadeOut) { DoFinish(immediate, fadeOut); }
    PlaybackState PlaybackStatus() const { return GetPlaybackState(); }
};

class TESForm;
class TESCondition;
class BGSMusicTrack : public BSIMusicTrack
{
public:
    virtual void InitItem(TESForm* form);

private:
    TESCondition* m_conditions;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

namespace BGSMusicUtil {
bool PickRandomTrack(unsigned int& index, const BSTArray<BSIMusicTrack*>& tracks, bool excludeCurrent,
                     unsigned int currentIndex);
}

class BGSMusicPaletteTrack : public BGSMusicTrack
{
private:
    void DoUpdate() override;

    BSTArray<BSIMusicTrack*> m_tracks[3];
    int m_trackIndices[3];
    float m_duration;
    float m_fadeOut;
    uint64_t m_startTime;
};

// src: PC_PDB_2019 0x1404b6ca0
void BGSMusicPaletteTrack::DoUpdate()
{
    const unsigned int duration = BSAudioUtil::SecondsToMilliseconds(m_duration);
    if (GetPlaybackState() != Finishing && GetPlaybackState() != Finished) {
        for (int group = 0; group < 3; ++group) {
            int& currentIndex = m_trackIndices[group];
            bool selectTrack;
            if (currentIndex >= 0) {
                m_tracks[group][currentIndex]->Update();
                selectTrack = m_tracks[group][currentIndex]->PlaybackStatus() == Finished;
            } else {
                selectTrack = true;
            }
            unsigned int nextIndex = -1;
            if (selectTrack && BGSMusicUtil::PickRandomTrack(nextIndex, m_tracks[group], m_tracks[group].size > 1,
                                                            currentIndex)) {
                currentIndex = nextIndex;
                m_tracks[group][currentIndex]->Play();
            }
        }
        if (GetPlaybackState() == Playing) {
            const uint64_t now = GetTickCount64();
            const unsigned int fadeOut = BSAudioUtil::SecondsToMilliseconds(m_fadeOut);
            if (now - m_startTime > duration - fadeOut)
                Finish(false, m_fadeOut);
        }
    } else if (GetPlaybackState() == Finishing && GetTickCount64() - m_startTime > duration) {
        m_playbackState = Finished;
    }
}
}   // namespace f4m_1404b6ca0

// @f4 0x1404b6e10
namespace f4m_1404b6e10 {
extern "C" __declspec(dllimport) uint64_t __stdcall GetTickCount64();

struct TimedSequence;
struct SequenceItem;

struct SequenceItemMethods
{
    void* lifetimeMethods[2];
    void (*Start)(SequenceItem* item);
};

struct SequenceItem
{
    const SequenceItemMethods* methods;
};

struct SequenceTrack
{
    SequenceItem** items;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct TimedSequenceMethods
{
    void* sequenceMethods[8];
    uint32_t (*GetState)(TimedSequence* sequence);
};

struct TimedSequence
{
    const TimedSequenceMethods* methods;
    uint32_t state;
    uint32_t sequenceFlags;
    void* owner;
    SequenceTrack tracks[3];
    int32_t activeIndices[3];
    void* callback;
    uint64_t elapsed;
    uint64_t startedAt;
};

bool FUN_140832600(int32_t* selected, SequenceTrack* track, bool multiple, int32_t previous);

void FUN_1404b6e10(TimedSequence* sequence)
{
    const uint64_t now = GetTickCount64();
    if (sequence->methods->GetState(sequence) == 2)
    {
        sequence->elapsed += now - sequence->startedAt;
    }
    else
    {
        int32_t selected = -1;
        for (uint32_t index = 0; index < 3; ++index)
        {
            const bool multiple = sequence->tracks[index].count > 1;
            int32_t& activeIndex = sequence->activeIndices[index];
            activeIndex = FUN_140832600(&selected, &sequence->tracks[index], multiple, activeIndex)
                ? selected : -1;
        }
        sequence->elapsed = now;
    }

    for (uint32_t index = 0; index < 3; ++index)
    {
        const int32_t activeIndex = sequence->activeIndices[index];
        if (activeIndex >= 0)
        {
            SequenceItem* item = sequence->tracks[index].items[static_cast<uint32_t>(activeIndex)];
            item->methods->Start(item);
        }
    }
    sequence->state = 1;
}
}   // namespace f4m_1404b6e10

// @f4 0x1404b6f00
namespace f4m_1404b6f00 {
// Pauses the palette track: each of its three item lists pauses its selected item (when one is selected), then the
// pause time (GetTickCount64) is kept and the status becomes paused (2).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// A BSTArray's layout over the shared headers: its heap block, then its element count.
template <class T>
class BSTArray
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: CommonLibF4 FormComponents.h (slots 00-0A and member)
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();                                   // 00
    virtual void DoUpdate() = 0;                                // 01
    virtual void DoPlay() = 0;                                  // 02
    virtual void DoPause() = 0;                                 // 03
    virtual void DoFinish(bool immediate, float fadeTime) = 0;  // 04
    virtual float GetDurationImpl() const = 0;                  // 05
    virtual uint32_t GetType() const = 0;                       // 06
    virtual bool TestCanPlay() const;                           // 07
    virtual int32_t GetMusicStatus() const;                     // 08
    virtual void DoSetDuckingAttenuation(uint16_t ducking);     // 09
    virtual void DoClearDucking();                              // 0A

    int32_t trackStatus;   // 08 (MUSIC_STATUS)
};

// src: RTTI (BGSMusicTrack; BSIMusicTrack first)
class BGSMusicTrack : public BSIMusicTrack
{
public:
    unsigned char unknown010[0x8];
};

// src: RTTI (BGSMusicPaletteTrack; BGSMusicTrack first); its fields are named by their offset
class BGSMusicPaletteTrack : public BGSMusicTrack
{
public:
    void DoPause();   // src: CommonLibF4 FormComponents.h (BSIMusicTrack slot 03; vtable from the f4decomp symbol map)

    BSTArray<BSIMusicTrack*> unknown018[3];   // 018
    int32_t unknown060[3];                    // 060
    unsigned char unknown06C[0x14];
    uint64_t unknown080;                      // 080
};

void BGSMusicPaletteTrack::DoPause()
{
    for (uint32_t i = 0; i < 3; ++i)
    {
        if (unknown060[i] >= 0)
            unknown018[i][unknown060[i]]->DoPause();
    }
    unknown080 = GetTickCount64();
    trackStatus = 2;
}
}   // namespace f4m_1404b6f00

// @f4 0x1404b6f80
namespace f4m_1404b6f80 {
// Finishes the palette track: each of its three item lists finishes its selected item (when one is selected) with the
// same arguments, then the status becomes finished (3).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// A BSTArray's layout over the shared headers: its heap block, then its element count.
template <class T>
class BSTArray
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: CommonLibF4 FormComponents.h (slots 00-0A and member)
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();                                   // 00
    virtual void DoUpdate() = 0;                                // 01
    virtual void DoPlay() = 0;                                  // 02
    virtual void DoPause() = 0;                                 // 03
    virtual void DoFinish(bool immediate, float fadeTime) = 0;  // 04
    virtual float GetDurationImpl() const = 0;                  // 05
    virtual uint32_t GetType() const = 0;                       // 06
    virtual bool TestCanPlay() const;                           // 07
    virtual int32_t GetMusicStatus() const;                     // 08
    virtual void DoSetDuckingAttenuation(uint16_t ducking);     // 09
    virtual void DoClearDucking();                              // 0A

    int32_t trackStatus;   // 08 (MUSIC_STATUS)
};

// src: RTTI (BGSMusicTrack; BSIMusicTrack first)
class BGSMusicTrack : public BSIMusicTrack
{
public:
    unsigned char unknown010[0x8];
};

// src: RTTI (BGSMusicPaletteTrack; BGSMusicTrack first); its fields are named by their offset
class BGSMusicPaletteTrack : public BGSMusicTrack
{
public:
    void DoFinish(bool immediate, float fadeTime);   // src: CommonLibF4 FormComponents.h (BSIMusicTrack slot 04; vtable from the f4decomp symbol map)

    BSTArray<BSIMusicTrack*> unknown018[3];   // 018
    int32_t unknown060[3];                    // 060
    unsigned char unknown06C[0x14];
    uint64_t unknown080;                      // 080
};

void BGSMusicPaletteTrack::DoFinish(bool immediate, float fadeTime)
{
    for (uint32_t i = 0; i < 3; ++i)
    {
        if (unknown060[i] >= 0)
            unknown018[i][unknown060[i]]->DoFinish(immediate, fadeTime);
    }
    trackStatus = 3;
}
}   // namespace f4m_1404b6f80
