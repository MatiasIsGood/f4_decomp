// src/f4staging/f4blk_140220000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x140228490
namespace f4m_140228490 {
namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}
using BSContainer::ForEachResult;
using BSContainer::kContinue;
using BSContainer::kStop;

class BGSLocationRefType;
class BGSKeyword;
class TESFaction;
class BGSMusicType;
class BGSEncounterZone;
struct UniqueNPCData;
struct OverrideData;

template<int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned iBits;
};
template<class T, class Handle>
class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class TESObjectREFR : public TESForm {
public:
    RefHandle GetHandle();
};

struct UnloadedRefData {
    UnloadedRefData() : iRefID(0), iParentSpaceID(0), uiCellKey(0x7fff7fff) {}
    unsigned iRefID;
    unsigned iParentSpaceID;
    unsigned uiCellKey;
};
struct SpecialRefData {
    SpecialRefData() : pType(0) {}
    BGSLocationRefType* pType;
    UnloadedRefData RefData;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};
template<class T, class U> struct BSTTuple;

class BSFixedStringCS {
public:
    BSStringPool::Entry* pData;
};
class BGSLocalizedString {
public:
    BSFixedStringCS StringData;
};
class TESFullName : public BaseFormComponent {
public:
    BGSLocalizedString strFullName;
};
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    BGSKeyword** pKeywordsA;
    unsigned uiNumKeywords;
};
class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm {
public:
    BGSLocation* pParentLoc;
    TESFaction* pUnreportedCrimeFaction;
    BGSMusicType* pMusicType;
    BGSEncounterZone* pZone;
    RefHandle hWorldLocMarker;
    float fWorldLocRadius;
    float fActorFadeMult;
    RefHandle hHorseLocMarker;
    BSTArray<SpecialRefData> SpecialRefsA;
    BSTArray<UniqueNPCData> UniqueNPCsA;
    OverrideData* pOverrideData;
    BSTArray<unsigned> NewUnloadedRefsA;
    BSTArray<BSTTuple<BGSLocationRefType*, unsigned> > NewSpecialRefsA;

    template<class Visitor> ForEachResult ForEachSpecialRef(Visitor& aVisitor) const;
};

extern BGSLocationRefType* DAT_1459dd7b8;
extern TESForm* FUN_140152c90(unsigned id);

struct WorkshopVisitor {
    RefHandle& result;

    ForEachResult operator()(const SpecialRefData& ref) const {
        ForEachResult visitResult = kContinue;
        if (DAT_1459dd7b8 && ref.pType == DAT_1459dd7b8) {
            TESForm* form = FUN_140152c90(ref.RefData.iRefID);
            if (form && form->cFormType == 0x40)
                result = static_cast<TESObjectREFR*>(form)->GetHandle();
            visitResult = kStop;
        }
        return visitResult;
    }
};

struct NewSpecialRefVisitor {
    SpecialRefData& tempdata;
    ForEachResult& eres;
    WorkshopVisitor& aVisitor;
};
extern void FUN_140222380(const BSTArray<BSTTuple<BGSLocationRefType*, unsigned> >* refs, NewSpecialRefVisitor& visitor);

// src: PC_PDB_2019 0x140228490
template<> ForEachResult BGSLocation::ForEachSpecialRef(WorkshopVisitor& aVisitor) const
{
    ForEachResult eres = kContinue;
    const unsigned count = SpecialRefsA.size;
    for (unsigned i = 0; i < count && eres == kContinue; ++i)
        eres = aVisitor(SpecialRefsA[i]);

    if (eres == kContinue) {
        SpecialRefData tempdata;
        NewSpecialRefVisitor visitor = { tempdata, eres, aVisitor };
        FUN_140222380(&NewSpecialRefsA, visitor);
    }
    return eres;
}
}   // namespace f4m_140228490

// @f4 0x140228590
namespace f4m_140228590 {
class TESBoundObject;
class TBO_InstanceData;
class BGSKeyword;

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
    T* operator->() const { return ptr; }
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        unsigned int uiCount;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;

    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const;
};

