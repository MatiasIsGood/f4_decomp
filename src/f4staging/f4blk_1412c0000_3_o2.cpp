// src/f4staging/f4blk_1412c0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <type_traits>
#include <string.h>

// @f4 0x1412c3000
namespace f4m_1412c3000 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458cf070;

void FUN_140109b50(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_1412c3000(void* item)
{
    FUN_140109b50(DAT_1458cf070, item);
    return true;
}
}   // namespace f4m_1412c3000

// @f4 0x1412c31d0
namespace f4m_1412c31d0 {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject_1412c31d0 {
    void* dispatch;
    uint64_t unk08[4];
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer_1412c31d0 {
    ReferencedObject_1412c31d0* object;

    explicit ObjectPointer_1412c31d0(ReferencedObject_1412c31d0* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// Allocator that keeps its items in the scrap heap's block.
class BSScrapArrayAllocator {
public:
    void* heap;
    ObjectPointer_1412c31d0* entries;
    uint32_t capacity;
};

// A BSTArray of ObjectPointer_1412c31d0 on the scrap allocator.
struct ObjectPointer_1412c31d0Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t FUN_1412c31d0(ObjectPointer_1412c31d0Array* array, ReferencedObject_1412c31d0* object)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity,
                                                  sizeof(ObjectPointer_1412c31d0));
    if (index != uint32_t(-1))
        new (array->allocator.entries + index) ObjectPointer_1412c31d0(object);
    return index;
}
}   // namespace f4m_1412c31d0

// @f4 0x1412c32b0
namespace f4m_1412c32b0 {
struct Form { char pad[0x1a]; unsigned char formType; };
struct Data { char pad[0x10]; int count; };
struct Entry { Form* form; void* extra; };
extern void* DAT_145aa4388;
Data* FUN_140154b60(Form*, unsigned int);
bool FUN_1412c1e00(void*, void*, Entry*, Data*);
struct Caps { unsigned char* result; void** a; };
struct EntryArray {
    Entry* data; char pad[8]; unsigned int size;
    int FUN_1412c32b0(Caps* caps);
};
int EntryArray::FUN_1412c32b0(Caps* caps) {
    Entry* it = size == 0 ? 0 : data;
    Entry* end = size == 0 ? 0 : data + size;
    int r = 1;
    if (it != end) {
    do {
        *caps->result = it->form->formType == 0x2b;
        if (*caps->result) {
            Data* d = FUN_140154b60(it->form, 0x41505041);
            if (d && d->count) {
                int ok = FUN_1412c1e00(*caps->a, DAT_145aa4388, it, d);
                *caps->result = (unsigned char)ok;
            } else {
                *caps->result = false;
            }
        }
        r = !*caps->result;
        if (r != 1) break;
        ++it;
    } while (it != end);
    }
    return r;
}
}   // namespace f4m_1412c32b0

// @f4 0x1412c3390
namespace f4m_1412c3390 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1412c3390 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1412c3390* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1412c3390* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1412c3390 {
    explicit ReadLockGuard1412c3390(ReadWriteLock1412c3390* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1412c3390() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1412c3390* lock;
};

struct Collection1412c3390 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1412c3390 lock;  // 78

    void FUN_1412c3390(void* argument);
};
// Work on the items with `argument`.
void FUN_1412c32b0(void* items, void* argument) throw();

// Run FUN_1412c32b0 on the items under the read lock.
void Collection1412c3390::FUN_1412c3390(void* argument)
{
    ReadLockGuard1412c3390 guard(&lock);
    FUN_1412c32b0(items, argument);
}
}   // namespace f4m_1412c3390

