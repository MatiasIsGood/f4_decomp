// src/f4staging/f4blk_140c50000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <emmintrin.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSTEventSink.h"
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x140c55060
namespace f4m_140c55060 {
void FUN_140011500(void* target);

int32_t FUN_140c55060(void** owner)
{
    FUN_140011500(*owner);
    return true;
}
}   // namespace f4m_140c55060

// @f4 0x140c55090
namespace f4m_140c55090 {
void FUN_1400115b0(void* target);

int32_t FUN_140c55090(void** owner)
{
    FUN_1400115b0(*owner);
    return true;
}
}   // namespace f4m_140c55090

// @f4 0x140c550b0
namespace f4m_140c550b0 {
class TESFile;
class TESObjectREFR;

enum DEFAULT_OBJECT : int; // src: PC_PDB_2019

// src: modding community action form hierarchy
class BGSKeyword : public TESForm {};
class BGSAction : public BGSKeyword {};

// src: PC_PDB_2019 0x14006b2a0
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: modding community default object manager layout
class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    // src: reasoned name for the default object lookup
    TESForm* GetObject(DEFAULT_OBJECT object) const { return objects[static_cast<int>(object)]; }

private:
    TESForm* objects[394];
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();

private:
    const char* data;
};

// src: PC_PDB_2019 0x14016a990
class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        kRequired = 2 // src: reasoned name for the priority used by casting
    };

    struct Data
    {
        float value; // src: reasoned name for the scalar action argument
    };

    virtual ~ActionInput() throw();

protected:
    ActionInput(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action,
        TESObjectREFR* target, Data data) throw();

private:
    ACTIONPRIORITY priority;
    uint32_t sourceHandle;
    uint32_t targetHandle;
    BGSAction* action;
    Data data;
};

// src: RTTI
class ActionOutput
{
public:
    ActionOutput() throw() : result(0) {}

    int GetResult() const { return result; } // src: reasoned name for the action outcome

private:
    BSFixedString eventName;
    BSFixedString targetEventName;
    int result;
};

// src: PC_PDB_2019 0x140013c70
class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action,
        TESObjectREFR* target, Data data) throw()
        : ActionInput(priority, source, action, target, data), actionState(_mm_setzero_si128())
    {
    }

    virtual ~BGSActionData() throw() {}
    virtual BGSActionData* CreateCopy() const;

private:
    __m128i actionState;
};

// src: PC_PDB_2019 0x140013d50
class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action,
        TESObjectREFR* target, Data data) throw()
        : BGSActionData(priority, source, action, target, data),
          actionFlags(0), actionTime(0)
    {
    }

    virtual ~TESActionData() throw() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt() throw();

private:
    unsigned int actionFlags;
    unsigned int actionContext;
    unsigned int actionTime;
};

namespace SourceActionMap
{
    bool DoAction(TESObjectREFR* apCaster, DEFAULT_OBJECT aeAction);
}

// src: PC_PDB_2019 0x140c550b0
bool SourceActionMap::DoAction(TESObjectREFR* apCaster, DEFAULT_OBJECT aeAction)
{
    bool success = false;
    const BGSDefaultObjectManager& manager = BGSDefaultObjectManager::QInstance();
    BGSAction* action = static_cast<BGSAction*>(manager.GetObject(aeAction));
    if (action)
    {
        ActionInput::Data data = {0.0f};
        TESActionData actionData(ActionInput::kRequired, apCaster, action, 0, data);
        success = actionData.DoIt() && actionData.GetResult() == 0;
    }
    return success;
}
}   // namespace f4m_140c550b0

