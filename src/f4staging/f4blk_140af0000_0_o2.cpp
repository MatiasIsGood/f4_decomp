// src/f4staging/f4blk_140af0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <string.h>
#include <float.h>

// @f4 0x140af0000
namespace f4m_140af0000 {
struct Form_140af0000 {
    uint8_t unk00[0x1a];
    uint8_t formType;     // 1a
    uint8_t unk1b[0x7d];
    uint64_t unk98;       // 98
};

struct FormRef_140af0000 {
    Form_140af0000* form;
};

struct FormTable_140af0000;

// A value handed to the movie.
struct MovieValue_140af0000 {
    void* objectInterface; // 00
    uint32_t type;         // 08
    union {
        double number;
        const char* string;
    } data;                // 10
};

struct MenuArgs_140af0000 {
    void* movie;           // 00
    uint32_t flags;        // 08
    uint32_t unk0c;
    void* root;            // 10
};

struct GainQuery_140af0000 {
    GainQuery_140af0000(Form_140af0000** form, float* gain) : form(form), gain(gain) {}
    Form_140af0000** form;
    float* gain;
};

extern FormTable_140af0000* DAT_1458d4980;

FormRef_140af0000* FUN_1401a3650(FormTable_140af0000* table, uint64_t formId);
void FUN_140af5180(uint64_t* data, const GainQuery_140af0000& query);
void FUN_1420d05e0(void* movie, void* root, const char* name, MovieValue_140af0000* value, bool isDisplayObject);
void FUN_1420b9c80(void* objectInterface, MovieValue_140af0000* value, const char* data);

// Sets a numeric property on the menu's root display object.
static inline void SetMovieNumber_140af0000(MenuArgs_140af0000* __restrict menu, const char* name, double number)
{
    int flags = menu->flags;
    MovieValue_140af0000 value;
    value.objectInterface = 0;
    value.type = 5u;
    value.data.number = number;
    void* root = menu->root;
    void* movie = menu->movie;
    FUN_1420d05e0(movie, root, name, &value, (flags & 0x8F) == 0xA);
    if ((uint8_t)(value.type >> 6) & 1)
        FUN_1420b9c80(value.objectInterface, &value, value.data.string);
}

void FUN_140af0000(uint64_t formId, MenuArgs_140af0000* menu)
{
    uint64_t id = formId;
    FormRef_140af0000* ref = FUN_1401a3650(DAT_1458d4980, id);
    float gain = 0.0f;
    if (ref && ref->form->formType == 0x30) {
        Form_140af0000* form;
        form = ref->form;
        FUN_140af5180(&form->unk98, GainQuery_140af0000(&form, &gain));
    }

    SetMovieNumber_140af0000(menu, "SelectedItemHPGain", gain);
}
}   // namespace f4m_140af0000

// @f4 0x140af00d0
namespace f4m_140af00d0 {
struct MovieValue_140af00d0 {
    void* objectInterface;
    uint32_t type;
    union {
        bool boolean;
        const char* string;
    } data;
};

struct MenuState_140af00d0 {
    void* movie;
    uint32_t flags;
    uint32_t unk0c;
    void* root;
};

struct Slot_140af00d0 {
    uint8_t unk00[0x1a];
    uint8_t kind;
};

struct Result_140af00d0 {
    Slot_140af00d0* slot;
};

class BGSInventoryInterface;
extern BGSInventoryInterface* DAT_1458d4980;

Result_140af00d0* FUN_1401a3650(BGSInventoryInterface* manager, void* key);
void FUN_1420c74f0(void* movie, void* root, uint32_t a, int b);
bool FUN_140c0a7d0(Slot_140af00d0* slot, uint32_t index);
void FUN_1420c2970(void* movie, void* root, MovieValue_140af00d0* value);
void FUN_1420b9c80(void* objectInterface, MovieValue_140af00d0* value, const char* data);

// src: PC_PDB_2019 0x140af00d0
void FUN_140af00d0(void* key, MenuState_140af00d0* menu)
{
    Result_140af00d0* result = FUN_1401a3650(DAT_1458d4980, key);

    if ((menu->flags & 0x8F) == 9)
    {
        FUN_1420c74f0(menu->movie, menu->root, 0, -1);

        if (result != 0 && result->slot != 0 && result->slot->kind == 0x1D)
        {
            for (uint32_t index = 0; index < 9; ++index)
            {
                bool value = FUN_140c0a7d0(result->slot, index);
                MovieValue_140af00d0 movieValue;
                movieValue.objectInterface = 0;
                movieValue.type = 2;
                movieValue.data.boolean = value;
                FUN_1420c2970(menu->movie, menu->root, &movieValue);
                if ((uint8_t)(movieValue.type >> 6) & 1)
                    FUN_1420b9c80(movieValue.objectInterface, &movieValue, movieValue.data.string);
            }
        }
    }
}
}   // namespace f4m_140af00d0

