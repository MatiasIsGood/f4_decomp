// src/f4staging/f4blk_1407f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x1407f10a0
namespace f4m_1407f10a0 {
struct HashMap_1407f10a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1407ef9e0(HashMap_1407f10a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1407f0d70(HashMap_1407f10a0* map);

void FUN_1407f10a0(HashMap_1407f10a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1407ef9e0(map, map->entries, keyHash, key, value, &result))
        FUN_1407f0d70(map);
}
}   // namespace f4m_1407f10a0

// @f4 0x1407f1170
namespace f4m_1407f1170 {
struct T1170Node;

// A list of child nodes.
struct T1170Children {
    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

// A node of the tree: its id at +0x14, its kind at +0x1A, its parent at +0x28, the previous sibling at +0x30 and
// its children at +0x48.
struct T1170Node {
    char unk00[0x14];                  // 00
    uint32_t id;                       // 14
    char unk18[0x02];                  // 18
    uint8_t kind;                      // 1A
    char unk1B[0x0D];                  // 1B
    T1170Node* parent;                 // 28
    T1170Node* previous;               // 30
    char unk38[0x10];                  // 38
    T1170Children children;            // 48
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);  // makes room for an item at an index

// The index of a child in the list, or -1.
__forceinline uint32_t T1170IndexOf(T1170Children* list, T1170Node* child)
{
    uint32_t found = 0xFFFFFFFF;
    const uint32_t size = list->base.size;
    for (uint32_t i = 0; i < size && found == 0xFFFFFFFF; ++i) {
        if (static_cast<T1170Node**>(list->allocator.data)[i] == child) {
            found = i;
        }
    }
    return found;
}

// src: reasoned name (adds a child to a tree node; the real name is not known yet).
// Puts the child at the index (or at the end for -1) unless it is the node itself; when linking, also sets its
// previous sibling, makes it the next one's previous sibling and sets its parent.
void FUN_1407f1170(T1170Node* parent, T1170Node* child, int32_t index, bool link)
{
    if (parent->kind == child->kind && parent->id == child->id) {
        return;
    }
    T1170Children* list = &parent->children;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&list->allocator);
    if (index == -1) {
        const uint32_t slot = list->base.AddUninitialized(functor, list->allocator.capacity, sizeof(T1170Node*));
        if (slot != 0xFFFFFFFF) {
            new (&static_cast<T1170Node**>(list->allocator.data)[slot]) T1170Node*(child);
        }
    } else if (FUN_141b10e10(&list->base, &functor, list->allocator.data, list->allocator.capacity, index,
                             sizeof(T1170Node*))) {
        new (&static_cast<T1170Node**>(list->allocator.data)[static_cast<uint32_t>(index)]) T1170Node*(child);
    }
    if (link) {
        const uint32_t position = index > -1 ? index : T1170IndexOf(list, child);
        child->previous = position ? static_cast<T1170Node**>(list->allocator.data)[position - 1] : NULL;
        if (static_cast<int32_t>(position) < static_cast<int32_t>(parent->children.base.size - 1)) {
            static_cast<T1170Node**>(list->allocator.data)[position + 1]->previous = child;
        }
        child->parent = parent;
    }
}
}   // namespace f4m_1407f1170

