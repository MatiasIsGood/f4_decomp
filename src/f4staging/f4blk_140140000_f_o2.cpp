// src/f4staging/f4blk_140140000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <new>
#include "BSScrapArray.h"
#include "TESForm.h"
#include <atomic>
#include <ctype.h>
#include <string.h>

// @f4 0x14014f040
namespace f4m_14014f040 {
struct KeyedEntry_14014f040 {
    uint8_t unk00[0x08];
    void* data;
};

struct KeyedList_14014f040 {
    uint8_t unk00[0x08];
    void** items;
    uint32_t count;
};

struct DataWithKey_14014f040 {
    uint8_t unk00[0x14];
    uint32_t key;
};

bool FUN_14014f040(KeyedList_14014f040* list, uint32_t key)
{
    bool found = false;
    uint32_t i = 0;
    if (list->count != 0) {
        do {
            KeyedEntry_14014f040* entry = (KeyedEntry_14014f040*)list->items[i];
            DataWithKey_14014f040* data = (DataWithKey_14014f040*)entry->data;
            if (data->key == key) {
                found = true;
                i = list->count;
            }
            ++i;
        } while (i < list->count);
    }
    return found;
}
}   // namespace f4m_14014f040

// @f4 0x14014f090
namespace f4m_14014f090 {
struct TESForm {
    bool IsDeleted() const { return ((flags >> 5) & 1) != 0; }

    uint8_t unk00[0x10];
    uint32_t flags;
};

float FUN_14016a290(TESForm* form, void* unused);

struct CountedForm {
    int32_t count;
    uint32_t unk04;
    TESForm* form;
};

struct CountedFormList {
    uint64_t unk00;
    CountedForm** data;
    uint32_t size;
};

// The total weight of the list: each live form's value times its absolute count.
float FUN_14014f090(CountedFormList* list) {
    float total = 0.0f;
    for (uint32_t i = 0; i < list->size; ++i) {
        CountedForm* entry = list->data[i];
        if (!entry->form->IsDeleted()) {
            total += FUN_14016a290(entry->form, 0) * static_cast<float>(abs(entry->count));
        }
    }
    return total;
}
}   // namespace f4m_14014f090

// @f4 0x14014f110
namespace f4m_14014f110 {
struct ItemForm;

struct ItemCount
{
    int32_t count;
    const ItemForm* form;
};

struct ItemCounts
{
    void* allocator;
    ItemCount** entries;
    uint32_t count;

    int32_t FUN_14014f110(const ItemForm* form) const;
};

int32_t ItemCounts::FUN_14014f110(const ItemForm* form) const
{
    const uint32_t size = count;
    int32_t total = 0;
    if (size)
    {
        ItemCount* const* entry = entries;
        size_t remaining = size;
        do
        {
            const ItemCount* item = *entry;
            if (item && item->form == form)
            {
                total += item->count;
            }
            ++entry;
        } while (--remaining);
    }
    return total;
}
}   // namespace f4m_14014f110

// @f4 0x14014f150
namespace f4m_14014f150 {
struct TESForm
{
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A
    uint8_t unk1B[0x2cf - 0x1b];
    int8_t sortPriority;  // 2CF
};

struct InventoryEntry
{
    void* unk00;
    TESForm* object;  // 08
};

struct InventorySorter
{
    int8_t FUN_14014f150(const InventoryEntry* a, const InventoryEntry* b) const;
};

// Orders two inventory entries: armour, then weapons and ammunition, then the rest by form type.
int8_t InventorySorter::FUN_14014f150(const InventoryEntry* a, const InventoryEntry* b) const
{
    if (!a || !b)
        return 0;
    int8_t result = 1;
    uint8_t firstType = a->object->formType;
    uint8_t secondType = b->object->formType;
    switch (firstType)
    {
    default:
        if (secondType == 0x1d || secondType == 0x2b || secondType == 0x2c || secondType > firstType)
            result = -1;
        else if (secondType == firstType)
            result = 0;
        break;
    case 0x1d:
        if (secondType == 0x2b || secondType == 0x2c)
            result = -1;
        break;
    case 0x2b:
        switch (secondType)
        {
        case 0x2b:
            {
                int firstPriority = a->object->sortPriority;
                int secondPriority = b->object->sortPriority;
                if (secondPriority > firstPriority)
                    result = -1;
                else if (secondPriority == firstPriority)
                    result = 0;
            }
            break;
        case 0x2c:
            result = -1;
            break;
        }
        break;
    }
    return result;
}
}   // namespace f4m_14014f150

