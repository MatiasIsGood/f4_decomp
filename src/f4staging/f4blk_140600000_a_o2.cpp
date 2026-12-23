// src/f4staging/f4blk_140600000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

// @f4 0x14060a0a0
namespace f4m_14060a0a0 {
struct CharacterTintEntry14060a0a0
{
    uint8_t unknown00[0x1c];
    uint16_t key;
};

struct CharacterTintGroup14060a0a0
{
    uint8_t unknown00[0x10];
    uint64_t entries;
    uint8_t unknown18[0x8];
    uint32_t entryCount;
};

struct CharacterTintGroupArray14060a0a0
{
    uint64_t entries;
    uint8_t unknown08[0x8];
    uint32_t entryCount;
};

struct CharacterTintQuery14060a0a0
{
    const uint16_t* key;
    CharacterTintEntry14060a0a0** found;
};

struct CharacterTintFunctor14060a0a0
{
    uint32_t* keepGoing;
    CharacterTintQuery14060a0a0* query;
};

struct CharacterTintGroupIterator14060a0a0
{
    CharacterTintGroup14060a0a0** current;
    CharacterTintGroupIterator14060a0a0(CharacterTintGroup14060a0a0** at) : current(at) {}
    bool operator!=(const CharacterTintGroupIterator14060a0a0& other) const { return current != other.current; }
    void operator++() { ++current; }
    CharacterTintGroup14060a0a0* operator*() const { return *current; }
};

struct CharacterTintEntryIterator14060a0a0
{
    CharacterTintEntry14060a0a0** current;
    CharacterTintEntryIterator14060a0a0(CharacterTintEntry14060a0a0** at) : current(at) {}
    bool operator!=(const CharacterTintEntryIterator14060a0a0& other) const { return current != other.current; }
    void operator++() { ++current; }
    CharacterTintEntry14060a0a0* operator*() const { return *current; }
};

// src: PC_PDB_2019 0x14060a0a0
uint32_t FUN_14060a0a0(CharacterTintGroupArray14060a0a0* groups, CharacterTintFunctor14060a0a0* functor)
{
    CharacterTintGroupIterator14060a0a0 it = CharacterTintGroupIterator14060a0a0(groups->entryCount == 0 ? 0 : reinterpret_cast<CharacterTintGroup14060a0a0**>(groups->entries));
    CharacterTintGroupIterator14060a0a0 end = CharacterTintGroupIterator14060a0a0(groups->entryCount == 0 ? 0 : reinterpret_cast<CharacterTintGroup14060a0a0**>(groups->entries) + groups->entryCount);
    if (it != end) {
        uint32_t result;
        do {
            CharacterTintGroup14060a0a0* group = *it;
            uint32_t* keepGoing = functor->keepGoing;
            CharacterTintQuery14060a0a0* query = functor->query;
            CharacterTintEntryIterator14060a0a0 entryIt = CharacterTintEntryIterator14060a0a0(group->entryCount == 0 ? 0 : reinterpret_cast<CharacterTintEntry14060a0a0**>(group->entries));
            CharacterTintEntryIterator14060a0a0 entryEnd = CharacterTintEntryIterator14060a0a0(group->entryCount == 0 ? 0 : reinterpret_cast<CharacterTintEntry14060a0a0**>(group->entries) + group->entryCount);
            for (; entryIt != entryEnd; ++entryIt) {
                CharacterTintEntry14060a0a0* entry = *entryIt;
                if (entry->key == *query->key)
                    *query->found = entry;
                *keepGoing = *query->found == 0;
                if (*keepGoing != 1)
                    break;
            }
            result = *functor->keepGoing;
            if (result != 1)
                break;
            ++it;
        } while (it != end);
        return result;
    }
    return 1;
}
}   // namespace f4m_14060a0a0

// @f4 0x14060a170
namespace f4m_14060a170 {
struct BGSCharacterTintEntry14060a170
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void method(void* target) = 0;
};

struct LambdaTarget14060a170
{
    void* value;
};

struct Lambda14060a170
{
    LambdaTarget14060a170* target;
};

