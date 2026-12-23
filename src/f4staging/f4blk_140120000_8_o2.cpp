// src/f4staging/f4blk_140120000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <memory>
#include <stdint.h>

// @f4 0x140128110
namespace f4m_140128110 {
extern "C" long _InterlockedCompareExchange(long* destination, long exchange, long comparand);

struct BSFixedString
{
    ~BSFixedString();
};

struct RefCounted
{
    virtual void unknown000(int value);
    uint8_t unknown008[4];
    long refCount;
};

struct Object
{
    BSFixedString string;
    RefCounted* refCounted;
    uint64_t unknown010;
};

void FUN_140128110(Object* object)
{
    object->unknown010 = 0;
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL)
    {
        long oldValue = refCounted->refCount;
        long newValue;
        long previous;
        do
        {
            previous = oldValue;
            newValue = oldValue - 0x1000;
            oldValue = _InterlockedCompareExchange(&refCounted->refCount, newValue, oldValue);
        } while (oldValue != previous);
        if ((newValue & 0xfffff000) == 0)
            refCounted->unknown000(1);
    }
    object->string.~BSFixedString();
}
}   // namespace f4m_140128110

// @f4 0x140128200
namespace f4m_140128200 {
struct NavObj_140128200 {
    virtual ~NavObj_140128200();
    uint64_t head[5];
    long refCount;
};

struct PtrElem_140128200 {
    NavObj_140128200* ptr;
    ~PtrElem_140128200() {
        NavObj_140128200* o = ptr;
        if (o && _InterlockedDecrement(&o->refCount) == 0) {
            delete o;
        }
    }
};

struct Arr_140128200 {
    PtrElem_140128200* data;
    uint32_t cap;
    uint32_t extra;
    uint32_t size;
    void DestructItems(uint32_t idx, uint32_t count);
};

// src: PC_PDB_2019 0x140128200
void Arr_140128200::DestructItems(uint32_t idx, uint32_t count) {
    PtrElem_140128200* p = &data[idx];
    for (uint32_t i = 0; i < count; ++i) {
        p->~PtrElem_140128200();
        ++p;
    }
}
}   // namespace f4m_140128200

// @f4 0x140128250
namespace f4m_140128250 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

class BSFixedStringCS;
extern void FUN_141b427e0(BSFixedStringCS* string);

class BSFixedStringCS {
    const char* text;
public:
    ~BSFixedStringCS() { FUN_141b427e0(this); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x140128250
void BSTArray<BSFixedStringCS, BSScrapArrayAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    BSFixedStringCS* first = static_cast<BSFixedStringCS*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~BSFixedStringCS();
}
}   // namespace f4m_140128250

// @f4 0x140128290
namespace f4m_140128290 {
// addr: 0x140128290
// src: reasoned name

struct SceneBase140128290 {
    char pad[1];
};

struct BGSScene : public SceneBase140128290 {
    void CopyInheritedPhasesAndActions();
};

struct InitJLPhaseList140128290 {
    char pad_0000[0xc38];
    BGSScene** items;
    char pad_0c40[0x8];
    uint32_t count;
};

struct InitJLState140128290 {
    char pad_0000[0x8];
    InitJLPhaseList140128290* phases;
};

extern InitJLState140128290* DAT_1458d31b0;

void FUN_140128290(void*)
{
    InitJLPhaseList140128290* list = DAT_1458d31b0->phases;
    BGSScene** cur = nullptr;
    if (list->count) cur = list->items;
    BGSScene** end = nullptr;
    if (list->count) {
        end = list->items;
        end = end + list->count;
    }
    for (; cur != end; cur++) {
        if (*cur != nullptr) {
            (*cur)->CopyInheritedPhasesAndActions();
        }
    }
}
}   // namespace f4m_140128290