// @f4 0x140af01b0
namespace f4m_140af01b0 {
struct Cls_140af01b0 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

struct List_140af01b0 {
    void** data;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" bool FUN_140af01b0(Cls_140af01b0* self, List_140af01b0* list, bool flag8, bool flag9)
{
    uint32_t idx = 0xFFFFFFFF;
    if (self != nullptr) {
        if (flag8 && self->unk1a == 0x2b) {
            goto skip;
        }
        if (flag9 && self->unk1a == 0x1d) {
            goto skip;
        }
        {
            uint32_t n = list->count;
            idx = 0xFFFFFFFF;
            uint32_t i = 0;
            if (n != 0) {
                uint64_t off = 0;
                do {
                    if (idx != 0xFFFFFFFF) {
                        break;
                    }
                    void** data = list->data;
                    if (*(void**)((uint8_t*)data + off) == self) {
                        idx = i;
                    }
                    ++i;
                    off += 8;
                } while (i < n);
            }
        }
    }
skip:
    {
        uint32_t n = list->count;
        uint32_t idx2 = 0xFFFFFFFF;
        uint32_t i = 0;
        if (n != 0) {
            uint64_t off = 0;
            do {
                if (idx2 != 0xFFFFFFFF) {
                    break;
                }
                void** data = list->data;
                if (*(void**)((uint8_t*)data + off) == self) {
                    idx2 = i;
                }
                ++i;
                off += 8;
            } while (i < n);
        }
        return idx2 != 0xFFFFFFFF;
    }
}
}   // namespace f4m_140af01b0

// @f4 0x140af0250
namespace f4m_140af0250 {
struct HandleRefObject_140af0250
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct TESObjectREFR_140af0250
{
    char pad00[0x20];
    HandleRefObject_140af0250 handleRefObject;   // 0x20
    char pad30[0x100 - 0x30];
    void* parent;                     // 0x100
};

struct SmartPtr_14000ac90
{
    TESObjectREFR_140af0250* ptr;
};

struct HandleNode_140af0250
{
    uint32_t handle;                  // 0x00
    uint32_t pad04;
    HandleNode_140af0250* next;       // 0x08
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);
HandleNode_140af0250* FUN_14008cc40(void* list) throw();

struct Owner_140af0250
{
    char pad00[0x100];
    void* list;                       // 0x100