struct EntryArray14060a170
{
    BSTArrayHeapAllocator items;
    BSTArrayBase itemCount;

    struct Iterator
    {
        BGSCharacterTintEntry14060a170** current;
        Iterator(BGSCharacterTintEntry14060a170** at) : current(at) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        void operator++() { ++current; }
        BGSCharacterTintEntry14060a170* operator*() const { return *current; }
    };

    Iterator begin() { return Iterator(itemCount.size == 0 ? 0 : static_cast<BGSCharacterTintEntry14060a170**>(items.data)); }
    Iterator end() { return Iterator(itemCount.size == 0 ? 0 : static_cast<BGSCharacterTintEntry14060a170**>(items.data) + itemCount.size); }
};

// src: PC_PDB_2019 0x14060a170
int FUN_14060a170(EntryArray14060a170* array, Lambda14060a170 const& functor)
{
    for (EntryArray14060a170::Iterator it = array->begin(), end = array->end(); it != end; ++it) {
        (*it)->method(functor.target->value);
    }
    return 1;
}
}   // namespace f4m_14060a170

// @f4 0x14060a1d0
namespace f4m_14060a1d0 {
// addr: 0x14060a1d0
// src: public symbol PC_PDB_2019 0x14060a1d0
// BSTArray<BGSCharacterTint::Template::Group*,BSTArrayHeapAllocator>::ForEach<<lambda_df889c6879e79c6a09d8e88334df9ee7> >

namespace BSContainer {
enum ForEachResult_14060a1d0 { kStop = 0, kContinue = 1 };
}

template <class T>
class BSTArrayIterator_14060a1d0
{
public:
    T* p;
    BSTArrayIterator_14060a1d0(T* ap) : p(ap) {}
    T& operator*() const { return *p; }
    BSTArrayIterator_14060a1d0& operator++() { ++p; return *this; }
    bool operator!=(const BSTArrayIterator_14060a1d0& o) const { return p != o.p; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray_14060a1d0 : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator_14060a1d0<T> iterator;
    bool empty() const { return size == 0; }
    iterator begin() const
    {
        if (empty())
            return iterator(0);
        return iterator(static_cast<T*>(data));
    }
    iterator end() const
    {
        if (empty())
            return iterator(0);
        return iterator(static_cast<T*>(data) + size);
    }
    template <class F>
    BSContainer::ForEachResult_14060a1d0 ForEach(const F& functor) const
    {
        iterator it = begin();
        const iterator last = end();
        for (; it != last; ++it)
        {
            if (functor(*it) != BSContainer::kContinue)
                return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

namespace BGSCharacterTint {
namespace Template {
    class Entry_14060a1d0
    {
    public:
        virtual ~Entry_14060a1d0();
        virtual void V1();
        virtual void InitItem(void* apForm);
    };
    class Group_14060a1d0
    {
    public:
        char pad[0x10];
        BSTArray_14060a1d0<Entry_14060a1d0*> Entries;
    };
}
}

struct InnerLambda_14060a1d0
{
    void*** pppTarget;
    BSContainer::ForEachResult_14060a1d0 operator()(BGSCharacterTint::Template::Entry_14060a1d0* apEntry) const
    {
        apEntry->InitItem(**pppTarget);
        return BSContainer::kContinue;
    }
};

struct Lambda_14060a1d0
{
    void*** pppTarget;
    BSContainer::ForEachResult_14060a1d0 operator()(BGSCharacterTint::Template::Group_14060a1d0* apGroup) const
    {
        InnerLambda_14060a1d0 f = { pppTarget };
        apGroup->Entries.ForEach(f);
        return BSContainer::kContinue;
    }
};

struct GroupArray_14060a1d0 : public BSTArray_14060a1d0<BGSCharacterTint::Template::Group_14060a1d0*>
{
    BSContainer::ForEachResult_14060a1d0 FUN_14060a1d0(const Lambda_14060a1d0& functor) const;
};

BSContainer::ForEachResult_14060a1d0 GroupArray_14060a1d0::FUN_14060a1d0(const Lambda_14060a1d0& functor) const
{
    iterator it = begin();
    const iterator last = end();
    for (; it != last; ++it)
    {
        if (functor(*it) != BSContainer::kContinue)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_14060a1d0

// @f4 0x14060a280
namespace f4m_14060a280 {
struct VisitorNode;
struct VisitContext
{
    void* firstArgument;
    void* secondArgument;
};

struct VisitorNodes
{
    VisitorNode** entries;
    uint64_t allocationState;
    uint32_t count;

    VisitorNode** GetIterator(uint32_t index, uint32_t entryCount) const
    {
        VisitorNode** result = 0;
        if (entryCount)
            result = entries + index;
        return result;
    }
};

int32_t FUN_14060a400(VisitorNode* node, void* firstArgument, void* secondArgument);

int32_t FUN_14060a280(const VisitorNodes* nodes, const VisitContext* context)
{
    uint32_t count = nodes->count;
    VisitorNode** current = nodes->GetIterator(0, count);
    VisitorNode** end = nodes->GetIterator(count, count);
    int32_t result = 1;
    for (; current != end; ++current)
    {
        int32_t status = FUN_14060a400(*current, context->firstArgument, context->secondArgument);
        result = status;
        if (status != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14060a280

// @f4 0x14060a300
namespace f4m_14060a300 {
class ActorValueInfo
{
	public:
		uint8_t unk000[0x16c];   // 000
		uint32_t uiFlags;        // 16c
		uint32_t eType;          // 170
};

class BGSPropertySheet
{
	public:
		void SetPropertyValue( const ActorValueInfo& arInfo, float afValue );
};

template <class T> class BSTSingletonImplicit
{
	public:
		static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
	public:
		enum AVType { AVTYPE_ALL = 0xa };


		ActorValueInfo* pInfoA[0x87];                              // 000
		BSTArray<ActorValueInfo*, BSTArrayHeapAllocator> AllA;      // 438
};

class TESDataHandler
{
	public:
		uint8_t unk000[0x998];                                     // 000
		BSTArray<ActorValueInfo*, BSTArrayHeapAllocator> AVInfoA;   // 998
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler::pinstanceS

class TESRace
{
	public:
		uint8_t unk000[0xa8];               // 000
		BGSPropertySheet PropertySheet;     // a8
};

// The lambda TESRace.cpp passes (<lambda_883289dd00b3acab3ed2c1ca5ae5eb98>): it captures the race.
struct ResetRacePropertyFunctor
{
	void operator()( ActorValueInfo* apInfo ) const { pRace->PropertySheet.SetPropertyValue( *apInfo, 0.0f ); }

	TESRace* pRace;   // 00
};

typedef BSTArray<ActorValueInfo*, BSTArrayHeapAllocator> AVInfoArray;
inline ActorValueInfo** AVBegin( AVInfoArray& arArray ) { ActorValueInfo** p = 0; if ( arArray.size ) p = static_cast<ActorValueInfo**>( arArray.data ); return p; }
inline ActorValueInfo** AVEnd( AVInfoArray& arArray ) { ActorValueInfo** p = 0; if ( arArray.size ) p = static_cast<ActorValueInfo**>( arArray.data ) + arArray.size; return p; }

// src: PC_PDB_2019 0x14060a300
// Real name: ActorValue::ForEachActorValue<<lambda_883289dd00b3acab3ed2c1ca5ae5eb98> >, the lambda TESRace.cpp passes;
// a lambda's type cannot be named in source, so the instance is written out with the functor above.
void FUN_14060a300( const ResetRacePropertyFunctor& arFunctor, ActorValue::AVType aeType )
{
	ActorValueInfo** pBegin;
	ActorValueInfo** pEnd;
	if ( aeType == 5 )
	{
		AVInfoArray& rArray = ActorValue::QInstance().AllA;
		pBegin = AVBegin( rArray );
		pEnd = AVEnd( rArray );
	}
	else
	{
		AVInfoArray& rArray = DAT_1458cf080->AVInfoA;
		pBegin = AVBegin( rArray );
		pEnd = AVEnd( rArray );
	}
	if ( aeType != 5 )
	{
		for ( ActorValueInfo** p = pBegin; p != pEnd; ++p )
		{
			ActorValueInfo* pInfo = *p;
			if ( pInfo && ( aeType == ActorValue::AVTYPE_ALL || pInfo->eType == aeType ) && ( (uint8_t)( pInfo->uiFlags >> 1 ) & 1 ) == 0 )
			{
				arFunctor( pInfo );
			}
		}
	}
	else
	{
		for ( ActorValueInfo** p = pBegin; p != pEnd; ++p )
		{
			if ( *p )
			{
				arFunctor( *p );
			}
		}
	}
}
}   // namespace f4m_14060a300

// @f4 0x14060a400
namespace f4m_14060a400 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_14060a400(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_14060a400(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_14060a400

// @f4 0x14060a4e0
namespace f4m_14060a4e0 {
class Interface;

class Source
{
public:
    Interface** unknown000;
};

class Interface
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(Interface* other);
};

class Container
{
public:
    uint32_t FUN_14060a4e0(Source* source);

    uint8_t unknown000[0x10];
    Interface** items;
    uint8_t unknown018[0x8];
    uint32_t count;
};

uint32_t Container::FUN_14060a4e0(Source* source)
{
    Interface** begin = count == 0 ? 0 : items;
    Interface** end = count == 0 ? 0 : items + count;
    for (Interface** item = begin; item != end; ++item)
    {
        Interface* element = *item;
        Interface** target = source->unknown000;
        element->unknown010(*target);
    }
    return 1;
}
}   // namespace f4m_14060a4e0

// @f4 0x14060a540
namespace f4m_14060a540 {
// addr: 0x1402a9010
// src: reasoned name

extern "C" void FUN_14060a1d0(void*, void*);

void FUN_14060a540(void* a, void* b)
{
    void* first = a;
    void* value = b;
    FUN_14060a1d0(first, &value);
}
}   // namespace f4m_14060a540

// @f4 0x14060a5c0
namespace f4m_14060a5c0 {
// One item in a group.  src: reasoned name
struct GroupItem
{
    char pad0[0x16C];
    unsigned int m_uiFlags16C;  // +0x16C
    unsigned int m_iField170;   // +0x170
};

// One group of items.  src: reasoned name
struct ItemGroup
{
    GroupItem** m_pItems;     // +0x00
    char pad8[0x10 - 0x08];
    unsigned int m_uiCount;   // +0x10
};

// The object holding the groups.  src: reasoned name
struct GroupHolder
{
    char pad0[0x68];
    ItemGroup m_groups[1];    // +0x68
};

// The arguments of the update.  src: reasoned name
struct UpdateArgs
{
    int* m_pId;       // +0x00
    void** m_pOwner;  // +0x08
};

// Applies the value to one item.  src: reasoned name
extern "C" void FUN_140054d90(void* aTarget, GroupItem* aItem, float aValue);

// Applies the value to every matching item of the group.
// src: reasoned name
void FUN_14060a5c0(GroupHolder* self, int aIndex, UpdateArgs* aArgs)
{
    ItemGroup& group = self->m_groups[aIndex];
    GroupItem** end = NULL;
    GroupItem** it = NULL;
    if (group.m_uiCount)
        it = group.m_pItems;
    if (group.m_uiCount)
        end = group.m_pItems + group.m_uiCount;

    for (; it != end; ++it)
    {
        GroupItem* item = *it;
        if (item == NULL)
            continue;
        int id = *aArgs->m_pId;
        if (id != 10 && item->m_iField170 != id)
            continue;
        unsigned char flagged = (unsigned char)(item->m_uiFlags16C >> 1);
        if ((flagged & 1) != 0)
            continue;
        FUN_140054d90((char*)*aArgs->m_pOwner + 0xa8, item, 0.0f);
    }
}
}   // namespace f4m_14060a5c0

// @f4 0x14060a700
namespace f4m_14060a700 {
struct SlotUpdate {
    uint32_t type;
    void* data;
};

struct SlotEntry {
    char header[0x140];
    void* primary;
    void* secondary;
};

struct SlotOwner {
    char header[0x58];
    SlotEntry* slots[26];
};

void FUN_1404c3d90(void* target, uint32_t type, void* data, void* extra);

// src: reasoned name (forwards an update to both targets of every slot)
void ForwardUpdateToAllSlots(SlotOwner* owner, SlotUpdate* update)
{
    for (int i = 0; i < 26; ++i) {
        SlotEntry* entry = owner->slots[i];
        if (entry) {
            if (entry->primary)
                FUN_1404c3d90(entry->primary, update->type, update->data, 0);
            if (entry->secondary)
                FUN_1404c3d90(entry->secondary, update->type, update->data, 0);
        }
    }
}
}   // namespace f4m_14060a700

// @f4 0x14060a7b0
namespace f4m_14060a7b0 {
struct TintContext {
    uint32_t* buffer;
    uint64_t value;
};

extern uint64_t FUN_14060a0a0(uint64_t, TintContext*);

uint64_t FUN_14060a7b0(int64_t argument1, uint64_t argument2, int argument3)
{
    uint32_t buffer;
    TintContext context;

    context.value = argument2;
    context.buffer = &buffer;

    int64_t* group = *(int64_t**)(argument1 + 0x698 + (int64_t)argument3 * 8);
    if (!group || !*group)
        return 1;

    return FUN_14060a0a0((uint64_t)*group, &context);
}
}   // namespace f4m_14060a7b0

// @f4 0x14060a800
namespace f4m_14060a800 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_14060a800(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_14060a800(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_14060a800

// @f4 0x14060a870
namespace f4m_14060a870 {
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
bool FUN_14060a870(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace f4m_14060a870

// @f4 0x14060a8e0
namespace f4m_14060a8e0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_14060a8e0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_14060a8e0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_14060a8e0

// @f4 0x14060a970
namespace f4m_14060a970 {
// A scratch-heap buffer with a write cursor.
struct ScrapBuffer14060a970 {
    void* data;
    uint32_t size;
    void* cursor;
    uint16_t count;
};

struct Object14060a970 {
    uint8_t unk000[0x2b0];
    uint16_t count;
    uint8_t unk2B2[0x6];
    uint32_t bufferSize;
};

struct Output14060a970;

void FUN_141b47f50(ScrapBuffer14060a970* buffer);
void FUN_141b47fb0(ScrapBuffer14060a970* buffer);
bool FUN_1401317f0(Object14060a970* object, void* data, uint32_t size);
void FUN_1405fd1b0(Output14060a970* output, ScrapBuffer14060a970* buffer);

// Writes the object into a scratch buffer and, if that worked, hands the buffer to the output.
bool FUN_14060a970(Object14060a970* object, Output14060a970* output)
{
    ScrapBuffer14060a970 buffer;
    buffer.size = object->bufferSize;
    FUN_141b47f50(&buffer);
    buffer.cursor = buffer.data;
    buffer.count = object->count;
    bool written = FUN_1401317f0(object, buffer.data, buffer.size);
    if (written)
        FUN_1405fd1b0(output, &buffer);
    FUN_141b47fb0(&buffer);
    return written;
}
}   // namespace f4m_14060a970

// @f4 0x14060aa80
namespace f4m_14060aa80 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class BGSDebris : public TESForm
{
public:
    virtual ~BGSDebris();
};

TESForm* FUN_140152c90(unsigned int aFormID);

bool FUN_14060aa80(BGSDebris** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = FUN_140152c90(aFormID);
        *apSlot = dynamic_cast<BGSDebris*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}
}   // namespace f4m_14060aa80

// @f4 0x14060ab00
namespace f4m_14060ab00 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class BGSMovementType : public TESForm
{
public:
    virtual ~BGSMovementType();
};

TESForm* FUN_140152c90(unsigned int aFormID);

bool FUN_14060ab00(BGSMovementType** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = FUN_140152c90(aFormID);
        *apSlot = dynamic_cast<BGSMovementType*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}
}   // namespace f4m_14060ab00

// @f4 0x14060ab80
namespace f4m_14060ab80 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class TESRace : public TESForm
{
public:
    virtual ~TESRace();
};

TESForm* FUN_140152c90(unsigned int aFormID);

bool FUN_14060ab80(TESRace** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = FUN_140152c90(aFormID);
        *apSlot = dynamic_cast<TESRace*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}
}   // namespace f4m_14060ab80

// @f4 0x14060ac00
namespace f4m_14060ac00 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_14060ac00(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_14060ac00

// @f4 0x14060acc0
namespace f4m_14060acc0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_14060acc0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_14060acc0

// @f4 0x14060ad80
namespace f4m_14060ad80 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b41e60(Slot* slot);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void FUN_14060ad80(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    FUN_141b41e60(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_14060ad80

// @f4 0x14060ae40
namespace f4m_14060ae40 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b41e60(Slot* slot);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void FUN_14060ae40(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    FUN_141b41e60(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_14060ae40

// @f4 0x14060af00
namespace f4m_14060af00 {
// One slot in the tracked-handle array.  The link field keeps the owner of the
// handle alive until the slot is released.  // src: reasoned name from the handle-release pattern
struct TrackedHandleSlot {
    void* handle;          // +0x00
    uint64_t reserved;     // +0x08
    void* link;            // +0x10
};

// Owner of the tracked-handle array.  // src: reasoned name from the field layout
struct TrackedHandleList {
    uint32_t unused0;      // +0x00
    uint32_t count;        // +0x04
    uint32_t mark8;        // +0x08
    uint32_t markC;        // +0x0c
    uint64_t unused10;     // +0x10
    uint64_t unused18;     // +0x18
    TrackedHandleSlot* slots; // +0x20
};

extern "C" {
void FUN_141b41e60(TrackedHandleSlot* slot);
void FUN_141b0f2e0(void* manager, void* list, int flags);
void FUN_141b0f450(void* manager, void* state);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
}

// Releases every live slot, optionally tearing the array down entirely.
// src: reasoned name from the slot-release and teardown behaviour
void FUN_14060af00(TrackedHandleList* self, void (*releaseSlot)(TrackedHandleSlot*, void*), bool tearDown)
{
    TrackedHandleSlot* slot = self->slots;
    if (slot) {
        uint32_t remaining = self->count;
        while (remaining--) {
            if (slot->link) {
                releaseSlot(slot, &slot->reserved);
                slot->link = nullptr;
                FUN_141b41e60(slot);
            }
            ++slot;
        }
        if (tearDown) {
            TrackedHandleSlot* const slots = self->slots;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, slots, 0);
            self->count = 0;
            self->slots = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t finalCount = self->count;
    self->mark8 = finalCount;
    self->markC = finalCount;
}
}   // namespace f4m_14060af00

// @f4 0x14060afc0
namespace f4m_14060afc0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_141b41e60(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14060afc0 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* data;
};

struct Node_14060afc0 {
    uint64_t unk00;
    void* ptr08;
    void* ptr10;
};

extern "C" uint32_t FUN_14060afc0(Cls_14060afc0* self, uint32_t unused, uint8_t flag)
{
    Node_14060afc0* node = static_cast<Node_14060afc0*>(self->data);
    if (node != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (node->ptr10 != nullptr) {
                    void* p = node->ptr08;
                    if (DAT_1438cce00 != 2U) {
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    FUN_141b0f2e0(&DAT_1438cc980, p, false);
                    node->ptr10 = nullptr;
                    FUN_141b41e60(node);
                }
                node = reinterpret_cast<Node_14060afc0*>(reinterpret_cast<uint8_t*>(node) + 0x18);
            } while (count != 0);
        }
        if (flag != 0) {
            void* p = self->data;
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
            self->count = 0;
            self->data = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t c = self->count;
    self->unk08 = c;
    self->unk0c = c;
    return c;
}
}   // namespace f4m_14060afc0