// @f4 0x1401282f0
namespace f4m_1401282f0 {
// src: PC_PDB_2019 0x140152bc0
class TESForm {
public:
    void InitItem();
};

// src: PC_PDB_2019 0x1404969b0
class TESWorldSpace {
public:
    static void PutAllFullLODRefsInSky();
};

// src: reasoned from the form array iterator and contiguous pointer storage
class FormIterator {
public:
    FormIterator() : entry(nullptr) {}
    explicit FormIterator(TESForm* const* entry) : entry(entry) {}

    FormIterator& operator++()
    {
        ++entry;
        return *this;
    }

    FormIterator& operator+=(uint32_t count)
    {
        entry += count;
        return *this;
    }

    bool operator!=(const FormIterator& other) const { return entry != other.entry; }
    TESForm* const& operator*() const { return *entry; }

private:
    TESForm* const* entry;
};

// src: reasoned from the allocator and count fields of the form arrays
struct FormArray : BSTArrayHeapAllocator, BSTArrayBase {
    FormIterator begin() const
    {
        FormIterator result;
        if (size)
            result = FormIterator(static_cast<TESForm* const*>(data));
        return result;
    }

    FormIterator end() const
    {
        FormIterator result;
        if (size)
            result = FormIterator(static_cast<TESForm* const*>(data) + size);
        return result;
    }
};

// src: reasoned from the worldspace form type and the data handler's form table
struct TESObjectList; // src: TESDataHandler::ConstructObjectList

struct TESDataHandler {
    enum { kWorldSpace = 0x4A }; // src: RTTI for the worldspace form factory

    bool singletonInitialized;
    BSSpinLock eventLock;
    FormArray eventSinks;
    FormArray pendingRegistrations;
    FormArray pendingUnregistrations;
    bool notifyingSinks;
    TESObjectList* objectList;
    FormArray formArrays[kWorldSpace + 1];
};

namespace {
// src: PC_PDB_2019 0x1401282f0
class InitJL {
public:
    static void DoExtInit(void*);

    void* jobList; // src: reasoned from the initialization job context
    TESDataHandler* dataHandler;
};
}

extern std::unique_ptr<InitJL> DAT_1458d31b0; // src: spInitJL

namespace {
// src: PC_PDB_2019 0x1401282f0
void InitJL::DoExtInit(void*)
{
    const FormArray& forms = DAT_1458d31b0->dataHandler->formArrays[TESDataHandler::kWorldSpace];
    for (TESForm* form : forms) {
        if (form)
            form->InitItem();
    }
    return TESWorldSpace::PutAllFullLODRefsInSky();
}
}
}   // namespace f4m_1401282f0

// @f4 0x140128350
namespace f4m_140128350 {
extern void* DAT_145aa4288;

void* FUN_1400fde70(void*);
void FUN_140152bc0(void*);

void FUN_140128350()
{
    FUN_140152bc0(FUN_1400fde70(DAT_145aa4288));
}
}   // namespace f4m_140128350

// @f4 0x140128370
namespace f4m_140128370 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14069b1b0();

void FUN_140128370(void)
{
    FUN_14069b1b0();
    return;
}
}   // namespace f4m_140128370

// @f4 0x140128380
namespace f4m_140128380 {
// src: PC_PDB_2019 0x140128380 (Shared/FileIO/TESDataHandler.cpp)

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced to the iteration used here)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin()
    {
        T* p = 0;
        if (size)
            p = (T*)data;
        return p;
    }

    T* end() { return !size ? 0 : (T*)data + size; }

    template <class F>
    void ForEach(F& aFunctor)
    {
        for (T* it = begin(), *last = end(); it != last; ++it)
            aFunctor(*it);
    }
};

// src: PC_PDB_2019
class TESForm
{
public:
    void InitItem();
};

class BGSStoryManagerBranchNode : public TESForm {};
class BGSStoryManagerQuestNode : public TESForm {};
class BGSStoryManagerEventNode : public TESForm {};