    bool FUN_140af0250(void* parent, TESObjectREFR_140af0250** out);
};

bool Owner_140af0250::FUN_140af0250(void* parent, TESObjectREFR_140af0250** out)
{
    HandleNode_140af0250* node = FUN_14008cc40(list);
    while (node)
    {
        SmartPtr_14000ac90 sp;
        sp.ptr = 0;
        ResolveHandle_14000ac90(&node->handle, sp);
        TESObjectREFR_140af0250* refr = sp.ptr;
        if (refr && refr->parent == parent)
        {
            TESObjectREFR_140af0250* old = *out;
            if (old != refr)
            {
                _InterlockedIncrement(&sp.ptr->handleRefObject.count);
                *out = sp.ptr;
                if (old)
                {
                    HandleRefObject_140af0250* o = &old->handleRefObject;
                    if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                        o->DeleteThis();
                }
            }
            HandleRefObject_140af0250* o = &sp.ptr->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
            break;
        }
        node = node->next;
        if (refr)
        {
            HandleRefObject_140af0250* o = &refr->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
    return *out != 0;
}
}   // namespace f4m_140af0250

// @f4 0x140af0350
namespace f4m_140af0350 {
// addr: 0x140af0350
// src: public symbol name, PC_PDB_2019 0x140af0350
// InventoryUserUIUtils::FindDroppedItemReference(arContainer, arEntry, arspDroppedItem)
extern "C" void* DAT_1458d4980;
extern "C" const void* FUN_1401a3650(void* apInterface, const unsigned int& arHandleID);

struct DroppedItemFunctor_140af0350 {
    void* pContainer;
    void** pspDroppedItem;
};
struct StackVisitor_140af0350 {
    const unsigned int* pEntry;
    unsigned int* pIndex;
    unsigned int* pCount;
    DroppedItemFunctor_140af0350* pFunctor;
};
struct Entry_140af0350 {
    unsigned int handle;
    unsigned int pad;
    void* p;
    void* q;
};
extern "C" void FUN_140af6840(const void* apItem, StackVisitor_140af0350* apVisitor);

bool FUN_140af0350(void* arContainer, Entry_140af0350 aEntry, void** arspDroppedItem) {
    DroppedItemFunctor_140af0350 functor = { arContainer, arspDroppedItem };
    const void* pItem = FUN_1401a3650(DAT_1458d4980, aEntry.handle);
    if (pItem) {
        unsigned int index = 0;
        unsigned int count = 0;
        StackVisitor_140af0350 visitor = { &aEntry.handle, &index, &count, &functor };
        FUN_140af6840(pItem, &visitor);
    }
    return *arspDroppedItem != 0;
}
}   // namespace f4m_140af0350

// @f4 0x140af03e0
namespace f4m_140af03e0 {
// src: reasoned name. One 0x18-byte slot of a fixed table of nine.
struct TableSlot {
    char bytes[0x18];
};

extern TableSlot DAT_145a66bf0[9];  // the table

// src: reasoned name. Returns the slot for index, or null when the index is out of range.
TableSlot* FUN_140af03e0(uint32_t index)
{
    if (index < 9) {
        return &DAT_145a66bf0[index];
    }
    return 0;
}
}   // namespace f4m_140af03e0

// @f4 0x140af0400
namespace f4m_140af0400 {
uint32_t FUN_140af0400()
{
    return 9;
}
}   // namespace f4m_140af0400

// @f4 0x140af0410
namespace f4m_140af0410 {
// src: PC_PDB_2019 0x140af0410
// InventoryUserUIUtils::ItemChangeComparator::ItemChangeComparator(): snapshots the armor rating, armor form and
// inventory value of every equipped biped slot of the player.

class TESForm {
public:
    uint8_t unknown00[0x1a];
    uint8_t formType;  // 1a
};

class TESBoundObject : public TESForm {
};

class TESObjectREFR;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : untypedHandle(other.untypedHandle) {}

    Handle untypedHandle;
};

enum BIPED_OBJECT {
    BIPED_OBJECT_COUNT = 32
};

enum ENUM_FORM_ID {
    kNONE = 0,
    kARMO = 0x1d
};

class TBO_InstanceData {
public:
    virtual void DeleteThis(uint32_t flags);  // slot 0: deleting destructor

    long refCount;  // 08

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis(1);
        }
    }
};

class BGSObjectInstance {
public:
    ~BGSObjectInstance() {
        if (instanceData) {
            instanceData->DecRef();
        }
    }

    TESBoundObject* object;          // 00
    TBO_InstanceData* instanceData;  // 08
};

class BGSInventoryItem {
public:
    int GetInventoryValue(uint32_t stack, bool scaled) const;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const uint32_t& handleID) const;
};

namespace InventoryInterface {
struct Handle {
    uint32_t id;
};
}

void FUN_1401a33e0(InventoryInterface::Handle* handle, BSPointerHandle<TESObjectREFR> owner, TESBoundObject* object);
void FUN_1401a3530(InventoryInterface::Handle* handle);

struct BIPOBJECT {
    TESBoundObject* parent;  // 00
    uint8_t unknown08[0x50];
};

struct BipedAnim {
    uint8_t unknown00[0x10];
    BIPOBJECT object[BIPED_OBJECT_COUNT];  // 10
};

struct TESObjectREFRVtbl;

class TESObjectREFR {
public:
    BGSObjectInstance GetEquippedObject(BIPED_OBJECT slot, ENUM_FORM_ID type) const;

    TESObjectREFRVtbl* vtable;
};

class Actor : public TESObjectREFR {
public:
    float CalcArmorRating(const BGSInventoryItem& item, uint32_t stack) const;
};

class PlayerCharacter : public Actor {
};

