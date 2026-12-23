// src/f4staging/f4blk_140b90000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <utility>

// @f4 0x140b92000
namespace f4m_140b92000 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b92000(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b92000

// @f4 0x140b92080
namespace f4m_140b92080 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b92080(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b92080

// @f4 0x140b92110
namespace f4m_140b92110 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b92110 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b92110 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b92110* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140b92110* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140b92110(void* context, Entry140b92110** item)
{
    EntryManager140b92110* manager = DAT_1438ccfd0;
    Entry140b92110* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b92110

// @f4 0x140b92160
namespace f4m_140b92160 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b92160(ManagedObject* const& object)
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
}   // namespace f4m_140b92160

// @f4 0x140b921c0
namespace f4m_140b921c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b921c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b921c0

// @f4 0x140b92210
namespace f4m_140b92210 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b92210(ManagedObject* const& object)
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
}   // namespace f4m_140b92210

// @f4 0x140b92270
namespace f4m_140b92270 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140b92270(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140b92270

// @f4 0x140b92290
namespace f4m_140b92290 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void FUN_1400ee6d0(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b92290(EventSink* sink)
{
    FUN_1400ee6d0(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140b92290

// @f4 0x140b922c0
namespace f4m_140b922c0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140b922c0(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140b922c0

// @f4 0x140b922e0
namespace f4m_140b922e0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void FUN_140109b50(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b922e0(EventSink* sink)
{
    FUN_140109b50(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140b922e0

// @f4 0x140b92330
namespace f4m_140b92330 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140b92330(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b92330

// @f4 0x140b92350
namespace f4m_140b92350 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b92350(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b92350

// @f4 0x140b923c0
namespace f4m_140b923c0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140b923c0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140b923c0

// @f4 0x140b92400
namespace f4m_140b92400 {
void FUN_1400115b0(void* apArg1);

int FUN_140b92400(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140b92400

// @f4 0x140b92460
namespace f4m_140b92460 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140b92460(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140b92460

// @f4 0x140b92490
namespace f4m_140b92490 {
struct ObjectWithValue28 {
    uint8_t unk00[0x18];
    uint32_t value;
};

uint32_t ReadValue28(const ObjectWithValue28* object);

void FUN_1400dd160(BSTArrayHeapAllocator* array, uint32_t count);

void FUN_140b92490(ObjectWithValue28* object, BSTArrayHeapAllocator* array)
{
    if (array->data != 0)
    {
        array->Deallocate();
        *(uint32_t*)((char*)array + 0x10) = 0;
    }

    uint32_t count = ReadValue28(object);
    FUN_1400dd160(array, count);

    uint32_t index = 0;
    uint32_t limit = ReadValue28(object);
    if (limit != 0)
    {
        do
        {
            ObjectWithValue28** table = *(ObjectWithValue28***)((char*)object + 0x18);
            ObjectWithValue28* item = table[index];
            if (item != 0)
            {
                uint32_t* dest = (uint32_t*)array->data;
                dest[index] = item->value;
            }
            ++index;
            limit = ReadValue28(object);
        } while (index < limit);
    }
}
}   // namespace f4m_140b92490

// @f4 0x140b92520
namespace f4m_140b92520 {
class Item;

class ItemVisitor
{
public:
    uint32_t FUN_140b90f10(Item* item);
};

class Visitor
{
public:
    ItemVisitor* callback;
};

class ItemArray
{
public:
    uint32_t FUN_140b92520(Visitor* visitor);

    Item** data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_140b92520(Visitor* visitor)
{
    uint32_t result = 1;
    Item** begin = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (Item** element = begin; element != end; ++element)
    {
        Item* item = *element;
        result = visitor->callback->FUN_140b90f10(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b92520

// @f4 0x140b92590
namespace f4m_140b92590 {
// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c52e70[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >, its vtable set by hand.
struct Unknown140b92590Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16> >.
class Unknown140b92590SmallArray {
public:
    uint32_t* GetData()
    {
        uint32_t* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<uint32_t*>(&local);
        } else {
            pData = heap;
        }
        return pData;
    }

    void Add(const uint32_t& item)
    {
        Unknown140b92590Functor functor;
        functor.vtable = DAT_142c52e70;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&GetData()[index]) uint32_t(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        uint32_t* heap;
        uint32_t local[4];
    };
    BSTArrayBase base;
};

// The lambda's capture: the array, by reference.
struct Unknown140b92590Lambda {
    Unknown140b92590SmallArray* items;
};

// BSContainer::ForEachResult
enum Unknown140b92590Result {
    kStop = 0,
    kContinue = 1
};

// A position in the array.
class Unknown140b92590Iterator {
public:
    explicit Unknown140b92590Iterator(uint32_t* item) : item(item) {}
    uint32_t& operator*() const { return *item; }
    Unknown140b92590Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140b92590Iterator& other) const { return item != other.item; }

    uint32_t* item;
};

// A BSTArray<unsigned int, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x140b92590
class Unknown140b92590Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140b92590Iterator begin()
    {
        uint32_t* first = nullptr;
        if (size) {
            first = static_cast<uint32_t*>(data);
        }
        return Unknown140b92590Iterator(first);
    }
    Unknown140b92590Iterator end()
    {
        uint32_t* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<uint32_t*>(data) + size;
        }
        return Unknown140b92590Iterator(last);
    }

    // BSTArray<unsigned int>::ForEach<lambda>  src: PC_PDB_2019 0x140b92590
    Unknown140b92590Result FUN_140b92590(const Unknown140b92590Lambda& functor);
};

// Adds every item to the captured small array.
Unknown140b92590Result Unknown140b92590Array::FUN_140b92590(const Unknown140b92590Lambda& functor)
{
    for (auto& item : *this) {
        functor.items->Add(item);
    }
    return kContinue;
}
}   // namespace f4m_140b92590

// @f4 0x140b92660
namespace f4m_140b92660 {
class Item;

class ItemVisitor
{
public:
    uint32_t FUN_140b90f10(Item* item);
};

class ItemArray
{
public:
    void FUN_140b92660(ItemVisitor* visitor);

    uint8_t unknown000[0x150];
    Item** items;
    uint8_t unknown158[0x8];
    uint32_t count;
};

void ItemArray::FUN_140b92660(ItemVisitor* visitor)
{
    Item** begin = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (Item** element = begin; element != end; ++element)
    {
        uint32_t result = visitor->FUN_140b90f10(*element);
        if (result != 1)
            break;
    }
}
}   // namespace f4m_140b92660

// @f4 0x140b926e0
namespace f4m_140b926e0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b926e0 { uint64_t key; void* value; ScatterEntry_140b926e0* next; };

struct ScatterTable_140b926e0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b926e0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b926e0* entries;

    __forceinline ScatterEntry_140b926e0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140b926e0* result = 0;
        if (entries) {
            ScatterEntry_140b926e0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140b926e0 {
    uint8_t pad0[0x20];
    ScatterTable_140b926e0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b926e0(Owner_140b926e0* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b926e0* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b926e0

// @f4 0x140b92770
namespace f4m_140b92770 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b92770 { uint64_t key; void* value; ScatterEntry_140b92770* next; };

struct ScatterTable_140b92770 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b92770* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b92770* entries;

    __forceinline ScatterEntry_140b92770* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140b92770* result = 0;
        if (entries) {
            ScatterEntry_140b92770* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140b92770 {
    uint8_t pad0[0x20];
    ScatterTable_140b92770 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b92770(Owner_140b92770* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b92770* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b92770

// @f4 0x140b92c10
namespace f4m_140b92c10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct PipboyValueChangedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPipboyValueChangedEvent@@@@)
template <>
class BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVPipboySubMenu@@)
class PipboySubMenu : public BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~PipboySubMenu() {}
};

// src: RTTI (.?AVPipboyInventoryMenu@@)
class PipboyInventoryMenu : public PipboySubMenu {
public:
    virtual ~PipboyInventoryMenu() {}
};

// src: RTTI (slot 0 of PipboyInventoryMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyInventoryMenu* object, unsigned int flags)
{
    object->PipboyInventoryMenu::~PipboyInventoryMenu();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b92c10

// @f4 0x140b92cf0
namespace f4m_140b92cf0 {
struct String_140b92cf0 {
    void* data;                        
};

struct Source_140b92cf0 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    String_140b92cf0 field18;          
};

struct MenuState_140b92cf0 {
    void* movie;                       
    uint32_t flags;                    
    uint32_t unk0c;                    
    void* root;                        
};

struct MovieValue_140b92cf0 {
    void* objectInterface;             
    uint32_t type;                     
    uint32_t unk0c;                    
    const char* string;                
    uint64_t unk18;                    
    uint64_t unk20;                    
};

Source_140b92cf0* FUN_140b85760(void* context, void* key);
void FUN_141b42770(String_140b92cf0* destination, const String_140b92cf0* source);
String_140b92cf0* FUN_141b427c0(String_140b92cf0* destination, const String_140b92cf0* source);
const char* FUN_141b42900(const String_140b92cf0* value);
void FUN_141b427e0(String_140b92cf0* value);
void FUN_1420d05e0(void* movie, void* root, const char* name, MovieValue_140b92cf0* value, bool isDisplayObject);
void FUN_1420b9c80(void* objectInterface, MovieValue_140b92cf0* value, const char* data);

void FUN_140b92cf0(void* context, void* key, const String_140b92cf0* name, MenuState_140b92cf0* menu)
{
    Source_140b92cf0* source = FUN_140b85760(context, key);

    String_140b92cf0 first;
    FUN_141b42770(&first, &source->field18);

    String_140b92cf0 second;
    String_140b92cf0* constructed = FUN_141b427c0(&second, &first);
    const char* valueString = FUN_141b42900(constructed);

    MovieValue_140b92cf0 value;
    value.objectInterface = 0;
    value.string = valueString;
    value.type = 6;

    const char* nameString = FUN_141b42900(name);
    FUN_1420d05e0(menu->movie, menu->root, nameString, &value, (menu->flags & 0x8F) == 0xA);

    if ((uint8_t)(value.type >> 6) & 1) {
        FUN_1420b9c80(value.objectInterface, &value, value.string);
        value.objectInterface = 0;
    }

    value.type = 0;
    FUN_141b427e0(&second);
    FUN_141b427e0(&first);
}
}   // namespace f4m_140b92cf0

// @f4 0x140b92dd0
namespace f4m_140b92dd0 {
// src: PC_PDB_2019 0x140b92dd0
// static void PipboySubMenu::UpdateCSStringDataEntryIfPresent(const PipboyObject* apDataSource,
//     const BSFixedString& aKeyToUse, const BSFixedStringCS& aScaleformKeyToUse, Scaleform::GFx::Value& rValueToModify)
// (Game/Interface/Menus/PipboyInventoryMenu.cpp): when the Pipboy data object has a case-sensitive string member
// under aKeyToUse, copies it into the Scaleform object as member aScaleformKeyToUse.

namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 (Scaleform::GFx::Value, reduced)
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    // src: PC_PDB_2019 (Scaleform::GFx::Value::ObjectInterface)
    class ObjectInterface
    {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj) throw();
        void ObjectRelease(Value* val, void* pobj) throw();
    };

    Value(const char* ps) : pObjectInterface(0), Type(VT_String) { mValue.pString = ps; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;  // 00
    unsigned Type;                      // 08
    union
    {
        const char* pString;
        void* pData;
    } mValue;                           // 10
};

}   // namespace GFx
}   // namespace Scaleform

// src: PC_PDB_2019 (BSFixedStringCS)
class BSFixedStringCS
{
public:
    BSFixedStringCS(const BSFixedStringCS& rhs) throw();
    BSFixedStringCS(BSFixedStringCS&& rhs) throw();
    ~BSFixedStringCS() throw();
    const char* QString() const throw();

    void* pData;    // 00
};

// src: PC_PDB_2019 (PipboyValue, reduced)
class PipboyValue
{
public:
    virtual ~PipboyValue();

    unsigned int uiID;          // 08
    PipboyValue* pParent;       // 10
};

// src: PC_PDB_2019 (PipboyPrimitiveValue<T>, reduced)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    T GetValue() const { return tValue; }

    T tValue;   // 18
};

// src: PC_PDB_2019 (PipboyObject, reduced)
class PipboyObject : public PipboyValue
{
public:
    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& aKey) const;
};

// src: PC_PDB_2019 (PipboySubMenu, reduced)
class PipboySubMenu
{
public:
    static void UpdateCSStringDataEntryIfPresent(const PipboyObject* apDataSource, const BSFixedString& aKeyToUse,
                                                 const BSFixedStringCS& aScaleformKeyToUse,
                                                 Scaleform::GFx::Value& rValueToModify);
};

void PipboySubMenu::UpdateCSStringDataEntryIfPresent(const PipboyObject* apDataSource, const BSFixedString& aKeyToUse,
                                                     const BSFixedStringCS& aScaleformKeyToUse,
                                                     Scaleform::GFx::Value& rValueToModify)
{
    const PipboyPrimitiveValue<BSFixedStringCS>* pValue = apDataSource->GetPrimitiveMember<BSFixedStringCS>(aKeyToUse);
    if (pValue)
    {
        BSFixedStringCS strValue(pValue->tValue);
        rValueToModify.SetMember(aScaleformKeyToUse.QString(), Scaleform::GFx::Value(BSFixedStringCS(std::move(strValue)).QString()));
    }
}
}   // namespace f4m_140b92dd0

// @f4 0x140b92f20
namespace f4m_140b92f20 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b92f20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b92f20

// @f4 0x140b92f70
namespace f4m_140b92f70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b92f70(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b92f70

// @f4 0x140b92fc0
namespace f4m_140b92fc0 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_140b92fc0: notify the optional object, then report success.
int FUN_140b92fc0(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140b92fc0

// @f4 0x140b92ff0
namespace f4m_140b92ff0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_140b92ff0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140b92ff0