// src: PC_PDB_2019 (TESDataHandler, reduced to the story manager node arrays)
class TESDataHandler
{
public:
    char m_unk000[0xb48];
    BSTArray<BGSStoryManagerBranchNode*> BranchNodes;   // b48 (form type array)
    BSTArray<BGSStoryManagerQuestNode*> QuestNodes;     // b60
    BSTArray<BGSStoryManagerEventNode*> EventNodes;     // b78
};

namespace
{
    // calls InitItem on every form it is given  (reasoned name)
    struct InitItemFunctor
    {
        void operator()(TESForm* apForm)
        {
            if (apForm)
                apForm->InitItem();
        }
    };

    // src: PC_PDB_2019
    class InitJL
    {
    public:
        static void DoInitStoryNodes(void* apData);

        void* pJobList;                    // 00 (reasoned name)
        TESDataHandler* pDataHandler;      // 08 (reasoned name)
    };
}

extern std::unique_ptr<InitJL> DAT_1458d31b0;   // InitJL::spInitJL

void InitJL::DoInitStoryNodes(void* apData)
{
    InitItemFunctor functor;
    DAT_1458d31b0->pDataHandler->BranchNodes.ForEach(functor);
    DAT_1458d31b0->pDataHandler->QuestNodes.ForEach(functor);
    DAT_1458d31b0->pDataHandler->EventNodes.ForEach(functor);
}
}   // namespace f4m_140128380

// @f4 0x140128480
namespace f4m_140128480 {
void FUN_140152bc0(void* object);

struct Slot_140128480
{
    char pad00[0x68];
    void** data;                // 0x68
    char pad70[0x8];
    uint32_t size;              // 0x78
    char pad7c[0x4];

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

struct Manager_140128480
{
    char pad00[0x8];
    char* slots;                // 0x08
};

extern Manager_140128480* DAT_1458d31b0;

void FUN_140128480(int index)
{
    Slot_140128480* slot = (Slot_140128480*)(DAT_1458d31b0->slots + (int64_t)index * 0x18);
    void** it = slot->begin();
    void** last = slot->end();
    for (; it != last; ++it)
    {
        if (*it)
            FUN_140152bc0(*it);
    }
}
}   // namespace f4m_140128480

// @f4 0x1401284f0
namespace f4m_1401284f0 {
struct Object2;

struct Object2
{
    uint8_t pad0[0xf60];
    void* mf60;
    uint8_t padf68[0x2];
    uint16_t mf6a;
};

struct StackObj20
{
    void* m0;
    void* m8;
    void* m10;
    int m18;
    uint8_t pad1c[0x4];
    void* m20;
};

extern unsigned char DAT_142c56c68[];
extern uint8_t* DAT_1458d31b0;
void* FUN_1403add60(void*, void*);
void* FUN_140d06340(void*);
void* FUN_140d069a0(void*);
void* FUN_140d069d0(void*);
void* FUN_141b14580(void*, void*);

void FUN_1401284f0()
{
    StackObj20 tmp;
    unsigned char tmp2[40];
    FUN_140d069a0(&tmp);
    FUN_140d06340(tmp2);
    tmp.m0 = (void*)DAT_142c56c68;
    Object2* value8 = (Object2*)(*((uint64_t*)DAT_1458d31b0 + 1));
    int count = value8->mf6a;
    if (count != 0)
    {
        Object2* value4 = value8;
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)count;
        do
        {
            if ((*(void**)((uint8_t*)value4->mf60 + cur)) != 0)
            {
                FUN_1403add60((*(void**)((uint8_t*)value4->mf60 + cur)), &tmp);
            }
            cur = cur + 8;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    FUN_141b14580(tmp.m10, tmp.m8);
    tmp.m8 = 0;
    tmp.m10 = 0;
    tmp.m18 = 0;
    tmp.m20 = 0;
    FUN_140d069d0(&tmp);
}
}   // namespace f4m_1401284f0

// @f4 0x1401285c0
namespace f4m_1401285c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_1458d31b0;

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b50370(void*);
void FUN_141b50500(void*, int, int);
void FUN_141b50520(void*);

void FUN_1401285c0()
{
    FUN_141b50500(DAT_1458d31b0, 0, 0);
    FUN_141b50520(DAT_1458d31b0);
    void* value = DAT_1458d31b0;
    if (value != 0) {
        FUN_141b50370(value);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value, 0);
        DAT_1458d31b0 = 0;
    }
}
}   // namespace f4m_1401285c0