// @f4 0x1412c33e0
namespace f4m_1412c33e0 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_1412c2490(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_1412c33e0(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_1412c2490(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1412c33e0

// @f4 0x1412c3450
namespace f4m_1412c3450 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1412c3450 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1412c3450* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1412c3450* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1412c3450 {
    explicit ReadLockGuard1412c3450(ReadWriteLock1412c3450* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1412c3450() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1412c3450* lock;
};

struct Collection1412c3450 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1412c3450 lock;  // 78

    void FUN_1412c3450(void* argument);
};
// Work on the items with `argument`.
void FUN_1412c33e0(void* items, void* argument) throw();

// Run FUN_1412c33e0 on the items under the read lock.
void Collection1412c3450::FUN_1412c3450(void* argument)
{
    ReadLockGuard1412c3450 guard(&lock);
    FUN_1412c33e0(items, argument);
}
}   // namespace f4m_1412c3450

// @f4 0x1412c34a0
namespace f4m_1412c34a0 {
struct VisitedItemc34a0;

// The visitor call for one element; it returns 1 to go on.
int FUN_1412c2580(void* a_visitor, VisitedItemc34a0** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArrayc34a0
{
	void*               unk00;       // 00
	VisitedItemc34a0**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItemc34a0** begin() { return empty() ? 0 : m_data; }
	VisitedItemc34a0** end() { return empty() ? 0 : m_data + m_size; }

	int FUN_1412c34a0(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArrayc34a0::FUN_1412c34a0(void* a_visitor)
{
	int result = 1;
	for (VisitedItemc34a0*& item : *this) {
		result = FUN_1412c2580(a_visitor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace f4m_1412c34a0

// @f4 0x1412c3510
namespace f4m_1412c3510 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_1412c2850(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_1412c3510(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_1412c2850(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1412c3510

// @f4 0x1412c3580
namespace f4m_1412c3580 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1412c3580 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1412c3580* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1412c3580* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1412c3580 {
    explicit ReadLockGuard1412c3580(ReadWriteLock1412c3580* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1412c3580() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1412c3580* lock;
};

struct Collection1412c3580 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1412c3580 lock;  // 78

    void FUN_1412c3580(void* argument);
};
// Work on the items with `argument`.
void FUN_1412c3510(void* items, void* argument) throw();

// Run FUN_1412c3510 on the items under the read lock.
void Collection1412c3580::FUN_1412c3580(void* argument)
{
    ReadLockGuard1412c3580 guard(&lock);
    FUN_1412c3510(items, argument);
}
}   // namespace f4m_1412c3580

// @f4 0x1412c35d0
namespace f4m_1412c35d0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_1412c47d0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1412c35d0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_1412c47d0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1412c35d0

// @f4 0x1412c3640
namespace f4m_1412c3640 {
class TESObjectREFR;

void FUN_1412c35d0(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_1412c3640();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_1412c3640()
{
    unk18++;
    FUN_1412c35d0(this);
    unk18--;
}
}   // namespace f4m_1412c3640

// @f4 0x1412c3660
namespace f4m_1412c3660 {
void FUN_1412c35d0(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412c3660(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[7](arg0);
    if (result2 != 0) {
        *reinterpret_cast<uint8_t*>((result2 + 0x18)) += 1;
        FUN_1412c35d0(result2, arg1);
        *reinterpret_cast<uint8_t*>((result2 + 0x18)) -= 1;
    }
}
}   // namespace f4m_1412c3660

// @f4 0x1412c36a0
namespace f4m_1412c36a0 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_1412c2850(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_1412c2850(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_1412c36a0(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_1412c36a0

// @f4 0x1412c3730
namespace f4m_1412c3730 {
namespace BSContainer { enum ForEachResult {kStop,kContinue}; }
class TESObjectREFR;
template<unsigned int Bits,unsigned int Flags>class BSUntypedPointerHandle {public:unsigned int value;};
template<class T,class Handle>class BSPointerHandle:public Handle {
public:BSPointerHandle(){}BSPointerHandle(const BSPointerHandle& other){value=other.value;}
 BSPointerHandle& operator=(const BSPointerHandle& other){value=other.value;return *this;}
};
class ExtraDataList {
public:
 void GetUniqueID(unsigned short&,unsigned int&)const;
 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > GetOriginalReference()const;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;T* operator->()const{return pPtr;} T* get()const{return pPtr;}};
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESForm:public BaseFormComponent {
public:void* SourceFiles;unsigned int iFormFlags,iFormID;unsigned short sInGameFormFlags;unsigned char cFormType;
};
class TESBoundObject:public TESForm {};
class BGSNote:public TESBoundObject {};
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
class BGSInventoryItem {
public:
 class Stack:public BSIntrusiveRefCounted {
 public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
 };
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};

template<unsigned int Kind>class BGSTypedKeywordValue;
template<unsigned int Kind>class BGSTypedKeywordValueArray {
public:BGSTypedKeywordValue<Kind>* pArray;unsigned int uiSize;
};
class BGSAttachParentArray:public BaseFormComponent,public BGSTypedKeywordValueArray<2> {};
// TESForm::GetFormComponent; current map has no complete decorated binding.
BaseFormComponent* FUN_140154b60(TESForm*,unsigned int);
// The anonymous-namespace HasNullMods helper.
bool FUN_1412c1e00(TESObjectREFR*,TESObjectREFR*,const BGSInventoryItem&,BGSAttachParentArray*);
extern TESObjectREFR* DAT_145aa4388;
struct NullModVisitor {
 bool& found;TESObjectREFR*& workbench;
 BSContainer::ForEachResult operator()(const BGSInventoryItem& item)const {
  found=item.pObject->cFormType==0x2b;
  if(found) {
   BGSAttachParentArray* parents=static_cast<BGSAttachParentArray*>(FUN_140154b60(item.pObject,0x41505041));
   if(parents&&parents->uiSize!=0)found=FUN_1412c1e00(workbench,DAT_145aa4388,item,parents);
   else found=false;
  }
  return found?BSContainer::kStop:BSContainer::kContinue;
 }
};
struct ContainerNullModVisitor {
 BGSInventoryItem& item;NullModVisitor& functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item);
  }
  return result;
 }
};
// src: PC_PDB_2019 0x1412c3730
// src: reasoned names for the null-modification visitor and captures
template<>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerNullModVisitor>(const ContainerNullModVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}
}   // namespace f4m_1412c3730

// @f4 0x1412c3840
namespace f4m_1412c3840 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_1412c2490(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_1412c2490(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_1412c3840(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_1412c3840

// @f4 0x1412c38d0
namespace f4m_1412c38d0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_1412c26b0(void* context, void* item);

void FUN_1412c38d0(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_1412c26b0(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_1412c38d0

// @f4 0x1412c3940
namespace f4m_1412c3940 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_1412c29d0(void* context, void* item);

void FUN_1412c3940(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_1412c29d0(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_1412c3940

// @f4 0x1412c3ad0
namespace f4m_1412c3ad0 {
struct Component;
struct ComponentVisitor;
struct VisitContext;

struct ComponentArray
{
    Component* entries;
    void* allocator;
    uint32_t count;
    uint32_t capacity;
};

struct ComponentLock
{
    uint32_t writerThread;
    uint32_t lockState;
};

struct AttachedComponents
{
    std::aligned_storage<0x58, 8>::type ownerState;
    ComponentArray components;
    void* registry;
    ComponentLock lock;
};

struct ComponentOwner
{
    std::aligned_storage<0xf8, 8>::type ownerState;
    AttachedComponents* attached;
};

struct DeferredVisitor
{
    VisitContext* context;
    ComponentVisitor* visitor;
};

void FUN_141b10930(ComponentLock* lock);
void FUN_141b10bf0(ComponentLock* lock);
void FUN_1412c3510(ComponentArray* components, ComponentVisitor* visitor);
Component* FUN_1404011f0(ComponentOwner* owner);
VisitContext* FUN_1401a5f80();
void FUN_1412c36a0(Component* component, DeferredVisitor* visitor);

struct ComponentReadAccess
{
    ComponentLock* lock;

    void Enter(ComponentLock* sharedLock)
    {
        lock = sharedLock;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
        {
            return FUN_141b10bf0(lock);
        }
    }
};

void FUN_1412c3ad0(ComponentOwner* owner, ComponentVisitor* visitor, bool attachedOnly)
{
    AttachedComponents* attached = owner->attached;
    if (attached)
    {
        ComponentReadAccess access;
        access.Enter(&attached->lock);
        FUN_1412c3510(&attached->components, visitor);
        return access.Leave();
    }

    if (!attachedOnly)
    {
        Component* component = FUN_1404011f0(owner);
        if (component)
        {
            DeferredVisitor deferred = { FUN_1401a5f80(), visitor };
            FUN_1412c36a0(component, &deferred);
        }
    }
}
}   // namespace f4m_1412c3ad0

// @f4 0x1412c3b60
namespace f4m_1412c3b60 {
struct Source_1412c3b60 {
    uint16_t* items;                  
    uint32_t count;                   
};

struct Context_1412c3b60 {
    uint64_t unk00;                   
    void* unk08;                      
};

struct Status_1412c3b60 {
    uint8_t* status;                  
    Context_1412c3b60* context;       
    void* extra;                      
};

void* FUN_140569070(int kind, uint16_t value);
uint8_t FUN_1412c1ce0(void* object, Context_1412c3b60* context, void* unk08, void* extra);

void FUN_1412c3b60(Source_1412c3b60* source, Status_1412c3b60* status)
{
    for (uint32_t i = 0; i < source->count; ++i)
    {
        void* object = FUN_140569070(2, source->items[i]);
        Context_1412c3b60* context = status->context;
        void* extra = status->extra;
        void* unk08 = context->unk08;
        uint8_t value = FUN_1412c1ce0(object, context, unk08, extra);
        *status->status = value;
        if (*status->status != 0)
            break;
    }
}
}   // namespace f4m_1412c3b60

// @f4 0x1412c3bd0
namespace f4m_1412c3bd0 {
struct HashNode {
    uint64_t key;
    uint8_t  value;
    uint8_t  pad[7];
    HashNode* next;
};

struct HashTable {
    uint32_t reserved0;
    uint32_t bucketCount;
    uint64_t reserved8;
    HashNode* endSentinel;
};

bool FUN_1412c3bd0(HashTable* table, HashNode* buckets, uint32_t key, const uint64_t* searchKey, uint8_t* out)
{
    HashNode* found = 0;
    if (buckets) {
        uint32_t index = key & (table->bucketCount - 1);
        HashNode* node = buckets + index;
        if (node && node->next) {
            uint64_t wanted = *searchKey;
            do {
                if (node->key == wanted) { found = node; break; }
                node = node->next;
            } while (node && node != table->endSentinel);
        }
    }
    bool ok = found != 0;
    if (ok) *out = found->value;
    return ok;
}
}   // namespace f4m_1412c3bd0

// @f4 0x1412c3c60
namespace f4m_1412c3c60 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b427e0(Slot* slot);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void FUN_1412c3c60(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    FUN_141b427e0(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_1412c3c60

// @f4 0x1412c3d20
namespace f4m_1412c3d20 {
struct KeyObj_1412c3d20 { void* pData; };
extern "C" void FUN_141b42770(KeyObj_1412c3d20* dst, const KeyObj_1412c3d20* src);

struct ScatterEntry_1412c3d20;
extern "C" void FUN_1412c4de0(ScatterEntry_1412c3d20* dst, ScatterEntry_1412c3d20* next, const KeyObj_1412c3d20* key, const uint8_t* value);

struct ScatterEntry_1412c3d20 {
    KeyObj_1412c3d20 key;
    uint8_t value;
    ScatterEntry_1412c3d20* next;
    __forceinline ScatterEntry_1412c3d20(ScatterEntry_1412c3d20* nextEntry, const KeyObj_1412c3d20& newKey, const uint8_t& newValue) {
        FUN_141b42770(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1412c3d20;
extern ScatterEntry_1412c3d20* FUN_1412c5020(ScatterTable_1412c3d20* table, ScatterEntry_1412c3d20* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_1412c3d20 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1412c3d20* sentinel;
    bool SetAt(ScatterEntry_1412c3d20* entries, uint32_t hash, const KeyObj_1412c3d20* key, const uint8_t* value);
};

// src: PC_PDB_2019 0x1412c3d20
bool ScatterTable_1412c3d20::SetAt(ScatterEntry_1412c3d20* entries, uint32_t hash, const KeyObj_1412c3d20* key, const uint8_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1412c3d20* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1412c3d20(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1412c3d20* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1412c3d20* freeEntry = FUN_1412c5020(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1412c3d20* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1412c4de0(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1412c3d20), entry, sizeof(ScatterEntry_1412c3d20));
                        home->next = freeEntry;
                        FUN_1412c4de0(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412c3d20

// @f4 0x1412c3e90
namespace f4m_1412c3e90 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1412c51b0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1412c3d20(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1412c3e90(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1412c3d20(table, table->entries, keyHash, key, value, extra)) {
        FUN_1412c51b0(table);
    }
}
}   // namespace f4m_1412c3e90

// @f4 0x1412c3f20
namespace f4m_1412c3f20 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1412c3f20: construct the array allocator and base, then return it.
void* FUN_1412c3f20(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412c3f20

// @f4 0x1412c3fe0
namespace f4m_1412c3fe0 {
void FUN_141b42770(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_1412c3fe0(char* p0, void* p1, char* p2)
{
    FUN_141b42770(p0);
    uint8_t v2 = *reinterpret_cast<uint8_t*>(p2);
    *reinterpret_cast<uint8_t*>((p0 + 0x8)) = v2;
    return p0;
}
}   // namespace f4m_1412c3fe0