// @f4 0x1407f12a0
namespace f4m_1407f12a0 {
// BSTArray<T, BSTArrayHeapAllocator>, reduced to what RemoveChild needs.  src: RTTI (class names), modding community
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t iIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size && iIndex == (uint32_t)-1; ++i)
        {
            if (((T*)this->data)[i] == item)
                iIndex = i;
        }
        return iIndex;
    }
    T& operator[](uint32_t index) { return ((T*)this->data)[index]; }

    void RemoveAt(uint32_t index)
    {
        if (size == 1)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

class BGSStoryManagerBranchNode;

// src: PC_PDB_2019 (BGSStoryManagerNodeBase, reduced)
class BGSStoryManagerNodeBase
{
public:
    char treeFormData[0x28];                     // 00 BGSStoryManagerTreeForm
    BGSStoryManagerBranchNode* pParent;          // 28
    BGSStoryManagerNodeBase* pPrevSibling;       // 30
    uint32_t iMaxQuests;                         // 38
    uint32_t iFlags;                             // 3c
    void* Conditions;                            // 40 TESCondition
};

// src: PC_PDB_2019 (BGSStoryManagerBranchNode)
class BGSStoryManagerBranchNode : public BGSStoryManagerNodeBase
{
public:
    bool RemoveChild(BGSStoryManagerNodeBase* apChild, bool abUpdatePointers);

    BSTArray<BGSStoryManagerNodeBase*> Children;   // 48
};

// src: PC_PDB_2019 0x1407f12a0
bool BGSStoryManagerBranchNode::RemoveChild(BGSStoryManagerNodeBase* apChild, bool abUpdatePointers)
{
    int iIndex = Children.GetItemIndex(apChild);

    if (iIndex == -1)
        return false;

    if (abUpdatePointers && iIndex < (int)(Children.GetSize() - 1))
    {
        BGSStoryManagerNodeBase* pNext = Children[iIndex + 1];
        if (iIndex == 0)
            pNext->pPrevSibling = 0;
        else
            pNext->pPrevSibling = Children[iIndex - 1];
    }

    Children.RemoveAt(iIndex);
    apChild->pParent = 0;
    return true;
}
}   // namespace f4m_1407f12a0

// @f4 0x1407f13a0
namespace f4m_1407f13a0 {
void FUN_1407f1db0();

void FUN_1407f13a0(void)
{
    FUN_1407f1db0();
    return;
}
}   // namespace f4m_1407f13a0

// @f4 0x1407f13b0
namespace f4m_1407f13b0 {
void FUN_140153d70(void*, unsigned char);
void FUN_1407f20b0(void*);

void FUN_1407f13b0(void* apArg1)
{
    FUN_1407f20b0(apArg1);
    FUN_140153d70(apArg1, 1);
}
}   // namespace f4m_1407f13b0

// @f4 0x1407f13e0
namespace f4m_1407f13e0 {
struct VirtualObject {
  virtual void Unknown00();
  virtual void Unknown08(void *value);
};

void FUN_1407f13e0(void *value, VirtualObject *object) {
  object->Unknown08(value);
}
}   // namespace f4m_1407f13e0

// @f4 0x1407f1400
namespace f4m_1407f1400 {
struct Cls_1407f1400 {
    uint8_t unk00[0x48];
    void** items;
    uint8_t unk50[0x8];
    uint32_t count;
};

extern "C" uint32_t FUN_1407f1400(Cls_1407f1400* self)
{
    uint32_t total = 0;
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            void* obj = self->items[i];
            void** vtbl = *reinterpret_cast<void***>(obj);
            typedef uint32_t (__fastcall *Fn)(void*);
            total += reinterpret_cast<Fn>(vtbl[0x270 / 8])(obj);
            ++i;
        } while (i < self->count);
    }
    return total;
}
}   // namespace f4m_1407f1400

// @f4 0x1407f1480
namespace f4m_1407f1480 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1407f1480(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1407f1480

// @f4 0x1407f14d0
namespace f4m_1407f14d0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_1407f14d0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1407f14d0

// @f4 0x1407f1520
namespace f4m_1407f1520 {
class TESForm;
class BGSStoryManagerBranchNode;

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
ConcreteFormFactory<BGSStoryManagerBranchNode, 116>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(116, this);
}
}   // namespace f4m_1407f1520

// @f4 0x1407f1550
namespace f4m_1407f1550 {
class TESForm;
class BGSStoryManagerBranchNode;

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
ConcreteFormFactory<BGSStoryManagerBranchNode, 116>::~ConcreteFormFactory()
{
    FUN_140151c30(116);
    FUN_140151af0(this);
}
}   // namespace f4m_1407f1550

