// src/f4staging/f4blk_1402f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x1402f4030
namespace f4m_1402f4030 {
// Visitor step: when the visited object shares its +0x10 field with the target, marks the search as found and
// passes the object to two handlers. Returns whether the search has found it.
// src: reasoned name unknown; kept as the placeholder.

struct VisitedObject1402f4030 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern void* DAT_145ac64f0;

void FUN_1403f6520(VisitedObject1402f4030* object);
void FUN_140d58ae0(void* manager, VisitedObject1402f4030* object);

struct FindVisitor1402f4030 {
    VisitedObject1402f4030** target;
    uint8_t* found;

    bool FUN_1402f4030(VisitedObject1402f4030* object);
};

bool FindVisitor1402f4030::FUN_1402f4030(VisitedObject1402f4030* object)
{
    if (object->unk10 == (*target)->unk10) {
        *found = 1;
        FUN_1403f6520(object);
        FUN_140d58ae0(DAT_145ac64f0, object);
    }
    return *found != 0;
}
}   // namespace f4m_1402f4030

// @f4 0x1402f40a0
namespace f4m_1402f40a0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402f40a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402f40a0

// @f4 0x1402f4120
namespace f4m_1402f4120 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402f4120(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402f4120

// @f4 0x1402f41b0
namespace f4m_1402f41b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402f41b0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402f41b0

// @f4 0x1402f4200
namespace f4m_1402f4200 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402f4200(ManagedObject* const& object)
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
}   // namespace f4m_1402f4200