// @f4 0x140c55280
namespace f4m_140c55280 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c55280(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c55280

// @f4 0x140c55300
namespace f4m_140c55300 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c55300(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c55300

// @f4 0x140c55380
namespace f4m_140c55380 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c55380(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c55380

// @f4 0x140c55410
namespace f4m_140c55410 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c55410(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c55410

// @f4 0x140c55460
namespace f4m_140c55460 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c55460(ManagedObject* const& object)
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
}   // namespace f4m_140c55460

// @f4 0x140c554e0
namespace f4m_140c554e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c554e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c554e0

// @f4 0x140c55500
namespace f4m_140c55500 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140c55500(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c55500

// @f4 0x140c55550
namespace f4m_140c55550 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c55550(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c55550

// @f4 0x140c555a0
namespace f4m_140c555a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c555a0(ManagedObject* const& object)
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
}   // namespace f4m_140c555a0

// @f4 0x140c55660
namespace f4m_140c55660 {
// src: modding community (TESForm_140c55660, formType at 0x1A)
struct TESForm_140c55660
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void FUN_140011500(void* array, TESForm_140c55660* const& form);

struct FormTypeFilter_140c55660
{
    const uint8_t* formType;
    void** array;
};

uint32_t FUN_140c55660(const FormTypeFilter_140c55660* filter, TESForm_140c55660* const& form)
{
    if (form->formType == *filter->formType)
    {
        FUN_140011500(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_140c55660

// @f4 0x140c556a0
namespace f4m_140c556a0 {
void FUN_1400115b0(void* apArg1);

int FUN_140c556a0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140c556a0

// @f4 0x140c556e0
namespace f4m_140c556e0 {
struct Form_140c556e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140c556e0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140c556e0** form);

struct Functor_140c556e0
{
    const uint8_t* formType;
    Collector_140c556e0** collector;

    uint32_t operator()(Form_140c556e0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140c556e0(Functor_140c556e0* self, Form_140c556e0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140c556e0

// @f4 0x140c55730
namespace f4m_140c55730 {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject {
    void* dispatch;
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer {
    ReferencedObject* object;

    explicit ObjectPointer(ReferencedObject* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// Allocator that keeps its items in the scrap heap's block.
// src: RTTI (the symbol map names the vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* heap;
    ObjectPointer* entries;
    uint32_t capacity;
};

// A BSTArray of ObjectPointer on the scrap allocator.
struct ObjectPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t FUN_140c55730(ObjectPointerArray* array, ReferencedObject* object)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity,
                                                  sizeof(ObjectPointer));
    if (index != uint32_t(-1))
        new (array->allocator.entries + index) ObjectPointer(object);
    return index;
}
}   // namespace f4m_140c55730

// @f4 0x140c55810
namespace f4m_140c55810 {
struct SearchValue
{
    uint32_t value;
};

struct SearchArray
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    void* data;
    uint32_t count;
};

int FUN_140c55810(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        uint32_t* entries;
        if (object->unknown000 & 0x80000000)
            entries = (uint32_t*)&object->data;
        else
            entries = (uint32_t*)object->data;
        if (entries[startIndex] == target->value)
            result = startIndex;
    }
    return result;
}
}   // namespace f4m_140c55810

// @f4 0x140c55870
namespace f4m_140c55870 {
struct SearchArray
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    union
    {
        uint32_t* heapEntries;
        uint32_t localEntries[2];
    };
    uint32_t count;
};

int FUN_140c55870(SearchArray* object, const uint32_t& target)
{
    uint32_t count = object->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        uint32_t* entries;
        if (object->flags & 0x80000000u)
            entries = object->localEntries;
        else
            entries = object->heapEntries;
        if (entries[i] == target)
            found = (int)i;
    }
    return found;
}
}   // namespace f4m_140c55870

// @f4 0x140c558d0
namespace f4m_140c558d0 {
// Gamebryo's RTTI record: the class name and the base class's record.
struct NiRTTI {
    const char* name;       // +0x00
    const NiRTTI* base;     // +0x08
};

// The RTTI record every element is tested against.
extern NiRTTI DAT_145a6ac98;

// One element of the array: an object with a vtable whose third virtual returns its RTTI.
class Entry {
public:
    virtual ~Entry();
    virtual void Unk08();
    virtual const NiRTTI* GetRTTI();    // vtable + 0x10

    void* unk08;      // +0x08
    void* unk10;      // +0x10
    void* unk18;      // +0x18
    void* unk20;      // +0x20
    void* unk28;      // +0x28
    void* unk30;      // +0x30
};

// BSTArray<Entry*>: the heap block followed by the shared element count.
class EntryArray {
public:
    Entry** begin() const { return base.size == 0 ? 0 : (Entry**)allocator.data; }
    Entry** end() const { return base.size == 0 ? 0 : (Entry**)allocator.data + base.size; }

    BSTArrayHeapAllocator allocator;   // +0x00
    BSTArrayBase base;                 // +0x10
};

int FUN_140c558d0(EntryArray* array, void** ppValue)
{
    Entry** it = array->begin();
    Entry** last = array->end();
    while (it != last) {
        Entry* entry = *it;
        if (!entry) {
            ++it;
            continue;
        }
        const NiRTTI* rtti = entry->GetRTTI();
        if (!rtti) {
            ++it;
            continue;
        }
        do {
            if (rtti == &DAT_145a6ac98) {
                if (entry->unk30 == *ppValue)
                    entry->unk30 = 0;
                break;
            }
            rtti = rtti->base;
        } while (rtti);
        ++it;
    }
    return 1;
}
}   // namespace f4m_140c558d0

// @f4 0x140c559f0
namespace f4m_140c559f0 {
class BGSArtObject : public TESForm
{
public:
	virtual ~BGSArtObject();
};

bool FUN_140d06bc0(void* a_stream, uint32_t* a_formID);
TESForm* FUN_140152c90(uint32_t a_formID);

bool FUN_140c559f0(void* a_stream, BGSArtObject** a_spell)
{
	uint32_t formID = 0;
	bool result = FUN_140d06bc0(a_stream, &formID);
	*a_spell = dynamic_cast<BGSArtObject*>(FUN_140152c90(formID));
	return result;
}
}   // namespace f4m_140c559f0

// @f4 0x140c55a70
namespace f4m_140c55a70 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorWardHealthChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorWardHealthChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace f4m_140c55a70

// @f4 0x140c55ad0
namespace f4m_140c55ad0 {
void FUN_141b10d00(void*);

void* FUN_140c55ad0(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_140c55ad0

// @f4 0x140c55b00
namespace f4m_140c55b00 {
void FUN_141b10d00(void*);

void* FUN_140c55b00(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_140c55b00

// @f4 0x140c55b90
namespace f4m_140c55b90 {
// The class vtable.  src: symbol (??_7BSAnimationGraphChannel@@6B@)
extern "C" char DAT_142d2d850[];

// Copies a fixed string.  src: symbol (??0BSFixedString@@QEAA@AEBV0@@Z)
extern "C" void FUN_141b41d70(void* pDestination, const void* pSource);

// The engine's fixed string.  src: RTTI (BSFixedString)
struct BSFixedString {
    uint8_t m_pad00[0x08];
};

// The animation graph channel.  src: RTTI (BSAnimationGraphChannel)
struct BSAnimationGraphChannel {
    void* m_pVTable;            // +0x00
    uint32_t m_uField08;        // +0x08
    uint8_t m_pad0c[0x04];
    BSFixedString m_kField10;   // +0x10
    uint32_t m_uField18;        // +0x18
};

// Builds the channel from a name.  src: RTTI (BSAnimationGraphChannel)
//
// Storing the first field through a pointer pins that store before the
// vtable address computation, which is the game's order.
BSAnimationGraphChannel* FUN_140c55b90(BSAnimationGraphChannel* self,
                                       const BSFixedString* pName)
{
    uint32_t* pField08 = &self->m_uField08;
    *pField08 = 0;

    self->m_pVTable = DAT_142d2d850;
    FUN_141b41d70(&self->m_kField10, pName);
    self->m_uField18 = 0;

    return self;
}
}   // namespace f4m_140c55b90

// @f4 0x140c55be0
namespace f4m_140c55be0 {
// The vtable of the technique input.  src: RTTI (??_7RefAttachTechniqueInput@@6B@)
extern "C" char DAT_142d2d638[];

// Constructs a fixed string object in place.  src: reasoned name
extern "C" void FUN_141b41ca0(void* string);

// A technique input object built around a fixed string.  src: reasoned name
struct RefAttachTechniqueInput {
    void* vtable;       // +0x00
    void* link08;       // +0x08
    void* link10;       // +0x10
    uint32_t value18;   // +0x18
    uint32_t pad1c;     // +0x1c
    void* link20;       // +0x20
    void* link28;       // +0x28
    void* link30;       // +0x30
    uint32_t value38;   // +0x38
    uint32_t pad3c;     // +0x3c
    void* name;         // +0x40
};

// Initialises the input object and its fixed string.  src: reasoned name
RefAttachTechniqueInput* BuildTechniqueInput(RefAttachTechniqueInput* self)
{
    self->link08 = NULL;
    self->link10 = NULL;
    self->value18 = 0;
    self->vtable = DAT_142d2d638;
    self->link20 = NULL;
    self->link28 = NULL;
    self->link30 = NULL;
    self->value38 = 0;
    FUN_141b41ca0(&self->name);
    return self;
}
}   // namespace f4m_140c55be0

// @f4 0x140c55c30
namespace f4m_140c55c30 {
void FUN_141b10d00(BSTArrayBase* array);

// A small container with an embedded array subobject at +0x10.
// src: reasoned name (container with an embedded array subobject)
struct Target {
    int32_t field00;
    uint64_t unk08;
    BSTArrayBase array10;
    void* ptr18;

    Target();
};

Target::Target() {
    field00 = 0x80000000;
    FUN_141b10d00(&array10);
    ptr18 = nullptr;
}
}   // namespace f4m_140c55c30

// @f4 0x140c55c80
namespace f4m_140c55c80 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint32_t value;
};

void FUN_141b11be0(Object* object);
void FUN_141b10fc0(uint32_t* value);

void FUN_140c55c80(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        FUN_141b11be0(object);
        object->value = 0;
    }
    FUN_141b10fc0(&object->value);
}
}   // namespace f4m_140c55c80

// @f4 0x140c55cc0
namespace f4m_140c55cc0 {
// Small-buffer array block: one item inline (flag bit 31 set) or a heap block.
struct SmallArrayAllocator
{
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        void* heapData;
        uint64_t localData;
    };  // 0x08

    void* data() { return (capacityAndFlags & 0x80000000) ? &localData : heapData; }
};

// BSTSmallArray: the block, then the element count.
struct SmallArray : SmallArrayAllocator, BSTArrayBase
{
};

void FUN_141b11be0(SmallArrayAllocator* allocator);
void FUN_141b10fc0(BSTArrayBase* array);

// Destructor body: frees the block if there is one, then tears down the count.
void FUN_140c55cc0(SmallArray* array)
{
    if (array->data())
    {
        FUN_141b11be0(array);
        array->size = 0;
    }
    FUN_141b10fc0(array);
}
}   // namespace f4m_140c55cc0

// @f4 0x140c55d40
namespace f4m_140c55d40 {
// src: RTTI (MagicItemDataCollector : MagicItemTraversalFunctor). Destructor: frees the collected-data array, then
// the base part (vtable only).

void FUN_141b10fc0(BSTArrayBase* base) throw();                     // ~BSTArrayBase
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();       // ~BSTArrayHeapAllocator

// src: RTTI (MagicItemTraversalFunctor)
class MagicItemTraversalFunctor
{
public:
    virtual ~MagicItemTraversalFunctor() {}

    char unk08[0x10 - 0x08];
};

struct DataArray140c55d40
{
    ~DataArray140c55d40() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

// src: RTTI (MagicItemDataCollector)
class MagicItemDataCollector : public MagicItemTraversalFunctor
{
public:
    virtual ~MagicItemDataCollector();

    DataArray140c55d40 data;   // 10
};

MagicItemDataCollector::~MagicItemDataCollector()
{
}
}   // namespace f4m_140c55d40

// @f4 0x140c55da0
namespace f4m_140c55da0 {
// src: reasoned name. A part embedded at +0x40 that is handled first.
class EmbeddedPart330 {
public:
    void FUN_141b41e60();
};

// src: reasoned name. An object that handles its embedded part and then itself.
class PartOwner330 {
public:
    void FUN_141cc0a30();  // handles the object itself
    void FUN_140c55da0();

    char unk000[0x40];
    EmbeddedPart330 part;  // 330
};

// Handles the part at +0x40, then the object.
void PartOwner330::FUN_140c55da0()
{
    part.FUN_141b41e60();
    FUN_141cc0a30();
}
}   // namespace f4m_140c55da0

// @f4 0x140c55dc0
namespace f4m_140c55dc0 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint32_t value;
};

void FUN_141b11be0(Object* object);
void FUN_141b10fc0(uint32_t* value);

void FUN_140c55dc0(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        FUN_141b11be0(object);
        object->value = 0;
    }
    FUN_141b10fc0(&object->value);
}
}   // namespace f4m_140c55dc0

// @f4 0x140c55e70
namespace f4m_140c55e70 {
struct EventNode {
    void* unk00;
    EventNode* next;
};

extern EventNode DAT_145a6ac98;

class GameEvent {
public:
    virtual void v00();
    virtual void v01();
    virtual EventNode* GetChain();

    uint8_t unk08[0x28];
    void* owner;
};

struct OwnerSink {
    uint32_t FUN_140c55e70(GameEvent* event);

    void* owner;
};

// Clears the event owner when the event chain contains the watched node.
uint32_t OwnerSink::FUN_140c55e70(GameEvent* event) {
    if (event) {
        for (EventNode* node = event->GetChain(); node; node = node->next) {
            if (node == &DAT_145a6ac98) {
                if (event->owner != owner) {
                    return 1;
                }
                event->owner = 0;
                return 1;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140c55e70

// @f4 0x140c55ee0
namespace f4m_140c55ee0 {
struct ActorMagicCasterPrimaryBase_140c55ee0 {
    virtual ~ActorMagicCasterPrimaryBase_140c55ee0();
    char pad[0x40];
};

struct ActorMagicCasterSecondaryBase_140c55ee0 {
    virtual ~ActorMagicCasterSecondaryBase_140c55ee0();
};

class ActorMagicCaster : public ActorMagicCasterPrimaryBase_140c55ee0, public ActorMagicCasterSecondaryBase_140c55ee0 {
public:
    // src: RTTI 0x140c55ee0
    virtual ~ActorMagicCaster();
};


template <class T>
void InstantiateVtable_140c55ee0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c55ee0<ActorMagicCaster>();
}   // namespace f4m_140c55ee0

// @f4 0x140c55eec
namespace f4m_140c55eec {
class MagicItem;
class TESObjectREFR;
class BSAnimationGraphManager;
struct BSAnimationGraphEvent;

// src: RTTI ActorMagicCaster primary base and animation holder.
// Only their combined extent before the event sink is known.
// src: reasoned member names from casting, targeting and animation operations.
class CasterAndAnimationState
{
public:
    virtual ~CasterAndAnimationState();

    MagicItem* currentSpell;
    TESObjectREFR* desiredTarget;
    NiPoint3 targetLocation;
    unsigned int castingState;
    float castingTimer;
    float currentSpellCost;
    float magnitudeOverride;
    float nextTargetUpdate;
    void* castingSounds;
    void* castingArt;
    BSAnimationGraphManager* graphManager;
    void* animationChannels;
    unsigned int graphFlags;
    unsigned int castingFlags;
};

static_assert(sizeof(CasterAndAnimationState) == 0x60, "Event sink offset");

// src: PC_PDB_2019 0x140c55eec (unverified function name conflicts with RTTI)
// src: RTTI ActorMagicCaster secondary deleting destructor
class ActorMagicCaster : public CasterAndAnimationState, public BSTEventSink<BSAnimationGraphEvent>
{
public:
    virtual ~ActorMagicCaster();
};

// The event sink shares the complete object's virtual destructor.
ActorMagicCaster::~ActorMagicCaster()
{
}
}   // namespace f4m_140c55eec

// @f4 0x140c55f00
namespace f4m_140c55f00 {
// src: PC_PDB_2019 0x140c55f00
// Byte-identical twin of the verified 0x140de6cc0 (scalar deleting destructor
// of BSAnimationGraphChannel). Body transcribed from the target disassembly.

class BSFixedString
{
public:
    ~BSFixedString() throw();
};

class MemoryManager
{
public:
    void Deallocate(void* pData, bool align) throw();
protected:
    static void UpdateInitState(char* pData, unsigned int* pState) throw();
    friend void* FUN_140c55f00(void*, unsigned int);
};

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
extern "C" char DAT_142d2d850[];   // ??_7BSAnimationGraphChannel@@6B@

// src: PC_PDB_2019 0x140c55f00
void* FUN_140c55f00(void* p, unsigned int flags)
{
    void** self = (void**)p;
    *self = DAT_142d2d850;
    ((BSFixedString*)((char*)p + 0x10))->~BSFixedString();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(p, false);
    }
    return p;
}
}   // namespace f4m_140c55f00

// @f4 0x140c55f70
namespace f4m_140c55f70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ActorMagicCaster;

void FUN_140c52520(ActorMagicCaster* object);  // ActorMagicCaster's destructor

// src: RTTI (slot 0 of ActorMagicCaster's vtable, .?AVActorMagicCaster@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActorMagicCaster* object, unsigned int flags)
{
    FUN_140c52520(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c55f70

// @f4 0x140c55fd0
namespace f4m_140c55fd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSAttachTechniques {
    struct AttachTechniqueInput;
}

void FUN_141cc0a30(BSAttachTechniques::AttachTechniqueInput* object);  // BSAttachTechniques::AttachTechniqueInput's destructor

// src: RTTI (slot 0 of BSAttachTechniques::AttachTechniqueInput's vtable, .?AUAttachTechniqueInput@BSAttachTechniques@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSAttachTechniques::AttachTechniqueInput* object, unsigned int flags)
{
    FUN_141cc0a30(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c55fd0