struct TESObjectREFRVtbl {
    void* unknownSlots[161];
    BipedAnim** (*GetBiped)(TESObjectREFR* reference, bool firstPerson);  // 508
};

extern PlayerCharacter* DAT_145aa4388;
extern BSPointerHandle<TESObjectREFR> DAT_145aa4390;
extern BGSInventoryInterface* DAT_1458d4980;

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

typedef BSTTuple<float, TESForm*> ArmorRating;

struct ArmorRatingArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10

    ArmorRatingArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    void Resize(uint32_t count) {
        uint32_t size = base.size;
        bool ok = true;
        if (size != count && allocator.capacity < count) {
            if (allocator.capacity == 0) {
                ok = FUN_141b10ff0(&allocator, count, sizeof(ArmorRating));
            } else {
                ok = FUN_141b11070(&allocator, count, size, 0, 0, sizeof(ArmorRating));
            }
        }
        if (ok) {
            base.size = count;
        }
    }

    ArmorRating& operator[](uint32_t index) { return static_cast<ArmorRating*>(allocator.data)[index]; }
};

inline float RoundRating(float value) {
    int whole = static_cast<int>(value);
    return static_cast<float>(whole + (value - static_cast<float>(whole) >= 0.5f ? 1 : 0));
}

namespace InventoryUserUIUtils {
struct ItemChangeComparator {
    ItemChangeComparator();

    ArmorRatingArray ArmorRatingsA;      // 00
    int ArmorValuesA[BIPED_OBJECT_COUNT];  // 18
};

ItemChangeComparator::ItemChangeComparator() {
    ArmorRatingsA.Resize(BIPED_OBJECT_COUNT);
    for (uint32_t slot = 0; slot < BIPED_OBJECT_COUNT; ++slot) {
        BIPOBJECT* object = &(*DAT_145aa4388->vtable->GetBiped(DAT_145aa4388, false))->object[slot];
        if (object && object->parent && object->parent->formType == kARMO) {
            TESBoundObject* equippedItem = DAT_145aa4388->GetEquippedObject(static_cast<BIPED_OBJECT>(slot), kNONE).object;
            InventoryInterface::Handle hequippedItem;
            FUN_1401a33e0(&hequippedItem, DAT_145aa4390, equippedItem);
            const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(hequippedItem.id);
            ArmorRatingsA[slot].first = item ? RoundRating(DAT_145aa4388->CalcArmorRating(*item, 0xffffffff)) : 0.0f;
            ArmorRatingsA[slot].second = object->parent;
            ArmorValuesA[slot] = item ? item->GetInventoryValue(0, false) : 0;
            FUN_1401a3530(&hequippedItem);
        } else {
            ArmorRatingsA[slot].first = 0.0f;
            ArmorRatingsA[slot].second = 0;
            ArmorValuesA[slot] = 0;
        }
    }
}
}
}   // namespace f4m_140af0410

// @f4 0x140af0a00
namespace f4m_140af0a00 {
extern "C" float FUN_140af2dd0(void* self);
extern "C" uint32_t FUN_1401a7550(void* self, uint32_t index, uint32_t zero);

extern "C" void FUN_140af0a00(void* self, uint32_t index, float* outFloat, uint32_t* outInt)
{
    float value = FUN_140af2dd0(self);
    *outFloat = value;
    uint32_t result = FUN_1401a7550(self, index, 0);
    *outInt = result;
}
}   // namespace f4m_140af0a00

// @f4 0x140af0a60
namespace f4m_140af0a60 {
struct StringEntry_140af0a60
{
    uint32_t code;                  
    uint32_t unk04;                 
    uint32_t flags;                 
    uint32_t unk0c;                 
    union
    {
        const uint16_t* pointer;    
        uint16_t inlineChar;        
    } data;                         
};

struct Context_140af0a60
{
    uint8_t unk00[0x98];            
    uint8_t flag98;                 
};

static inline uint32_t firstChar_140af0a60(const StringEntry_140af0a60* entry)
{
    const uint16_t* chars = (entry->flags & 0x80000000u) ? &entry->data.inlineChar : entry->data.pointer;
    return *chars;
}

void* FUN_140af7390(void* output, Context_140af0a60* context);
void FUN_140af0b00(uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint8_t fifth, void* sixth);

void FUN_140af0a60(Context_140af0a60* context, const StringEntry_140af0a60* second, const StringEntry_140af0a60* third)
{
    uint32_t thirdChar = firstChar_140af0a60(third);
    uint32_t secondChar = firstChar_140af0a60(second);
    uint8_t buffer[0xa0];
    void* resolved = FUN_140af7390(buffer, context);
    uint32_t thirdCode = third->code;
    uint32_t secondCode = second->code;
    uint8_t flag = context->flag98;
    FUN_140af0b00(secondCode, thirdCode, secondChar, thirdChar, flag, resolved);
}
}   // namespace f4m_140af0a60