// @f4 0x1402f4280
namespace f4m_1402f4280 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1402f4280(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402f4280

// @f4 0x1402f42a0
namespace f4m_1402f42a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1402f42a0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402f42a0

// @f4 0x1402f4340
namespace f4m_1402f4340 {
struct Holder
{
    uint8_t* value;
};

void FUN_1402f54d0(uint8_t* object, void** context);

int FUN_1402f4340(Holder* holder, void* argument)
{
    uint8_t result;
    void* context[2];
    context[0] = argument;
    context[1] = &result;
    result = 0;
    FUN_1402f54d0(holder->value, context);
    return 1;
}
}   // namespace f4m_1402f4340

// @f4 0x1402f4390
namespace f4m_1402f4390 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* FUN_14003ca20(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t FUN_1402f3b30(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = FUN_1402f3b30(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t FUN_1402f4390(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::FUN_1402f4390(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = FUN_14003ca20(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1402f4390

// @f4 0x1402f4400
namespace f4m_1402f4400 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1402f4400: hash a 64-bit value with the supplied seed.
uint32_t FUN_1402f4400(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1402f4400

// @f4 0x1402f4420
namespace f4m_1402f4420 {
void FUN_141b10830(uint32_t*,const void*,uint32_t);

// Scales the value the source points at and returns the result.
uint32_t FUN_1402f4420(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, (const void*)(*source), scale);
    return value;
}
}   // namespace f4m_1402f4420

// @f4 0x1402f4440
namespace f4m_1402f4440 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_1402f4440(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1402f4440

// @f4 0x1402f4510
namespace f4m_1402f4510 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_1402f4510(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1402f4510

// @f4 0x1402f4610
namespace f4m_1402f4610 {
struct ItemArray_1402f4610
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

struct VisitArgs_1402f4610
{
    void** item;
    bool* stop;
};

void FUN_1402f54d0(void* context, VisitArgs_1402f4610* args);

// Passes every entry of the array to FUN_1402f54d0; always returns 1.
int FUN_1402f4610(ItemArray_1402f4610* list, void** context)
{
    void** it = list->begin();
    void** last = list->end();
    for (; it != last; ++it)
    {
        bool stop = false;
        VisitArgs_1402f4610 args = { it, &stop };
        FUN_1402f54d0(*context, &args);
    }
    return 1;
}
}   // namespace f4m_1402f4610

// @f4 0x1402f4690
namespace f4m_1402f4690 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_1402f4b10(void* object, Holder** holder);

void FUN_1402f4690(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_1402f4b10(object, &holderPtr);
}
}   // namespace f4m_1402f4690

// @f4 0x1402f46d0
namespace f4m_1402f46d0 {
// The engine's CRC-32.  src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

class TESForm;
class TESObjectList;

// What the map holds for a form; the class is not identified yet.
class Unknown1402f46d0Value;

// One slot of the map: the form, its value and the next slot of the chain.
struct Unknown1402f46d0Entry {
    TESForm* key;
    Unknown1402f46d0Value* value;
    Unknown1402f46d0Entry* next;
};

// A position in the map, or nowhere.
struct Unknown1402f46d0Iterator {
    explicit Unknown1402f46d0Iterator(Unknown1402f46d0Entry* entry) : entry(entry) {}

    Unknown1402f46d0Entry* entry;
};

// A BSTHashMap<TESForm*, Unknown1402f46d0Value*>.  src: modding community (BSTScatterTable layout)
struct Unknown1402f46d0Map {
    Unknown1402f46d0Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool GetAt(TESForm* key, Unknown1402f46d0Value*& value)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        Unknown1402f46d0Entry* found = nullptr;
        if (entries) {
            Unknown1402f46d0Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown1402f46d0Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            value = it.entry->value;
        }
        return result;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown1402f46d0Entry* sentinel;
    void* unk20;
    Unknown1402f46d0Entry* entries;
};

extern Unknown1402f46d0Map DAT_1436e2140;

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1402f46d0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray<TESForm*>.
class Unknown1402f46d0FormArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(TESForm* form)
    {
        Unknown1402f46d0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(TESForm*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<TESForm**>(data) + index) TESForm*(form);
        }
    }
};

// The lambda: collects the forms the map ties to one value.
struct Unknown1402f46d0Func {
    Unknown1402f46d0Value* value;
    Unknown1402f46d0FormArray* forms;
};

// A position in the array.
class Unknown1402f46d0Position {
public:
    explicit Unknown1402f46d0Position(TESForm** item) : item(item) {}
    TESForm*& operator*() const { return *item; }
    Unknown1402f46d0Position& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1402f46d0Position& other) const { return item != other.item; }

    TESForm** item;
};

// A BSTArray<TESForm*> on the heap allocator.
class Unknown1402f46d0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1402f46d0Position begin()
    {
        TESForm** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<TESForm**>(data);
        }
        return Unknown1402f46d0Position(first);
    }
    Unknown1402f46d0Position end()
    {
        TESForm** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESForm**>(data) + size;
        }
        return Unknown1402f46d0Position(last);
    }
};

enum ENUM_FORM_ID {
};

// The game's form tables.  src: PC_PDB_2019 (TESDataHandler layout)
class TESDataHandler {
public:
    void FUN_1402f46d0(ENUM_FORM_ID aeType, const Unknown1402f46d0Func& arFunc);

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
    TESObjectList* pObjectList;
    Unknown1402f46d0Array pFormArrayA[159];
};

// Calls the function on every form of the type.  src: PC_PDB_2019 0x1402f46d0
void TESDataHandler::FUN_1402f46d0(ENUM_FORM_ID aeType, const Unknown1402f46d0Func& arFunc)
{
    for (auto form : pFormArrayA[aeType]) {
        if (form) {
            Unknown1402f46d0Value* formValue = nullptr;
            DAT_1436e2140.GetAt(form, formValue);
            if (formValue == arFunc.value) {
                arFunc.forms->Add(form);
            }
        }
    }
}
}   // namespace f4m_1402f46d0

// @f4 0x1402f4820
namespace f4m_1402f4820 {
struct ArrayElement_1402f4820;
struct Visitor_1402f4820;

int FUN_1402f3d70(Visitor_1402f4820* a_visitor, ArrayElement_1402f4820* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray_1402f4820
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement_1402f4820** begin() { if (!m_size) return 0; return static_cast<ArrayElement_1402f4820**>(m_block.data); }
	ArrayElement_1402f4820** end() { if (!m_size) return 0; return static_cast<ArrayElement_1402f4820**>(m_block.data) + m_size; }
};

struct ArrayOwner_1402f4820
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	PointerArray_1402f4820 m_elements;   // 20

	void FUN_1402f4820(Visitor_1402f4820* a_visitor);
};

// Offers every element to the visitor (FUN_1402f3d70) in order, stopping at the first one it declines.
void ArrayOwner_1402f4820::FUN_1402f4820(Visitor_1402f4820* a_visitor)
{
	ArrayElement_1402f4820** it = m_elements.begin();
	ArrayElement_1402f4820** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!FUN_1402f3d70(a_visitor, *it))
			break;
	}
}
}   // namespace f4m_1402f4820

