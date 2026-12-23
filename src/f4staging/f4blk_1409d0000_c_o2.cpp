// src/f4staging/f4blk_1409d0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include <new>
#include <stdint.h>

// @f4 0x1409dc010
namespace f4m_1409dc010 {
// A BSTArray of 16-byte entries: the heap block, its capacity and the element count.
struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(uint32_t* count);
bool FUN_141b10d50(uint32_t* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                   uint32_t capacity, uint32_t elementSize);

// Constructs the array, then reserves room for capacity entries of 16 bytes.
EntryArray* FUN_1409dc010(EntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->size);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    FUN_141b10d50(&array->size, &allocator, capacity, 16);
    return array;
}
}   // namespace f4m_1409dc010

// @f4 0x1409dc150
namespace f4m_1409dc150 {
void FUN_141b10d00(void* member); // constructor

struct Object_1409dc150
{
    Object_1409dc150* FUN_1409dc150(void* a, void* b, bool flag); // constructor

    void*    a;      // 0x00
    void*    b;      // 0x08
    struct Range
    {
        void Clear()
        {
            first = NULL;
            last = NULL;
            count = 0;
        }
        void*    first; // 0x10
        void*    last;  // 0x18
        uint32_t count; // 0x20
    } range;
    uint8_t  member[8]; // 0x28
    bool     flag;   // 0x30
};

Object_1409dc150* Object_1409dc150::FUN_1409dc150(void* x, void* y, bool f)
{
    a = x;
    b = y;
    range.Clear();
    FUN_141b10d00(member);
    flag = f;
    return this;
}
}   // namespace f4m_1409dc150

// @f4 0x1409dc190
namespace f4m_1409dc190 {
extern void* DAT_142d110c0[];
void FUN_140d3e560(void* apThis);

void** FUN_1409dc190(void** apThis)
{
	*apThis = DAT_142d110c0;
	FUN_140d3e560(apThis);
	return apThis;
}
}   // namespace f4m_1409dc190

