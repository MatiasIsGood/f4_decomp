// src/f4staging/f4blk_140f20000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"

// @f4 0x140f2b1b0
namespace f4m_140f2b1b0 {
struct Arg1;
struct Object;
struct Type2_48;
struct Local8;

struct Arg1
{
	float f0;
	float f4;
	float f8;
};

struct Object
{
	char pad00[0x48];
	Type2_48* p48;
};

struct Type2_48
{
	char pad00[0x300];
	unsigned __int64 u300;
};

struct Local8
{
	float f0;
	char pad04[0x4];
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
unsigned char FUN_140e483a0(unsigned __int64, float, void*);

unsigned char FUN_140f2b1b0(Object* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	apArg1->f0 = DAT_145c08da0;
	float v0 = DAT_145c08da4;
	apArg1->f4 = v0;
	float v1 = DAT_145c08da8;
	apArg1->f8 = v1;
	unsigned __int64 v2 = apThis->p48->u300;
	kLocal8.f0 = 0.0f;
	unsigned __int64 v3;
	v3 = (unsigned __int64)apThis->p48;
	if (v2)
	{
	unsigned char r0 = FUN_140e483a0(v2, v0, &kLocal8);
	if ((unsigned char)r0)
	{
	return 1;
	}
	v3 = r0;
	}
	return 0;
}
}   // namespace f4m_140f2b1b0

// @f4 0x140f2b220
namespace f4m_140f2b220 {
struct Position
{
    float x;
    float y;
    float z;
};

struct PositionSource;

struct ActorState
{
    std::aligned_storage<0x300, 8>::type processState;
    PositionSource* positionSource;
};

struct ActorPositionQuery
{
    std::aligned_storage<0x48, 8>::type queryState;
    ActorState* actor;