// @f4 0x1402f4880
namespace f4m_1402f4880 {
struct Form_1402f4880
{
    char pad00[0x10];
    uint32_t flags;                     // 0x10
    bool IsBit15() const { return (flags >> 15) & 1; }
};

struct Ctx_1402f4880
{
    void* actor;                        // 0x00
    uint32_t* result;                   // 0x08
};

Form_1402f4880* FUN_140569070(uint32_t type, uint32_t id);
int FUN_14015b3d0(void* actor, Form_1402f4880* form);

struct Array_1402f4880
{
    uint16_t* data;
    uint32_t size;
    void FUN_1402f4880(Ctx_1402f4880* ctx);
};

void Array_1402f4880::FUN_1402f4880(Ctx_1402f4880* ctx)
{
    for (uint32_t i = 0; i < size; ++i)
    {
        Form_1402f4880* form = FUN_140569070(4, data[i]);
        if (form && form->IsBit15())
        {
            if (FUN_14015b3d0(ctx->actor, form) == 0)
                *ctx->result = 0;
        }
        if (!(*ctx->result > 0))
            break;
    }
}
}   // namespace f4m_1402f4880

// @f4 0x1402f4910
namespace f4m_1402f4910 {
class TBO_InstanceData;

class BGSKeyword {
public:
    enum KeywordType { KeywordType_Five = 5 };
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType type, uint16_t index);
};

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class KeywordVisitor {
public:
    virtual void Reserved();
    virtual bool Visit(BGSKeyword* keyword, TBO_InstanceData* data);
};

struct KeywordOwner {
    void* tag;
    KeywordVisitor visitor;
};

template <int N>
struct BGSTypedKeywordValue {
    uint16_t keywordIndex;
};

template <int N>
class BGSTypedKeywordValueArray {
public:
    template <class F>
    void ForEachKeyword(const F& aFunc) const;

    BGSTypedKeywordValue<N>* pArray;
    unsigned int uiSize;
};

struct KeywordCallback {
    bool* keepGoing;
    KeywordOwner** owner;
    ExtraDataList* extra;
};

// src: PC_PDB_2019 0x1402f4910
template <int N>
template <class F>
void BGSTypedKeywordValueArray<N>::ForEachKeyword(const F& aFunc) const {
    for (unsigned int i = 0; i < uiSize; ++i) {
        BGSKeyword* keyword = BGSKeyword::GetTypedKeywordByIndex(static_cast<BGSKeyword::KeywordType>(N), pArray[i].keywordIndex);
        *aFunc.keepGoing = keyword == nullptr || (&(*aFunc.owner)->visitor)->Visit(keyword, aFunc.extra->GetInstanceData());
        if (!*aFunc.keepGoing) {
            break;
        }
    }
}

template void BGSTypedKeywordValueArray<5>::ForEachKeyword<KeywordCallback>(const KeywordCallback& aFunc) const;
}   // namespace f4m_1402f4910

// @f4 0x1402f49c0
namespace f4m_1402f49c0 {
class BGSKeyword;

template <int N>
class BGSTypedKeywordValueArray {
public:
    bool HasKeyword(BGSKeyword* apKeyword) const;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// BSScrapArray<T> stand-in: scrap allocator {heap, data, capacity} + BSTArrayBase size.
struct BSScrapArrayAllocator {
    void* pHeap;
    void* pData;
    uint32_t uiCapacity;
};

template <class T>
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t i) const { return ((T*)pData)[i]; }
};