// @f4 0x140128640
namespace f4m_140128640 {
class TESDataHandler;

struct InitJobListData
{
    uint64_t unk00;                // the job list itself starts here
    TESDataHandler* dataHandler;   // 0x08
};
extern InitJobListData* DAT_1458d31b0;

void FUN_14011cf30(TESDataHandler* dataHandler);

// Job "TemplateActorBC" that TESDataHandler::InitAllForms adds to its job list; the argument of the job is not used.
void FUN_140128640(void* jobData)
{
    FUN_14011cf30(DAT_1458d31b0->dataHandler);
}
}   // namespace f4m_140128640

// @f4 0x140128760
namespace f4m_140128760 {
extern "C" void FUN_1401223b0(void* arg1, void* arg2);

extern "C" void FUN_140128760(void* self)
{
    void* ptr = self;
    FUN_1401223b0((uint8_t*)self + 0x22600, &ptr);
}
}   // namespace f4m_140128760

// @f4 0x140128780
namespace f4m_140128780 {
namespace BShkbHkxDB
{
  struct DBTraits; // src: PDB 1.10.155
}

// An entry bucket queue drains one released entry per Process call.
struct EntryBucketQueue
{
  char data[0x10];
};

// The database base: a large directory followed by its release queue.
struct EntryDBBase  // src: PDB 1.10.155
{
  char data[0x22600];
  EntryBucketQueue queue;
};

template <class Traits>
struct EntryDB  // src: PDB 1.10.155
{
  char pad00[0x100];
  EntryDBBase base;

  void FlushReleases(bool abFullQueue);
};

void FUN_1401223b0(EntryBucketQueue* queue, void* functor);

// Drains the release queue, either all 32 of its buckets or a single entry.
template <class Traits>
void EntryDB<Traits>::FlushReleases(bool abFullQueue)
{
  if ( abFullQueue )
  {
    EntryDBBase* base = &this->base;
    auto functor = [base](void*) {};
    for ( __int64 i = 32; i != 0; --i )
      FUN_1401223b0(&base->queue, &functor);
  }
  else
  {
    EntryDBBase* base = &this->base;
    auto functor = [base](void*) {};
    FUN_1401223b0(&base->queue, &functor);
  }
}

template struct EntryDB<BShkbHkxDB::DBTraits>;
}   // namespace f4m_140128780

// @f4 0x140128890
namespace f4m_140128890 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t count;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* end;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const uint32_t& key) const
    {
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
    }

    HashEntry* FUN_140128890(HashEntry* buckets, uint32_t hash, const uint32_t& key) const;
};

HashEntry* HashTable::FUN_140128890(HashEntry* buckets, uint32_t hash, const uint32_t& key) const
{
    HashEntry* entry;
    Find(entry, buckets, hash, key);
    return entry;
}
}   // namespace f4m_140128890

// @f4 0x140128940
namespace f4m_140128940 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FindEntry32(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FindEntry32(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140128940

// @f4 0x1401289a0
namespace f4m_1401289a0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FindEntry(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FindEntry(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1401289a0

// @f4 0x140128a40
namespace f4m_140128a40 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const uint32_t& key) const
    {
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (static_cast<size_t>(capacity - 1) & hash);
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                }
                while (entry && entry != chainEnd);
            }
        }
    }

    bool FUN_140128a40(const uint32_t& key, void*& value) const;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

bool HashTable::FUN_140128a40(const uint32_t& key, void*& value) const
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    HashEntry* entry;
    Find(entry, entries, hash, key);
    bool found = entry != 0;
    if (found)
    {
        value = entry->value;
    }
    return found;
}
}   // namespace f4m_140128a40