// Capture names inferred from their use in the workshop inventory visitor.
struct WorkshopKeywordCounts {
    BGSKeywordForm*& keywordForm;
    const BGSKeyword*& firstKeyword;
    unsigned int& firstCount;
    const BGSKeyword*& secondKeyword;
    unsigned int& secondCount;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) const
    {
        if (keywordForm->HasKeyword(firstKeyword, stack.spExtra->GetInstanceData()))
            firstCount += stack.uiCount;
        else if (keywordForm->HasKeyword(secondKeyword, stack.spExtra->GetInstanceData()))
            secondCount += stack.uiCount;
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140228590
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<WorkshopKeywordCounts>(const WorkshopKeywordCounts& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    const Stack* stack = spStackData.ptr;
    while (result == BSContainer::kContinue && stack) {
        result = arFunctor(*stack);
        stack = stack->spNextStack.ptr;
    }
    return result;
}
}   // namespace f4m_140228590

// @f4 0x140228640
#pragma push_macro("F4_LINKED_CHILD_VISIT_TYPES")
namespace f4m_140228640 {
#ifndef F4_LINKED_CHILD_VISIT_TYPES
#define F4_LINKED_CHILD_VISIT_TYPES
struct TESFileArray;
struct TESObjectCELL;
struct TESBoundObject;
struct LoadedReferenceData;
struct BGSInventoryList;
struct ExtraDataList;
struct BGSKeyword;

struct FormHeader {
    const void* dispatch;
    TESFileArray* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t inGameFlags;
    uint8_t type;
};

struct HandleRefObject {
    const void* dispatch;
    uint32_t refCount;
};

struct SinkArrayStorage {
    void** data;
    uint32_t capacity;
};

struct SinkArray {
    SinkArrayStorage storage;
    uint32_t size;
};

struct EventSourceLayout {
    uint32_t lockOwner;
    uint32_t lockCount;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    int8_t notifying;
};

struct __declspec(align(16)) ReferencePoint {
    float x;
    float y;
    float z;
};

struct ReferenceTransform {
    ReferencePoint angle;
    ReferencePoint location;
    TESBoundObject* objectReference;
};

struct TESObjectREFR {
    FormHeader form;
    HandleRefObject handle;
    const void* inactiveGraphSink;
    const void* animationGraphSink;
    const void* inventoryEventSink;
    const void* animationGraphManager;
    const void* keywordForm;
    const void* actorValueOwner;
    EventSourceLayout actorValueEvents;
    TESObjectCELL* parentCell;
    ReferenceTransform transform;
    LoadedReferenceData* loadedData;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;
    uint16_t scale;
    int8_t modelState;
    bool predestroyed;
};

struct LinkedChildVisit {
    void* context;
    const uint32_t* depth;
};

#endif

extern BGSKeyword* DAT_1458df790;
void FUN_140226040(ExtraDataList* list, const LinkedChildVisit& visit, BGSKeyword* keyword);

extern "C" void FUN_140228640(TESObjectREFR* reference, void* context, uint32_t depth)
{
    if (reference && DAT_1458df790) {
        LinkedChildVisit visit = { context, &depth };
        FUN_140226040(reference->extraList, visit, DAT_1458df790);
    }
}
}   // namespace f4m_140228640
#pragma pop_macro("F4_LINKED_CHILD_VISIT_TYPES")