struct KeywordOwner_1402f49c0 {
    char unmodelled[0xb0];  // owner fields before its keyword array (type unknown)
    BGSTypedKeywordValueArray<4> Keywords;
};

// Closure of the BGSMod_Object.cpp lambda (captures by reference).
struct KeywordChanceLambda_1402f49c0 {
    KeywordOwner_1402f49c0& rObject;
    uint32_t& rChance;
    bool& rDone;
    KeywordOwner_1402f49c0*& rpOther;

    void operator()(BGSKeyword* apKeyword, uint32_t auiChance) const {
        if (auiChance == 0) {
            if (rObject.Keywords.HasKeyword(apKeyword)) {
                    rChance = 0;
                    rDone = true;
            }
        } else if (auiChance >= 100) {
            if (rObject.Keywords.HasKeyword(apKeyword)) {
                rChance = 100;
            } else if (rpOther && rpOther->Keywords.HasKeyword(apKeyword)) {
                    rChance = 0;
                    rDone = true;
            }
        } else if (rObject.Keywords.HasKeyword(apKeyword)) {
                if (rChance == (uint32_t)-1)
                    rChance = auiChance;
                else
                    rChance = rChance > auiChance ? rChance : auiChance;
        } else if (rpOther && rpOther->Keywords.HasKeyword(apKeyword)) {
                uint32_t uiInverse = 100 - auiChance;
                if (rChance == (uint32_t)-1)
                    rChance = uiInverse;
                else
                    rChance = rChance > uiInverse ? rChance : uiInverse;
        }
    }
};

struct INSTANCE_FILTER {
    uint32_t uiLevelOverride;
    uint8_t cTierStartLevel;
    uint8_t cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, uint32_t> > KeywordChanceA;
};

// src: PC_PDB_2019 0x1402f49c0 (INSTANCE_FILTER::ForEachKeywordChance<lambda>; lambda type not nameable)
void FUN_1402f49c0(const INSTANCE_FILTER* self, const KeywordChanceLambda_1402f49c0& arFunc)
{
    for (uint32_t i = 0; i < self->KeywordChanceA.GetSize(); ++i) {
        BGSKeyword* pKeyword = self->KeywordChanceA[i].first;
        uint32_t uiChance = self->KeywordChanceA[i].second;
        if (pKeyword)
            arFunc(pKeyword, uiChance);
        if (arFunc.rDone)
            i = self->KeywordChanceA.GetSize();
    }
}
}   // namespace f4m_1402f49c0

// @f4 0x1402f4af0
namespace f4m_1402f4af0 {
// Second argument points at an 8-byte value the callee reads.
void FUN_1402f4b10(void* owner, void* value);

void FUN_1402f4af0(void* owner, void* value)
{
    void* saved = value;
    FUN_1402f4b10(owner, &saved);
}
}   // namespace f4m_1402f4af0