// @f4 0x1407f15b0
namespace f4m_1407f15b0 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142d03c68[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfBGSStoryManagerBranchNode; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfBGSStoryManagerBranchNode(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d03c68;
    FUN_140151c30(116);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1407f15b0

// @f4 0x1407f1620
namespace f4m_1407f1620 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1407f1620(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1407f1620

// @f4 0x1407f1680
namespace f4m_1407f1680 {
struct BGSStoryManagerNodeBase;  // BGSStoryManagerNodeBase

// BSTArray<BGSStoryManagerNodeBase*, BSTArrayHeapAllocator>
struct BGSStoryManagerNodeBasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSStoryManagerNodeBasePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSStoryManagerNodeBase*));
}
}   // namespace f4m_1407f1680

// @f4 0x1407f16c0
namespace f4m_1407f16c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_140123f30(void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_1407f16c0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 96, 0, 0);
    if (result != 0) {
        FUN_140123f30(result);
    }
}
}   // namespace f4m_1407f16c0

// @f4 0x1407f1710
namespace f4m_1407f1710 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSStoryManagerBranchNode;

const ENUM_FORM_ID kSMBN = static_cast<ENUM_FORM_ID>(0x74);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSStoryManagerBranchNode, kSMBN>*)
{
    return kSMBN;
}
}   // namespace f4m_1407f1710

// @f4 0x1407f1720
namespace f4m_1407f1720 {
// An object whose word at 0x08 is read.
struct Word08Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

uint64_t FUN_1407f1720(Word08Holder* object)
{
    return object->unk08;
}
}   // namespace f4m_1407f1720

// @f4 0x1407f1730
namespace f4m_1407f1730 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_1407f1730(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = FUN_141b10e10(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_1407f1730

// @f4 0x1407f17a0
namespace f4m_1407f17a0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1407f17a0(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_1407f17a0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_1407f17a0

// @f4 0x1407f17e0
namespace f4m_1407f17e0 {
struct BGSStoryManagerNodeBase;  // BGSStoryManagerNodeBase

// BSTArray<BGSStoryManagerNodeBase*, BSTArrayHeapAllocator>
struct BGSStoryManagerNodeBasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSStoryManagerNodeBasePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSStoryManagerNodeBase*));
}
}   // namespace f4m_1407f17e0