// @f4 0x140af0b00
namespace f4m_140af0b00 {
struct TESForm
{
    uint8_t formHeader[0x14];
    uint32_t formID;
    uint8_t formFlags[2];
    uint8_t formType;
};

struct TESObjectWEAP : TESForm
{
    uint8_t weaponData[0x2b3];
    uint8_t animationType;
};

struct BGSKeyword;
struct ExtraDataList;

struct KeywordForm
{
    virtual void Function00();
    virtual bool HasKeyword(BGSKeyword* keyword, ExtraDataList* extra);
};

struct KeywordHolder
{
    uint64_t header;
    KeywordForm keywords;
};

struct InventoryEntry
{
    TESForm* object;
};

struct InventoryInterface;

void FUN_141b111f0(BSTArrayHeapAllocator* allocator);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Scratch entries handed to the comparison, which releases them before returning.
struct SortScratch
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Release()
    {
        if (allocator.data)
        {
            FUN_141b111f0(&allocator);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
};

extern InventoryInterface* DAT_1458d4980;
extern BGSKeyword* DAT_1459d7430;
extern TESForm* DAT_1459dcbb0;
extern TESForm* DAT_1459dcbe8;
extern TESForm* DAT_1459d6f60;

InventoryEntry* FUN_1401a3650(InventoryInterface* inventory, const uint32_t* handle);
bool FUN_1401a3880(InventoryInterface* inventory, const uint32_t* handle, uint32_t stackIndex);
const char* FUN_1401a37a0(InventoryInterface* inventory, const uint32_t* handle, uint32_t stackIndex);
bool FUN_140c0ab30(TESForm* form);
bool FUN_14014f320(TESForm* form);
KeywordHolder* FUN_1401414d0(TESForm* form);
ExtraDataList* FUN_1401a61f0(InventoryEntry* entry, uint32_t stackIndex);
void FUN_140af0630(SortScratch* scratch, InventoryEntry* entry, uint32_t stackIndex, float* value, int32_t* count,
                   bool first, bool second);
int32_t FUN_1401a7550(InventoryEntry* entry, uint32_t stackIndex, bool equipped);

static inline bool IsMeleeWeapon(TESForm* form)
{
    return form->formType == 0x2b && static_cast<TESObjectWEAP*>(form)->animationType == 0xa;
}

static inline uint32_t FormID(TESForm* form)
{
    return form ? form->formID : 0;
}

int32_t FUN_140af0b00(uint32_t firstHandle, uint32_t secondHandle, uint32_t firstStack, uint32_t secondStack,
                      bool detailed, SortScratch& scratch)
{
    InventoryEntry* firstEntry = FUN_1401a3650(DAT_1458d4980, &firstHandle);
    InventoryEntry* secondEntry = FUN_1401a3650(DAT_1458d4980, &secondHandle);
    TESForm* first = firstEntry ? firstEntry->object : 0;
    TESForm* second = secondEntry ? secondEntry->object : 0;

    int32_t result = 0;
    if (first)
    {
        if (!second)
            result = 1;
    }
    else if (second)
    {
        result = -1;
    }

    if (detailed && !result)
    {
        if (FUN_140c0ab30(first) && !FUN_140c0ab30(second))
            result = 1;
        else if (!FUN_140c0ab30(first) && FUN_140c0ab30(second))
            result = -1;

        if (!result)
        {
            const bool firstFlag = FUN_1401a3880(DAT_1458d4980, &firstHandle, firstStack);
            const bool secondFlag = FUN_1401a3880(DAT_1458d4980, &secondHandle, secondStack);
            if (firstFlag && !secondFlag)
                result = -1;
            else if (!firstFlag && secondFlag)
                result = 1;
        }

        if (!result)
        {
            BGSKeyword* keyword = DAT_1459d7430;
            KeywordHolder* firstHolder = FUN_1401414d0(first);
            KeywordHolder* secondHolder = FUN_1401414d0(second);
            const bool firstKeyword = firstHolder && FUN_1401414d0(first)->keywords.HasKeyword(keyword, FUN_1401a61f0(firstEntry, firstStack));
            const bool secondKeyword = secondHolder && FUN_1401414d0(second)->keywords.HasKeyword(keyword, FUN_1401a61f0(secondEntry, secondStack));
            if (firstKeyword && !secondKeyword)
                result = -1;
            else if (!firstKeyword && secondKeyword)
                result = 1;
        }

        if (!result)
        {
            if (first->formType == 0x2f && second->formType != 0x2f)
                result = -1;
            else if (first->formType != 0x2f && second->formType == 0x2f)
                result = 1;
        }

        if (!result)
        {
            if (first->formType == 0x32 && second->formType != 0x32)
                result = -1;
            else if (first->formType != 0x32 && second->formType == 0x32)
                result = 1;
        }

        if (!result)
        {
            if (first->formType == 0x1e && second->formType != 0x1e)
                result = -1;
            else if (first->formType != 0x1e && second->formType == 0x1e)
                result = 1;
        }

        if (!result)
        {
            if (FUN_14014f320(first) && !FUN_14014f320(second))
                result = -1;
            else if (!FUN_14014f320(first) && FUN_14014f320(second))
                result = 1;
        }

        if (!result)
        {
            if (first->formType == 0x2c && second->formType != 0x2c)
                result = -1;
            else if (first->formType != 0x2c && second->formType == 0x2c)
                result = 1;
        }

        if (!result)
        {
            const bool firstMelee = IsMeleeWeapon(first);
            const bool secondMelee = IsMeleeWeapon(second);
            if (firstMelee && !secondMelee)
                result = -1;
            else if (!firstMelee && secondMelee)
                result = 1;
        }

        if (!result)
        {
            if ((first == DAT_1459dcbb0 || first == DAT_1459dcbe8) && second != DAT_1459dcbb0 && second != DAT_1459dcbe8)
                result = -1;
            if (first != DAT_1459dcbb0 && first != DAT_1459dcbe8 && (second == DAT_1459dcbb0 || second == DAT_1459dcbe8))
                result = 1;
        }

        if (!result)
        {
            if (first == DAT_1459d6f60 && second != DAT_1459d6f60)
                result = -1;
            else if (first != DAT_1459d6f60 && second == DAT_1459d6f60)
                result = 1;
        }

        if (!result)
        {
            if (first->formType == 0x30 && second->formType != 0x30)
                result = -1;
            else if (first->formType != 0x30 && second->formType == 0x30)
                result = 1;
        }

        if (!result)
        {
            float firstValue = FLT_MIN;
            float secondValue = FLT_MIN;
            int32_t firstCount = 0;
            int32_t secondCount = 0;
            FUN_140af0630(&scratch, firstEntry, firstStack, &firstValue, &firstCount, true, false);
            FUN_140af0630(&scratch, secondEntry, secondStack, &secondValue, &secondCount, true, false);
            if (firstValue > secondValue)
                result = -1;
            // An unordered value sorts after the other one.
            else if (!(firstValue >= secondValue))
                result = 1;
            else if (firstCount > secondCount)
                result = -1;
            else if (firstCount < secondCount)
                result = 1;
            else if (FUN_1401a7550(firstEntry, firstStack, false) > FUN_1401a7550(secondEntry, secondStack, false))
                result = -1;
            else if (FUN_1401a7550(firstEntry, firstStack, false) < FUN_1401a7550(secondEntry, secondStack, false))
                result = 1;
        }
    }

    if (!result)
    {
        const char* firstName = FUN_1401a37a0(DAT_1458d4980, &firstHandle, firstStack);
        const char* secondName = FUN_1401a37a0(DAT_1458d4980, &secondHandle, secondStack);
        if (firstName && secondName)
            result = strcmp(firstName, secondName);
    }

    if (!result)
    {
        if (FormID(first) < FormID(second))
            result = -1;
        else if (FormID(first) > FormID(second))
            result = 1;
    }

    scratch.Release();
    return result;
}
}   // namespace f4m_140af0b00
