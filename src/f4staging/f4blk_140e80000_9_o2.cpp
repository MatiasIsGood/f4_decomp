// src/f4staging/f4blk_140e80000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140e89020
namespace f4m_140e89020 {
// A 40-byte array entry; its fields are not known yet.
struct Entry_140dd2080_140e89020 {
    uint64_t data[5];
};

// The owner: an array of entries after an 8-byte header.
struct Owner_140dd2080_140e89020 {
    void* header;
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

int FUN_140e87120(void* context, Entry_140dd2080_140e89020* entry);

int FUN_140e89020(Owner_140dd2080_140e89020* owner, void* context) {
    Entry_140dd2080_140e89020* last = 0;
    Entry_140dd2080_140e89020* it = 0;
    if (owner->entryCount.size) {
        it = static_cast<Entry_140dd2080_140e89020*>(owner->entries.data);
    }
    if (owner->entryCount.size) {
        last = static_cast<Entry_140dd2080_140e89020*>(owner->entries.data) + owner->entryCount.size;
    }
    int result = 1;
    for (; it != last; ++it) {
        result = FUN_140e87120(context, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140e89020

// @f4 0x140e890a0
namespace f4m_140e890a0 {
// src: PC_PDB_2019 0x140e890a0

namespace BSContainer {
enum ForEachResult {
    kContinue = 0,
    kStop = 1
};
}

typedef struct {
    void* heap;
    void* Allocate(unsigned int size) const;
} BSTObjectArenaScrapAlloc;

typedef struct {
    void* value;
} SubgraphIdentifier;

template <class T, class Allocator, int PageSize>
class BSTObjectArena : public Allocator {
public:
    typedef struct Page {
        T items[PageSize];
        Page* pNext;
    } Page;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned int Size;
};

template <int N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned int flags;
    unsigned int pad04;
    void* data;
    unsigned int capacity;
    unsigned int pad14;
};

typedef BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32> Arena;
typedef struct {
    Arena* arena;
} Lambda_140e890a0;

typedef struct {
    SubgraphIdentifier const* p;
} IterRef;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T const* begin() const
    {
        if (size == 0)
            return 0;
        if (flags & 0x80000000)
            return (T const*)&data;
        return (T const*)data;
    }

    T const* end() const
    {
        if (size == 0)
            return 0;
        T const* base;
        if (flags & 0x80000000)
            base = (T const*)&data;
        else
            base = (T const*)data;
        return base + size;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor const& functor) const
    {
        IterRef itRef = { begin() };
        const SubgraphIdentifier* endPtr = end();
        for (; itRef.p != endPtr; ++itRef.p)
        {
            Arena* arena = functor.arena;
            if (!arena->pCurr || arena->pCurrAddPos == arena->pCurr->items + 32)
            {
                Arena::Page* page = arena->pAvail;
                if (page)
                {
                    arena->pAvail = page->pNext;
                }
                else
                {
                    page = (Arena::Page*)arena->Allocate(sizeof(Arena::Page));
                }
                if (page)
                {
                    page->pNext = 0;
                    *arena->ppTail = page;
                    arena->ppTail = &page->pNext;
                }
                else
                {
                    page = 0;
                }
                arena->pCurr = page;
                arena->pCurrAddPos = page->items;
                if (!arena->pCurrHeadPos)
                    arena->pCurrHeadPos = page->items;
            }
            SubgraphIdentifier* slot = arena->pCurrAddPos;
            ++arena->Size;
            arena->pCurrAddPos = slot + 1;
            if (slot)
                *slot = *itRef.p;
        }
        return BSContainer::kStop;
    }
};

template BSContainer::ForEachResult BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> >::ForEach<Lambda_140e890a0>(Lambda_140e890a0 const& functor) const;
}   // namespace f4m_140e890a0

// @f4 0x140e891c0
namespace f4m_140e891c0 {
struct Part {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2a0;
    void* unk2a8;
    void* unk2b0;
    void* unk2b8;
    void* unk2c0;
    void* unk2c8;
    void* unk2d0;
    void* unk2d8;
    void* unk2e0;
    void* unk2e8;
    void* unk2f0;
    void* unk2f8;
    void* handler;      // 300
};

struct Args {
    void** first;
    void** second;
};

struct PartArray {
    void* unk00;
    Part** data;        // 08
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;      // 18
    Part** begin() { return size == 0 ? 0 : data; }
    Part** end() { return size == 0 ? 0 : data + size; }
};

void FUN_140e3b430(void* handler, Part* part, void* a, void* b) throw();

int FUN_140e891c0(PartArray* self, Args* args)
{
    Part** it = self->begin();
    Part** last = self->end();
    while (it != last) {
        if ((*it)->handler)
            FUN_140e3b430((*it)->handler, *it, *args->first, *args->second);
        ++it;
    }
    return 1;
}
}   // namespace f4m_140e891c0

// @f4 0x140e89230
namespace f4m_140e89230 {
// FUN_140e89230: hands each item of an array whose object has the filter's type to FUN_140e87020 with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t FUN_140e87020(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? FUN_140e87020(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t FUN_140e89230(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::FUN_140e89230(TypeFilter& filter)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e89230

// @f4 0x140e892d0
namespace f4m_140e892d0 {
struct Record
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct Element
{
    Record* record;
    uint8_t unknown008[0x20];
};

struct ElementArray
{
    Element* begin() const { return count == 0 ? 0 : data; }
    Element* end() const { return count == 0 ? 0 : data + count; }

    Element* data;
    uint8_t unknown008[8];
    uint32_t count;
};

struct Context
{
    const uint8_t* key;
    void** receiver;
};

void FUN_140011500(void* receiver, Element& element);

int FUN_140e892d0(ElementArray* array, Context* context)
{
    for (Element& element : *array)
    {
        if (element.record->unknown01a == *context->key)
            FUN_140011500(*context->receiver, element);
    }
    return 1;
}
}   // namespace f4m_140e892d0

// @f4 0x140e89350
namespace f4m_140e89350 {
// src: PC_PDB_2019 0x140e89350

struct BSTObjectArenaScrapAlloc {
    void* heap;
    void* Allocate(unsigned int size) const;
};

struct SubgraphIdentifier {
    void* value;
};

template <class T, class Allocator, int PageSize>
class BSTObjectArena : public Allocator {
public:
    struct Page {
        T items[PageSize];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned int Size;
};

template <int N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned int flags;
    unsigned int pad04;
    void* data;
    unsigned int capacity;
    unsigned int pad14;
};

typedef BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32> Arena;
struct ForEachFunctor {
    Arena* arena;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T const* begin() const
    {
        if (size == 0)
            return 0;
        if (flags & 0x80000000)
            return (T const*)&data;
        return (T const*)data;
    }

    T const* end() const
    {
        if (size == 0)
            return 0;
        T const* base;
        if (flags & 0x80000000)
            base = (T const*)&data;
        else
            base = (T const*)data;
        return base + size;
    }
};

struct IterRef {
    SubgraphIdentifier const* p;
};

unsigned int FUN_140e89350(
    BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> > const* self,
    ForEachFunctor const& functor)
{
    IterRef itRef = { self->begin() };
    const SubgraphIdentifier* end = self->end();
    for (; itRef.p != end; ++itRef.p)
    {
        Arena* arena = functor.arena;
        if (!arena->pCurr || arena->pCurrAddPos == arena->pCurr->items + 32)
        {
            Arena::Page* page = arena->pAvail;
            if (page)
            {
                arena->pAvail = page->pNext;
            }
            else
            {
                page = (Arena::Page*)arena->Allocate(sizeof(Arena::Page));
            }
            if (page)
            {
                page->pNext = 0;
                *arena->ppTail = page;
                arena->ppTail = &page->pNext;
            }
            else
            {
                page = 0;
            }
            arena->pCurr = page;
            arena->pCurrAddPos = page->items;
            if (!arena->pCurrHeadPos)
                arena->pCurrHeadPos = page->items;
        }
        SubgraphIdentifier* slot = arena->pCurrAddPos;
        ++arena->Size;
        arena->pCurrAddPos = slot + 1;
        if (slot)
            *slot = *itRef.p;
    }
    return true;
}
}   // namespace f4m_140e89350

// @f4 0x140e89470
namespace f4m_140e89470 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class TESForm;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140e89470Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A keyword list.  src: f4decomp_symbols.json (BGSKeywordForm::GetFormAsKeywordForm)
class BGSKeywordForm {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};

// src: f4decomp_symbols.json (QueryObjectOrFallback)
void* QueryObjectOrFallback(void* apObject, void* apFallback);

// The object the lookup returns; the part the lambda collects sits at 0x08.
class Unknown140e89470Base {
public:
    void* unk00;
};

class Unknown140e89470Part {
public:
    void* unk00;
};

class Unknown140e89470Object : public Unknown140e89470Base, public Unknown140e89470Part {
};

// A BSScrapArray of the collected parts.
class Unknown140e89470Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(Unknown140e89470Part* apPart)
    {
        Unknown140e89470Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(Unknown140e89470Part*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown140e89470Part** slot = static_cast<Unknown140e89470Part**>(pBuffer) + index;
            if (slot) {
                *slot = apPart;
            }
        }
    }
};

// A BSTArray<BGSEquipSlot*>.
class Unknown140e89470SlotArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// An equip slot.  src: PC_PDB_2019 BGSEquipSlot (uiFlags at 0x38)
class BGSEquipSlot {
public:
    bool GetFlag(uint32_t auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }

    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    Unknown140e89470SlotArray ParentSlotA;
    uint32_t uiFlags;
};

// An object and its instance data.  src: PC_PDB_2019 BGSObjectInstance
struct BGSObjectInstance {
    TESForm* pObject;
    void* spInstanceData;
};

// One equipped item.  src: PC_PDB_2019 EquippedItem
struct EquippedItem {
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    uint32_t EquipIndex;
    void* spData;
};

// The lambda: collects the keyword part of every equipped item whose slot has flag bit 2.
struct Unknown140e89470Lambda {
    void operator()(EquippedItem& arItem) const
    {
        if (arItem.pEquipSlot->GetFlag(2)) {
            Unknown140e89470Array& arParts = *pParts;
            BGSKeywordForm* pKeywords = BGSKeywordForm::GetFormAsKeywordForm(arItem.Item.pObject);
            if (pKeywords) {
                Unknown140e89470Part* pPart = static_cast<Unknown140e89470Object*>(QueryObjectOrFallback(pKeywords, arItem.Item.spInstanceData));
                if (pPart) {
                    arParts.Add(pPart);
                }
            }
        }
    }

    Unknown140e89470Array* pParts;
};

// A position in the array.
class Unknown140e89470Iterator {
public:
    explicit Unknown140e89470Iterator(EquippedItem* item) : item(item) {}
    EquippedItem& operator*() const { return *item; }
    Unknown140e89470Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140e89470Iterator& other) const { return item != other.item; }

    EquippedItem* item;
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown140e89470Result {
    kStop = 0,
    kContinue = 1,
};

// A BSTArray<EquippedItem> on the heap allocator.
class Unknown140e89470Items : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140e89470Iterator begin()
    {
        EquippedItem* first = nullptr;
        if (size) {
            first = static_cast<EquippedItem*>(data);
        }
        return Unknown140e89470Iterator(first);
    }
    Unknown140e89470Iterator end()
    {
        EquippedItem* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<EquippedItem*>(data) + size;
        }
        return Unknown140e89470Iterator(last);
    }