// @f4 0x1409dc260
namespace f4m_1409dc260 {
struct TESObjectARMO;  // TESObjectARMO
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<TESObjectARMO*, BSScrapArrayAllocator>
struct TESObjectARMOPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1409dc260();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESObjectARMOPtrArrayScrap::FUN_1409dc260()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1409dc260

// @f4 0x1409dc290
namespace f4m_1409dc290 {
// The block of a BSTArray on the scrap heap: the heap, then the data.
struct BSScrapArrayAllocator {
    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArray on the scrap heap allocator.
struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b114b0(BSScrapArray* array);  // frees the allocator's block
void FUN_141b10fc0(BSTArrayBase* base);    // BSTArrayBase destructor

// src: reasoned name (BSTArray destructor: frees the block, clears the size, destroys the base)
void FUN_1409dc290(BSScrapArray* array)
{
    if (array->allocator.data) {
        FUN_141b114b0(array);
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
}
}   // namespace f4m_1409dc290

// @f4 0x1409dc2c0
namespace f4m_1409dc2c0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1409dc2c0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1409dc2c0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1409dc2c0

// @f4 0x1409dc2f0
namespace f4m_1409dc2f0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1409dc2f0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1409dc2f0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1409dc2f0

// @f4 0x1409dc3d0
namespace f4m_1409dc3d0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>): the allocator of scrap-heap arrays.
class BSScrapArrayAllocator {
public:
    void* heap;         // 00
    void* data;         // 08
    uint32_t capacity;  // 10
};

// src: reasoned name. A scrap-heap array, seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

// src: reasoned name. An object with a scrap-heap array at +0x10.
struct ScrapArrayOwner10 {
    char unk00[0x10];
    ScrapArrayParts array;  // 10
};

void FUN_141b114b0(BSScrapArrayAllocator* allocator);  // frees the scrap block
void FUN_141b10fc0(BSTArrayBase* base);                // BSTArrayBase's destructor

// src: reasoned name (the array member's destructor, written out). Frees the block, empties the array and destroys
// the base part.
void FUN_1409dc3d0(ScrapArrayOwner10* owner)
{
    ScrapArrayParts* array = &owner->array;
    if (array->allocator.data) {
        FUN_141b114b0(&array->allocator);
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
}
}   // namespace f4m_1409dc3d0

// @f4 0x1409dc400
namespace f4m_1409dc400 {
extern void* DAT_142d110c0[];
extern void* DAT_142c4df38[];
void FUN_140d3e590(void* apThis);

void FUN_1409dc400(void** apThis)
{
	*apThis = DAT_142d110c0;
	FUN_140d3e590(apThis);
	*apThis = DAT_142c4df38;
}
}   // namespace f4m_1409dc400

// @f4 0x1409dc560
namespace f4m_1409dc560 {
class FormMatchContext;

// src: reasoned name. The form's matcher at +0x210 (virtual slot 1).
class FormMatcher {
public:
    virtual void Unk00();
    virtual bool Matches(FormMatchContext* context, void* extra);  // 01 (reasoned name)
};

// src: reasoned name. A form as seen here: its type byte at +0x1a and its matcher at +0x210.
struct MatchedForm {
    char unk000[0x1a];
    uint8_t formType;   // 01A
    char unk01B[0x1f5];
    FormMatcher matcher;  // 210
};

// src: reasoned name. A visitor: the context and whether a match was found.
struct FormMatchVisitor {
    FormMatchContext* context;  // 00
    bool found;                 // 08
};

// src: reasoned name (one instance of a visitor template). Marks a match for a type-0x1d form whose matcher accepts
// the context; asks for the next form until one is found.
bool FUN_1409dc560(FormMatchVisitor* visitor, MatchedForm* form)
{
    if (form->formType == 0x1d && form->matcher.Matches(visitor->context, 0)) {
        visitor->found = true;
    }
    return visitor->found == false;
}
}   // namespace f4m_1409dc560

// @f4 0x1409dc5a0
namespace f4m_1409dc5a0 {
class Actor;
class ActorValueInfo;

// src: reasoned names (the form type values of armor and weapon forms)
enum
{
    ARMO_ID = 0x1d,
    WEAP_ID = 0x2b
};

// src: reasoned names (the weapon types this function accepts)
enum
{
    WEAPON_TYPE_NONE = -1,
    WEAPON_TYPE_HAND_TO_HAND_MELEE = 0
};

class TBO_InstanceData
{
};

// Only the virtual this function calls is named: slots 74-86 are placeholders.
class TESBoundObject : public TESForm
{
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual TBO_InstanceData* GetBaseInstanceData() const;   // slot 87 (+0x2b8)
};

class TESObjectARMO : public TESBoundObject
{
public:
    bool Protects(const ActorValueInfo& arActorValue, bool abCheckAddons) const;
};

class TESObjectWEAP : public TESBoundObject
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        char unk000[0x137];
        signed char eType;   // 0x137
    };
};

// src: reasoned name (downcast checked by form type)
inline TESObjectWEAP* AsWeapon(TESForm* apForm)
{
    return apForm->cFormType == WEAP_ID ? static_cast<TESObjectWEAP*>(apForm) : 0;
}

class BGSInventoryItem
{
public:
    class Stack;

    // src: reasoned name (the function reads the object through an accessor: the value is taken before the array grows)
    TESBoundObject* QObject() const { return pObject; }

    TESBoundObject* pObject;   // 0x00
    Stack* spStackData;        // 0x08
};

namespace BSContainer
{
enum ForEachResult
{
    STOP = 0,
    CONTINUE = 1
};
}

// Only the member this function uses: the game's Add for a temporary (its kept copies do not test the new index).
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    uint32_t Add(T&& arItem)
    {
        uint32_t uiIndex = AddUninitialized();
        ::new (&static_cast<T*>(data)[uiIndex]) T(static_cast<T&&>(arItem));
        return uiIndex;
    }

private:
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }
};

namespace
{
// Collects the worn items that fit a power armor condition value: built from (value, actor, flag) and run over the
// actor's equipped items.
class FindPowerArmorUnwearablesConditionFunctor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    const ActorValueInfo* pActorValue;      // 0x00
    Actor* pActor;                          // 0x08
    BSScrapArray<TESBoundObject*> Found;    // 0x10
    bool bFindUnprotecting;                 // 0x30
};

