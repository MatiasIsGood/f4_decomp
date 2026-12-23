// src/f4staging/f4blk_140810000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1408140c0
namespace f4m_1408140c0 {
// A reference-counted object that keeps a pending count at +0xa0.
struct CountedObject1408140c0 {
    void* vtable;
    long refCount;
    char pad0C[0xa0 - 0x0c];
    uint32_t pendingCount;
};

// A counted pointer to such an object; copying it takes a reference.
struct ObjectPointer1408140c0 {
    ObjectPointer1408140c0(const ObjectPointer1408140c0& other) : object(other.object)
    {
        if (other.object)
            _InterlockedIncrement(&other.object->refCount);
    }

    CountedObject1408140c0* object;
};

struct ObjectArray1408140c0 : BSTArrayHeapAllocator, BSTArrayBase {
};

extern ObjectArray1408140c0 DAT_145a588b8;

bool FUN_14080ce90(CountedObject1408140c0* object, const uint32_t& key, int flags);
void FUN_14080f970(CountedObject1408140c0* object, void* other);
bool FUN_140810000(CountedObject1408140c0* object, void* other);

// The state a visitor carries: a key to look up and a second object to link.
struct ObjectVisitor1408140c0 {
    const uint32_t* key;
    void** other;

    int FUN_1408140c0(ObjectPointer1408140c0& pointer, bool& added);
};

// Visits one object: if it accepts the key, lowers its pending count, links the second object to it and,
// unless it already holds that object, appends it to the global list and reports it as added.
int ObjectVisitor1408140c0::FUN_1408140c0(ObjectPointer1408140c0& pointer, bool& added)
{
    added = false;
    if (pointer.object) {
        uint32_t lookupKey = *key;
        if (FUN_14080ce90(pointer.object, lookupKey, 0)) {
            if (pointer.object->pendingCount)
                --pointer.object->pendingCount;
            if (*other)
                FUN_14080f970(pointer.object, *other);
            if (!*other || !FUN_140810000(pointer.object, *other)) {
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_145a588b8);
                uint32_t index = DAT_145a588b8.AddUninitialized(functor, DAT_145a588b8.capacity, sizeof(ObjectPointer1408140c0));
                if (index != 0xFFFFFFFF)
                    new (static_cast<ObjectPointer1408140c0*>(DAT_145a588b8.data) + index) ObjectPointer1408140c0(pointer);
                added = true;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1408140c0

// @f4 0x1408141f0
namespace f4m_1408141f0 {
struct Object;
struct Type1_8;
struct Arg1;
struct Type3_0;
struct Type4_0;

struct Object
{
	Type3_0* p0;
	Type1_8* p8;
};

struct Type1_8
{
	int u0;
};

struct Member10_Arg1
{
	char data[0x40];
};

struct Arg1
{
	char pad00[0x10];
	Member10_Arg1 k10;
	unsigned int u50;
};

struct Type3_0
{
	Type4_0* p0;
};

struct Type4_0
{
	unsigned int a0[1];
};

void FUN_141b10740(Type4_0*, void*, unsigned int, unsigned int);

unsigned int FUN_1408141f0(Object* apThis, Arg1* apArg1)
{
	apThis->p0->p0->a0[apThis->p8->u0] = apArg1->u50;
	++apThis->p8->u0;
	Type4_0* v0 = &apThis->p0->p0[apThis->p8->u0];
	apThis->p8->u0 = (unsigned int)apThis->p8->u0 + 1;
	FUN_141b10740(v0, &apArg1->k10, 0x40, 0);
	return 1;
}
}   // namespace f4m_1408141f0

// @f4 0x140814260
namespace f4m_140814260 {
struct IdPair
{
    uint32_t low;  // +0x0
    uint32_t high; // +0x4
};

struct Holder
{
    IdPair* id; // +0x0
};

struct StreamVTable
{
    void (*reserved0)(void*);
    void (*reserved1)(void*);
    void (*release)(void*);
};

struct StreamObject
{
    StreamVTable* vtable; // +0x0
    uint32_t reserved;    // +0x8
    volatile long flags;  // +0xc
};

struct SyncOwner
{
    StreamObject* data; // +0x0
};

void FUN_140813450(void*);
void FUN_141b93840(void*, void*, uint8_t, uint8_t);
void FUN_141b93a00(void*);

int FUN_140814260(Holder* holder, IdPair* id, SyncOwner* owner)
{
    struct { __int64 q[6]; } lframe;
    uint8_t resolvedSyncFile = 1;

    IdPair* otherId = holder->id;
    uint32_t lowB = id->low;
    uint32_t highB = id->high;
    uint32_t highA = otherId->high;
    uint64_t shiftedB = (uint64_t)highB << 32;
    SyncOwner* savedOwner = owner;
    uint64_t idB = shiftedB | lowB;
    uint32_t lowA = otherId->low;
    uint64_t shiftedA = (uint64_t)highA << 32;
    uint64_t idA = shiftedA | lowA;
    if (idB != idA)
    {
        FUN_141b93840(&lframe, savedOwner, resolvedSyncFile, resolvedSyncFile);
        FUN_140813450(&lframe);
        StreamObject* syncData = savedOwner->data;
        long oldFlags;
        long newFlags;
        do
        {
            oldFlags = syncData->flags;
            newFlags = oldFlags & (long)0xfffffff1;
        } while (_InterlockedCompareExchange(&syncData->flags, newFlags, oldFlags) != oldFlags);
        syncData->vtable->release(syncData);
        FUN_141b93a00(&lframe);
    }
    return 1;
}
}   // namespace f4m_140814260

// @f4 0x140814300
namespace f4m_140814300 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140814300(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140814300

// @f4 0x140814380
namespace f4m_140814380 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140814380(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140814380

// @f4 0x140814410
namespace f4m_140814410 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140814410(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140814410

// @f4 0x140814430
namespace f4m_140814430 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140814430(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140814430

// @f4 0x140814480
namespace f4m_140814480 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140814480 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140814480 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140814480* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140814480* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140814480(void* context, Entry140814480** item)
{
    EntryManager140814480* manager = DAT_1438ccfd0;
    Entry140814480* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140814480

// @f4 0x1408144d0
namespace f4m_1408144d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1408144d0(ManagedObject* const& object)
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
}   // namespace f4m_1408144d0

// @f4 0x1408145b0
namespace f4m_1408145b0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1408145b0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1408145b0

// @f4 0x1408145f0
namespace f4m_1408145f0 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t FUN_1408145f0(VisitedItem* const* const& holder)
{
    FUN_1400115b0(*holder);
    return 1;
}
}   // namespace f4m_1408145f0

// @f4 0x140814630
namespace f4m_140814630 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140814630(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140814630

// @f4 0x140814660
namespace f4m_140814660 {
// A small array of 32-bit values: two kept inline (flag bit 31 of the first word), more on the heap.
struct SmallValueArray_140814660
{
	unsigned int m_capacityAndFlags;
	unsigned int m_pad04;
	union
	{
		unsigned int* m_heap;
		unsigned int m_inline[2];
	};
	unsigned int m_size;

	unsigned int Find(const unsigned int& a_value)
	{
		unsigned int size = m_size;
		unsigned int index = 0xFFFFFFFF;
		for (unsigned int i = 0; i < size && index == 0xFFFFFFFF; ++i)
		{
			unsigned int* items = (m_capacityAndFlags & 0x80000000) ? m_inline : m_heap;
			if (items[i] == a_value)
				index = i;
		}
		return index;
	}

	unsigned int FUN_140818870(const unsigned int& a_value);
	unsigned int FUN_140814660(const unsigned int& a_value);
};

// Returns the index of the value, appending it first when the array does not hold it yet.
unsigned int SmallValueArray_140814660::FUN_140814660(const unsigned int& a_value)
{
	unsigned int index = Find(a_value);
	if (index == 0xFFFFFFFF)
		index = FUN_140818870(a_value);
	return index;
}
}   // namespace f4m_140814660

// @f4 0x1408146d0
namespace f4m_1408146d0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1408146d0: hash a 64-bit value with the supplied seed.
uint32_t FUN_1408146d0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1408146d0

// @f4 0x1408146f0
namespace f4m_1408146f0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_1408146f0(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_1408146f0

// @f4 0x140814750
namespace f4m_140814750 {
// src: RTTI. The instance is destroyed when its last intrusive reference is released.
class BGSSynchronizedAnimationInstance {
public:
    virtual ~BGSSynchronizedAnimationInstance();

    volatile long refCount;
};

// src: PC_PDB_2019 0x14081ae10
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
};

// src: PC_PDB_2019 0x14081ae10
template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() { RefCountPolicy::Release(object); }

private:
    T* object;
};

// src: PC_PDB_2019 0x14081af00
template <class T>
class BSTArrayIterator {
public:
    template <class Array>
    BSTArrayIterator(Array& array, uint32_t index)
    {
        if (array.size == 0) {
            element = nullptr;
        } else {
            element = static_cast<T*>(array.data) + index;
        }
    }
    ~BSTArrayIterator() {}

    T& operator*() const { return *element; }
    bool operator!=(const BSTArrayIterator& other) const { return element != other.element; }
    BSTArrayIterator& operator++()
    {
        ++element;
        return *this;
    }

private:
    T* element;
};

namespace BSContainer {
// src: PC_PDB_2019 and the predicate's continuation test.
enum ForEachResult { kStop, kContinue };
}

// src: PC_PDB_2019 0x140814750
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Remove(uint32_t index, uint32_t count);

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);

private:
    typedef BSTArrayIterator<T> Iterator;

    T* Elements() { return static_cast<T*>(this->data); }
};

typedef BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount> AnimationInstancePtr;
class RemoveAnimationPredicate;  // src: PC_PDB_2019 0x1408140c0

BSContainer::ForEachResult FUN_1408140c0(const RemoveAnimationPredicate& predicate,
                                        const AnimationInstancePtr& instance, bool& shouldDelete);

// src: PC_PDB_2019 0x140814750
template <>
template <>
void BSTArray<AnimationInstancePtr, BSTArrayHeapAllocator>::ConditionalRemove(
    const RemoveAnimationPredicate& aFunctor, bool abRemoveFast)
{
    Iterator&& curr = Iterator(*this, 0);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (curr != Iterator(*this, size) && result == BSContainer::kContinue) {
        bool bshouldDelete = false;
        result = FUN_1408140c0(aFunctor, *curr, bshouldDelete);
        if (bshouldDelete) {
            if (abRemoveFast) {
                AnimationInstancePtr* elements = Elements();
                const uint32_t index = static_cast<uint32_t>(&*curr - elements);
                const uint32_t remaining = size - index - 1;
                const uint32_t moveCount = remaining < 1 ? remaining : 1;
                elements[index].~AnimationInstancePtr();
                MoveItems(Elements(), index, size - moveCount, moveCount, sizeof(AnimationInstancePtr));
                --size;
                const Iterator& next = Iterator(*this, index);
                curr = next;
            } else {
                const uint32_t index = static_cast<uint32_t>(&*curr - Elements());
                Remove(index, 1);
                const Iterator& next = Iterator(*this, index);
                curr = next;
            }
        } else {
            ++curr;
        }
    }
}
}   // namespace f4m_140814750

// @f4 0x140814e10
namespace f4m_140814e10 {
struct FileID_140814e10
{
    FileID_140814e10* FUN_141b6efb0(uint32_t first, uint32_t second);

    uint32_t low;                        
    uint32_t high;                       
};

struct EntryID_140814e10
{
    EntryID_140814e10()
    {
        fileId.low = 0;
        fileId.high = 0;
        type = 0;
    }
    explicit EntryID_140814e10(uint32_t entryType)
    {
        fileId.FUN_141b6efb0(0, 0);
        type = entryType;
    }

    FileID_140814e10 fileId;             
    uint32_t type;                       
};

struct StreamObject_140814e10
{
    virtual ~StreamObject_140814e10();
    virtual void unk08();
    virtual void unk10();

    uint32_t unk08Value;                 
    long refCountAndFlags;               

    void ClearFlag()
    {
        for (;;)
        {
            long oldValue = refCountAndFlags;
            long newValue = oldValue & 0xFFFFFFF1;
            if (_InterlockedCompareExchange(&refCountAndFlags, newValue, oldValue) == oldValue)
                break;
        }
        unk10();
    }

    void DecRef()
    {
        long current = refCountAndFlags;
        long expected;
        long nextValue;
        do
        {
            expected = current;
            nextValue = expected - 0x1000;
            current = _InterlockedCompareExchange(&refCountAndFlags, nextValue, expected);
        } while (current != expected);
        if ((nextValue & 0xFFFFF000) == 0)
            delete this;
    }
};

struct BinaryStream_140814e10
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
};

struct Database_140814e10
{
    void FUN_141b71ed0(const EntryID_140814e10* id);
    bool FUN_141b71f60(EntryID_140814e10* id, StreamObject_140814e10** stream);
    void FUN_141b715e0();
};

void FUN_141b71700(Database_140814e10** database);
void FUN_141b93840(BinaryStream_140814e10* stream, StreamObject_140814e10** source, bool flag1, bool flag2);
void* FUN_140813450(BinaryStream_140814e10* stream);
void FUN_141b93a00(BinaryStream_140814e10* stream);

struct Query_140814e10;

uint32_t FUN_140814e10(Query_140814e10* query, uint32_t type, FileID_140814e10** target)
{
    EntryID_140814e10 id;
    StreamObject_140814e10* stream = 0;
    Database_140814e10* database;
    FUN_141b71700(&database);

    uint32_t result = 1;
    EntryID_140814e10 start(type);
    database->FUN_141b71ed0(&start);

    while (database->FUN_141b71f60(&id, &stream) && id.type == type)
    {
        uint64_t currentId = ((uint64_t)id.fileId.high << 32) | id.fileId.low;
        uint64_t targetId = ((uint64_t)(*target)->high << 32) | (*target)->low;
        if (currentId != targetId)
        {
            BinaryStream_140814e10 fileStream;
            FUN_141b93840(&fileStream, &stream, true, true);
            FUN_140813450(&fileStream);
            stream->ClearFlag();
            FUN_141b93a00(&fileStream);
        }
        result = 0;
    }
    database->FUN_141b715e0();
    if (stream)
        stream->DecRef();
    return result;
}
}   // namespace f4m_140814e10

// @f4 0x140814f70
namespace f4m_140814f70 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140814f70(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140814f70

// @f4 0x140814fc0
namespace f4m_140814fc0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140814fc0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140814fc0