// @f4 0x140228680
#pragma push_macro("F4_LINKED_CHILD_VISIT_TYPES")
namespace f4m_140228680 {
#ifndef F4_LINKED_CHILD_VISIT_TYPES
#define F4_LINKED_CHILD_VISIT_TYPES
struct TESFileArray;
struct TESObjectCELL;
struct TESBoundObject;
struct LoadedReferenceData;
struct BGSInventoryList;
struct ExtraDataList;
struct BGSKeyword;

struct FormHeader {
    const void* dispatch;
    TESFileArray* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t inGameFlags;
    uint8_t type;
};

struct HandleRefObject {
    const void* dispatch;
    uint32_t refCount;
};

struct SinkArrayStorage {
    void** data;
    uint32_t capacity;
};

struct SinkArray {
    SinkArrayStorage storage;
    uint32_t size;
};

struct EventSourceLayout {
    uint32_t lockOwner;
    uint32_t lockCount;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    int8_t notifying;
};

struct __declspec(align(16)) ReferencePoint {
    float x;
    float y;
    float z;
};

struct ReferenceTransform {
    ReferencePoint angle;
    ReferencePoint location;
    TESBoundObject* objectReference;
};

struct TESObjectREFR {
    FormHeader form;
    HandleRefObject handle;
    const void* inactiveGraphSink;
    const void* animationGraphSink;
    const void* inventoryEventSink;
    const void* animationGraphManager;
    const void* keywordForm;
    const void* actorValueOwner;
    EventSourceLayout actorValueEvents;
    TESObjectCELL* parentCell;
    ReferenceTransform transform;
    LoadedReferenceData* loadedData;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;
    uint16_t scale;
    int8_t modelState;
    bool predestroyed;
};

struct LinkedChildVisit {
    void* context;
    const uint32_t* depth;
};

#endif

extern BGSKeyword* DAT_1458df790;
void FUN_140225ea0(ExtraDataList* list, const LinkedChildVisit& visit, BGSKeyword* keyword);

extern "C" void FUN_140228680(TESObjectREFR* reference, void* context, uint32_t depth)
{
    if (reference && DAT_1458df790) {
        LinkedChildVisit visit = { context, &depth };
        FUN_140225ea0(reference->extraList, visit, DAT_1458df790);
    }
}
}   // namespace f4m_140228680
#pragma pop_macro("F4_LINKED_CHILD_VISIT_TYPES")

// @f4 0x1402286c0
namespace f4m_1402286c0 {
extern void* DAT_1458df790;

void FUN_140225dd0(void* owner, void* request, void* key);

// Stand-in layout: only the pointer at 0x100 is used by this function.
struct RefObject
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
};

struct QueryRequest
{
    const void* item;
    const int* value;
};

void FUN_1402286c0(RefObject* object, const void* item, int value)
{
    if (!object)
        return;
    if (!DAT_1458df790)
        return;
    QueryRequest request;
    request.item = item;
    request.value = &value;
    FUN_140225dd0(object->unk100, &request, DAT_1458df790);
}
}   // namespace f4m_1402286c0

// @f4 0x140228700
namespace f4m_140228700 {
extern void* DAT_1458df790;
void FUN_1402261e0(void* owner, void* request, void* key);

struct LocalRequestOwner
{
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    void* requestOwner;
};

struct LocalQueryRequest
{
    const void* item;
    const int* value;
};

void FUN_140228700(LocalRequestOwner* object, const void* item, int value)
{
    if (object == nullptr)
        return;
    if (DAT_1458df790 == nullptr)
        return;
    LocalQueryRequest request;
    request.item = item;
    request.value = &value;
    FUN_1402261e0(object->requestOwner, &request, DAT_1458df790);
}
}   // namespace f4m_140228700

// @f4 0x140228740
namespace f4m_140228740 {
struct DispatchContext
{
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    void* unk100;
};

struct ForwardedArguments
{
    void* value;
    uint32_t* count;

    ForwardedArguments(void* initialValue, uint32_t* initialCount) : value(initialValue), count(initialCount)
    {
    }
};

extern void* DAT_1458df790;
void FUN_140226520(void* context, const ForwardedArguments& arguments, void* shared, void* fourth);

void FUN_140228740(DispatchContext* context, void* value, uint32_t count, void* fourth)
{
    if (context == 0)
        return;

    void* shared = DAT_1458df790;
    if (shared == 0)
        return;

    FUN_140226520(context->unk100, ForwardedArguments(value, &count), shared, fourth);
}
}   // namespace f4m_140228740