// With the flag clear it keeps the armor that protects the value. With the flag set it keeps the armor that does not,
// and the weapons whose type is none or hand to hand.
// src: PC_PDB_2019 0x1409dc5a0
BSContainer::ForEachResult FindPowerArmorUnwearablesConditionFunctor::operator()(const BGSInventoryItem& arItem)
{
    if (arItem.QObject())
    {
        if (arItem.QObject()->cFormType == ARMO_ID)
        {
            const bool bProtects = static_cast<TESObjectARMO*>(arItem.QObject())->Protects(*pActorValue, false);
            if ((bProtects && !bFindUnprotecting) || (!bProtects && bFindUnprotecting))
            {
                Found.Add(arItem.QObject());
            }
        }
        else if (bFindUnprotecting && arItem.QObject()->cFormType == WEAP_ID)
        {
            const TESObjectWEAP::InstanceData* pData =
                static_cast<const TESObjectWEAP::InstanceData*>(AsWeapon(arItem.QObject())->GetBaseInstanceData());
            if (pData && (pData->eType == WEAPON_TYPE_NONE || pData->eType == WEAPON_TYPE_HAND_TO_HAND_MELEE))
            {
                Found.Add(arItem.QObject());
            }
        }
    }
    return BSContainer::CONTINUE;
}
}
}   // namespace f4m_1409dc5a0

// @f4 0x1409dc680
namespace f4m_1409dc680 {
class TESModel;
class TESObjectARMA;
class TESQueuedHandles;
class QueuedResourceCollection;

struct ArmorAddon
{
    void* armor;
    TESObjectARMA* addon;
};

struct QueuedHandlesPointer
{
    TESQueuedHandles* handles;
};

struct ArgsType
{
    uint32_t contextLow;
    uint32_t contextHigh;
    uint8_t flags;
};

QueuedHandlesPointer* FUN_140106db0(QueuedResourceCollection*);
void FUN_1401376b0(TESQueuedHandles*, TESModel*, const ArgsType&);
TESModel* FUN_14032f090(TESObjectARMA*, int);
TESModel* FUN_14032f0e0(TESObjectARMA*, int);
TESModel* FUN_14032f190(TESObjectARMA*, int);

struct QueueAddonsFunctor
{
    QueuedResourceCollection* resources;
    int sex;
    uint8_t queueFirstPerson;

    int FUN_1409dc680(const ArmorAddon& arArmorAddon);
};

int QueueAddonsFunctor::FUN_1409dc680(const ArmorAddon& arArmorAddon)
{
    ArgsType args;
    TESObjectARMA* addon = arArmorAddon.addon;
    if (addon)
    {
        TESModel* model = FUN_14032f090(addon, sex);
        uint32_t empty = 0;
        if (model)
        {
            args.contextLow = empty;
            args.contextHigh = empty;
            args.flags = static_cast<uint8_t>((args.flags & 0xed) | 0x2d);
            QueuedHandlesPointer* queued = FUN_140106db0(resources);
            FUN_1401376b0(queued->handles, model, args);
        }
        if (queueFirstPerson != static_cast<uint8_t>(empty))
        {
            TESModel* firstPerson = FUN_14032f0e0(addon, sex);
            if (firstPerson)
            {
                QueuedResourceCollection* collection = resources;
                args.contextLow = empty;
                args.contextHigh = empty;
                args.flags = static_cast<uint8_t>((args.flags & 0xed) | 0x2d);
                QueuedHandlesPointer* queued = FUN_140106db0(collection);
                FUN_1401376b0(queued->handles, firstPerson, args);
            }
        }
        TESModel* facebones = FUN_14032f190(addon, sex);
        if (facebones)
        {
            args.contextLow = empty;
            args.contextHigh = empty;
            args.flags = static_cast<uint8_t>((args.flags & 0xed) | 0x2d);
            QueuedHandlesPointer* queued = FUN_140106db0(resources);
            FUN_1401376b0(queued->handles, facebones, args);
        }
    }
    return 1;
}
}   // namespace f4m_1409dc680