    // Calls the lambda on every item.  src: PC_PDB_2019 0x140e89470 (BSTArray<EquippedItem>::ForEach)
    Unknown140e89470Result FUN_140e89470(Unknown140e89470Lambda& functor);
};

Unknown140e89470Result Unknown140e89470Items::FUN_140e89470(Unknown140e89470Lambda& functor)
{
    for (auto& item : *this) {
        functor(item);
    }
    return kContinue;
}
}   // namespace f4m_140e89470

// @f4 0x140e89580
namespace f4m_140e89580 {
class MuzzleFlash;

namespace DeferredDeleter {
    void Add(const MuzzleFlash* mf);
}

struct FormObj {
    uint8_t pad00[0x1A];
    uint8_t formType;
};

struct WeaponInstance {
    uint8_t pad00[0x28];
    MuzzleFlash* muzzleFlash;
};

struct EquippedEntry {
    FormObj* form;
    uint8_t pad08[0x18];
    WeaponInstance* instance;
};

struct EquippedArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    EquippedEntry* begin() {
        if (size == 0) {
            return nullptr;
        }
        return reinterpret_cast<EquippedEntry*>(data);
    }
    EquippedEntry* end() {
        if (size == 0) {
            return nullptr;
        }
        return reinterpret_cast<EquippedEntry*>(data) + size;
    }
};