// @f4 0x1407f1810
namespace f4m_1407f1810 {
void FUN_1407f1810(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1407f1810

// @f4 0x1407f1890
namespace f4m_1407f1890 {
// Sets a story manager event node's data to its defaults: the node's own defaults, then no event.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 BGSStoryManagerTreeForm.h.
class BGSRegisteredStoryEvent;

class BGSStoryManagerNodeBase
{
public:
    void FUN_1407f1d80();                // BGSStoryManagerNodeBase::InitializeData
};

// src: RTTI (BGSStoryManagerEventNode)
class BGSStoryManagerEventNode : public BGSStoryManagerNodeBase
{
public:
    void FUN_1407f1890();

    unsigned char unknown000[0x60];
    const BGSRegisteredStoryEvent* event;
};

void BGSStoryManagerEventNode::FUN_1407f1890()
{
    BGSStoryManagerNodeBase::FUN_1407f1d80();
    event = 0;
}
}   // namespace f4m_1407f1890

// @f4 0x1407f18c0
namespace f4m_1407f18c0 {
void FUN_1407f1db0();

void FUN_1407f18c0(void)
{
    FUN_1407f1db0();
    return;
}
}   // namespace f4m_1407f18c0

// @f4 0x1407f18d0
namespace f4m_1407f18d0 {
struct Local18;
struct Object;

struct Local18
{
	unsigned int u0;
	char pad04[0x4];
};

struct Object
{
	char pad00[0x60];
	unsigned __int64 u60;
};

unsigned char FUN_1407f1e10();
unsigned int FUN_1401316e0(unsigned __int64);
void FUN_1401317f0(unsigned __int64, void*, unsigned int);
void FUN_140131730(unsigned __int64);

unsigned char FUN_1407f18d0(Object* apThis, unsigned __int64 auiArg1)
{
	Local18 kLocal18;
	unsigned char r0 = FUN_1407f1e10();
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	unsigned int r1 = FUN_1401316e0(auiArg1);
	if ((unsigned int)r1 == 0x4d414e45)
	{
	kLocal18.u0 = 0;
	FUN_1401317f0(auiArg1, &kLocal18, 4);
	FUN_140131730(auiArg1);
	unsigned int v0 = kLocal18.u0;
	apThis->u60 = (unsigned __int64)v0;
	}
	return 1;
}
}   // namespace f4m_1407f18d0

// @f4 0x1407f1950
namespace f4m_1407f1950 {
void SetDwordBitAt10Mask8(uint32_t* object, bool value) throw();

class BGSRegisteredStoryEvent;
class BGSStoryManagerEventNode;

class BGSStoryEventManager
{
public:
    uint32_t GetEventIndex(uint32_t id) const throw();
    const BGSRegisteredStoryEvent* GetEventData(uint32_t index) const throw();
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance() throw();
};

class BGSStoryManager
{
public:
    void AddEventNode(const BGSRegisteredStoryEvent* apEvent, BGSStoryManagerEventNode* apNode) throw();
};

extern BGSStoryManager* DAT_1458d32f8;     // BGSStoryManager::pinstanceS

class BGSStoryManagerNodeBase
{
public:
    virtual ~BGSStoryManagerNodeBase();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void InitItemImpl();

    bool IsInitialized() const { return (flags >> 3) & 1; }

    char pad08[0x10 - 0x08];
    uint32_t flags;                 // 0x10
    char pad14[0x60 - 0x14];
};

// src: RTTI (class name), virtual function slot 22
class BGSStoryManagerEventNode : public BGSStoryManagerNodeBase
{
public:
    virtual void InitItemImpl();

    union
    {
        uint32_t eventId;                       // 0x60
        const BGSRegisteredStoryEvent* pEvent;
    };
};

// src: PC_PDB_2019 0x1407f1950
void BGSStoryManagerEventNode::InitItemImpl()
{
    if (IsInitialized())
        return;
    BGSStoryManagerNodeBase::InitItemImpl();
    uint32_t uiEventID = eventId;
    uint32_t index = BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventIndex(uiEventID);
    if (index != 0xFFFFFFFF)
    {
        pEvent = BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventData(index);
        DAT_1458d32f8->AddEventNode(pEvent, this);
    }
    else
    {
        pEvent = 0;
    }
    SetDwordBitAt10Mask8((uint32_t*)this, true);
}
}   // namespace f4m_1407f1950

// @f4 0x1407f19d0
namespace f4m_1407f19d0 {
// The node's editor ID: its event's name, or a fixed text when it has no event or is not initialized (form flag bit 3).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSRegisteredStoryEvent)
class BGSRegisteredStoryEvent
{
public:
    const char* FUN_1407ecf50() const;   // the event's name
};

// src: RTTI (TESForm); formFlags after CommonLibF4 TESForms.h, with a bit test of our own
class TESForm
{
public:
    virtual ~TESForm();

    bool IsFlagSet(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }

    unsigned char unknown008[0x8];
    uint32_t formFlags;   // 010
};

// src: RTTI (BGSStoryManagerEventNode; bases BGSStoryManagerBranchNode ... TESForm); event after CommonLibF4
// BGSStoryManagerTreeForm.h
class BGSStoryManagerEventNode : public TESForm
{
public:
    const char* FUN_1407f19d0() const;

    unsigned char unknown018[0x48];
    const BGSRegisteredStoryEvent* event;   // 060
};

const char* BGSStoryManagerEventNode::FUN_1407f19d0() const
{
    if (IsFlagSet(3))
    {
        if (event)
            return event->FUN_1407ecf50();
        return "(No event)";
    }
    return "(Uninitialized event node)";
}
}   // namespace f4m_1407f19d0

// @f4 0x1407f1a00
namespace f4m_1407f1a00 {
class TESForm;
class BGSStoryManagerEventNode;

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
ConcreteFormFactory<BGSStoryManagerEventNode, 118>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(118, this);
}
}   // namespace f4m_1407f1a00

// @f4 0x1407f1af0
namespace f4m_1407f1af0 {
class TESForm;
class BGSStoryManagerEventNode;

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
ConcreteFormFactory<BGSStoryManagerEventNode, 118>::~ConcreteFormFactory()
{
    FUN_140151c30(118);
    FUN_140151af0(this);
}
}   // namespace f4m_1407f1af0

// @f4 0x1407f1b50
namespace f4m_1407f1b50 {
extern void* DAT_142d03cc8[];
void FUN_1407f1db0(void* apThis);
void FUN_140124e60(void* apThis);

void FUN_1407f1b50(void** apThis)
{
	*apThis = DAT_142d03cc8;
	FUN_1407f1db0(apThis);
	FUN_140124e60(apThis);
}
}   // namespace f4m_1407f1b50

// @f4 0x1407f1b80
namespace f4m_1407f1b80 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142d03f48[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfBGSStoryManagerEventNode; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfBGSStoryManagerEventNode(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d03f48;
    FUN_140151c30(118);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1407f1b80

// @f4 0x1407f1bf0
namespace f4m_1407f1bf0 {
extern "C" void FUN_140151c30(unsigned char formType);
extern "C" void FUN_140151af0(void *obj);
extern "C" void FUN_141b0f450(void *pool, int *state);
extern "C" void FUN_141b0f2e0(void *pool, void *item, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];
extern "C" char DAT_142d03f48;

// src: RTTI vtable ??_7?$ConcreteFormFactory@VBGSStoryManagerEventNode@@struct FactoryStubHG@@@6B@ (form type 0x76).
struct FactoryStub
{
    void *ConstructStoryManagerEventNodeFactory(unsigned int mode);
};

void *FactoryStub::ConstructStoryManagerEventNodeFactory(unsigned int mode)
{
    *(void **)this = &DAT_142d03f48;
    FUN_140151c30(0x76);
    FUN_140151af0(this);

    if (mode & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }

    return this;
}
}   // namespace f4m_1407f1bf0

// @f4 0x1407f1c60
namespace f4m_1407f1c60 {
void FUN_1407f1db0(void* object);
extern const void* const DAT_142d03cc8[];
void FUN_140124e60(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BGSStoryManagerEventNode; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSStoryManagerEventNode(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d03cc8;
    FUN_1407f1db0(object);
    FUN_140124e60(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1407f1c60

// @f4 0x1407f1cd0
namespace f4m_1407f1cd0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* pool, int* state);
void FUN_1407f1a70(void* object);

void FUN_1407f1cd0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = DAT_1438cc980.Allocate(0x68, 0, false);
    if (memory != NULL)
        FUN_1407f1a70(memory);
}
}   // namespace f4m_1407f1cd0

// @f4 0x1407f1d20
namespace f4m_1407f1d20 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSStoryManagerEventNode;

const ENUM_FORM_ID kSMEN = static_cast<ENUM_FORM_ID>(0x76);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSStoryManagerEventNode, kSMEN>*)
{
    return kSMEN;
}
}   // namespace f4m_1407f1d20

// @f4 0x1407f1d30
namespace f4m_1407f1d30 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1407f1d30(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1407f1d30

// @f4 0x1407f1d40
namespace f4m_1407f1d40 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSStoryManagerEventNode;

const OBJECT_CATEGORY_TYPE kBGSStoryManagerEventNodeObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    BGSStoryManagerEventNode, static_cast<ENUM_FORM_ID>(0x76),
    static_cast<OBJECT_TYPE>(93), kBGSStoryManagerEventNodeObjectCategory> BGSStoryManagerEventNodeObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const BGSStoryManagerEventNodeObjectFactory*)
{
    return kBGSStoryManagerEventNodeObjectCategory;
}
}   // namespace f4m_1407f1d40

// @f4 0x1407f1d50
namespace f4m_1407f1d50 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1407f1d50(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1407f1d50

// @f4 0x1407f1d60
namespace f4m_1407f1d60 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSStoryManagerEventNode;

const OBJECT_TYPE kBGSStoryManagerEventNodeObjectType = static_cast<OBJECT_TYPE>(93);
typedef ConcreteObjectFormFactory<
    BGSStoryManagerEventNode, static_cast<ENUM_FORM_ID>(0x76),
    kBGSStoryManagerEventNodeObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> BGSStoryManagerEventNodeObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSStoryManagerEventNodeObjectFactory*)
{
    return kBGSStoryManagerEventNodeObjectType;
}
}   // namespace f4m_1407f1d60

