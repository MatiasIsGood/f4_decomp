// src/f4staging/f4blk_140530000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x14053e060
namespace f4m_14053e060 {
class Visitor
{
public:
    uint32_t FUN_140534e40(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t FUN_14053e060(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::FUN_14053e060(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->FUN_140534e40(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14053e060

// @f4 0x14053e0e0
namespace f4m_14053e0e0 {
struct ReferenceForm;
struct AliasData;
struct AliasVisitor;
struct AliasFilter;
struct AliasResult;

struct AliasEntry
{
    ReferenceForm* reference;
    AliasData* aliases;
};

struct AliasVisitOptions
{
    AliasVisitor* visitor;
    AliasFilter* filter;
    AliasResult* result;
};

struct AliasVisit
{
    ReferenceForm** reference;
    AliasVisitor* visitor;
    AliasFilter* filter;
    AliasResult* result;
};

void FUN_140540610(AliasEntry* entry, const AliasVisit& visit);

struct AliasEntries
{
    AliasEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    AliasEntry* Iterator(uint32_t index, uint32_t entryCount)
    {
        AliasEntry* position = 0;
        if (entryCount)
        {
            position = entries + index;
        }
        return position;
    }
};

uint32_t FUN_14053e0e0(AliasEntries* aliases, const AliasVisitOptions& options)
{
    const uint32_t count = aliases->count;
    AliasEntry* first = aliases->Iterator(0, count);
    AliasEntry* last = aliases->Iterator(count, count);
    for (; first != last; ++first)
    {
        ReferenceForm* reference = first->reference;
        if (reference)
        {
            AliasVisit visit = { &reference, options.visitor, options.filter, options.result };
            FUN_140540610(first, visit);
        }
    }
    return 1;
}
}   // namespace f4m_14053e0e0

// @f4 0x14053e170
namespace f4m_14053e170 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead: re-entrant for the thread that holds the write lock
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class TableVisitor;
class TableKeyVisitor;  // is given the key it looks for

// A BSTArray of 16-byte entries.
class TableEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Calls the visitor on each entry until it asks to stop. The game keeps no unwind state across this call,
    // so it is declared as not throwing.
    void FUN_14053e0e0(TableVisitor& visitor) throw();
    void FUN_14053ed50(TableKeyVisitor& visitor) throw();  // the same walk with a visitor that holds a key
};

// src: reasoned name. An object that keeps a BSTArray of 16-byte entries at +0x58 behind a reader/writer lock
// at +0x78 (the same layout as the locked entry list of the 0x140510000 block).
class LockedEntryTable {
public:
    void FUN_14053e170(TableVisitor& visitor);
    void FUN_14053edf0(TableKeyVisitor& visitor);

    char unk00[0x58];
    TableEntryArray entries;  // 58
    char unk70[0x8];
    BSReadWriteLock lock;     // 78
};

// Visits every entry while holding the read lock.
void LockedEntryTable::FUN_14053e170(TableVisitor& visitor)
{
    BSAutoReadLock locker(&lock);
    entries.FUN_14053e0e0(visitor);
}
}   // namespace f4m_14053e170

// @f4 0x14053e1c0
namespace f4m_14053e1c0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140539840(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_14053e1c0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140539840(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14053e1c0

// @f4 0x14053e230
namespace f4m_14053e230 {
// addr: 0x14053e230
// src: public PC_PDB_2019 0x14053e230

namespace BSContainer
{
enum ForEachResult_14053e230 { kStop = 0, kContinue = 1 };
}

class BSFixedString_14053e230
{
public:
    const char* FUN_141b41fe0() const;   // QString
    void* pData;
};

const char* FUN_140053f30(const char* apString, const char* apSubString);   // BSstristr

struct NiNode_14053e230
{
    char pad00[0x10];
    BSFixedString_14053e230 name;
};

struct FindNodeLambda_14053e230
{
    const char* pName;
    NiNode_14053e230*& rpFound;

    BSContainer::ForEachResult_14053e230 operator()(NiNode_14053e230* const& arpNode) const
    {
        if (FUN_140053f30(arpNode->name.FUN_141b41fe0(), pName))
            rpFound = arpNode;
        return rpFound == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};

class NodeArray_14053e230
{
public:
    NiNode_14053e230** pData;
    uint32_t uiCapacity;
    uint32_t uiPad0c;
    uint32_t uiSize;

    NiNode_14053e230** begin() const { return uiSize == 0 ? 0 : pData; }
    NiNode_14053e230** end() const { return uiSize == 0 ? 0 : pData + uiSize; }

    BSContainer::ForEachResult_14053e230 FUN_14053e230(const FindNodeLambda_14053e230& arFunctor) const;
};

BSContainer::ForEachResult_14053e230 NodeArray_14053e230::FUN_14053e230(const FindNodeLambda_14053e230& arFunctor) const
{
    BSContainer::ForEachResult_14053e230 eResult = BSContainer::kContinue;
    NiNode_14053e230** pIter = begin();
    NiNode_14053e230** pEnd = end();
    for (; pIter != pEnd; ++pIter)
    {
        eResult = arFunctor(*pIter);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_14053e230

// @f4 0x14053e2e0
namespace f4m_14053e2e0 {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}

enum QUEST_OBJECTIVE_STATE {
    QOS_DISPLAYED = 1,
    QOS_COMPLETED_DISPLAYED = 3,
};

// src: PDB 1.10.155
struct BGSQuestObjective {
    void SetState(QUEST_OBJECTIVE_STATE state);
};

// The lambda passed to ForEach has no captures.
struct QuestObjectiveFunctor {
};

// BSTArray<T, Allocator>: the allocator's block members come first, the
// element-count base second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const
    {
        if (size == 0)
            return nullptr;
        return (T*)data;
    }

    T* end() const
    {
        if (size == 0)
            return nullptr;
        return (T*)data + size;
    }
};

struct ObjectiveCursor {
    BGSQuestObjective** p;
};

// BSTArray<BGSQuestObjective *,BSTArrayHeapAllocator>::ForEach<<lambda_6a8ffa4d74489b61d42f742f3337dc81> >
// src: PC_PDB_2019 0x14053e2e0
BSContainer::ForEachResult FUN_14053e2e0(const BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>* pArray,
                                         const QuestObjectiveFunctor* /*functor*/)
{
    ObjectiveCursor first = { pArray->begin() };
    BGSQuestObjective** last = pArray->end();
    for (; first.p != last; ++first.p) {
        BGSQuestObjective* objective = *first.p;
        objective->SetState(QOS_DISPLAYED);
        objective->SetState(QOS_COMPLETED_DISPLAYED);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_14053e2e0

// @f4 0x14053e350
namespace f4m_14053e350 {
struct VisitEntry;

struct EntryVisitor;
extern "C" int FUN_140539400(EntryVisitor*, VisitEntry* const*);

struct VisitArray {
    VisitEntry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

int FUN_14053e350(const VisitArray* array, EntryVisitor* visitor)
{
    VisitEntry** end = 0;
    VisitEntry** entry = end;
    if (array->count)
        entry = array->entries;
    if (array->count)
        end = array->entries + array->count;

    int result = 1;
    for (; entry != end; ++entry) {
        const int status = FUN_140539400(visitor, entry);
        result = status;
        if (status != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14053e350

// @f4 0x14053e500
namespace f4m_14053e500 {
struct NameString;
const char* FUN_141b41fe0(NameString* name);

struct NameBlock {
    NameString* names[32];
    NameBlock* next;
};

struct JoinContext {
    bool* first;
    char* buffer;
    const char** separator;
};

struct NameList {
    uint32_t FUN_14053e500(JoinContext* context);

    uint64_t unk00;
    NameBlock* head;
    uint8_t unk10[0x20];
    NameString** firstName;
    uint32_t count;
};

// Joins every name into the context buffer, separated.
uint32_t NameList::FUN_14053e500(JoinContext* context) {
    NameBlock* block = head;
    uint32_t remaining = count;
    NameString** item = firstName;
    NameString** blockEnd = reinterpret_cast<NameString**>(&block->next);
    while (remaining) {
        --remaining;
        if (!*context->first) {
            strcat_s(context->buffer, 0x100, *context->separator);
        }
        strcat_s(context->buffer, 0x100, FUN_141b41fe0(reinterpret_cast<NameString*>(item)));
        *context->first = false;
        ++item;
        if (item >= blockEnd) {
            block = block->next;
            if (block) {
                item = block->names;
                blockEnd = reinterpret_cast<NameString**>(&block->next);
            }
        }
    }
    return 1;
}
}   // namespace f4m_14053e500

// @f4 0x14053e5c0
namespace f4m_14053e5c0 {
struct VisitedItem3e5c0;

// The visitor call for one element; it returns 1 to go on.
int FUN_1405389d0(void* a_visitor, VisitedItem3e5c0** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArray3e5c0
{
	void*               unk00;       // 00
	VisitedItem3e5c0**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItem3e5c0** begin() { return empty() ? 0 : m_data; }
	VisitedItem3e5c0** end() { return empty() ? 0 : m_data + m_size; }

	int FUN_14053e5c0(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArray3e5c0::FUN_14053e5c0(void* a_visitor)
{
	int result = 1;
	for (VisitedItem3e5c0*& item : *this) {
		result = FUN_1405389d0(a_visitor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace f4m_14053e5c0

// @f4 0x14053e630
namespace f4m_14053e630 {
struct VisitedItem3e630;

// The visitor call for one element; it returns 1 to go on.
int FUN_140538e10(void* a_visitor, VisitedItem3e630** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArray3e630
{
	void*               unk00;       // 00
	VisitedItem3e630**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItem3e630** begin() { return empty() ? 0 : m_data; }
	VisitedItem3e630** end() { return empty() ? 0 : m_data + m_size; }

	int FUN_14053e630(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArray3e630::FUN_14053e630(void* a_visitor)
{
	int result = 1;
	for (VisitedItem3e630*& item : *this) {
		result = FUN_140538e10(a_visitor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace f4m_14053e630

// @f4 0x14053e920
namespace f4m_14053e920 {
struct Entry;
struct Visitor;

struct EntryArray
{
    Entry** entries;
    uint64_t capacity;
    uint32_t count;
};

uint32_t FUN_14053a0c0(Visitor* visitor, Entry* const& entry);

uint32_t FUN_14053e920(const EntryArray* array, Visitor* visitor)
{
    Entry** end = 0;
    Entry** current = end;
    if (array->count)
        current = array->entries;
    if (array->count)
        end = array->entries + array->count;

    uint32_t result = 1;
    for (; current != end; ++current)
    {
        const uint32_t status = FUN_14053a0c0(visitor, *current);
        result = status;
        if (status != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14053e920

// @f4 0x14053ead0
namespace f4m_14053ead0 {
struct VisitedItem3ead0;

// The visitor call for one element; it returns 1 to go on.
int FUN_1405380d0(void* a_visitor, VisitedItem3ead0** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArray3ead0
{
	void*               unk00;       // 00
	VisitedItem3ead0**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItem3ead0** begin() { return empty() ? 0 : m_data; }
	VisitedItem3ead0** end() { return empty() ? 0 : m_data + m_size; }

	int FUN_14053ead0(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArray3ead0::FUN_14053ead0(void* a_visitor)
{
	int result = 1;
	for (VisitedItem3ead0*& item : *this) {
		result = FUN_1405380d0(a_visitor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace f4m_14053ead0

// @f4 0x14053eb40
namespace f4m_14053eb40 {
struct VisitedItem3eb40;

// The visitor call for one element; it returns 1 to go on.
int FUN_140538550(void* a_visitor, VisitedItem3eb40** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArray3eb40
{
	void*               unk00;       // 00
	VisitedItem3eb40**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItem3eb40** begin() { return empty() ? 0 : m_data; }
	VisitedItem3eb40** end() { return empty() ? 0 : m_data + m_size; }

	int FUN_14053eb40(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArray3eb40::FUN_14053eb40(void* a_visitor)
{
	int result = 1;
	for (VisitedItem3eb40*& item : *this) {
		result = FUN_140538550(a_visitor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace f4m_14053eb40

// @f4 0x14053ebb0
namespace f4m_14053ebb0 {
// src: reasoned name. An object that holds a reference-counted pointer at +0x28; 0x140f5d870 clears it.
class HandleHolder {
public:
    void FUN_140f5d870();  // drops the reference at +0x28
};

// One entry of the array: a key and the object it maps to.
struct HolderEntry {
    void* key;             // 00
    HandleHolder* holder;  // 08
};

// src: reasoned name. A BSTArray of key/holder entries.
class HolderArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t FUN_14053ebb0();

    HolderEntry* Entries() const { return static_cast<HolderEntry*>(data); }
};

// Drops the reference of every entry's holder; always reports that the walk may go on.
uint32_t HolderArray::FUN_14053ebb0()
{
    HolderEntry* end = 0;
    HolderEntry* begin = 0;
    if (size) {
        begin = Entries();
        end = begin + size;
    }
    for (HolderEntry* entry = begin; entry != end; ++entry) {
        entry->holder->FUN_140f5d870();
    }
    return 1;
}
}   // namespace f4m_14053ebb0

// @f4 0x14053ec00
namespace f4m_14053ec00 {
int FUN_140535cb0( void* target, uint32_t* item );

struct UInt32ArrayOwner // src: reasoned
{
    uint64_t unk00;
    uint32_t* data;
    uint32_t capacity;
    uint32_t unk14;
    uint32_t size;

    bool empty() const
    {
        return size == 0;
    }

    uint32_t* begin() const
    {
        return empty() ? nullptr : data;
    }

    uint32_t* end() const
    {
        return empty() ? nullptr : ( data + size );
    }

    int FUN_14053ec00( void* target ) const;
};

int UInt32ArrayOwner::FUN_14053ec00( void* target ) const
{
    int status = 1;
    uint32_t* it = begin();
    uint32_t* last = end();
    while ( it != last )
    {
        status = FUN_140535cb0( target, it );
        if ( status != 1 )
        {
            break;
        }
        ++it;
    }
    return status;
}
}   // namespace f4m_14053ec00

// @f4 0x14053ec70
namespace f4m_14053ec70 {
class ArrayElement;

uint32_t FUN_14053f4e0(ArrayElement* element, void* first, void* second);  // visits one element with both values

// src: reasoned name. What the walk hands to each element: two values the caller set up.
struct ElementPairVisitor {
    void* first;   // 00
    void* second;  // 08
};

// src: reasoned name. A BSTArray of element pointers.
class ElementPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t FUN_14053ec70(ElementPairVisitor& visitor);

    ArrayElement** Items() const { return static_cast<ArrayElement**>(data); }
};

// Visits each element with the visitor's values until one asks to stop, and returns that answer (1 when the
// walk reached the end).
uint32_t ElementPointerArray::FUN_14053ec70(ElementPairVisitor& visitor)
{
    ArrayElement** it = size == 0 ? 0 : Items();
    ArrayElement** end = size == 0 ? 0 : Items() + size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = FUN_14053f4e0(*it, visitor.first, visitor.second);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14053ec70

// @f4 0x14053ecf0
namespace f4m_14053ecf0 {
// Applies FUN_140545fb0 to every pointer in an array, passing the same context each time; always returns 1
// (continue). Reached only through a pointer table, so its real name is unknown.

struct Element;
struct Context;
void FUN_140545fb0(Element* element, Context* context);

template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    T** begin() { T** p = 0; if (size) p = (T**)data; return p; }
    T** end() { T** p = 0; if (size) p = (T**)data + size; return p; }
};

int FUN_14053ecf0(PointerArray<Element>& elements, Context* const& context)
{
    for (Element** it = elements.begin(), **last = elements.end(); it != last; ++it)
        FUN_140545fb0(*it, context);
    return 1;
}
}   // namespace f4m_14053ecf0

// @f4 0x14053ed50
namespace f4m_14053ed50 {
struct Element_14053ed50
{
    char pad00[0x10];
};

struct Context_14053ed50
{
    void* value0;
    void* value8;
};

struct FunctorLocal_14053ed50
{
    void* value0;
    Element_14053ed50* current;
    void* value8;
    int* zero;
};

struct Array_14053ed50
{
    Element_14053ed50* data;   // +0x00
    char pad08[0x08];
    uint32_t size;             // +0x10

    bool empty() const { return size == 0; }
    Element_14053ed50* begin() const { return empty() ? 0 : data; }
    Element_14053ed50* end() const { return empty() ? 0 : data + size; }
};

void FUN_1405404a0(Element_14053ed50* element, FunctorLocal_14053ed50* local);

int FUN_14053ed50(Array_14053ed50* self, Context_14053ed50* context)
{
    Element_14053ed50* current = self->begin();
    Element_14053ed50* limit = self->end();

    while (current != limit)
    {
        int zero = 0;
        FunctorLocal_14053ed50 local;
        local.value0 = context->value0;
        local.current = current;
        local.value8 = context->value8;
        local.zero = &zero;

        FUN_1405404a0(current, &local);
        ++current;
    }
    return 1;
}
}   // namespace f4m_14053ed50

// @f4 0x14053edf0
namespace f4m_14053edf0 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead: re-entrant for the thread that holds the write lock
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class TableVisitor;
class TableKeyVisitor;  // is given the key it looks for

// A BSTArray of 16-byte entries.
class TableEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Calls the visitor on each entry until it asks to stop. The game keeps no unwind state across this call,
    // so it is declared as not throwing.
    void FUN_14053e0e0(TableVisitor& visitor) throw();
    void FUN_14053ed50(TableKeyVisitor& visitor) throw();  // the same walk with a visitor that holds a key
};

// src: reasoned name. An object that keeps a BSTArray of 16-byte entries at +0x58 behind a reader/writer lock
// at +0x78 (the same layout as the locked entry list of the 0x140510000 block).
class LockedEntryTable {
public:
    void FUN_14053e170(TableVisitor& visitor);
    void FUN_14053edf0(TableKeyVisitor& visitor);

    char unk00[0x58];
    TableEntryArray entries;  // 58
    char unk70[0x8];
    BSReadWriteLock lock;     // 78
};

// Visits the entries with a keyed visitor while holding the read lock.
void LockedEntryTable::FUN_14053edf0(TableKeyVisitor& visitor)
{
    BSAutoReadLock locker(&lock);
    entries.FUN_14053ed50(visitor);
}
}   // namespace f4m_14053edf0

// @f4 0x14053ee40
namespace f4m_14053ee40 {
class Visitor;

extern "C" void FUN_14053c7b0(Visitor* visitor, uint32_t* item);

class ItemArray
{
public:
    uint32_t FUN_14053ee40(Visitor* const& visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_14053ee40(Visitor* const& visitor)
{
    uint32_t* current = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (; current != end; ++current)
        FUN_14053c7b0(visitor, current);
    return 1;
}
}   // namespace f4m_14053ee40

// @f4 0x14053eea0
namespace f4m_14053eea0 {
struct FormIdSet;

struct FormIdCollector
{
    FormIdSet* set;
};

struct FormIdArray
{
    const uint32_t* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    const uint32_t* GetIterator(uint32_t index, uint32_t size) const
    {
        const uint32_t* iterator = 0;
        if (size)
            iterator = entries + index;
        return iterator;
    }

    uint32_t FUN_14053eea0(FormIdCollector& collector) const;
};

void FUN_14053c7b0(FormIdSet* set, const uint32_t& formId);

uint32_t FormIdArray::FUN_14053eea0(FormIdCollector& collector) const
{
    const uint32_t size = count;
    const uint32_t* current = GetIterator(0, size);
    const uint32_t* end = GetIterator(size, size);
    for (; current != end; ++current)
        FUN_14053c7b0(collector.set, *current);
    return 1;
}
}   // namespace f4m_14053eea0

// @f4 0x14053ef00
namespace f4m_14053ef00 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140539c80(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_14053ef00(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140539c80(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14053ef00

// @f4 0x14053ef70
namespace f4m_14053ef70 {
// src: PC_PDB_2019 0x14053ef70

class ConsoleLog
{
public:
	void PrintLine(const char* a_format, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

// Form with the name accessor at vtable slot 58 (+0x1d0).
class BGSLocation14053ef70
{
public:
	virtual void vf00();
	virtual void vf01();
	virtual void vf02();
	virtual void vf03();
	virtual void vf04();
	virtual void vf05();
	virtual void vf06();
	virtual void vf07();
	virtual void vf08();
	virtual void vf09();
	virtual void vf10();
	virtual void vf11();
	virtual void vf12();
	virtual void vf13();
	virtual void vf14();
	virtual void vf15();
	virtual void vf16();
	virtual void vf17();
	virtual void vf18();
	virtual void vf19();
	virtual void vf20();
	virtual void vf21();
	virtual void vf22();
	virtual void vf23();
	virtual void vf24();
	virtual void vf25();
	virtual void vf26();
	virtual void vf27();
	virtual void vf28();
	virtual void vf29();
	virtual void vf30();
	virtual void vf31();
	virtual void vf32();
	virtual void vf33();
	virtual void vf34();
	virtual void vf35();
	virtual void vf36();
	virtual void vf37();
	virtual void vf38();
	virtual void vf39();
	virtual void vf40();
	virtual void vf41();
	virtual void vf42();
	virtual void vf43();
	virtual void vf44();
	virtual void vf45();
	virtual void vf46();
	virtual void vf47();
	virtual void vf48();
	virtual void vf49();
	virtual void vf50();
	virtual void vf51();
	virtual void vf52();
	virtual void vf53();
	virtual void vf54();
	virtual void vf55();
	virtual void vf56();
	virtual void vf57();
	virtual const char* GetName();

	uint64_t unk08;
	uint32_t unk10;
	uint32_t m_formID;
};

struct LocationArray14053ef70
{
	void*                   unk00;       // 00
	BGSLocation14053ef70**  m_data;      // 08
	uint32_t                m_capacity;  // 10
	uint32_t                unk14;       // 14
	uint32_t                m_size;      // 18

	bool empty() const { return m_size == 0; }

	BGSLocation14053ef70** begin() { return empty() ? 0 : m_data; }
	BGSLocation14053ef70** end() { return empty() ? 0 : m_data + m_size; }

	int FUN_14053ef70();
};

struct LocationIterator14053ef70
{
	BGSLocation14053ef70** pCurr;
};

int LocationArray14053ef70::FUN_14053ef70()
{
	LocationIterator14053ef70 it = { begin() };
	BGSLocation14053ef70** last = end();
	for (; it.pCurr != last; ++it.pCurr) {
		ConsoleLog* log = DAT_1458e0ae0;
		uint32_t id = (*it.pCurr)->m_formID;
		const char* name = (*it.pCurr)->GetName();
		log->PrintLine("-%s (%08X)", name, id);
	}
	return 1;
}
}   // namespace f4m_14053ef70
