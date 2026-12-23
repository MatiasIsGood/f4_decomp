// src/f4staging/f4blk_140690000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x140691190
namespace f4m_140691190 {
struct BGSHeadPart;  // BGSHeadPart
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
struct BGSHeadPartPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(BGSHeadPartPtrArrayScrap& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array);
        FUN_141b10f40(array, allocator, array.capacity, needed, sizeof(BGSHeadPart*));
    }
}
}   // namespace f4m_140691190

// @f4 0x140691340
namespace f4m_140691340 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_1406911d0(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_140691340(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_1406911d0(range, items, low, high);
        if (split != 0) {
            FUN_140691340(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140691340

// @f4 0x1406913d0
namespace f4m_1406913d0 {
extern void FUN_14068e6f0(void*);

class NiNode : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    void Release() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arRhs) {
        return (*this = arRhs.m_pObject);
    }

    T* m_pObject;
};

namespace BSModelDB {
    struct DBTraits {
    };
}

namespace BSResource {
    struct EntryBase {
        uint8_t pad00[0x20];
    };

    struct EntryDBBaseUtil {
        enum RequestAction {
            eNone = 0,
            eCreate = 1
        };

        static RequestAction DemandUserCreateAction(EntryBase* apEntry);
        static void PostDemandEntryAction(EntryBase* apEntry);
    };

    template <class T>
    class EntryDB {
    };

    template <class TTraits, class TDB>
    struct EntryDBTraits {
        struct CArgs {
        };
    };

    template <class TData, class TCArgs>
    class Entry : public EntryBase {
    public:
        TData data;
    };

    template <class TEntry, class TDB>
    class RHandleType {
    public:
        TEntry* pEntry;
    };
}

struct CreateHeadNodeLambda {
    uint8_t pad00[0x08];
    NiPointer<NiNode>* pHeadNode;
    uint8_t pad10[0x08];
    void* pBuildLambda;

    void operator()(NiPointer<NiNode>& arData) const {
        FUN_14068e6f0(pBuildLambda);
        arData = *pHeadNode;
    }
};

// src: PC_PDB_2019 0x1406913d0
bool FUN_1406913d0(
    BSResource::EntryDB<BSModelDB::DBTraits>*,
    const BSResource::RHandleType<
        BSResource::Entry<
            NiPointer<NiNode>,
            BSResource::EntryDBTraits<
                BSModelDB::DBTraits,
                BSResource::EntryDB<BSModelDB::DBTraits>
            >::CArgs
        >,
        BSResource::EntryDB<BSModelDB::DBTraits>
    >& arHandle,
    const CreateHeadNodeLambda& arCreate)
{
    bool bResult = false;
    if (arHandle.pEntry) {
        if (BSResource::EntryDBBaseUtil::DemandUserCreateAction(arHandle.pEntry) == BSResource::EntryDBBaseUtil::eCreate) {
            NiPointer<NiNode> spData;
            arCreate(spData);
            arHandle.pEntry->data = spData;
            BSResource::EntryDBBaseUtil::PostDemandEntryAction(arHandle.pEntry);
            bResult = true;
            spData.Release();
        }
    }
    return bResult;
}
}   // namespace f4m_1406913d0

// @f4 0x140691490
namespace f4m_140691490 {
class Node;

extern "C" void FUN_14068c670(void* object, Node* element);

class NodeArray
{
public:
    uint32_t FUN_140691490(NodeArray* target);

    Node** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t NodeArray::FUN_140691490(NodeArray* target)
{
    Node** current = count == 0 ? 0 : items;
    Node** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
        FUN_14068c670(*(void**)target, *current);
    return 1;
}
}   // namespace f4m_140691490

// @f4 0x1406914f0
namespace f4m_1406914f0 {
struct Sink_1406914f0
{
    void FUN_1406921f0(void* args) throw();
};

struct Args_1406914f0
{
    void* a;
    void* b;
    void* c;
};

void* FUN_140da4320(void* object) throw();

class Object_1406914f0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual Sink_1406914f0* GetSink();
};

struct List_1406914f0
{
    void** data;            // 0x00
    uint32_t capacity;      // 0x08
    uint32_t pad0c;
    uint32_t size;          // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

struct Owner_1406914f0
{
    int FUN_1406914f0(Object_1406914f0** context);

    List_1406914f0 list;
};

int Owner_1406914f0::FUN_1406914f0(Object_1406914f0** context)
{
    void** it = list.begin();
    void** last = list.end();
    for (; it != last; ++it)
    {
        Object_1406914f0* object = *context;
        void* item = *it;
        void* source = FUN_140da4320(object);
        Sink_1406914f0* sink = object->GetSink();
        if (source && sink)
        {
            Args_1406914f0 args = { source, sink, item };
            sink->FUN_1406921f0(&args);
        }
    }
    return 1;
}
}   // namespace f4m_1406914f0

// @f4 0x1406915a0
namespace f4m_1406915a0 {
void FUN_1405b52e0(void* a, void* b, void* c, void* d, bool e);

struct PtrArray_1406915a0 {
    void** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

struct Ctx_1406915a0 {
    void* obj;
};

int FUN_1406915a0(PtrArray_1406915a0* arr, Ctx_1406915a0* ctx)
{
    void** it = arr->begin();
    void** last = arr->end();
    for (; it != last; ++it)
        FUN_1405b52e0(ctx->obj, *it, 0, 0, false);
    return 1;
}
}   // namespace f4m_1406915a0

// @f4 0x140691610
namespace f4m_140691610 {
struct ItemForm;
struct InstanceData;
struct OutputCollection;

struct ObjectInstance
{
    ItemForm* form;
    InstanceData* data;
};

struct CollectionEntry
{
    const void* dispatch;
    uint64_t state;
    ObjectInstance instance;
};

struct EntryArray
{
    CollectionEntry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    CollectionEntry** GetIterator(uint32_t offset, uint32_t size) const
    {
        CollectionEntry** iterator = nullptr;
        if (size)
            iterator = entries + offset;
        return iterator;
    }
};

struct EntryWriter
{
    OutputCollection** output;
    uint32_t* index;
};

void FUN_14067f4e0(OutputCollection* output, uint32_t index, const ObjectInstance* instance);

uint32_t FUN_140691610(const EntryArray* array, const EntryWriter& writer)
{
    const uint32_t count = array->count;
    CollectionEntry** entry = array->GetIterator(0, count);
    CollectionEntry** end = array->GetIterator(count, count);
    for (; entry != end; ++entry)
    {
        FUN_14067f4e0(*writer.output, *writer.index, &(*entry)->instance);
        ++*writer.index;
    }
    return 1;
}
}   // namespace f4m_140691610

// @f4 0x140691680
namespace f4m_140691680 {
struct Item;
struct Context;

uint32_t FUN_1406903a0(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140691680(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_1406903a0(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140691680

// @f4 0x140691700
namespace f4m_140691700 {
struct Item;
struct Context;

uint32_t FUN_1406905e0(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140691700(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_1406905e0(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140691700

// @f4 0x140691780
namespace f4m_140691780 {
class Item;

class ItemVisitor
{
public:
    uint32_t FUN_1406907f0(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t FUN_140691780(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_140691780(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->FUN_1406907f0(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140691780

// @f4 0x1406917f0
namespace f4m_1406917f0 {
void FUN_1405b5560(void* context, void* item, int flag);

struct ItemList_1406917f0
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }

    int FUN_1406917f0(void** context);
};

int ItemList_1406917f0::FUN_1406917f0(void** context)
{
    void** it = begin();
    void** last = end();
    for (; it != last; ++it)
        FUN_1405b5560(*context, *it, 0);
    return 1;
}
}   // namespace f4m_1406917f0

// @f4 0x140691850
namespace f4m_140691850 {
class Entry;

extern "C" void FUN_14068bfc0(void* owner, Entry* entry, void* second, void* third);

class EntryArray
{
public:
    uint8_t unknown000[0x8];
    Entry** entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

class Source
{
public:
    void* first;
    void* second;
    void* third;
};

uint32_t FUN_140691850(EntryArray* array, Source* source)
{
    Entry** begin = array->count == 0 ? 0 : array->entries;
    Entry** end = array->count == 0 ? 0 : array->entries + array->count;
    for (Entry** element = begin; element != end; ++element)
    {
        FUN_14068bfc0(source->first, *element, source->second, source->third);
    }
    return 1;
}
}   // namespace f4m_140691850

// @f4 0x1406918c0
namespace f4m_1406918c0 {
extern "C" void FUN_14068b6e0(void* object, void* element, void* data, uint8_t flag);

class Source
{
public:
    void* unknown000;
    void* data;
    uint8_t flag;
};

class Collection
{
public:
    uint32_t FUN_1406918c0(Source& source);

    uint8_t unknown000[0x8];
    void** items;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t Collection::FUN_1406918c0(Source& source)
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
        FUN_14068b6e0(source.unknown000, *element, source.data, source.flag);
    return 1;
}
}   // namespace f4m_1406918c0

// @f4 0x140691930
namespace f4m_140691930 {
struct Item;
struct Context;

uint32_t FUN_14068f1b0(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140691930(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_14068f1b0(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140691930

// @f4 0x1406919a0
namespace f4m_1406919a0 {
struct Item;
struct Context;

uint32_t FUN_14068fc10(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_1406919a0(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_14068fc10(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1406919a0

// @f4 0x140691a20
namespace f4m_140691a20 {
struct Child_140691a20 {
    virtual void Reserved00();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved10();
    virtual void* GetNode();
    char pad[0x138];
    void* target;       // 0x140
};

struct Parent_140691a20 {
    char pad[0x128];
    Child_140691a20** children;     // 0x128
    uint16_t pad130;
    uint16_t childCount;            // 0x132

    int FUN_140691a20(void*** context);
};

void FUN_1405b1850(void* a, void* b);

int Parent_140691a20::FUN_140691a20(void*** context)
{
    uint32_t i = 0;
    bool done = false;
    while (!done) {
        if (i >= childCount) {
            done = true;
        } else {
            Child_140691a20* child = children[i];
            if (child && child->GetNode() && child->target)
                FUN_1405b1850(**context, child->target);
            ++i;
        }
    }
    return 1;
}
}   // namespace f4m_140691a20

// @f4 0x140691aa0
namespace f4m_140691aa0 {
class Item;

extern "C" void FUN_14068c670(Item* first, Item* second);

class Container
{
public:
    void FUN_140691aa0(Item* const& source);

    uint8_t unknown000[0x78];
    Item** elements;
    uint8_t unknown080[0x8];
    uint32_t count;
};

void Container::FUN_140691aa0(Item* const& source)
{
    Item** current = count == 0 ? 0 : elements;
    Item** end = count == 0 ? 0 : elements + count;
    for (; current != end; ++current)
        FUN_14068c670(source, *current);
}
}   // namespace f4m_140691aa0

// @f4 0x140691b10
namespace f4m_140691b10 {
struct Target;
struct Source;

void FUN_1405b52e0(Source* source, Target* target, void* context, uint32_t flags, bool force) throw();

struct TargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    Target** begin() throw()
    {
        Target** result = 0;
        if (size) {
            result = static_cast<Target**>(data);
        }
        return result;
    }
    Target** end() throw()
    {
        Target** result = 0;
        if (size) {
            result = static_cast<Target**>(data) + size;
        }
        return result;
    }
};

struct Broadcaster {
    void FUN_140691b10(Source** source) throw();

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
    TargetArray targets;
};

// Applies the source to every target in the list.
void Broadcaster::FUN_140691b10(Source** source) throw()
{
    Target** target = targets.begin();
    Target** last = targets.end();
    for (; target != last; ++target) {
        FUN_1405b52e0(*source, *target, 0, 0, false);
    }
}
}   // namespace f4m_140691b10

// @f4 0x140691b80
namespace f4m_140691b80 {
struct EntryGroup;
struct EntryOwner;

struct EntryArray
{
    EntryGroup** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    struct Iterator
    {
        EntryGroup** entry;
    };

    Iterator Begin() const
    {
        Iterator result = {0};
        if (count)
            result.entry = entries;
        return result;
    }

    Iterator End() const
    {
        Iterator result = {0};
        if (count)
            result.entry = entries + count;
        return result;
    }
};

struct EntryGroup
{
    void* dispatch;
    uint64_t groupData08;
    uint64_t groupData10;
    uint64_t groupData18;
    uint64_t groupData20;
    uint64_t groupData28;
    uint64_t groupData30;
    uint64_t groupData38;
    uint64_t groupData40;
    uint64_t groupData48;
    uint64_t groupData50;
    uint64_t groupData58;
    uint64_t groupData60;
    uint64_t groupData68;
    uint64_t groupData70;
    EntryArray children;
};

struct RemovalContext
{
    EntryOwner* owner;
};

void FUN_1405b5560(EntryOwner* owner, EntryGroup* entry, bool includeChildren);

void FUN_140691b80(const EntryGroup& group, const RemovalContext& context)
{
    EntryArray::Iterator current = group.children.Begin();
    EntryArray::Iterator end = group.children.End();

    for (; current.entry != end.entry; ++current.entry)
        FUN_1405b5560(context.owner, *current.entry, false);
}
}   // namespace f4m_140691b80

// @f4 0x140691c20
namespace f4m_140691c20 {
enum ENUM_FORM_ID {}; enum SEX {};
namespace BSContainer {enum ForEachResult {Stop,Continue};}
 class TESRace; class BGSTextureSet;
class TESNPC {public:SEX GetSex();TESRace* Race()const{return *reinterpret_cast<TESRace*const*>(reinterpret_cast<const char*>(this)+440);}};
class BGSHeadPart:public TESForm {
public:enum HeadPartType {};
 HeadPartType Type()const{return *reinterpret_cast<const HeadPartType*>(reinterpret_cast<const char*>(this)+116);}
 BGSTextureSet* Texture()const{return *reinterpret_cast<BGSTextureSet*const*>(reinterpret_cast<const char*>(this)+144);}
 bool GetIsValidForRace(TESRace*)const;
 bool ClearFlag(unsigned bit)const {
  // src: PC_PDB_2019 cFlags112; L0521 measured byte-truncated test.
  unsigned flags=*reinterpret_cast<const signed char*>(reinterpret_cast<const char*>(this)+112);
  unsigned char enabled=static_cast<unsigned char>(~(flags>>bit));
  return (enabled&1)!=0;
 }
 bool AllowsSex(SEX sex)const {
  bool enabled=false;
  if(sex==0)enabled=ClearFlag(2);else enabled=ClearFlag(1);
  return enabled;
 }};
template<class T>class BSTArrayConstIterator {const T* item;public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T*p):item(p){}const T& operator*()const{return *item;}bool operator!=(const T*end)const{return item!=end;}BSTArrayConstIterator& operator++(){++item;return *this;}};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}const T*end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}};
class HeadPartMatch {public:TESNPC* npc;BGSHeadPart*const& reference;BGSHeadPart*& found;
 BSContainer::ForEachResult operator()(TESForm* form)const{
  BGSHeadPart*part=static_cast<BGSHeadPart*>(form);
  if(!part)return BSContainer::Continue;
  if(part->Type()==2&&part->GetIsValidForRace(npc->Race())&&part->AllowsSex(npc->GetSex())&&part->Texture()==reference->Texture())found=part;
  return static_cast<BSContainer::ForEachResult>(found==0);
 }
};
class TESDataHandler {public:
 const BSTArray<TESForm*>& Forms(ENUM_FORM_ID type)const{return reinterpret_cast<const BSTArray<TESForm*>*>(reinterpret_cast<const char*>(this)+104)[type];}
 template<class F>void ForEachFormOfType(ENUM_FORM_ID,const F&);
};
// src: PC_PDB_2019 0x140691c20
// lambda_aa13ca36f8b140f2a04217d8eb9593e1, readable capture equivalent HeadPartMatch.
template<>void TESDataHandler::ForEachFormOfType<HeadPartMatch>(ENUM_FORM_ID type,const HeadPartMatch&functor){
 auto callback=[&functor](TESForm*form)->BSContainer::ForEachResult {
  BGSHeadPart*part=static_cast<BGSHeadPart*>(form);
  BSContainer::ForEachResult result=BSContainer::Continue;
  if(part){
   if(part->Type()==2&&part->GetIsValidForRace(functor.npc->Race())&&part->AllowsSex(functor.npc->GetSex())&&part->Texture()==functor.reference->Texture())functor.found=part;
   result=static_cast<BSContainer::ForEachResult>(functor.found==0);
  }
  return result;
 };
 const BSTArray<TESForm*>& forms=Forms(type);BSTArrayConstIterator<TESForm*> current=forms.begin();TESForm*const*finish=forms.end();
 for(;current!=finish;++current){if(callback(*current)==BSContainer::Stop)break;}
}
}   // namespace f4m_140691c20

// @f4 0x140691d00
namespace f4m_140691d00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x2d0];
    void* m2d0;
    uint8_t pad2d8[0x10];
    unsigned char m2e8;
};

struct Object2
{
    Object4* m0;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct Object5
{
    void* m0;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c496c8[];
extern unsigned char DAT_142c49db8[];
unsigned char FUN_1405c0110(Object*, void*);
void* FUN_1405c0230(Object*);
int FUN_1405c02e0(Object*);
int FUN_141b10d80(void*, void*, int, int);

void FUN_140691d00(Object* t, Object2* apArg1)
{
    StackObj20 tmp;
    void* value = t->m2d0;
    int value2 = t->m2e8;
    unsigned char result = FUN_1405c0110(t, apArg1);
    void* value6 = value;
    int value7 = value2;
    if (result != 0)
    {
        void* result2 = FUN_1405c0230(t);
        int result3 = FUN_1405c02e0(t);
        value6 = result2;
        value7 = result3;
    }
    Object3* value17 = (Object3*)value6;
    if (value7 != 0)
    {
        Object3* cur = (Object3*)value6;
        unsigned __int64 cur2 = (unsigned int)value7;
        unsigned int result4;
        Object4* value10;
        void* value11;
        do
        {
            value10 = apArg1->m0;
            value11 = cur->m0;
            int value12 = apArg1->m0->m10;
            void* value13 = &apArg1->m0->m18;
            tmp.m0 = DAT_142c49db8;
            tmp.m8 = value10;
            result4 = FUN_141b10d80(value13, &tmp, value12, 8);
            tmp.m0 = DAT_142c496c8;
            if (result4 != -1)
            {
                unsigned int index = result4;
                void* data = value10->m8;
                void** slot = (void**)data + index;
                if (slot)
                {
                    *slot = value11;
                }
            }
            cur = (Object3*)((uint8_t*)cur + 0x8);
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
        value17 = cur;
    }
}
}   // namespace f4m_140691d00

// @f4 0x140691de0
namespace f4m_140691de0 {
struct Source_140691de0 {
    uint64_t first;
    uint64_t second;
};

struct Entry_140691de0 {
    uint64_t value;
};

struct Owner_140691de0 {
    uint8_t unk00[0x2d0];
    Entry_140691de0* entries;
    uint8_t unk2d8[0x10];
    uint8_t count;
};

bool FUN_1405c0110(Owner_140691de0* owner);
Entry_140691de0* FUN_1405c0230(Owner_140691de0* owner);
uint32_t FUN_1405c02e0(Owner_140691de0* owner);
void FUN_14068bbc0(uint64_t first, uint64_t second, uint64_t value);

void FUN_140691de0(Owner_140691de0* owner, Source_140691de0* source)
{
    Entry_140691de0* entries = owner->entries;
    uint32_t count = owner->count;

    if (FUN_1405c0110(owner)) {
        entries = FUN_1405c0230(owner);
        count = FUN_1405c02e0(owner);
    }

    for (uint32_t i = 0; i < count; ++i)
        FUN_14068bbc0(source->first, source->second, entries[i].value);
}
}   // namespace f4m_140691de0

// @f4 0x140691e60
namespace f4m_140691e60 {
struct SkinNode;
struct SkinRoot;
struct SkinHolder;

struct NodeVisitorArgs {
    void** target;
    void* extra;
};

struct MorphEntry {
    BSFixedString key;   // 0x00
    void* value;         // 0x08
    MorphEntry* next;    // 0x10
};

struct SkinChild {
    char pad[1];
};

struct SkinNode {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual SkinNode* GetSkinNode();
    void* pad8;
    BSFixedString name;
    char pad18[0x110];
    SkinChild** children;
    unsigned short pad130;
    unsigned short childCount;
};

struct SkinProvider {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual SkinNode* GetSkinNode();
};

struct ForEachFunctor {
    void* target;
    void* extra;
    SkinProvider** provider;
};

struct EntryVisitor {
    MorphEntry* entry;
    void** target;
    void* extra;
};

extern const char DAT_142cebb30[];
int BSsprintf(char* buffer, size_t size, const char* format, ...);
const char* FUN_141b41fe0(BSFixedString* str);
void FUN_140692930(SkinNode* node, NodeVisitorArgs* args);
int FUN_1406929f0(SkinChild* child, EntryVisitor* visitor);

class MorphTable {
public:
    unsigned int pad0;
    unsigned int capacity;
    char pad8[0x18];
    MorphEntry* entries;

    // src: PC_PDB_2019 0x140691e60
    void ForEachImpl(const ForEachFunctor& functor) const;
};

struct MorphIterator {
    MorphIterator(MorphEntry* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
    {
        if (apData) {
            pEntry = apData;
            pEnd = apData + auiCapacity;
            while (!Done())
                ++pEntry;
        }
    }
    MorphIterator(MorphEntry* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
    bool Done() const { return pEntry >= pEnd || pEntry->next; }
    MorphIterator& operator++()
    {
        do {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->next);
        return *this;
    }
    bool operator!=(const MorphIterator& aRhs) const { return pEntry != aRhs.pEntry; }

    MorphEntry* pEntry;
    MorphEntry* pEnd;
};

// src: PC_PDB_2019 0x140691e60
void MorphTable::ForEachImpl(const ForEachFunctor& functor) const
{
    MorphIterator it(entries, capacity);
    MorphIterator itEnd(entries ? entries + capacity : 0);
    for (; it != itEnd; ++it) {
        MorphEntry* first = it.pEntry;
        void* target;
        EntryVisitor visitor;
        visitor.entry = first;
        SkinProvider* provider = *functor.provider;
        target = functor.target;
        visitor.target = &target;
        visitor.extra = functor.extra;
        if (provider) {
            SkinNode* node = provider->GetSkinNode();
            if (node) {
                int done;
                MorphEntry* current = visitor.entry;
                char buffer[256];
                bool match = node->name.pData == current->key.pData;
                if (!match) {
                    BSsprintf(buffer, sizeof(buffer), DAT_142cebb30, FUN_141b41fe0(&current->key));
                    match = _stricmp(FUN_141b41fe0(&node->name), buffer) == 0;
                }
                if (match) {
                    NodeVisitorArgs args;
                    args.target = visitor.target;
                    args.extra = visitor.extra;
                    FUN_140692930(node, &args);
                    done = 1;
                } else {
                    done = 0;
                }
                unsigned int count = node->childCount;
                for (unsigned int i = 0; i < count && done != 1; ++i) {
                    SkinChild* child = node->children[i];
                    if (child)
                        done = FUN_1406929f0(child, &visitor);
                }
            }
        }
    }
}
}   // namespace f4m_140691e60