// @f4 0x1407f1d70
namespace f4m_1407f1d70 {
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
    void* unk60;
};

void* FUN_1407f1d70(UnkObject* self) {
    return self->unk60;
}
}   // namespace f4m_1407f1d70

// @f4 0x1407f1d80
namespace f4m_1407f1d80 {
// Sets a story manager node's data to its defaults: the form's own defaults, then no parent or previous sibling, no
// quest limit and no flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 BGSStoryManagerTreeForm.h.
class TESForm
{
public:
    void FUN_140152130();                // TESForm::InitializeData

    unsigned char unknown000[0x20];
};

class BGSStoryManagerBranchNode;

// src: RTTI (BGSStoryManagerNodeBase)
class BGSStoryManagerNodeBase : public TESForm
{
public:
    void FUN_1407f1d80();

    unsigned char unknown020[0x8];
    BGSStoryManagerBranchNode* parent;
    BGSStoryManagerNodeBase* prevSibling;
    uint32_t maxQuests;
    uint32_t flags;
};

void BGSStoryManagerNodeBase::FUN_1407f1d80()
{
    TESForm::FUN_140152130();
    parent = 0;
    prevSibling = 0;
    maxQuests = 0;
    flags = 0;
}
}   // namespace f4m_1407f1d80

// @f4 0x1407f1db0
namespace f4m_1407f1db0 {
// Clears a story manager node's data: the form's own data and its conditions, then, unless the data handler is
// clearing all data, detaches an initialized node from its parent branch.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESDataHandler;
extern TESDataHandler* DAT_1458cf080;                  // TESDataHandler::singleton (src: CommonLibF4 TESDataHandler.h, id 711558)

class TESDataHandler
{
public:
    static TESDataHandler* GetSingleton() { return DAT_1458cf080; }   // src: CommonLibF4 TESDataHandler.h