// @f4 0x140128ad0
namespace f4m_140128ad0 {
// Hash helper: writes the dword hash of key into *out.
extern "C" void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);

struct LookupEntry {
    uint32_t key;
    void* value;
    LookupEntry* next;
};

struct LookupTable {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t unk08;
    uint32_t unk0c;
    LookupEntry* terminator;
    uint32_t unk18;
    uint32_t unk1c;
    LookupEntry* buckets;
};

struct LookupKey {
    uint32_t key;
};

bool FUN_140128ad0(LookupTable* tableObj, LookupKey* keyKey, void** out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, keyKey->key, 0);

    LookupEntry* found = nullptr;
    LookupEntry* buckets = tableObj->buckets;
    if (buckets) {
        size_t index = (size_t)(tableObj->bucketCount - 1) & (size_t)hash;
        LookupEntry* entry = &buckets[index];
        if (entry) {
            if (entry->next) {
                uint32_t wanted = keyKey->key;
                do {
                    if (entry->key == wanted) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != tableObj->terminator);
            }
        }
    }

    bool result = found != nullptr;
    if (result) {
        *out = found->value;
    }
    return result;
}
}   // namespace f4m_140128ad0

// @f4 0x140128b60
namespace f4m_140128b60 {
// FUN_140128b60: returns entry a_index of the pointer array whose data is at +0x48.
// src: reasoned (name unknown)
struct Object_140128b60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    void**   data;  // 48

    void* FUN_140128b60(uint32_t a_index);
};

void* Object_140128b60::FUN_140128b60(uint32_t a_index)
{
    return data[a_index];
}
}   // namespace f4m_140128b60

// @f4 0x140128b70
namespace f4m_140128b70 {
class BGSStoryManagerTreeForm;

// src: RTTI and CommonLibF4, BGSStoryManagerTreeForm::GetChild, slot 0x4B.
extern "C" BGSStoryManagerTreeForm* FUN_140128b70(const BGSStoryManagerTreeForm*, unsigned int /* index */)
{
    return nullptr;
}
}   // namespace f4m_140128b70

// @f4 0x140128b80
namespace f4m_140128b80 {
struct Object_140128b80
{
    uint8_t FUN_140128b80() const;

    uint8_t unk00[0x100D];
    uint8_t value; // 0x100D
};

// Returns the field at 0x100D.
uint8_t Object_140128b80::FUN_140128b80() const
{
    return value;
}
}   // namespace f4m_140128b80

// @f4 0x140128b90
namespace f4m_140128b90 {
struct HalfwordField {
    void* unk00;      // 0x00
    void* unk08;      // 0x08
    uint32_t unk10;   // 0x10
    uint16_t word14;  // 0x14
};

uint16_t FUN_140128b90(HalfwordField* self)
{
    return self->word14;
}
}   // namespace f4m_140128b90

// @f4 0x140128ba0
namespace f4m_140128ba0 {
struct Obj { char m_pad[1]; };
Obj* FUN_140128ba0(Obj* self) { return (Obj*)((char*)self + 0x308); }
}   // namespace f4m_140128ba0