// @f4 0x14014f1f0
namespace f4m_14014f1f0 {
// True for the value kinds 26, 29, 30, 33, 34, 35, 43, 44, 47, 48, 50, 54, 56 and 143. Real name and enum unknown.

bool FUN_14014f1f0(int32_t kind)
{
    switch (kind) {
    case 26:
    case 29:
    case 30:
    case 33:
    case 34:
    case 35:
    case 43:
    case 44:
    case 47:
    case 48:
    case 50:
    case 54:
    case 56:
    case 143:
        return true;
    default:
        return false;
    }
}
}   // namespace f4m_14014f1f0

// @f4 0x14014f2a0
namespace f4m_14014f2a0 {
class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESFileArray;
struct TESFileContainer { const TESFileArray* files; };
enum ENUM_FORM_ID { kLIGH = 34, kPROJ = 51 };
class TESObjectREFR;
class TESForm : public BaseFormComponent {
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
public:
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }
    const TESObjectREFR* AsReference() const {
        // The const reference query in TESForm's primary virtual table.
        typedef const TESObjectREFR* (*AsReferenceFn)(const TESForm*);
        enum { kAsReferenceSlot = 0x32 };
        return (*reinterpret_cast<const AsReferenceFn* const*>(this))[kAsReferenceSlot](this);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
class TESObject : public TESForm {};
namespace BGSMod { namespace Template {
class Item;
class Items : public BaseFormComponent { BSTArray<Item*> items; };
} }
class BGSTransform;
class BGSPreviewTransform : public BaseFormComponent { BGSTransform* transform; };
class BGSSoundTagComponent : public BaseFormComponent {};
struct BOUND_DATA {
    int16_t boundMin[3];
    int16_t boundMax[3];
};
class TESBoundObject : public TESObject {
    BOUND_DATA boundData;
    BGSMod::Template::Items templateItems;
    BGSPreviewTransform previewTransform;
    BGSSoundTagComponent soundTag;
};
class TESBoundAnimObject : public TESBoundObject {};

class BSFixedString { const char* data; };
class BGSLocalizedString { BSFixedString string; };
class TESFullName : public BaseFormComponent { BGSLocalizedString fullName; };
namespace BSResource { struct ID; }
class TESModel : public BaseFormComponent {
    BSFixedString model;
    BSResource::ID* textures;
    BSResource::ID* materials;
    uint32_t* addons;
    uint8_t textureCount, alternateTextureCount, addonCount, materialCount;
    uint8_t flags;
};
class BGSMaterialSwap;
class BGSModelMaterialSwap : public TESModel {
    BGSMaterialSwap* materialSwap;
    float colorRemappingIndex;
};
class TESTexture : public BaseFormComponent { BSFixedString textureName; };
class TESIcon : public TESTexture {};
class BGSMessageIcon : public BaseFormComponent { TESIcon icon; };
class TESWeightForm : public BaseFormComponent { float weight; };
class TESValueForm : public BaseFormComponent { int value; };
class BGSPreloadable : public BaseFormComponent {};
struct DestructibleObjectData;
class BGSDestructibleObjectForm : public BaseFormComponent { DestructibleObjectData* data; };
class BGSEquipSlot;
class BGSEquipType : public BaseFormComponent { BGSEquipSlot* equipSlot; };
template <class K, class V> struct BSTTuple { K first; V second; };
namespace BGSTypedFormValuePair { union SharedVal { uint32_t integer; float real; }; }
class BGSPropertySheet : public BaseFormComponent {
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* properties;
};
class BGSOpenCloseForm : public BaseFormComponent {};
class BGSKeyword;
class TBO_InstanceData;
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

struct OBJ_LIGH {
    enum { kCanCarry = 1 << 1 };
    int32_t time;
    uint32_t radius, color, flags;
};
class TESObjectLIGH : public TESBoundAnimObject, public BGSModelMaterialSwap, public TESIcon,
    public BGSMessageIcon, public TESWeightForm, public TESValueForm, public BGSDestructibleObjectForm,
    public BGSEquipType, public BGSPropertySheet, public BGSOpenCloseForm, public BGSKeywordForm {
public:
    OBJ_LIGH data;
};
struct BGSProjectileData {
    enum { kCanBePickedUp = 1 << 6 };
    uint32_t flags;
};
class BGSProjectile : public TESBoundObject, public TESFullName, public TESModel,
    public BGSPreloadable, public BGSDestructibleObjectForm {
public:
    BGSProjectileData Data;
};

class BSHandleRefObject : public NiRefObject {};
template <class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };
template <class Event> class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks, pendingRegisters, pendingUnregisters;
    bool notifying;
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { protected: virtual ~IAnimationGraphManagerHolder(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };
class TESObjectCELL;
struct NiPoint3A { __m128 value; };
struct OBJ_REFR { NiPoint3A angle, location; TESBoundObject* objectReference; };
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
    TESObjectCELL* pParentCell;
public:
    OBJ_REFR data;
};

class TESContainer {
public:
    static bool ContainerCanHoldForm(const TESForm* form);
    static bool ContainerCanHoldType(ENUM_FORM_ID type);
};

// src: PC_PDB_2019 0x14014f2a0
bool TESContainer::ContainerCanHoldForm(const TESForm* form)
{
    bool canHold = false;
    if (form) {
        if (const TESObjectREFR* reference = form->AsReference())
            canHold = ContainerCanHoldForm(reference->data.objectReference);
        else if (form->GetFormType() == kLIGH)
            canHold = (static_cast<const TESObjectLIGH*>(form)->data.flags & OBJ_LIGH::kCanCarry) != 0;
        else if (form->GetFormType() == kPROJ)
            canHold = (static_cast<const BGSProjectile*>(form)->Data.flags & BGSProjectileData::kCanBePickedUp) != 0;
        else
            canHold = ContainerCanHoldType(form->GetFormType());
    }
    return canHold;
}
}   // namespace f4m_14014f2a0