// @f4 0x1409dc7a0
namespace f4m_1409dc7a0 {
uint64_t FUN_14032f090(uint64_t, uint32_t);
uint64_t FUN_14032f0e0(uint64_t, uint32_t);
uint64_t FUN_1409d4780(uint64_t, uint32_t);

bool FUN_1409dc7a0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    if (!(value101 == 0)) {
        const uint32_t value221 = *reinterpret_cast<const uint32_t*>(arg1);
        const uint64_t callResult271 = FUN_14032f090(value101, value221);
        if (!(callResult271 == 0)) {
            const uint64_t callResult421 = FUN_1409d4780(callResult271, 0);
            *reinterpret_cast<uint8_t*>(arg1 + 0x4) = static_cast<uint8_t>(callResult421);
        }
        const uint32_t value501 = *reinterpret_cast<const uint32_t*>(arg1);
        const uint64_t callResult551 = FUN_14032f0e0(value101, value501);
        if (!(callResult551 == 0)) {
            const uint64_t callResult701 = FUN_1409d4780(callResult551, 0);
            *reinterpret_cast<uint8_t*>(arg1 + 0x4) = static_cast<uint8_t>(callResult701);
        }
    }
    const uint8_t value801 = *reinterpret_cast<const uint8_t*>(arg1 + 0x4);
    return value801 != static_cast<uint8_t>(0);
}
}   // namespace f4m_1409dc7a0

// @f4 0x1409dc820
namespace f4m_1409dc820 {
// The event sink's virtual table.
extern const void* const DAT_142d11210[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* FUN_1409dc820(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = DAT_142d11210;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, sink, 0);
    }
    return sink;
}
}   // namespace f4m_1409dc820

// @f4 0x1409dc870
namespace f4m_1409dc870 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESTriggerLeaveEvent;

// src: RTTI (BSTEventSink<TESTriggerLeaveEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_1409dc870(unsigned int flags);
};

template <>
void* BSTEventSink<TESTriggerLeaveEvent>::FUN_1409dc870(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409dc870

// @f4 0x1409dc8c0
namespace f4m_1409dc8c0 {
struct MemoryManager;
class TESHitEvent;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, int32_t alignment);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Receiver interface for an event type.
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// Scalar deleting destructor: resets the vtable and frees the object when bit 0 of flags is set.
BSTEventSink<TESHitEvent>* FUN_1409dc8c0(BSTEventSink<TESHitEvent>* sink, uint8_t flags)
{
    sink->BSTEventSink<TESHitEvent>::~BSTEventSink();
    if (flags & 1)
    {
        FreeMemory(sink);
    }
    return sink;
}
}   // namespace f4m_1409dc8c0

// @f4 0x1409dc910
namespace f4m_1409dc910 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d11070[];
extern unsigned char DAT_142d11210[];
extern unsigned char DAT_142d11228[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1409dc910(Object* apArg1, unsigned char apArg2)
{
    apArg1->m10 = DAT_142d11228;
    apArg1->m8 = DAT_142d11210;
    apArg1->m0 = DAT_142d11070;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1409dc910

// @f4 0x1409dc980
namespace f4m_1409dc980 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142d110c0[];
    extern char DAT_142c4df38[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void FUN_140d3e590(void*);
    void FUN_141b0f450(void*, void*);
    void FUN_141b0f2e0(void*, void*, void*);
}

struct FUN_1409dc980 {
    void* vptr;

    FUN_1409dc980(int flag);
};

FUN_1409dc980::FUN_1409dc980(int flag)
{
    vptr = DAT_142d110c0;
    FUN_140d3e590(this);
    vptr = DAT_142c4df38;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_1409dc980

// @f4 0x1409dc9f0
namespace f4m_1409dc9f0 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_1409dc9f0(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1409dc9f0

// @f4 0x1409dca50
namespace f4m_1409dca50 {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Elem2_8
{
	unsigned __int64 u0;
};



unsigned int FUN_1409dca50(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 8);
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = apArg1->u0;
	}
	return r0;
}
}   // namespace f4m_1409dca50

// @f4 0x1409dcab0
namespace f4m_1409dcab0 {
extern "C" void* DAT_142c4a948;
extern "C" void* DAT_142c496c8;
extern "C" void FUN_1401a5eb0(void* self, void* src);
extern "C" uint32_t FUN_141b10d80(void* self, void* functor, uint32_t capacity, uint32_t itemSize);

struct BSTArray_1409dcab0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
    void* allocator;
};

extern "C" uint32_t FUN_1409dcab0(BSTArray_1409dcab0* self, void* src)
{
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &DAT_142c4a948;
    functor.allocator = self;
    uint32_t index = FUN_141b10d80(&self->size, &functor, self->capacity, 0x10);
    functor.vtable = &DAT_142c496c8;
    if (index != 0xFFFFFFFFU) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self->data) + (static_cast<uint64_t>(index) << 4);
        if (p != nullptr) {
            FUN_1401a5eb0(p, src);
        }
    }
    return index;
}
}   // namespace f4m_1409dcab0