// @f4 0x1402f4b10
namespace f4m_1402f4b10 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* FUN_14003ca20(uint32_t id);
extern int FUN_1402f3b30(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void FUN_1402f4b10(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = FUN_14003ca20(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!FUN_1402f3b30(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace f4m_1402f4b10

// @f4 0x1402f4ca0
namespace f4m_1402f4ca0 {
struct Element_1402f4ca0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20();
};

struct Source_1402f4ca0
{
    uint64_t unk00;
    Element_1402f4ca0* elements[103];
    uint32_t count;
};

struct Context_1402f4ca0
{
    void** current;
    int* status;
    void* unk10;
    void** unk18;
};

uint32_t FUN_1402f3570(void* arg1, void* arg2, void* arg3, void* arg4);

void FUN_1402f4ca0(Source_1402f4ca0* source, Context_1402f4ca0* ctx)
{
    if (source->count == 0)
        return;

    int ok = 1;

    uint32_t index = source->count - 1;
    while (index != 0)
    {
        --index;
        if (ok != 1)
            return;

        Element_1402f4ca0* element = source->elements[index];
        if (element != 0)
        {
            void* candidate = element->unk20();
            if (candidate != 0)
            {
                void* current = *ctx->current;
                if (candidate != current)
                    *ctx->status = FUN_1402f3570(ctx->unk10, candidate, current, *ctx->unk18);
            }
        }
        ok = (*ctx->status == 0);
    }

    if (ok != 1)
        return;

    for (index = 0; index < source->count; ++index)
    {
        if (ok != 1)
            return;

        Element_1402f4ca0* element = source->elements[index];
        if (element != 0)
        {
            void* candidate = element->unk20();
            if (candidate != 0)
            {
                void* current = *ctx->current;
                if (candidate != current)
                    *ctx->status = FUN_1402f3570(ctx->unk10, candidate, current, *ctx->unk18);
            }
        }
        ok = (*ctx->status == 0);
    }
}
}   // namespace f4m_1402f4ca0

// @f4 0x1402f4da0
namespace f4m_1402f4da0 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool FUN_1402f4da0(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_1402f4da0

// @f4 0x1402f4e10
namespace f4m_1402f4e10 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool FUN_1402f4e10(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_1402f4e10

// @f4 0x1402f4e80
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402f4e80 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_1402f4e80(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_1402f4e80
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402f4f40
namespace f4m_1402f4f40 {
// Forward declarations for callees // src: PDB 1.10.155
struct MemoryManagerBuffer; // src: PDB 1.10.155
void __fastcall FUN_141b0f450(char *buffer, unsigned int *uiinitFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void __fastcall FUN_141b0f2e0(MemoryManagerBuffer *buffer, void *ptr, bool param3); // MemoryManager::Deallocate // src: PDB 1.10.155

// Globals // src: PDB 1.10.155
extern unsigned int DAT_1438cce00; // MemoryManager::Instance::`2'::uiinitFence
extern char DAT_1438cc980; // MemoryManager::Instance::`2'::cbuffer (start)

// Scatter table entry type // src: PDB 1.10.155
struct BSTScatterTableEntry_Mod_MISC // src: PDB 1.10.155
{
    const void *Key;       // +0: BGSMod::Attachment::Mod const *
    void *Value;           // +8: TESObjectMISC *
    BSTScatterTableEntry_Mod_MISC *pNext; // +0x10
};

// The scatter table base // src: PDB 1.10.155
struct BSTScatterTableBase_Mod_MISC // src: PDB 1.10.155
{
    char pad_0;            // +0 (gap0 from PDB)
    unsigned int uiSize;    // +4
    unsigned int uiFree;    // +8
    unsigned int uiLastFree; // +0xC
    char pad_10[0x10];
    BSTScatterTableEntry_Mod_MISC *pTable; // +0x20
};

typedef void (__fastcall *FunctorType)(const void **key, void **value);

void __fastcall FUN_1402f4f40(
    BSTScatterTableBase_Mod_MISC *table,
    FunctorType functor,
    bool abFreeMemory)
{
    BSTScatterTableEntry_Mod_MISC *pTable = table->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = table->uiSize;
        for (; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                functor(&pTable->Key, &pTable->Value);
                pTable->pNext = nullptr;
            }
        }
        if (abFreeMemory)
        {
            pTable = table->pTable;
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(
                    (char *)&DAT_1438cc980,
                    &DAT_1438cce00);
            }
            FUN_141b0f2e0((MemoryManagerBuffer *)&DAT_1438cc980, pTable, false);
            table->uiSize = 0;
            table->pTable = nullptr;
        }
    }
    else
    {
        table->uiSize = 0;
    }
    unsigned int uiSize = table->uiSize;
    table->uiFree = uiSize;
    table->uiLastFree = uiSize;
}
}   // namespace f4m_1402f4f40