// @f4 0x14014f320
namespace f4m_14014f320 {
// An object with its kind at +0x14.  src: reasoned name
struct Object {
    char unknown000[0x14];
    uint32_t kind;
};

// True for an object of kind 15.
bool FUN_14014f320(const Object* object)
{
    return object && object->kind == 15;
}
}   // namespace f4m_14014f320

// @f4 0x14014f340
namespace f4m_14014f340 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class TESBoundObject;
class ContainerItemExtra;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14014f340Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x14014f340 (parameter type)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

    void Add(const T& item)
    {
        Unknown14014f340Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(item);
        }
    }
};

// One entry of a container.  src: PC_PDB_2019 ContainerObject
class ContainerObject {
public:
    int32_t i_count;
    TESBoundObject* pObj;
    ContainerItemExtra* pItemExtra;
};

// src: PC_PDB_2019 BaseFormComponent
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019 TESContainer
class TESContainer : public BaseFormComponent {
public:
    void GetFilteredObjects(BSScrapArray<ContainerObject*>& arDestArray) const;

    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

// src: PC_PDB_2019 0x14014f340
void TESContainer::GetFilteredObjects(BSScrapArray<ContainerObject*>& arDestArray) const
{
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i) {
        for (uint32_t j = 0; i < arDestArray.size; ++j) {
            if (pContainerObjectsA[i]->pObj == arDestArray[j]->pObj) {
                j = arDestArray.size;
            }
        }
        arDestArray.Add(pContainerObjectsA[i]);
    }
}
}   // namespace f4m_14014f340