    unsigned char unknown000[0x100D];
    bool clearingData;                   // src: CommonLibF4 TESDataHandler.h
};

class TESForm
{
public:
    bool TestFlag(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }
    void FUN_140152220();                // TESForm::ClearData

    unsigned char unknown000[0x10];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
    unsigned char unknown014[0xC];
};

class TESCondition
{
public:
    void FUN_14072aec0();

    void* head;                          // src: CommonLibF4 TESCondition.h
};

class BGSStoryManagerNodeBase;

class BGSStoryManagerBranchNode
{
public:
    void FUN_1407f12a0(BGSStoryManagerNodeBase* child, uint32_t option);
};

// src: RTTI (BGSStoryManagerNodeBase); fields after CommonLibF4 BGSStoryManagerTreeForm.h.
class BGSStoryManagerNodeBase : public TESForm
{
public:
    void FUN_1407f1db0();

    unsigned char unknown020[0x8];
    BGSStoryManagerBranchNode* parent;
    unsigned char unknown030[0x10];
    TESCondition conditions;
};

void BGSStoryManagerNodeBase::FUN_1407f1db0()
{
    TESForm::FUN_140152220();
    conditions.FUN_14072aec0();
    if (!TESDataHandler::GetSingleton()->clearingData && TestFlag(3) && parent)
        parent->FUN_1407f12a0(this, 0);
}
}   // namespace f4m_1407f1db0