// @f4 0x140128bb0
namespace f4m_140128bb0 {
struct FUN_140128bb0_Struct {
    uint64_t* unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t* unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* FUN_140128bb0(FUN_140128bb0_Struct* self, uint32_t handle)
{
    uint32_t high = handle >> 0x18;
    if (high == 0xFE) {
        uint32_t idx = (handle >> 0xC) & 0xFFF;
        if (idx < self->unk28) {
            return reinterpret_cast<void*>(self->unk18[idx]);
        }
    } else if (high < self->unk10) {
        return reinterpret_cast<void*>(self->unk00[high]);
    }
    return nullptr;
}
}   // namespace f4m_140128bb0

// @f4 0x140128bf0
namespace f4m_140128bf0 {
struct Obj { char m_pad[1]; };
Obj* FUN_140128bf0(Obj* self) { return (Obj*)((char*)self + 0xfb0); }
}   // namespace f4m_140128bf0

// @f4 0x140128c00
namespace f4m_140128c00 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    long long unk198;
    long long unk1a0;
    long long unk1a8;
    long long unk1b0;
    long long unk1b8;
    long long unk1c0;
    long long unk1c8;
    long long unk1d0;
    long long unk1d8;
    long long unk1e0;
    long long unk1e8;
    long long unk1f0;
    long long unk1f8;
    long long unk200;
    long long unk208;
    long long unk210;
    long long unk218;
    long long unk220;
    long long unk228;
    long long unk230;
    long long unk238;
    long long unk240;
    long long unk248;
    long long unk250;
    long long unk258;
    long long unk260;
    long long unk268;
    long long unk270;
    long long unk278;
    long long unk280;
    long long unk288;
    long long unk290;
    long long unk298;
    long long unk2a0;
    long long unk2a8;
    long long unk2b0;
    unsigned char pad2b8;
    unsigned char pad2b9;
    unsigned char pad2ba;
    unsigned char pad2bb;
    unsigned int unk2bc;
};

unsigned int FUN_140128c00(C* self)
{
    return self->unk2bc;
}
}   // namespace f4m_140128c00

// @f4 0x140128c10
namespace f4m_140128c10 {
// Stand-in for the object whose flags word sits at offset 8.
struct S140128c10 {
    int unk00;
    int unk04;
    int flags;
};

// Returns true when any of the given mask bits is set in the flags word.
bool FUN_140128c10(S140128c10* self, int mask) { return (self->flags & mask) != 0; }
}   // namespace f4m_140128c10

// @f4 0x140128c20
namespace f4m_140128c20 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    long long unk198;
    long long unk1a0;
    long long unk1a8;
    long long unk1b0;
    long long unk1b8;
    long long unk1c0;
    long long unk1c8;
    long long unk1d0;
    long long unk1d8;
    long long unk1e0;
    long long unk1e8;
    long long unk1f0;
    long long unk1f8;
    long long unk200;
    long long unk208;
    long long unk210;
    long long unk218;
    long long unk220;
    long long unk228;
    long long unk230;
    long long unk238;
    long long unk240;
    long long unk248;
    long long unk250;
    long long unk258;
    long long unk260;
    long long unk268;
    long long unk270;
    long long unk278;
    long long unk280;
    long long unk288;
    long long unk290;
    long long unk298;
    long long unk2a0;
    long long unk2a8;
    long long unk2b0;
    long long unk2b8;
    long long unk2c0;
    long long unk2c8;
    long long unk2d0;
    long long unk2d8;
    long long unk2e0;
    long long unk2e8;
    long long unk2f0;
    long long unk2f8;
    long long unk300;
    long long unk308;
    long long unk310;
    long long unk318;
    long long unk320;
    unsigned char pad328;
    unsigned char pad329;
    unsigned char pad32a;
    unsigned char pad32b;
    unsigned int unk32c;
};

unsigned int FUN_140128c20(C* self)
{
    return self->unk32c;
}
}   // namespace f4m_140128c20

// @f4 0x140128c30
namespace f4m_140128c30 {
struct Obj { char m_pad[1]; };
Obj* FUN_140128c30(Obj* self) { return (Obj*)((char*)self + 0x29c); }
}   // namespace f4m_140128c30

// @f4 0x140128c40
namespace f4m_140128c40 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140128c40 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_140128c40(Owner_140128c40* p) { return p->value; }
}   // namespace f4m_140128c40

// @f4 0x140128c50
namespace f4m_140128c50 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    long long unk198;
    long long unk1a0;
    long long unk1a8;
    long long unk1b0;
    long long unk1b8;
    long long unk1c0;
    long long unk1c8;
    long long unk1d0;
    long long unk1d8;
    long long unk1e0;
    long long unk1e8;
    long long unk1f0;
    long long unk1f8;
    long long unk200;
    long long unk208;
    long long unk210;
    long long unk218;
    long long unk220;
    long long unk228;
    long long unk230;
    long long unk238;
    long long unk240;
    long long unk248;
    long long unk250;
    long long unk258;
    long long unk260;
    long long unk268;
    long long unk270;
    long long unk278;
    long long unk280;
    long long unk288;
    long long unk290;
    long long unk298;
    long long unk2a0;
    unsigned int unk2a8;
};

