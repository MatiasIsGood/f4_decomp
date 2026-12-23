// src/f4staging/f4blk_142750000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x142751040
namespace f4m_142751040 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_14275e940(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_142751040(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_14275e940(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_142751040

// @f4 0x1427510b0
namespace f4m_1427510b0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_14275ebd0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1427510b0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_14275ebd0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1427510b0

// @f4 0x142751130
namespace f4m_142751130 {
struct DataRecord;
struct SaveStream;
struct SaveContext;

bool FUN_142730670(const DataRecord* record, SaveStream* stream, SaveContext* context);

struct DataRecord
{
    uint8_t type;
    void* key;
    void* value;
};

enum VisitResult
{
    kStop,
    kContinue
};

struct RecordWriter
{
    SaveStream* stream;
    SaveContext* context;
    bool success;

    VisitResult Visit(const DataRecord* record)
    {
        success = success && FUN_142730670(record, stream, context);
        return success ? kContinue : kStop;
    }
};

struct RecordArray
{
    DataRecord* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    DataRecord* Begin() const { return count == 0 ? 0 : entries; }
    DataRecord* End() const { return count == 0 ? 0 : entries + count; }

    VisitResult FUN_142751130(RecordWriter& writer) const;
};

VisitResult RecordArray::FUN_142751130(RecordWriter& writer) const
{
    const DataRecord* current = Begin();
    const DataRecord* end = End();
    VisitResult result = kContinue;
    while (current != end)
    {
        const VisitResult step = writer.Visit(current);
        result = step;
        if (step != kContinue)
            break;
        ++current;
    }
    return result;
}
}   // namespace f4m_142751130

// @f4 0x1427511e0
namespace f4m_1427511e0 {
struct VisitContext {
    void* first;
    void* second;
    bool keepGoing;
};

struct ListNode {
    bool FUN_142730670(void* first, void* second);
    uint8_t unk00[0x18];
    ListNode* next;
};

struct NodeList {
    void FUN_1427511e0(VisitContext& context);

    uint64_t unk00;
    volatile long lock;
    uint32_t pad0c;
    uint64_t unk10;
    ListNode* head;
};

// Visits the nodes under the spin lock while the context keeps going.
void NodeList::FUN_1427511e0(VisitContext& context) {
    bool acquired;
    do {
        acquired = _InterlockedCompareExchange(&lock, 1, 0) == 0;
    } while (!acquired);
    _mm_mfence();
    for (ListNode* node = head; node; node = node->next) {
        context.keepGoing = context.keepGoing && node->FUN_142730670(context.first, context.second);
        if (!context.keepGoing) {
            break;
        }
    }
    _mm_mfence();
    _InterlockedCompareExchange(&lock, 0, 1);
}
}   // namespace f4m_1427511e0

// @f4 0x142751290
namespace f4m_142751290 {
// FUN_142751290: hands each element of a small array to FUN_14275ee90 with the visitor, in order, while it answers 1
// (go on); returns the last answer (1 for an empty array). The array keeps a single element in place and more on the
// heap. The array, its elements and the visitor are private stand-ins in own words.

struct ArrayElement
{
    uint8_t unknown000[0x8];
};

class ElementVisitor;

uint32_t FUN_14275ee90(ElementVisitor& visitor, ArrayElement* element);

struct SmallArray
{
    uint32_t FUN_142751290(ElementVisitor& visitor);

    ArrayElement* data() { return count > 1 ? heapElements : &localElement; }

    uint32_t count;
    union
    {
        ArrayElement* heapElements;
        ArrayElement localElement;
    };
};

uint32_t SmallArray::FUN_142751290(ElementVisitor& visitor)
{
    ArrayElement* elements = data();
    uint32_t result = 1;
    for (uint32_t i = 0; i < count && result == 1; ++i)
        result = FUN_14275ee90(visitor, &elements[i]);
    return result;
}
}   // namespace f4m_142751290

// @f4 0x142751320
namespace f4m_142751320 {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

namespace BSScript {
class Object;
namespace Internal {
namespace {

class WriteSingleObjectFunctor
{
public:
    BSContainer::ForEachResult operator()(Object* apObject)
    {
        FUN_14274b470(apObject);
        return bOK ? BSContainer::kContinue : BSContainer::kStop;
    }

    void FUN_14274b470(Object* apObject);

    char pad00[0x28];
    bool bOK;               // 0x28
};

}
}
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const { return size == 0 ? 0 : (T*)data; }
    T* end() const { return size == 0 ? 0 : (T*)data + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

template <class T>
class BSTSmartPointer
{
public:
    T* ptr;
};

// src: PC_PDB_2019 0x142751320
template <>
template <>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<BSScript::Object>, BSTArrayHeapAllocator>::ForEach<BSScript::Internal::WriteSingleObjectFunctor>(BSScript::Internal::WriteSingleObjectFunctor& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    BSTSmartPointer<BSScript::Object>* it = begin();
    BSTSmartPointer<BSScript::Object>* last = end();
    for (; it != last; ++it)
    {
        result = functor(it->ptr);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_142751320

// @f4 0x1427513b0
namespace f4m_1427513b0 {
extern "C" void FUN_14274b470(void* self, void* item);

struct Cls_1427513b0 {
    uint32_t count;
    uint32_t pad04;
    void* data;
};

extern "C" void FUN_1427513b0(Cls_1427513b0* self, void* arg)
{
    void** r14;
    uint32_t ecx = self->count;
    if (ecx > 1) {
        r14 = static_cast<void**>(self->data);
    } else {
        r14 = &self->data;
    }
    uint32_t eax = 1;
    uint32_t ebx = 0;
    if (ecx != 0) {
        do {
            if (eax != 1) {
                break;
            }
            void* rdx = r14[ebx];
            rdx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(rdx) & 0xFFFFFFFFFFFFFFFEULL);
            FUN_14274b470(arg, rdx);
            eax = (static_cast<uint8_t*>(arg)[0x28] != 0) ? 1U : 0U;
            ++ebx;
        } while (ebx < self->count);
    }
}
}   // namespace f4m_1427513b0

// @f4 0x142751440
namespace f4m_142751440 {
// src: PC_PDB_2019 BSContainer
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: RTTI
class BSStorage;

namespace BSScript
{
    // src: RTTI
    class IVMSaveLoadInterface;

    namespace Internal
    {
        // src: PC_PDB_2019 0x142730940
        class SuspendedStack
        {
        public:
            bool WriteStack(BSStorage& arStorage, const IVMSaveLoadInterface& arInterface) const;
            uint64_t unk00;
            uint64_t unk08;
        };

        namespace
        {
            // src: PC_PDB_2019 0x142751440
            class WriteSuspendedStackFunctor
            {
            public:
                BSContainer::ForEachResult operator()(const SuspendedStack& arStack)
                {
                    bSuccess = bSuccess && arStack.WriteStack(*pStorage, *pInterface);
                    return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
                }

                BSStorage* pStorage;
                const IVMSaveLoadInterface* pInterface;
                bool bSuccess;
            };
        }
    }
}

// src: PC_PDB_2019 BSTArray
template <class T, class TAllocator = BSTArrayHeapAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apPtr) : pPtr(apPtr) {}
        T& operator*() const { return *pPtr; }
        iterator& operator++() { ++pPtr; return *this; }
        bool operator!=(const iterator& arOther) const { return pPtr != arOther.pPtr; }
    private:
        T* pPtr;
    };

    iterator begin()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(data));
    }

    iterator end()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(data) + size);
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(TFunctor& functor);
};

// src: PC_PDB_2019 0x142751440
template <>
template <>
BSContainer::ForEachResult
BSTArray<BSScript::Internal::SuspendedStack, BSTArrayHeapAllocator>::ForEach<BSScript::Internal::WriteSuspendedStackFunctor>(
    BSScript::Internal::WriteSuspendedStackFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_142751440

// @f4 0x142751610
namespace f4m_142751610 {
struct MappingValue;

struct MappingEntry
{
    uint32_t key;
    MappingValue* value;
    MappingEntry* chain;
};

struct MappingTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t freeSearchStart;
    MappingEntry* endOfChain;
    void* allocator;
    MappingEntry* entries;
};

struct MappingCollection
{
    void* dispatch;
    MappingTable table;
};

struct CopyDestination
{
    MappingCollection* collection;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1427564b0(MappingTable* table, MappingEntry* buckets, uint32_t hash,
                   const uint32_t* key, MappingValue* const* value, bool* inserted);
void FUN_142768d30(MappingTable* table);

struct MappingIterator
{
    MappingEntry* entry;
    MappingEntry* bound;

    explicit MappingIterator(const MappingTable& table) : entry(0), bound(0)
    {
        if (table.entries)
        {
            entry = table.entries;
            bound = entry + table.capacity;
            SkipEmpty();
        }
    }

    void SkipEmpty()
    {
        bool occupied = false;
        while (!occupied && entry < bound)
        {
            if (entry->chain)
                occupied = true;
            else
                ++entry;
        }
    }

    void Advance()
    {
        do
        {
            ++entry;
        } while (entry < bound && !entry->chain);
    }
};

inline void CopyMapping(const CopyDestination& destination, const MappingEntry& entry)
{
    MappingTable& table = destination.collection->table;
    MappingValue* const& value = entry.value;
    uint32_t computedHash;
    FUN_141b107a0(&computedHash, entry.key, 0);
    const uint32_t hash = computedHash;
    bool inserted;
    while (!FUN_1427564b0(&table, table.entries, hash, &entry.key, &value, &inserted))
    {
        FUN_142768d30(&table);
    }
}

void FUN_142751610(const MappingTable* source, const CopyDestination* destination)
{
    MappingIterator first(*source);
    const MappingEntry* last = source->entries ? source->entries + source->capacity : 0;
    for (; first.entry != last; first.Advance())
    {
        CopyMapping(*destination, *first.entry);
    }
}
}   // namespace f4m_142751610

// @f4 0x142751730
namespace f4m_142751730 {
namespace BSScript
{
    class ErrorLogger;

    // src: PC_PDB_2019 0x142705860
    class Stack
    {
    public:
        void DumpVarsPointingAtObjToLog(const char* typeName, unsigned __int64 handle, ErrorLogger& log) const;
    };
}

extern const char DAT_142c4bb83[];

struct BSFixedString
{
    const char* data;

    const char* c_str() const { return data ? data : ""; }
};

struct ObjectTypeInfo
{
    uint8_t unk00[0x40];
    BSFixedString name;     // 40
};

struct VirtualMachine
{
    uint8_t unk00[0x80];
    BSScript::ErrorLogger* errorLogger;    // 80
};

struct StackEntry
{
    uint32_t key;               // 00
    BSScript::Stack* value;     // 08
    StackEntry* next;           // 10
};

// The lambda: logs every stack that refers to the object.
struct DumpStacksFunctor
{
    unsigned __int64 handle;
    VirtualMachine* vm;
    ObjectTypeInfo& type;

    void operator()(const StackEntry& entry) const
    {
        if (entry.value)
            entry.value->DumpVarsPointingAtObjToLog(type.name.c_str(), handle, *vm->errorLogger);
    }
};

struct StackTable
{
    uint32_t unk00;             // 00
    uint32_t uiSize;            // 04
    uint32_t uiFree;            // 08
    uint32_t uiLastFree;        // 0C
    StackEntry* pSentinel;      // 10
    uint64_t unk18;             // 18
    StackEntry* pTable;         // 20

    struct const_iterator
    {
        const_iterator(StackEntry* entry, StackEntry* last) : current(entry), end(last) {}

        const StackEntry& operator*() const { return *current; }

        const_iterator& operator++()
        {
            do
            {
                ++current;
            } while (current < end && !current->next);
            return *this;
        }

        bool operator!=(const const_iterator& other) const { return current != other.current; }

        StackEntry* current;
        StackEntry* end;
    };

    const_iterator begin() const
    {
        StackEntry* first = 0;
        StackEntry* last = 0;
        if (pTable)
        {
            first = pTable;
            last = pTable + uiSize;
            bool found = false;
            while (!found && first < last)
            {
                if (first->next)
                    found = true;
                else
                    ++first;
            }
        }
        return const_iterator(first, last);
    }

    const_iterator end() const
    {
        StackEntry* last = 0;
        if (pTable)
            last = pTable + uiSize;
        return const_iterator(last, last);
    }

    void FUN_142751730(const DumpStacksFunctor& aFunctor) const;
};

void StackTable::FUN_142751730(const DumpStacksFunctor& aFunctor) const
{
    for (const StackEntry& entry : *this)
        aFunctor(entry);
}
}   // namespace f4m_142751730

// @f4 0x1427519f0
namespace f4m_1427519f0 {
// src: PC_PDB_2019 0x1427519f0

struct Entry_1427519f0 {
    uint64_t key;
    void* val;
    Entry_1427519f0* next;
};

struct Iter_1427519f0 {
    Entry_1427519f0* cur;
    Entry_1427519f0* end;

    Iter_1427519f0(Entry_1427519f0* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table_1427519f0 {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry_1427519f0* entries;

    Iter_1427519f0 Begin() const {
        return Iter_1427519f0(entries, cap);
    }

    Entry_1427519f0* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Holder_1427519f0 {
    uint8_t pad00[0x40];
    const char* name;
};

struct Visitor_1427519f0 {
    uint64_t f00;
    void* f08;
    void* f10;
    Holder_1427519f0* f18;
};

extern "C" void __fastcall FUN_142795f70(void* obj, const char* name, uint64_t key, uint64_t f00, void* f08, void* f10);

void FUN_1427519f0(Table_1427519f0* table, Visitor_1427519f0* vis) {
    Iter_1427519f0 it = table->Begin();
    Entry_1427519f0* end = table->End();
    while (it.cur != end) {
        void* v = it.cur->val;
        if (v) {
            uint64_t k = it.cur->key;
            const char* name = vis->f18->name ? vis->f18->name : "";
            FUN_142795f70(v, name, k, vis->f00, vis->f08, vis->f10);
        }
        it.Advance();
    }
}
}   // namespace f4m_1427519f0

// @f4 0x142751ad0
namespace f4m_142751ad0 {
extern "C" void FUN_14274baa0(void* ctx, const uint64_t* key);
struct _142751ad0_Entry {
    uint64_t key;
    _142751ad0_Entry* next;
};

struct _142751ad0_Iter {
    _142751ad0_Entry* cur;
    _142751ad0_Entry* end;

    _142751ad0_Iter(_142751ad0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _142751ad0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _142751ad0_Entry* entries;

    _142751ad0_Iter Begin() const {
        return _142751ad0_Iter(entries, cap);
    }

    _142751ad0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x142751ad0
void _142751ad0_TraverseEntries(_142751ad0_Table* table, void** ctx) {
    _142751ad0_Iter it = table->Begin();
    _142751ad0_Entry* end = table->End();
    while (it.cur != end) {
        FUN_14274baa0(*ctx, &it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_142751ad0

// @f4 0x142751b70
namespace f4m_142751b70 {
int FUN_14275dfa0(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void FUN_142751b70(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = FUN_14275dfa0(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_142751b70

// @f4 0x142751c10
namespace f4m_142751c10 {
// src: PC_PDB_2019 0x142751c10
// BSTScatterTableBase<...>::ForEachImpl<BSScript::Internal::CollectObjectTypesFunctor>

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString&);

    const char* data;
};

struct BSFixedStringArray
{
    uint32_t size;          // 0x00
    uint32_t capacity;      // 0x04
    BSFixedString* data;    // 0x08
};

struct CollectObjectTypesFunctor
{
    BSFixedStringArray* array;  // 0x00
    uint32_t count;             // 0x08

    void operator()(const BSFixedString& key)
    {
        array->data[count] = key;
        ++count;
    }
};

class BSTScatterTableBase
{
public:
    struct Entry
    {
        BSFixedString key;  // 0x00
        uint32_t value;     // 0x08
        Entry* next;        // 0x10
    };

    static bool IsEmpty(const Entry* cur, const Entry* end)
    {
        return cur < end && cur->next == 0;
    }

    uint32_t pad00;       // 0x00
    uint32_t size;        // 0x04
    uint8_t pad08[0x18];  // 0x08
    Entry* entries;       // 0x20
};

void FUN_142751c10(const BSTScatterTableBase& table, CollectObjectTypesFunctor& aFunctor)
{
    BSTScatterTableBase::Entry* it = 0;
    BSTScatterTableBase::Entry* skipEnd = 0;
    if (table.entries)
    {
        it = table.entries;
        skipEnd = it + table.size;
        while (BSTScatterTableBase::IsEmpty(it, skipEnd))
            ++it;
    }

    BSTScatterTableBase::Entry* end = table.entries ? table.entries + table.size : 0;
    while (it != end)
    {
        aFunctor(it->key);
        do
        {
            ++it;
        } while (BSTScatterTableBase::IsEmpty(it, skipEnd));
    }
}
}   // namespace f4m_142751c10

// @f4 0x142751cc0
namespace f4m_142751cc0 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSScript
{
    class ErrorLogger;

    class Stack
    {
    public:
        void DumpDebugInfo(ErrorLogger& arLogger) const;
    };

    namespace Internal
    {
        struct StackIDSetNode
        {
            unsigned int Entries[8];        // +0x00
            StackIDSetNode* pNodes[9];      // +0x20
            unsigned int uiUsedEntries;     // +0x68
        };

        // BSTScrapSet<unsigned int>
        struct StackIDSet
        {
            // src: PC_PDB_2019 (BSTBTreePolicy::NoOpFunctor)
            struct NoOpFunctor
            {
                void operator()(const unsigned int&) const {}
            };

            // Walks down from apNode: a binary search for the first entry that is not below arKey, then either a
            // hit (the functor gets the stored entry) or the child at that position.
            // src: PC_PDB_2019 (BSTBTreePolicy::Search<NoOpFunctor>; its kept copy for unsigned int keys is 0x14022a780)
            template <class Functor>
            static bool Search(const StackIDSetNode* apNode, const unsigned int& arKey, Functor& arFunctor)
            {
                do
                {
                    const unsigned int uiCount = apNode->uiUsedEntries;
                    unsigned int uiLow = 0;
                    unsigned int uiHigh = uiCount;
                    while (uiLow < uiHigh)
                    {
                        const unsigned int uiMid = (uiLow + uiHigh) >> 1;
                        if (arKey <= apNode->Entries[uiMid])
                            uiHigh = uiMid;
                        else
                            uiLow = uiMid + 1;
                    }
                    if (uiHigh < uiCount && apNode->Entries[uiHigh] == arKey)
                    {
                        arFunctor(apNode->Entries[uiHigh]);
                        return true;
                    }
                    apNode = apNode->pNodes[uiHigh];
                } while (apNode);
                return false;
            }

            // src: reasoned
            bool Find(const unsigned int& arKey) const
            {
                NoOpFunctor kFunctor;
                if (!pRoot)
                    return false;
                return Search(pRoot, arKey, kFunctor);
            }

            void* pScrapHeap;               // +0x00
            unsigned int uiActiveEntry;     // +0x08
            unsigned int uiAllocatedSize;   // +0x0C
            StackIDSetNode* pRoot;          // +0x10
            StackIDSetNode* pAvailNodes;    // +0x18
        };
    }
}

// BSTScatterTableEntry<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,...>
struct StackTableEntry
{
    unsigned int uiStackID;         // +0x00
    BSScript::Stack* spStack;       // +0x08
    StackTableEntry* pNext;         // +0x10
};

struct StackTableIterator
{
    StackTableIterator(StackTableEntry* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
    {
        if (apData)
        {
            pEntry = apData;
            pEnd = apData + auiCapacity;
            while (!Done())
                ++pEntry;
        }
    }
    StackTableIterator(StackTableEntry* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
    bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
    StackTableIterator& operator++()
    {
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
        return *this;
    }
    bool operator!=(const StackTableIterator& aRhs) const { return pEntry != aRhs.pEntry; }

    StackTableEntry* pEntry;
    StackTableEntry* pEnd;
};

// BSScript::Internal::`anonymous namespace'::DumpRunningStacksFunctor
struct DumpRunningStacksFunctor
{
    // src: PC_PDB_2019 (its kept copy is 0x14275e390)
    BSContainer::ForEachResult operator()(unsigned int auiStackID, BSScript::Stack* const& akStack)
    {
        if (!kSuspendedStacks.Find(auiStackID))
            akStack->DumpDebugInfo(kLogger);
        return BSContainer::kContinue;
    }
    const BSScript::Internal::StackIDSet& kSuspendedStacks;
    BSScript::ErrorLogger& kLogger;
};

// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::Stack,...>,...,8> >
class StackTable
{
public:
    void FUN_142751cc0(DumpRunningStacksFunctor& aFunctor) const;

    unsigned int uiUnknown00;       // meaning unknown
    unsigned int uiCapacity;        // +0x04
    unsigned int uiFree;            // +0x08
    unsigned int uiLastFree;        // +0x0C
    StackTableEntry* pSentinel;     // +0x10
    char cAllocator;                // +0x18
    StackTableEntry* pTable;        // +0x20
};

// BSTScatterTableBase<...>::ForEachImpl<BSScript::Internal::`anonymous namespace'::DumpRunningStacksFunctor>
void StackTable::FUN_142751cc0(DumpRunningStacksFunctor& aFunctor) const
{
    StackTableIterator it(pTable, uiCapacity);
    StackTableIterator itEnd(pTable ? pTable + uiCapacity : 0);
    for (; it != itEnd; ++it)
        aFunctor(it.pEntry->uiStackID, it.pEntry->spStack);
}
}   // namespace f4m_142751cc0

// @f4 0x142751db0
namespace f4m_142751db0 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


struct BSTSmartPointerIntrusiveRefCount
{
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

namespace BSScript
{
    class Stack
    {
    public:
        // src: reasoned names (the run state and the freeze state)
        enum State
        {
            kRunning = 0
        };
        enum FreezeState
        {
            kUnfrozen = 0,
            kFreezing = 1
        };
        char cStackData[0x68];
        State eState;
        FreezeState eFreezeState;
    };

    namespace Internal
    {
        namespace
        {
            class FreezeStacksFunctor
            {
            public:
                BSContainer::ForEachResult operator()(const unsigned int&, const BSTSmartPointer<Stack>& arspStack)
                {
                    arspStack->eFreezeState = Stack::kFreezing;
                    return BSContainer::kContinue;
                }
            };
        }
    }
}

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSScript::Stack>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSScript::Stack>, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// BSTScatterTableBase<...>::ForEachImpl<BSScript::Internal::FreezeStacksFunctor>; the functor type cannot be named in a matching symbol
// (lambda or anonymous namespace), so the instantiation is written out here.
// src: PC_PDB_2019 0x142751db0
void FUN_142751db0(const TargetTable* apTable, BSScript::Internal::FreezeStacksFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace f4m_142751db0

// @f4 0x142751e30
namespace f4m_142751e30 {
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

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// A counted reference.  src: modding community (Buffout 4 PDB, name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return object; }
    operator T*() const { return object; }

    T* object;
};

namespace BSScript {
// The save and load interface of the script machine.  src: RTTI
class IVMSaveLoadInterface;
// The script machine.  src: RTTI
class IVirtualMachine;

// A script call stack.  src: modding community (Buffout 4 PDB, name)
class Stack {
public:
    // BSScript::Stack::PreSave  // src: modding community (Buffout 4 PDB)
    void FUN_142704440(IVMSaveLoadInterface& saveLoad, IVirtualMachine& vm);
};
}

// A hash table: stack ids to stacks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class StackTable {
public:
    struct Entry {
        uint32_t key;
        BSTSmartPointer<BSScript::Stack> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSScript::Internal::`anonymous_namespace'::PreSaveFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_142751e30(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace BSScript {
namespace Internal {
namespace {
// Gets each stack ready to be saved.  src: modding community (Buffout 4 PDB, name)
struct PreSaveFunctor {
    BSContainer::ForEachResult operator()(uint32_t& id, BSTSmartPointer<Stack>& stack)
    {
        if (stack) {
            stack->FUN_142704440(saveLoad, vm);
        }
        return BSContainer::kContinue;
    }

    IVMSaveLoadInterface& saveLoad;
    IVirtualMachine& vm;
};
}
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void StackTable::FUN_142751e30<BSScript::Internal::PreSaveFunctor>(BSScript::Internal::PreSaveFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_142751e30

// @f4 0x142751ed0
namespace f4m_142751ed0 {
// src: reasoned - visits every tagged entry of a bucket table.

struct Bucket
{
    char m_pad0[8];
    unsigned int m_count;
    unsigned int m_capacity;
    union
    {
        void** m_pItems;
        unsigned long long m_inline;
    };
    void* m_pOccupied;
};

struct Container
{
    unsigned int m_unknown0;
    unsigned int m_count;
    char m_pad[0x20 - 8];
    Bucket* m_pData;
};

struct Ctx
{
    void* m_p0;
    char m_pad[8];
    unsigned int m_counter;
};

void FUN_1426ec190(void* item, void* ctx);

void FUN_142751ed0(Container* self, Ctx* ctx)
{
    Bucket* data = self->m_pData;
    Bucket* p = 0;
    Bucket* end = 0;

    if (data)
    {
        p = data;
        end = p + self->m_count;

        for (;;)
        {
            bool stop = p >= end || p->m_pOccupied != 0;
            if (stop)
                break;
            ++p;
        }
    }

    Bucket* limit = self->m_pData ? self->m_pData + self->m_count : 0;

    while (p != limit)
    {
        unsigned int count = p->m_count;
        void** items = count > 1 ? (void**)p->m_pItems : (void**)&p->m_pItems;
        unsigned int i = 0;

        if (count != 0)
        {
            do
            {
                ++ctx->m_counter;
                void* value = items[i];
                value = (void*)((unsigned long long)value & ~1ULL);
                if (value)
                    FUN_1426ec190(value, ctx->m_p0);
                ++i;
            } while (i < p->m_count);
        }

        do
        {
            ++p;
        } while (p < end && p->m_pOccupied == 0);
    }
}
}   // namespace f4m_142751ed0

// @f4 0x142751fa0
namespace f4m_142751fa0 {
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

namespace BSScript {
// The save and load interface of the script machine.  src: RTTI
class IVMSaveLoadInterface;

namespace Internal {
// The relay of a script event.  src: RTTI
class EventRelay {
public:
    // BSScript::Internal::EventRelay::PreSave  // src: modding community (Buffout 4 PDB)
    void FUN_142795620(IVMSaveLoadInterface& saveLoad);
};
}
}

// A hash table: event ids to event relays.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class EventRelayTable {
public:
    struct Entry {
        uint64_t key;
        BSTSmartPointer<BSScript::Internal::EventRelay> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSScript::Internal::`anonymous_namespace'::PreSaveFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_142751fa0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace BSScript {
namespace Internal {
namespace {
// Gets each event relay ready to save.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct PreSaveFunctor {
    BSContainer::ForEachResult operator()(uint64_t& id, BSTSmartPointer<EventRelay>& relay)
    {
        if (relay.get()) {
            relay->FUN_142795620(saveLoad);
        }
        return BSContainer::kContinue;
    }

    IVMSaveLoadInterface& saveLoad;
};
}
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void EventRelayTable::FUN_142751fa0<BSScript::Internal::PreSaveFunctor>(BSScript::Internal::PreSaveFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_142751fa0