struct FilterCtx {
    uint8_t* targetFormType;
};

uint32_t FUN_140e89580(EquippedArray* arr, FilterCtx* ctx) {
    EquippedEntry* it = arr->begin();
    EquippedEntry* end = arr->end();
    for (; it != end; ++it) {
        if (it->form->formType == *ctx->targetFormType) {
            WeaponInstance* inst = it->instance;
            DeferredDeleter::Add(inst->muzzleFlash);
            inst->muzzleFlash = nullptr;
        }
    }
    return 1;
}
}   // namespace f4m_140e89580

// @f4 0x140e89610
namespace f4m_140e89610 {
// Each element is tested against two values carried by the caller's context.
int FUN_140e8a140(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_140e89610(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140e8a140(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e89610

// @f4 0x140e89690
namespace f4m_140e89690 {
struct Info_140e89690 {
	char pad[0x1a];
	uint8_t kind;
};

struct Entry_140e89690 {
	Info_140e89690* info;
	char pad[0x20];
};

struct Handler_140e89690 {
	int x;
};

struct Context_140e89690 {
	uint8_t* kind;
	Handler_140e89690** handler;
};

int FUN_140e87890(Handler_140e89690* handler, Entry_140e89690* entry);

struct Entries_140e89690 {
	Entry_140e89690* data;
	uint32_t pad8;
	uint32_t pad0c;
	uint32_t size;

	Entry_140e89690* begin() { return size == 0 ? 0 : data; }
	Entry_140e89690* end() { return size == 0 ? 0 : data + size; }

	int FUN_140e89690(Context_140e89690* ctx);
};

int Entries_140e89690::FUN_140e89690(Context_140e89690* ctx)
{
	Entry_140e89690* it = begin();
	Entry_140e89690* last = end();
	int result = 1;
	for (; it != last; ++it) {
		if (it->info->kind == *ctx->kind)
			result = FUN_140e87890(*ctx->handler, it);
		else
			result = 1;
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace f4m_140e89690

// @f4 0x140e89730
namespace f4m_140e89730 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A spell, potion, enchantment or other magic item.  src: RTTI
class MagicItem;

// One effect of a magic item.  src: modding community (CommonLibF4, name)
class EffectItem;

// A magic effect form.  src: RTTI
class EffectSetting;

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
struct BSTSmartPointerIntrusiveRefCount;

// A pointer that holds a reference on its object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

// An effect that is running on a target.  src: RTTI; layout src: reasoned
class ActiveEffect {
public:
    // ActiveEffect::QEffectSetting  // src: modding community (Buffout 4 PDB)
    EffectSetting* FUN_140c4eb80();
    // ActiveEffect::GetMagnitude  // src: modding community (Buffout 4 PDB)
    float FUN_140c4eb90();
    // ActiveEffect::Dispel  // src: modding community (Buffout 4 PDB)
    void FUN_140c4ede0(bool force);

    uint8_t pad00[0x48];
    MagicItem* spell;    // src: reasoned (+0x48)
    EffectItem* effect;  // src: reasoned (+0x50)
};

namespace MagicSystem {
// MagicSystem::CheckEffectFlares  // src: modding community (Buffout 4 PDB)
uint32_t FUN_14007bdb0(EffectSetting* effect);
}

// The array of a target's active effects.  src: modding community (Buffout 4 PDB, name)
class ActiveEffectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTSmartPointer<ActiveEffect> Item;

    bool empty() const { return size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(data) + size; }

    // BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<_lambda_x_>  // src: modding community
    // (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult FUN_140e89730(F& functor);
};

// The lambda of 0x140e89730: gathers the flare flags of the active effects (its type has no name in C++).
struct EffectFlares {
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect>& item)
    {
        uint32_t flares = MagicSystem::FUN_14007bdb0(item->FUN_140c4eb80());
        flags |= flares;
        return BSContainer::kContinue;
    }

    uint32_t& flags;
};

// Calls the lambda on each active effect until it says to stop.
template <>
BSContainer::ForEachResult ActiveEffectArray::FUN_140e89730<EffectFlares>(EffectFlares& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (Item& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140e89730

// @f4 0x140e897a0
namespace f4m_140e897a0 {
class EffectSetting;

class ActiveEffect
{
public:
    EffectSetting* FUN_140c4eb80() const;
};

uint32_t FUN_14007bdb0(const EffectSetting*);
namespace MagicSystem
{
    enum FlareType { kNone = 0 };
    
}

struct ActiveEffectPtr
{
    ActiveEffect* p;
};

struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator { ActiveEffectPtr* p; iterator(ActiveEffectPtr* a) : p(a) {} bool operator!=(const iterator& o) const { return p != o.p; } void operator++() { ++p; } ActiveEffectPtr& operator*() const { return *p; } };
    iterator begin() { return !size ? 0 : (ActiveEffectPtr*)data; }
    iterator end() { return !size ? 0 : (ActiveEffectPtr*)data + size; }
};

class ActiveEffectList
{
public:
    EffectArray DataA;
    uint8_t ucIterating;
};

struct Functor
{
    uint32_t* pFlags;
    void operator()(ActiveEffect* e) const { uint32_t f = FUN_14007bdb0(e->FUN_140c4eb80()); *pFlags |= f; }
};

void FUN_140e897a0(ActiveEffectList* list, const Functor& arFunctor)
{
    ++list->ucIterating;
    for (ActiveEffectPtr& e : list->DataA)
        arFunctor(e.p);
    --list->ucIterating;
}
}   // namespace f4m_140e897a0

// @f4 0x140e89820
namespace f4m_140e89820 {
struct Target_140e89820
{
    char pad00[0x1a];
    uint8_t kind;               // 0x1a
};

struct Item_140e89820
{
    Target_140e89820* target;   // 0x00
    char pad08[0x20];
};

struct Context_140e89820;
int FUN_140e87450(Context_140e89820* context, Item_140e89820* item);

struct KindVisitor_140e89820
{
    const uint8_t* kind;        // 0x00
    Context_140e89820** context; // 0x08

    int operator()(Item_140e89820* item)
    {
        int result = 1;
        if (item->target->kind == *kind)
            result = FUN_140e87450(*context, item);
        return result;
    }
};

struct ItemArray_140e89820
{
    Item_140e89820* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    Item_140e89820* begin() { return size == 0 ? 0 : data; }
    Item_140e89820* end() { return size == 0 ? 0 : data + size; }
};

int FUN_140e89820(ItemArray_140e89820* list, KindVisitor_140e89820& visit)
{
    Item_140e89820* it = list->begin();
    Item_140e89820* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        if (it->target->kind == *visit.kind)
            result = FUN_140e87450(*visit.context, it);
        else
            result = 1;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e89820

// @f4 0x140e898c0
namespace f4m_140e898c0 {
// A 40-byte array entry; its fields are not known yet.
struct Entry_140dd2080_140e898c0 {
    uint64_t data[5];
};

// The owner: an array of entries after an 8-byte header.
struct Owner_140dd2080_140e898c0 {
    void* header;
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

int FUN_140e872e0(void* context, Entry_140dd2080_140e898c0* entry);

int FUN_140e898c0(Owner_140dd2080_140e898c0* owner, void* context) {
    Entry_140dd2080_140e898c0* last = 0;
    Entry_140dd2080_140e898c0* it = 0;
    if (owner->entryCount.size) {
        it = static_cast<Entry_140dd2080_140e898c0*>(owner->entries.data);
    }
    if (owner->entryCount.size) {
        last = static_cast<Entry_140dd2080_140e898c0*>(owner->entries.data) + owner->entryCount.size;
    }
    int result = 1;
    for (; it != last; ++it) {
        result = FUN_140e872e0(context, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140e898c0

// @f4 0x140e89940
namespace f4m_140e89940 {
// src: PC_PDB_2019 0x140e89940

namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}

class TESObjectWEAP {
public:
    char pad[0x1a];
    unsigned char type;
};

class AnimationStanceFireLocationData {
public:
    char pad[0x28];
};

struct BSTTuple {
    unsigned int first;
    char pad[4];
    AnimationStanceFireLocationData second;  // +0x08, sizeof tuple = 0x30
};

// The nested BSTArray at component+0x40: data at +0x00, size at +0x10.
struct AnimArray {
    BSTTuple* data;      // +0x00
    uint32_t capacity;   // +0x08
    char pad[4];         // +0x0c
    uint32_t size;       // +0x10
    char pad2[0x28];
};

// Component at +0x20 of EquippedItem.
struct EquippedItemComponentReal {
    char pad[0x40];
    AnimArray array;     // +0x40
};

struct EquippedItem {
    TESObjectWEAP* object;                 // +0x00
    char pad[0x18];                        // +0x08
    EquippedItemComponentReal* component;  // +0x20, sizeof = 0x28
};

struct LambdaFunctor {
    unsigned char const* type;
};

// Single-field wrapper to make the iterator win callee-saved rbx.
struct IterRef {
    EquippedItem* p;
};

extern "C" void FUN_1416afe80(void*);

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return size == 0 ? nullptr : (T*)data; }
    T* end() const { return size == 0 ? nullptr : (T*)data + size; }
};

BSContainer::ForEachResult FUN_140e89940(BSTArrayT<EquippedItem, BSTArrayHeapAllocator> const* self, LambdaFunctor const& functor)
{
    IterRef itRef = { self->begin() };
    EquippedItem* last = self->end();
    for (; itRef.p != last; ++itRef.p) {
        EquippedItem* it = itRef.p;
        if (it->object->type == *functor.type) {
            AnimArray* a = &it->component->array;
            BSTTuple* p = a->data;
            if (p) {
                unsigned int cnt = a->size;
                if (cnt) {
                    char* q = (char*)p + 8;
                    size_t n = cnt;
                    do {
                        FUN_1416afe80(q);
                        q += 0x30;
                    } while (--n);
                }
                ((BSTArrayHeapAllocator*)a)->Deallocate();
                a->size = 0;
            }
        }
    }
    return BSContainer::CONTINUE;
}
}   // namespace f4m_140e89940

// @f4 0x140e89a20
namespace f4m_140e89a20 {
// FUN_140e89a20: visits every ref-counted entry of an array with a visitor,
// stopping at the first result other than 1 (continue).

struct RefCounted
{
	void* vtable;
	uint32_t refCount;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* a_object) : object(a_object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	NiPointer(const NiPointer& a_rhs) : object(a_rhs.object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	~NiPointer()
	{
		if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
			object = 0;
	}

	T* object;
};

struct EntryArray
{
	struct iterator
	{
		iterator(RefCounted** a_ptr) : ptr(a_ptr) {}
		bool operator!=(const iterator& a_rhs) const { return ptr != a_rhs.ptr; }
		iterator& operator++() { ++ptr; return *this; }
		RefCounted* operator*() const { return *ptr; }

		RefCounted** ptr;
	};

	iterator begin() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data); }
	iterator end() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data + size); }

	BSTArrayHeapAllocator allocator;
	uint32_t size;
};

uint32_t FUN_140e863f0(void* visitor, NiPointer<RefCounted> entry);

uint32_t FUN_140e89a20(EntryArray* entries, void* visitor)
{
	uint32_t result = 1;
	for (EntryArray::iterator it = entries->begin(), last = entries->end(); it != last; ++it) {
		result = [&it, visitor]() { return FUN_140e863f0(visitor, NiPointer<RefCounted>(*it)); }();
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace f4m_140e89a20

// @f4 0x140e89ac0
namespace f4m_140e89ac0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock DAT_1458d0658;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct LockedPartOwner {
    char unk00[0x18];
    char part[8];  // 18
};

void FUN_140e89a20(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void FUN_140e89ac0(LockedPartOwner* owner, void* argument)
{
    BSAutoSpinLock locker(&DAT_1458d0658);
    FUN_140e89a20(owner->part, argument);
}
}   // namespace f4m_140e89ac0

// @f4 0x140e89b30
namespace f4m_140e89b30 {
struct Actor;
struct Owner;

struct Subject
{
    uint8_t GetType() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x1a); }
};

struct Entry
{
    Subject* subject;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    Owner* owner;
};

void FUN_140e6ee50(Owner* owner, Actor* actor, Entry& entry, uint32_t value);

struct EntryArray
{
    Entry* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    Entry* begin()
    {
        Entry* first = 0;
        if (size)
            first = data;
        return first;
    }

    Entry* end()
    {
        Entry* last = 0;
        if (size)
            last = data + size;
        return last;
    }
};

struct MatchCapture
{
    const uint8_t* type;
    Actor*** actor;
};

int FUN_140e89b30(EntryArray& entries, const MatchCapture& capture)
{
    for (Entry& entry : entries)
    {
        if (entry.subject->GetType() == *capture.type)
            FUN_140e6ee50(entry.owner, **capture.actor, entry, entry.unk18);
    }
    return 1;
}
}   // namespace f4m_140e89b30

// @f4 0x140e89bc0
namespace f4m_140e89bc0 {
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

uint32_t FUN_1401ab2c0(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140e89bc0(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_1401ab2c0(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e89bc0

// @f4 0x140e89c30
namespace f4m_140e89c30 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140e89c30 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140e89c30* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140e89c30* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140e89c30 {
    explicit ReadLockGuard140e89c30(ReadWriteLock140e89c30* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140e89c30() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140e89c30* lock;
};

struct Collection140e89c30 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140e89c30 lock;  // 78

    void FUN_140e89c30(void* argument);
};
// Work on the items with `argument`.
void FUN_140e89bc0(void* items, void* argument) throw();

// Run FUN_140e89bc0 on the items under the read lock.
void Collection140e89c30::FUN_140e89c30(void* argument)
{
    ReadLockGuard140e89c30 guard(&lock);
    FUN_140e89bc0(items, argument);
}
}   // namespace f4m_140e89c30

// @f4 0x140e89cd0
namespace f4m_140e89cd0 {
class Item;

class Visitor
{
public:
    virtual uint32_t unknown000(Item* item);
};

class ItemArray
{
public:
    uint32_t FUN_140e89cd0(Visitor* visitor);

    Item** data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_140e89cd0(Visitor* visitor)
{
    uint32_t result = 1;
    Item** begin = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (Item** element = begin; element != end; ++element)
    {
        result = visitor->unknown000(*element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e89cd0

// @f4 0x140e89df0
namespace f4m_140e89df0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm {
public:
    uint8_t pad00[0x14];
    uint32_t formID;  // src: modding community (TESForm, +0x14)
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {

    TESForm* object;
    void* stacks;
};

namespace InventoryUserUIUtils {
// Compares items for the item card.  src: modding community (Buffout 4 PDB)
class ItemChangeComparator {
public:
    // InventoryUserUIUtils::ItemChangeComparator::SetItemInfoHelper  // src: modding community (Buffout 4 PDB)
    static void FUN_140af0a00(BGSInventoryItem& item, uint32_t stackIndex, float& value, int32_t& count);
};
}

// The ammo value and count shown on the item card.  src: reasoned
extern float DAT_145a66b78;
extern int32_t DAT_145a66b84;

// Puts the ammo item's information on the item card.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
struct SetAmmoItemInfoFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (item.object == ammo) {
            InventoryUserUIUtils::ItemChangeComparator::FUN_140af0a00(item, 0, DAT_145a66b78, DAT_145a66b84);
            result = BSContainer::kStop;
        }
        return result;
    }

    TESForm* ammo;
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<SetAmmoItemInfoFunctor>(SetAmmoItemInfoFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140e89df0

// @f4 0x140e89e90
namespace f4m_140e89e90 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140e89e90 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140e89e90* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140e89e90* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140e89e90 {
    explicit ReadLockGuard140e89e90(ReadWriteLock140e89e90* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140e89e90() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140e89e90* lock;
};

struct Collection140e89e90 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140e89e90 lock;  // 78

    void FUN_140e89e90(void* argument);
};
// Work on the items with `argument`.
void FUN_140e89df0(void* items, void* argument) throw();

// Run FUN_140e89df0 on the items under the read lock.
void Collection140e89e90::FUN_140e89e90(void* argument)
{
    ReadLockGuard140e89e90 guard(&lock);
    FUN_140e89df0(items, argument);
}
}   // namespace f4m_140e89e90

// @f4 0x140e89fc0
namespace f4m_140e89fc0 {
// FUN_140e89fc0: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to FUN_140e89ee0, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_140e89fc0 {
public:
    virtual ~Result_140e89fc0();

    volatile long refCount;  // 08
};

void FUN_140e89ee0(Result_140e89fc0* a_result, void* a_arg);

class Object_140e89fc0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_140e89fc0** a_result);  // 20

    void FUN_140e89fc0(void* a_arg);
};

void Object_140e89fc0::FUN_140e89fc0(void* a_arg)
{
    Result_140e89fc0* result = 0;
    if (Unk04(&result)) {
        FUN_140e89ee0(result, a_arg);
    }
    Result_140e89fc0* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_140e89fc0