// @f4 0x14014f520
namespace f4m_14014f520 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14014f520(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14014f520

// @f4 0x14014f5a0
namespace f4m_14014f5a0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14014f5a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14014f5a0

// @f4 0x14014f630
namespace f4m_14014f630 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_14014f630(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14014f630

// @f4 0x14014f650
namespace f4m_14014f650 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14014f650(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14014f650

// @f4 0x14014f6a0
namespace f4m_14014f6a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14014f6a0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14014f6a0

// @f4 0x14014f6f0
namespace f4m_14014f6f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14014f6f0(ManagedObject* const& object)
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
}   // namespace f4m_14014f6f0

// @f4 0x14014f7b0
namespace f4m_14014f7b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14007e940(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14014f7b0(void* object, uint32_t flags)
{
    FUN_14007e940(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14014f7b0

// @f4 0x14014f810
namespace f4m_14014f810 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_14007e940(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

Object* FUN_14014f810(Object* apArg1, int apArg2)
{
    void* value5 = apArg1->m10;
    if (apArg1->m10 != 0)
    {
        void* value = apArg1->m10;
        FUN_14007e940(apArg1->m10, apArg2);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value, 0);
        value5 = value;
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
}   // namespace f4m_14014f810

// @f4 0x14014f8b0
namespace f4m_14014f8b0 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142c58fc8[];
    extern char DAT_142c4bf38[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void FUN_14014e890(void*);
    void FUN_141b0f450(void*, void*);
    void FUN_141b0f2e0(void*, void*, void*);
}

struct FUN_14014f8b0 {
    void* vptr;

    FUN_14014f8b0(int flag);
};

FUN_14014f8b0::FUN_14014f8b0(int flag)
{
    vptr = DAT_142c58fc8;
    FUN_14014e890(this);
    vptr = DAT_142c4bf38;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_14014f8b0

// @f4 0x14014f920
namespace f4m_14014f920 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_14014f920(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_14014f920

// @f4 0x14014f980
namespace f4m_14014f980 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t FUN_14014f980();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_14014f980()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_14014f980

// @f4 0x14014f9e0
namespace f4m_14014f9e0 {
class TESContainer;

unsigned int FUN_14014f9e0(const TESContainer*)
{
    return 0x544e4343u;
}
}   // namespace f4m_14014f9e0

// @f4 0x14014f9f0
namespace f4m_14014f9f0 {
// src: REASONED tests whether any selected bits of the field are set.
bool DwordAtC0HasMaskBits(const uint32_t* fields, uint32_t mask) {
    return (fields[48] & mask) != 0;
}
}   // namespace f4m_14014f9f0

// @f4 0x14014fa00
namespace f4m_14014fa00 {
struct BGSLocalizedStringDL { uint32_t id; };
extern void FUN_1401b3370(BGSLocalizedStringDL *string);
class TESDescription {
public:
  TESDescription();
  virtual ~TESDescription();
  uint32_t fileOffset;
  uint32_t chunkOffset;
  BGSLocalizedStringDL descriptionText;
};

// src: RTTI and modding community TESDescription layout.
TESDescription::TESDescription() {
  FUN_1401b3370(&descriptionText);
  fileOffset = 0;
  chunkOffset = 0;
}
}   // namespace f4m_14014fa00

// @f4 0x14014fa40
namespace f4m_14014fa40 {
// AlchemyItem virtual slot 2 (RTTI). The form keeps its source-file list at
// offset 0x08 (the pointer TESForm::GetFile walks); this override detaches the
// form from that list by clearing the pointer.
struct Self14014fa40 {
    void* vtable;
    void* fileList;
};

void FUN_14014fa40(Self14014fa40* self)
{
    memset(&self->fileList, 0, sizeof(self->fileList));
}
}   // namespace f4m_14014fa40

// @f4 0x14014fa50
namespace f4m_14014fa50 {
// Does nothing (an empty override or callback).
void FUN_14014fa50()
{
}
}   // namespace f4m_14014fa50

// @f4 0x14014faf0
namespace f4m_14014faf0 {
class BSString;
struct DataLoadState {
    char unk0000[0x1010];
    bool loading;
};
extern DataLoadState* DAT_1458cf080;

// A form component holding the form's description text.  src: F4SE 0.6.23 (GameFormComponents.h)
class TESDescription {
public:
    virtual ~TESDescription();
    void Get(BSString* out, TESForm* parent);
};

void FUN_14014fcb0(TESDescription* self, BSString* out, TESForm* parent);

// Reads the description into `out`; the owning form is found from the component when not given.
void TESDescription::Get(BSString* out, TESForm* parent)
{
    if (DAT_1458cf080->loading)
        return;
    if (!parent)
        parent = dynamic_cast<TESForm*>(this);
    FUN_14014fcb0(this, out, parent);
}
}   // namespace f4m_14014faf0

// @f4 0x14014fb50
namespace f4m_14014fb50 {
extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cee48[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern unsigned char DAT_1458cf080[];
void FUN_14014fcb0(__int64, __int64, __int64);
void FUN_14014ff40(__int64, __int64);
void FUN_141b0f2e0(__int64, __int64, int);
void FUN_141b0f450(__int64, __int64);
__int64 FUN_142936c62(__int64, int, __int64, __int64, int);

void FUN_14014fb50(__int64 a0, __int64 a1, __int64 a2, __int64 a3, __int64 a4)
{
    struct { __int64 q[4]; } lframe;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1011;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1040;
    __int64 v1041;
    __int64 v1055;
    __int64 v1056;
    __int64 v1057;
    __int64 v1071;
    unsigned int v1072;
    __int64 v1073;
    v1003 = (__int64)((__int64)(*(__int64*)DAT_1458cf080));
    v1004 = (__int64)((__int64)(a0));
    v1005 = (unsigned int)((unsigned int)0);
    v1006 = (__int64)((__int64)(a1));
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)((__int64)(a2));
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)((__int64)(a3));
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1005);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    *(int*)((char*)((__int64)&lframe) + 8) = (int)((unsigned int)(v1005));
    if ((unsigned char)*(unsigned char*)((char*)(v1003) + 4112) == (unsigned char)(v1005)) {
        v1007 = (__int64)((__int64)(a4));
        if (v1007 == (__int64)0) {
            v1008 = (__int64)((__int64)DAT_1436cb140);
            v1009 = (__int64)((__int64)DAT_1436cee48);
            v1010 = (unsigned int)((unsigned int)0);
            v1011 = (__int64)(v1004);
            v1007 = (__int64)FUN_142936c62((__int64)(v1011), (int)((int)(v1010)), (__int64)(v1009), (__int64)(v1008), (int)((int)(v1005)));
        }
        v1024 = (__int64)(v1007);
        v1025 = (__int64)(v1006);
        v1026 = (__int64)(v1004);
        FUN_14014fcb0((__int64)(v1026), (__int64)(v1025), (__int64)(v1024));
    }
    v1040 = (__int64)((__int64)&lframe);
    v1041 = (__int64)(v1006);
    FUN_14014ff40((__int64)(v1041), (__int64)(v1040));
    v1055 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
    if (v1055 != (__int64)0) {
        if ((int)(*(int*)DAT_1438cce00) != (int)2) {
            v1056 = (__int64)((__int64)DAT_1438cce00);
            v1057 = (__int64)((__int64)DAT_1438cc980);
            FUN_141b0f450((__int64)(v1057), (__int64)(v1056));
        }
        v1071 = (__int64)((__int64)DAT_1438cc980);
        v1072 = (unsigned int)((unsigned int)0);
        v1073 = (__int64)(v1055);
        FUN_141b0f2e0((__int64)(v1071), (__int64)(v1073), (int)((int)(v1072)));
    }
    return;
}
}   // namespace f4m_14014fb50

// @f4 0x14014fe60
namespace f4m_14014fe60 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14014fe60(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14014fe60

// @f4 0x14014fef0
namespace f4m_14014fef0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_14014fef0(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14014fef0

// @f4 0x14014ff10
namespace f4m_14014ff10 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14014ff10(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14014ff10

// @f4 0x14014ff40
namespace f4m_14014ff40 {
class ScrapHeap {
public:
  void *FUN_141b13f70(uint64_t aSize, uint64_t aAlignment);
  void FUN_141b14580(void *apMem);
};
class MemoryManager {
public:
  static void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
  ScrapHeap *GetThreadScrapHeap();
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

inline MemoryManager &GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    MemoryManager::FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return *reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}

extern const char DAT_142c4e300[];
extern const char DAT_142c4c178[];

class BSString {
public:
  char *pString;
  unsigned short usLen;
  unsigned short usMaxLen;
  bool FUN_140044040(const char *apString, uint64_t auiMaxLen);
  BSString &FUN_14006e150(const char *apString);
  uint64_t FUN_14006e420() const;
  const char *c_str() const { return pString ? pString : ""; }
  unsigned length() const {
    if (usLen == 0xFFFF)
      return (unsigned)strlen(pString);
    return usLen;
  }
  void SetAt(uint64_t i, char c) {
    if (pString && i < length()) {
      pString[i] = c;
      if (!c)
        usLen = (unsigned short)(i <= 0xFFFF ? i : 0xFFFF);
    }
  }
};
extern int FormatBSString(BSString *, const char *, ...);

namespace {
class DescriptionReplaceTagsFunc {
public:
  BSString cBuffer;
  const char *pBeginTagFormat;
  const char *pEndTagFormat;
  const char *operator()(const char *apTag) {
    cBuffer.FUN_140044040("", 0);
    FormatBSString(&cBuffer, "%s%s%s", pBeginTagFormat, apTag, pEndTagFormat);
    return cBuffer.c_str();
  }
};
} // namespace

// src: PC_PDB_2019 0x14014ff40
template <class F> void ReplaceTagsWithText(BSString &aInOutText, F &arReplaceFunc) {
  if (!strchr(aInOutText.c_str(), '<'))
    return;
  unsigned size = aInOutText.length() + 1;
  char *copy = (char *)GetMemoryManager().GetThreadScrapHeap()->FUN_141b13f70(size, 8);
  strcpy_s(copy, size, aInOutText.c_str());
  aInOutText.FUN_140044040("", 0);
  char *cursor = copy;
  char *open = strchr(copy, '<');
  while (open) {
    char *close = strchr(open, '>');
    if (close) {
      *close = 0;
      char *dot = strchr(open, '.');
      if (dot && dot > close)
        dot = 0;
      char *eq = strchr(open, '=');
      if (eq && eq > close)
        eq = 0;
      if (dot) {
        *dot = 0;
        ++dot;
      }
      if (eq)
        *eq = 0;
      bool capitalize = false;
      if (dot) {
        char *flag = strstr(dot, DAT_142c4e300);
        if (flag) {
          capitalize = true;
          *flag = 0;
        }
      }
      const unsigned char *text = (const unsigned char *)arReplaceFunc(open + 1);
      *open = 0;
      aInOutText.FUN_14006e150(cursor);
      unsigned pos = 0;
      if (capitalize)
        pos = (unsigned)aInOutText.FUN_14006e420();
      aInOutText.FUN_14006e150((const char *)text);
      if (capitalize && *text && !isupper(*text))
        aInOutText.SetAt(pos, (char)toupper(*text));
      cursor = close + 1;
    } else {
      *open = 0;
      aInOutText.FUN_14006e150(cursor);
      aInOutText.FUN_14006e150(DAT_142c4c178);
      cursor = open + 1;
    }
    open = strchr(cursor, '<');
  }
  aInOutText.FUN_14006e150(cursor);
  GetMemoryManager().GetThreadScrapHeap()->FUN_141b14580(copy);
}

template void ReplaceTagsWithText<DescriptionReplaceTagsFunc>(BSString &, DescriptionReplaceTagsFunc &);
}   // namespace f4m_14014ff40