    bool FUN_140f2b220(Position& position);
};

extern Position DAT_145c08da0;
const Position& FUN_140e484f0(PositionSource* source);

bool ActorPositionQuery::FUN_140f2b220(Position& position)
{
    position.x = DAT_145c08da0.x;
    position.y = DAT_145c08da0.y;
    position.z = DAT_145c08da0.z;
    PositionSource* source = actor->positionSource;
    const bool available = source != 0;
    if (available)
        position = FUN_140e484f0(source);
    return available;
}
}   // namespace f4m_140f2b220

// @f4 0x140f2b2c0
namespace f4m_140f2b2c0 {
struct Object;
struct Type1_190;

struct Object
{
	char pad00[0x190];
	Type1_190* p190;
};

struct Type1_190
{
	char pad00[0x10];
	unsigned int u10;
};

unsigned int FUN_140db2460(Type1_190*);
unsigned int FUN_140d8c710(Type1_190*);

unsigned int FUN_140f2b2c0(Object* apThis, void*, unsigned int auiArg2)
{
	unsigned int r0 = FUN_140db2460(apThis->p190);
	unsigned __int64 v0 = r0;
	unsigned int v1 = (unsigned int)v0;
	unsigned int r1 = FUN_140d8c710(apThis->p190);
	if ((unsigned int)r1 == (unsigned int)auiArg2)
	{
	unsigned int v2 = apThis->p190->u10;
	if (!((unsigned char)(v2 >> 0xb) & 1))
	{
	if (!((unsigned char)(v2 >> 5) & 1))
	{
	return v1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140f2b2c0

// @f4 0x140f2b350
namespace f4m_140f2b350 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140f2b350(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140f2b350

// @f4 0x140f2b380
namespace f4m_140f2b380 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140f2b380(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140f2b380

// @f4 0x140f2b3a0
namespace f4m_140f2b3a0 {
// An object visited by FUN_140f2b3a0; slot 13 is the action applied to it.
struct VisitedObject140f2b3a0 {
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
    virtual void Apply();
};

// Visitor callback: apply slot 13 to `object` when there is one; always continue (returns 1).
int32_t FUN_140f2b3a0(void* context, VisitedObject140f2b3a0* object)
{
    if (object != NULL)
    {
        object->Apply();
    }
    return 1;
}
}   // namespace f4m_140f2b3a0

// @f4 0x140f2b3d0
namespace f4m_140f2b3d0 {
extern "C" {
    void FUN_140f2b3d0_vtable_call(void* param_rax);
}

struct TargetObject {
    void* vtable;
    uint8_t unk00[0x68];
};

int32_t FUN_140f2b3d0(TargetObject* self) {
    if (self != nullptr) {
        void** vtable = (void**)self->vtable;
        void* func = *(void**)((uint8_t*)vtable + 0x68);
        ((void (*)(void*))func)(self);
    }

    return 1;
}
}   // namespace f4m_140f2b3d0

// @f4 0x140f2b410
namespace f4m_140f2b410 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f2b410(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f2b410

// @f4 0x140f2b490
namespace f4m_140f2b490 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f2b490(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f2b490

// @f4 0x140f2b520
namespace f4m_140f2b520 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f2b520(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f2b520

// @f4 0x140f2b540
namespace f4m_140f2b540 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f2b540(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f2b540

// @f4 0x140f2b590
namespace f4m_140f2b590 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f2b590 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f2b590 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f2b590* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140f2b590* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140f2b590(void* context, Entry140f2b590** item)
{
    EntryManager140f2b590* manager = DAT_1438ccfd0;
    Entry140f2b590* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f2b590

// @f4 0x140f2b5e0
namespace f4m_140f2b5e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f2b5e0(ManagedObject* const& object)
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
}   // namespace f4m_140f2b5e0

// @f4 0x140f2b680
namespace f4m_140f2b680 {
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
int FUN_140f2b680(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f2b680

// @f4 0x140f2b6c0
namespace f4m_140f2b6c0 {
void FUN_1400115b0(void* apArg1);

int FUN_140f2b6c0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140f2b6c0

// @f4 0x140f2b700
namespace f4m_140f2b700 {
struct Form_140f2b700
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f2b700
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140f2b700** form);

struct Functor_140f2b700
{
    const uint8_t* formType;
    Collector_140f2b700** collector;

    uint32_t operator()(Form_140f2b700** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140f2b700(Functor_140f2b700* self, Form_140f2b700** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f2b700

// @f4 0x140f2b730
namespace f4m_140f2b730 {
struct OptWarpToMessage; // src: PC_PDB_2019 0x140f2b730
class ScrapHeap; // src: RTTI

// src: PC_PDB_2019 0x140f2b730
class BSScrapArrayAllocator {
protected:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// src: PC_PDB_2019 0x140f2b730
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class SourceItem, class SourceAllocator>
    BSTArray(const BSTArray<SourceItem, SourceAllocator>& aCopy);

    uint32_t Add(const T& item);
};

void FUN_141b10d00(BSTArrayBase* array);
bool FUN_141b10d50(BSTArrayBase* array,
                   const BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t count,
                   uint32_t itemSize);

// src: PC_PDB_2019 0x140f2b730
template <>
template <>
BSTArray<OptWarpToMessage, BSScrapArrayAllocator>::BSTArray(
    const BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>& aCopy) {
    const uint32_t itemSize = 64; // src: message stride in the copy loop
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    FUN_141b10d50(this, allocator, aCopy.size, itemSize);

    const unsigned char* item = 0;
    if (aCopy.size) {
        item = static_cast<const unsigned char*>(aCopy.data);
    }
    const unsigned char* end = 0;
    if (aCopy.size) {
        end = item + static_cast<size_t>(aCopy.size) * itemSize;
    }
    for (; item != end; item += itemSize) {
        Add(*reinterpret_cast<const OptWarpToMessage*>(item));
    }
}
}   // namespace f4m_140f2b730

// @f4 0x140f2b7d0
namespace f4m_140f2b7d0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSTArray.
class Unknown140f2b7d0ScrapAllocator {
public:
    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140f2b7d0Functor {
    const void* const* vtable;
    Unknown140f2b7d0ScrapAllocator* allocator;
};

void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, const Unknown140f2b7d0Functor& functor, uint32_t count, uint32_t itemSize);

// A message with an intrusive reference count at 0x08.
class Unknown140f2b7d0Object {
public:
    virtual ~Unknown140f2b7d0Object();

    uint32_t refCount;
};

// A BSTSmartPointer with an intrusive reference count.
class Unknown140f2b7d0Ptr {
public:
    static void Acquire(Unknown140f2b7d0Object* object) { _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount)); }
    static void Release(Unknown140f2b7d0Object* object)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
            delete object;
        }
    }

    Unknown140f2b7d0Ptr(const Unknown140f2b7d0Ptr& other) : object(other.object)
    {
        if (other.object) {
            Acquire(other.object);
        }
    }
    Unknown140f2b7d0Ptr& operator=(const Unknown140f2b7d0Ptr& other)
    {
        Unknown140f2b7d0Object* newObject = other.object;
        Unknown140f2b7d0Object* old = object;
        if (newObject != old) {
            if (newObject) {
                Acquire(newObject);
            }
            object = newObject;
            if (old) {
                Release(old);
            }
        }
        return *this;
    }

    Unknown140f2b7d0Object* object;
};

// A position in an array.
class Unknown140f2b7d0Iterator {
public:
    explicit Unknown140f2b7d0Iterator(Unknown140f2b7d0Ptr* item) : item(item) {}
    Unknown140f2b7d0Ptr& operator*() const { return *item; }
    Unknown140f2b7d0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140f2b7d0Iterator& other) const { return item != other.item; }

    Unknown140f2b7d0Ptr* item;
};

// A BSTArray of messages on the heap allocator.
class Unknown140f2b7d0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140f2b7d0Iterator begin() const
    {
        Unknown140f2b7d0Ptr* first = nullptr;
        if (size) {
            first = static_cast<Unknown140f2b7d0Ptr*>(data);
        }
        return Unknown140f2b7d0Iterator(first);
    }
    Unknown140f2b7d0Iterator end() const
    {
        Unknown140f2b7d0Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140f2b7d0Ptr*>(data) + size;
        }
        return Unknown140f2b7d0Iterator(last);
    }
};

// A BSTArray of messages on the scrap allocator.
class Unknown140f2b7d0ScrapArray : public Unknown140f2b7d0ScrapAllocator, public BSTArrayBase {
public:
    // src: PC_PDB_2019 0x140f2b7d0 (BSTArray<BSTSmartPointer<MovementMessage>, BSScrapArrayAllocator> copy from a heap array)
    Unknown140f2b7d0ScrapArray(const Unknown140f2b7d0Array& copy);
};

// Builds the array as a copy of a heap array, taking a reference to every message.
Unknown140f2b7d0ScrapArray::Unknown140f2b7d0ScrapArray(const Unknown140f2b7d0Array& copy)
{
    scrapHeap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    Unknown140f2b7d0Functor reserveFunctor;
    reserveFunctor.vtable = DAT_142c49db8;
    reserveFunctor.allocator = this;
    FUN_141b10d50(this, reserveFunctor, copy.size, sizeof(Unknown140f2b7d0Ptr));
    for (auto& item : copy) {
        Unknown140f2b7d0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown140f2b7d0Ptr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown140f2b7d0Ptr*>(data) + index) Unknown140f2b7d0Ptr(item);
        }
    }
}
}   // namespace f4m_140f2b7d0

// @f4 0x140f2b9a0
namespace f4m_140f2b9a0 {
// Stand-in for the element's leading member; its copy constructor is FUN_142488de0.
class Block_FUN_142488de0
{
public:
    Block_FUN_142488de0(const Block_FUN_142488de0& other) throw();

    char data[0x30];
};

struct Quad_140f2b9a0
{
    uint32_t a, b, c, d;
    Quad_140f2b9a0(const Quad_140f2b9a0& o) : a(o.a), b(o.b), c(o.c), d(o.d) {}
};

struct Element_140f2b9a0
{
    Block_FUN_142488de0 block;   // 0x00
    Quad_140f2b9a0 extra;        // 0x30
};

struct ElementArray_140f2b9a0
{
    void* allocator;             // 0x00
    Element_140f2b9a0* data;     // 0x08
};

template <class T>
inline void ConstructCopies_140f2b9a0(T* items, uint32_t count, const T& value)
{
    if (count)
    {
        uint64_t n = count;
        do
        {
            new (items) T(value);
            ++items;
        } while (--n);
    }
}

// Copy-constructs count elements from the value, starting at the index.
void FUN_140f2b9a0(ElementArray_140f2b9a0* array, uint32_t index, uint32_t count, const Element_140f2b9a0* value)
{
    ConstructCopies_140f2b9a0(&array->data[index], count, *value);
}
}   // namespace f4m_140f2b9a0

// @f4 0x140f2bb30
namespace f4m_140f2bb30 {
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct OptWarpPoint
{
    OptWarpPoint& operator=(const OptWarpPoint& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

struct OptWarpToMessage
{
    BSPathingLocation kLocation;
    OptWarpPoint kPoint;
    uint32_t unk3C;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140f2bb30
template <>
template <>
bool BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>::CopyTo<OptWarpToMessage, BSScrapArrayAllocator>(BSTArray<OptWarpToMessage, BSScrapArrayAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arDestArray), uiCapacity, size, sizeof(OptWarpToMessage)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140f2bb30

// @f4 0x140f2bcb0
namespace f4m_140f2bcb0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSTArray.
class Unknown140f2bcb0ScrapAllocator {
public:
    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140f2bcb0Functor {
    const void* const* vtable;
    Unknown140f2bcb0ScrapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown140f2bcb0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A message with an intrusive reference count at 0x08.
class Unknown140f2bcb0Object {
public:
    virtual ~Unknown140f2bcb0Object();

    uint32_t refCount;
};

// A BSTSmartPointer with an intrusive reference count.
class Unknown140f2bcb0Ptr {
public:
    static void Acquire(Unknown140f2bcb0Object* object) { _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount)); }
    static void Release(Unknown140f2bcb0Object* object)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
            delete object;
        }
    }

    Unknown140f2bcb0Ptr(const Unknown140f2bcb0Ptr& other) : object(other.object)
    {
        if (other.object) {
            Acquire(other.object);
        }
    }
    Unknown140f2bcb0Ptr& operator=(const Unknown140f2bcb0Ptr& other)
    {
        Unknown140f2bcb0Object* newObject = other.object;
        Unknown140f2bcb0Object* old = object;
        if (newObject != old) {
            if (newObject) {
                Acquire(newObject);
            }
            object = newObject;
            if (old) {
                Release(old);
            }
        }
        return *this;
    }

    Unknown140f2bcb0Object* object;
};

// A position in an array.
class Unknown140f2bcb0Iterator {
public:
    explicit Unknown140f2bcb0Iterator(Unknown140f2bcb0Ptr* item) : item(item) {}
    Unknown140f2bcb0Ptr& operator*() const { return *item; }
    Unknown140f2bcb0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140f2bcb0Iterator& other) const { return item != other.item; }

    Unknown140f2bcb0Ptr* item;
};

class Unknown140f2bcb0ScrapArray;

void FUN_140f303c0(Unknown140f2bcb0ScrapArray* array, uint32_t size);

// A BSTArray of messages on the scrap allocator.
class Unknown140f2bcb0ScrapArray : public Unknown140f2bcb0ScrapAllocator, public BSTArrayBase {
public:
    Unknown140f2bcb0Ptr& operator[](uint32_t index) { return static_cast<Unknown140f2bcb0Ptr*>(data)[index]; }

    void Add(const Unknown140f2bcb0Ptr& item)
    {
        Unknown140f2bcb0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown140f2bcb0Ptr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown140f2bcb0Ptr*>(data) + index) Unknown140f2bcb0Ptr(item);
        }
    }
};

// A BSTArray of messages on the heap allocator.
class Unknown140f2bcb0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140f2bcb0Iterator begin()
    {
        Unknown140f2bcb0Ptr* first = nullptr;
        if (size) {
            first = static_cast<Unknown140f2bcb0Ptr*>(data);
        }
        return Unknown140f2bcb0Iterator(first);
    }
    Unknown140f2bcb0Iterator end()
    {
        Unknown140f2bcb0Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140f2bcb0Ptr*>(data) + size;
        }
        return Unknown140f2bcb0Iterator(last);
    }

    // Copies every message of this array into other; false when other cannot grow.
    bool FUN_140f2bcb0(Unknown140f2bcb0ScrapArray& other);
};

bool Unknown140f2bcb0Array::FUN_140f2bcb0(Unknown140f2bcb0ScrapArray& other)
{
    if (other.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            other[index++] = item;
        }
        FUN_140f303c0(&other, size);
        return true;
    } else {
        if (other.capacity < size) {
            Unknown140f2bcb0Functor functor;
            functor.vtable = DAT_142c49db8;
            functor.allocator = &other;
            if (!FUN_141b10f40(&other, functor, other.capacity, size, sizeof(Unknown140f2bcb0Ptr))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = other.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                other[index++] = item;
            } else {
                Unknown140f2bcb0Functor functor;
                functor.vtable = DAT_142c49db8;
                functor.allocator = &other;
                uint32_t added = other.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), other.capacity, sizeof(Unknown140f2bcb0Ptr));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    new (&other[added]) Unknown140f2bcb0Ptr(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_140f2bcb0

// @f4 0x140f2be90
namespace f4m_140f2be90 {
struct SaveStream {
    virtual void StreamSlot0() = 0;
    virtual void StreamSlot1() = 0;
    virtual void StreamSlot2() = 0;
    virtual void StreamSlot3() = 0;
    virtual void StreamSlot4() = 0;
    virtual void StreamSlot5() = 0;
    virtual void StreamSlot6() = 0;
    virtual void StreamSlot7() = 0;
    virtual void WriteByte(unsigned char value) = 0;
};

struct MovementAgent {
    virtual void AgentSlot0() = 0;
    virtual void AgentSlot1() = 0;
    virtual unsigned char GetType() = 0;
    virtual void AgentSlot3() = 0;
    virtual void AgentSlot4() = 0;
    virtual void AgentSlot5() = 0;
    virtual void AgentSlot6() = 0;
    virtual void AgentSlot7() = 0;
    virtual void AgentSlot8() = 0;
    virtual void AgentSlot9() = 0;
    virtual void AgentSlot10() = 0;
    virtual void Save(SaveStream* stream) = 0;
};

struct AgentIterator {
    const uintptr_t* current;
    explicit AgentIterator(const uintptr_t* entry) : current(entry) {}
    bool operator!=(AgentIterator other) const { return current != other.current; }
    void operator++() { ++current; }
    uintptr_t operator*() const { return *current; }
};

struct ActiveAgentArray {
    unsigned capacityFlags;
    union { uintptr_t* heap; uintptr_t local[1]; };
    unsigned size;
    const uintptr_t* data() const { return capacityFlags & 0x80000000u ? local : heap; }
    AgentIterator begin() const { if (!size) return AgentIterator(0); return AgentIterator(data()); }
    AgentIterator end() const { return AgentIterator(size ? data() + size : 0); }
};

struct SaveAgent { SaveStream* stream; };

int FUN_140f2be90(const ActiveAgentArray* agents, const SaveAgent& save) {
    for (AgentIterator it = agents->begin(), end = agents->end(); it != end; ++it) {
        MovementAgent* agent = reinterpret_cast<MovementAgent*>(*it & ~uintptr_t(1));
        unsigned char type = agent->GetType();
        save.stream->WriteByte(type);
        agent->Save(save.stream);
    }
    return 1;
}
}   // namespace f4m_140f2be90

// @f4 0x140f2bf40
namespace f4m_140f2bf40 {
struct Target_140f2bf40
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void setFlag(bool flag) = 0;     
};

struct Item_140f2bf40
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual bool check() = 0;                
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk58() = 0;
    virtual void unk50() = 0;
    virtual void unk60() = 0;
    virtual void process(Target_140f2bf40* __restrict target) = 0;  
};

struct Entry_140f2bf40
{
    uintptr_t handle;                        
};

struct SmallArray_140f2bf40
{
    uint32_t capacityAndStorage;             
    unsigned int unk04;                          
    union
    {
        Entry_140f2bf40* heapEntries;        
        Entry_140f2bf40 inlineStorage[2];    
    };                                       
    uint32_t count;                          

    Entry_140f2bf40* begin()
    {
        if (!count)
            return 0;
        if (capacityAndStorage & 0x80000000)
            return inlineStorage;
        return heapEntries;
    }

    Entry_140f2bf40* end()
    {
        if (!count)
            return 0;
        Entry_140f2bf40* entries;
        if (capacityAndStorage & 0x80000000)
            entries = inlineStorage;
        else
            entries = heapEntries;
        return entries + count;
    }
};

struct Context_140f2bf40
{
    Target_140f2bf40* target;                
};

int FUN_140f2bf40(SmallArray_140f2bf40* self, Context_140f2bf40* context)
{
    union { Entry_140f2bf40* it; unsigned char pad_1[8]; }; it = self->begin();
    Entry_140f2bf40* end = self->end();
    for (; it != end; ++it)
    {
        Item_140f2bf40* item = (Item_140f2bf40*)((&it->handle)[0] & ~(uintptr_t)1);
        bool flag = item->check();
        context->target->setFlag(flag);
        item->process(context->target);
    }
    return 1;
}
}   // namespace f4m_140f2bf40

// @f4 0x140f2bff0
namespace f4m_140f2bff0 {
class Handler_140f2bff0
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual void Process();         // slot 13
};

struct HandlerList_140f2bff0
{
    uint32_t flags;                 // 0x00
    uint32_t pad04;
    uint64_t* dataSlot;             // 0x08 (inline storage start, or the data pointer)
    uint32_t count;                 // 0x10

    uint64_t* Data() { return (flags & 0x80000000) ? (uint64_t*)&dataSlot : dataSlot; }
    uint64_t* begin() { return count == 0 ? 0 : Data(); }
    uint64_t* end() { return count == 0 ? 0 : Data() + count; }

    int FUN_140f2bff0();
};

int HandlerList_140f2bff0::FUN_140f2bff0()
{
    uint64_t* it = begin();
    uint64_t* last = end();
    for (; it != last; ++it)
    {
        Handler_140f2bff0* handler = (Handler_140f2bff0*)(*it & ~(uint64_t)1);
        if (handler)
            handler->Process();
    }
    return true;
}
}   // namespace f4m_140f2bff0