// @f4 0x140228780
namespace f4m_140228780 {
// Private stand-in (Q5 debt): subject pointer behind a wide header.
struct PayloadHolder {
    char pad0000[0x100];
    void* payload;               // 0x100
};

extern void* DAT_1458df790;      // the current handler, process-wide

void FUN_140225d00(void* payload, void** args, void* handler);

// Forwards to the current handler when one is installed, passing the holder's
// subject and a two-slot argument pack.
void FUN_140228780(PayloadHolder* self, void* subject, unsigned int mode)
{
    if (self == NULL) {
        return;
    }

    void* handler = DAT_1458df790;
    if (handler != NULL) {
        void* args[2];
        args[0] = subject;
        args[1] = &mode;
        FUN_140225d00(self->payload, args, handler);
    }
}
}   // namespace f4m_140228780

// @f4 0x1402287c0
namespace f4m_1402287c0 {
// Private stand-in (Q5 debt): subject pointer behind a wide header.
struct PayloadHolder {
    char pad0000[0x100];
    void* payload;               // 0x100
};

extern void* DAT_1458df790;      // the current handler, process-wide

void FUN_140225c30(void* payload, void** args, void* handler);

// Forwards to the current handler when one is installed, passing the holder's
// subject and a two-slot argument pack.
void FUN_1402287c0(PayloadHolder* self, void* subject, unsigned int mode)
{
    if (self == NULL) {
        return;
    }

    void* handler = DAT_1458df790;
    if (handler != NULL) {
        void* args[2];
        args[0] = subject;
        args[1] = &mode;
        FUN_140225c30(self->payload, args, handler);
    }
}
}   // namespace f4m_1402287c0