unsigned int FUN_140128c50(C* self)
{
    return self->unk2a8;
}
}   // namespace f4m_140128c50

// @f4 0x140128c60
namespace f4m_140128c60 {
struct Obj {
    char m_pad[0xa8];
    int m_value;
};

int FUN_140128c60(Obj* self) { return self->m_value; }
}   // namespace f4m_140128c60

// @f4 0x140128c70
namespace f4m_140128c70 {
uint8_t FUN_140128c70(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x114);
    *reinterpret_cast<uint64_t*>(arg2 + 0x10) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x11c);
    *reinterpret_cast<uint64_t*>(arg2) = value3;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x124);
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg1 + 0x130);
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg1 + 0x12c);
    *reinterpret_cast<uint64_t*>(arg2 + 0x18) = ((static_cast<uint64_t>(value8) << 0x20) | static_cast<uint64_t>(value7));
    return 1;
}
}   // namespace f4m_140128c70

// @f4 0x140128cb0
namespace f4m_140128cb0 {
class Sky;
struct MemoryManager;

extern Sky* DAT_1459db980;
extern __declspec(thread) int32_t DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

Sky* FUN_14064c340(void* memory);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateSky()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, 0x480, 0, false);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

Sky* FUN_140128cb0()
{
    Sky* sky = DAT_1459db980;
    if (!sky)
    {
        AllocationContextScope scope;
        scope.Enter(0x5a);
        void* memory = AllocateSky();
        sky = memory ? FUN_14064c340(memory) : 0;
        scope.Leave();
        DAT_1459db980 = sky;
    }
    return sky;
}
}   // namespace f4m_140128cb0

// @f4 0x140128dd0
namespace f4m_140128dd0 {
extern void* DAT_1458d31b0;
extern void* DAT_145aa4288;

void* FUN_1400fde70(void*);
void FUN_140128350();
void FUN_141b503d0(void*, void (*)(), int, const char*);

void FUN_140128dd0()
{
    if (FUN_1400fde70(DAT_145aa4288) != 0) {
        FUN_141b503d0(DAT_1458d31b0, FUN_140128350, 0, "GetNVInfoMap");
    }
}
}   // namespace f4m_140128dd0

// @f4 0x140128e10
namespace f4m_140128e10 {
struct HashEntry_140128e10
{
    uint64_t value;     // 00
    HashEntry_140128e10* next;    // 08
};

struct HashTable_140128e10
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140128e10* FUN_140128e10(HashTable_140128e10* table, HashEntry_140128e10* entries)
{
    HashEntry_140128e10* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140128e10* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140128e10

// @f4 0x140128e60
namespace f4m_140128e60 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, char*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values char*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* FUN_140128e60(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntryKernel::FUN_140128e60(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140128e60

// @f4 0x140128ec0
namespace f4m_140128ec0 {
// BSTScatterTableEntry<BSFixedString, TESForm*>: one slot of the hash table.
struct BSFixedStringTESFormEntry {
    void* key;
    void* value;
    BSFixedStringTESFormEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values TESForm*: the counts of a hash table.
struct BSFixedStringTESFormEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringTESFormEntry* FUN_140128ec0(BSFixedStringTESFormEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringTESFormEntry* BSFixedStringTESFormEntryKernel::FUN_140128ec0(BSFixedStringTESFormEntry* entries)
{
    BSFixedStringTESFormEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140128ec0

// @f4 0x140128f20
namespace f4m_140128f20 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntry* FUN_140128f20(BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntryKernel::FUN_140128f20(BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140128f20