// @f4 0x1409dcb30
namespace f4m_1409dcb30 {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t FUN_1409dcb30(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1409dcb30

// @f4 0x1409dcb70
namespace f4m_1409dcb70 {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t FUN_1409dcb70(ScrapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace f4m_1409dcb70

// @f4 0x1409dcbb0
namespace f4m_1409dcbb0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1409dcbb0(bool enable);
};

void NiCamera::FUN_1409dcbb0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1409dcbb0

// @f4 0x1409dcbe0
namespace f4m_1409dcbe0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1409dcbe0(bool enable);
};

void NiCamera::FUN_1409dcbe0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1409dcbe0

// @f4 0x1409dcc40
namespace f4m_1409dcc40 {
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

// BSTHashMap<unsigned int, BSPointerHandle<TESObjectREFR>, BSTDefaultScatterTable>
struct ReferenceMap_1409dcc40
{
    uint32_t size() const { return uiCapacity - uiFree; }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiCapacity;            // 0x0c
    uint32_t uiFree;                // 0x10
    uint32_t pad14;
    char pad18[0x18];
};

class LoadedReferenceMap
{
public:
    unsigned int GetCount();

    BSReadWriteLock Lock;           // 0x00
    ReferenceMap_1409dcc40 ReferenceMap;   // 0x08
};

// src: PC_PDB_2019 0x1409dcc40
unsigned int LoadedReferenceMap::GetCount()
{
    BSAutoReadLock guard(&Lock);
    return ReferenceMap.size();
}
}   // namespace f4m_1409dcc40

// @f4 0x1409dcc80
namespace f4m_1409dcc80 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1409dcc80 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_1409dcc80(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1409dcc80::FUN_1409dcc80(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1409dcc80

// @f4 0x1409dccc0
namespace f4m_1409dccc0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1409dccc0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_1409dccc0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1409dccc0::FUN_1409dccc0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1409dccc0

// @f4 0x1409dcd00
namespace f4m_1409dcd00 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_1409dcd00(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1409dcd00(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 16);
}
}   // namespace f4m_1409dcd00

// @f4 0x1409dcd40
namespace f4m_1409dcd40 {
// FUN_1409dcd40: reserves storage for a 16-byte-element BSTArray by allocating
// through a temporary allocator functor.  src: reasoned from the vtable store.

extern "C" void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                              uint32_t count, uint32_t itemSize);

void FUN_1409dcd40(BSTArrayHeapAllocator* p, uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(p);
    FUN_141b10d50(reinterpret_cast<BSTArrayBase*>(p + 1), functor, count, 0x10);
}
}   // namespace f4m_1409dcd40

// @f4 0x1409dcd80
namespace f4m_1409dcd80 {
struct StateChangeEvent {
    uint32_t state;
};

void FUN_1409d0430(void* sink);

// src: reasoned name (event sink: refreshes when the event's state is 2, then continues dispatch)
uint32_t ProcessStateChangeEvent(void* sink, const StateChangeEvent* event)
{
    if (event->state == 2)
        FUN_1409d0430(sink);
    return 0;
}
}   // namespace f4m_1409dcd80

// @f4 0x1409dce40
namespace f4m_1409dce40 {
// src: reasoned name. The object whose pointer at +0x190 is returned.
struct ProvidedState {
    char unk000[0x190];
    void* value;  // 190
};

ProvidedState* FUN_14006b1f0();  // the state object

// src: reasoned name. Returns the state's value at +0x190.
void* FUN_1409dce40()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_1409dce40

// @f4 0x1409dce60
namespace f4m_1409dce60 {
// src: reasoned name. What the getter returns: a record whose word at +0x198 is wanted.
struct GotRecord198 {
    char unk00[0x198];
    void* field;  // 198
};

GotRecord198* FUN_14006b1f0(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x198 of the source's record.
void* FUN_1409dce60(void* source)
{
    return FUN_14006b1f0(source)->field;
}
}   // namespace f4m_1409dce60

// @f4 0x1409dce80
namespace f4m_1409dce80 {
// src: reasoned name. What the getter returns: a record whose word at +0x1a8 is wanted.
struct GotRecord1a8 {
    char unk00[0x1a8];
    void* field;  // 1a8
};

GotRecord1a8* FUN_14006b1f0(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x1a8 of the source's record.
void* FUN_1409dce80(void* source)
{
    return FUN_14006b1f0(source)->field;
}
}   // namespace f4m_1409dce80

// @f4 0x1409dcea0
namespace f4m_1409dcea0 {
// src: reasoned name. What the getter returns: a record whose word at +0x1b8 is wanted.
struct GotRecord1b8 {
    char unk00[0x1b8];
    void* field;  // 1b8
};

GotRecord1b8* FUN_14006b1f0(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x1b8 of the source's record.
void* FUN_1409dcea0(void* source)
{
    return FUN_14006b1f0(source)->field;
}
}   // namespace f4m_1409dcea0

// @f4 0x1409dcec0
namespace f4m_1409dcec0 {
// src: reasoned name. What the getter returns: a record whose word at +0x1b0 is wanted.
struct GotRecord1b0 {
    char unk00[0x1b0];
    void* field;  // 1b0
};

GotRecord1b0* FUN_14006b1f0(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x1b0 of the source's record.
void* FUN_1409dcec0(void* source)
{
    return FUN_14006b1f0(source)->field;
}
}   // namespace f4m_1409dcec0

// @f4 0x1409dcee0
namespace f4m_1409dcee0 {
// src: reasoned name. What the getter returns: a record whose word at +0x1c0 is wanted.
struct GotRecord1c0 {
    char unk00[0x1c0];
    void* field;  // 1c0
};

GotRecord1c0* FUN_14006b1f0(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x1c0 of the source's record.
void* FUN_1409dcee0(void* source)
{
    return FUN_14006b1f0(source)->field;
}
}   // namespace f4m_1409dcee0

// @f4 0x1409dcf00
namespace f4m_1409dcf00 {
// src: reasoned name. What the getter returns: a record whose word at +0x1a0 is wanted.
struct GotRecord1a0 {
    char unk00[0x1a0];
    void* field;  // 1a0
};

GotRecord1a0* FUN_14006b1f0(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x1a0 of the source's record.
void* FUN_1409dcf00(void* source)
{
    return FUN_14006b1f0(source)->field;
}
}   // namespace f4m_1409dcf00

// @f4 0x1409dcf70
namespace f4m_1409dcf70 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Member member;

    void FUN_1409dcf70(Arg* arg);
};

void FUN_1409d8830(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void Owner::FUN_1409dcf70(Arg* arg)
{
    Arg* copy = arg;
    FUN_1409d8830(&member, &copy);
}
}   // namespace f4m_1409dcf70

// @f4 0x1409dcfa0
namespace f4m_1409dcfa0 {
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b112d0(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11360(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<float, BSScrapArrayAllocator>
struct FloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool FloatArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b112d0(this, newSize, 4  /* sizeof(float) */);
        } else {
            result = FUN_141b11360(this, newSize, size, 0, 0, 4  /* sizeof(float) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1409dcfa0