// @f4 0x140228800
namespace f4m_140228800 {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool FUN_140228800(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_140228800

// @f4 0x140228870
namespace f4m_140228870 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_140228870(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140228870

// @f4 0x140228990
namespace f4m_140228990 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct ScatterTable
{
    uint32_t growth;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* sentinel;
};

bool FUN_140228990(const ScatterTable* table, HashEntry* entries, uint32_t hash, const uint32_t& key)
{
    HashEntry* found = 0;
    if (entries)
    {
        const size_t bucket = size_t(table->capacity - 1) & hash;
        HashEntry* entry = entries + bucket;
        if (entry && entry->next)
        {
            const uint32_t searchKey = key;
            do
            {
                if (entry->key == searchKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140228990

// @f4 0x140228aa0
namespace f4m_140228aa0 {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTEventSink<Workshop::BuildableAreaEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_BuildableAreaEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_BuildableAreaEvent* a, const BSTEventSinkWorkshop_BuildableAreaEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140228aa0(BSTEventSinkWorkshop_BuildableAreaEventPtrArray& array, BSTEventSinkWorkshop_BuildableAreaEvent*& key, BSTEventSinkWorkshop_BuildableAreaEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_BuildableAreaEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140228aa0

// @f4 0x140228b00
namespace f4m_140228b00 {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140228b00(BSTEventSinkWorkshop_BuildableAreaEventPtrArray& array, BSTEventSinkWorkshop_BuildableAreaEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_BuildableAreaEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140228b00

// @f4 0x140228b60
namespace f4m_140228b60 {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTEventSink<Workshop::ItemDestroyedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemDestroyedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemDestroyedEvent* a, const BSTEventSinkWorkshop_ItemDestroyedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140228b60(BSTEventSinkWorkshop_ItemDestroyedEventPtrArray& array, BSTEventSinkWorkshop_ItemDestroyedEvent*& key, BSTEventSinkWorkshop_ItemDestroyedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemDestroyedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140228b60

// @f4 0x140228bc0
namespace f4m_140228bc0 {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140228bc0(BSTEventSinkWorkshop_ItemDestroyedEventPtrArray& array, BSTEventSinkWorkshop_ItemDestroyedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemDestroyedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140228bc0

// @f4 0x140228c20
namespace f4m_140228c20 {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTEventSink<Workshop::ItemGrabbedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemGrabbedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemGrabbedEvent* a, const BSTEventSinkWorkshop_ItemGrabbedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140228c20(BSTEventSinkWorkshop_ItemGrabbedEventPtrArray& array, BSTEventSinkWorkshop_ItemGrabbedEvent*& key, BSTEventSinkWorkshop_ItemGrabbedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemGrabbedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140228c20

// @f4 0x140228c80
namespace f4m_140228c80 {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140228c80(BSTEventSinkWorkshop_ItemGrabbedEventPtrArray& array, BSTEventSinkWorkshop_ItemGrabbedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemGrabbedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140228c80

// @f4 0x140228ce0
namespace f4m_140228ce0 {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemMovedEvent>*, BSTEventSink<Workshop::ItemMovedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemMovedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemMovedEvent* a, const BSTEventSinkWorkshop_ItemMovedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140228ce0(BSTEventSinkWorkshop_ItemMovedEventPtrArray& array, BSTEventSinkWorkshop_ItemMovedEvent*& key, BSTEventSinkWorkshop_ItemMovedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemMovedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140228ce0

// @f4 0x140228d40
namespace f4m_140228d40 {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140228d40(BSTEventSinkWorkshop_ItemMovedEventPtrArray& array, BSTEventSinkWorkshop_ItemMovedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemMovedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140228d40

// @f4 0x140228da0
namespace f4m_140228da0 {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTEventSink<Workshop::ItemPlacedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemPlacedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemPlacedEvent* a, const BSTEventSinkWorkshop_ItemPlacedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140228da0(BSTEventSinkWorkshop_ItemPlacedEventPtrArray& array, BSTEventSinkWorkshop_ItemPlacedEvent*& key, BSTEventSinkWorkshop_ItemPlacedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemPlacedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140228da0

// @f4 0x140228e00
namespace f4m_140228e00 {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140228e00(BSTEventSinkWorkshop_ItemPlacedEventPtrArray& array, BSTEventSinkWorkshop_ItemPlacedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemPlacedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140228e00

// @f4 0x140228e60
namespace f4m_140228e60 {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTEventSink<Workshop::ItemRepairedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemRepairedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemRepairedEvent* a, const BSTEventSinkWorkshop_ItemRepairedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140228e60(BSTEventSinkWorkshop_ItemRepairedEventPtrArray& array, BSTEventSinkWorkshop_ItemRepairedEvent*& key, BSTEventSinkWorkshop_ItemRepairedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemRepairedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140228e60

// @f4 0x140228ec0
namespace f4m_140228ec0 {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140228ec0(BSTEventSinkWorkshop_ItemRepairedEventPtrArray& array, BSTEventSinkWorkshop_ItemRepairedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemRepairedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140228ec0

// @f4 0x140228f20
namespace f4m_140228f20 {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTEventSink<Workshop::ItemScrappedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemScrappedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemScrappedEvent* a, const BSTEventSinkWorkshop_ItemScrappedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140228f20(BSTEventSinkWorkshop_ItemScrappedEventPtrArray& array, BSTEventSinkWorkshop_ItemScrappedEvent*& key, BSTEventSinkWorkshop_ItemScrappedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemScrappedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140228f20

// @f4 0x140228f80
namespace f4m_140228f80 {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140228f80(BSTEventSinkWorkshop_ItemScrappedEventPtrArray& array, BSTEventSinkWorkshop_ItemScrappedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemScrappedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140228f80

// @f4 0x140228fe0
namespace f4m_140228fe0 {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PickRefUpdateEvent>*, BSTEventSink<PickRefUpdateEvent>*>: tells whether two items are the same.
struct BSTEventSinkPickRefUpdateEventEqualFunctor {
    bool operator()(const BSTEventSinkPickRefUpdateEvent* a, const BSTEventSinkPickRefUpdateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140228fe0(BSTEventSinkPickRefUpdateEventPtrArray& array, BSTEventSinkPickRefUpdateEvent*& key, BSTEventSinkPickRefUpdateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPickRefUpdateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140228fe0
