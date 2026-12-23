// src/f4staging/f4blk_140f40000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140f47020
namespace f4m_140f47020 {
struct PointerSearchArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: reasoned name; searches pointer entries from a supplied starting index.
unsigned int FindPointerEntryFromIndex(PointerSearchArray* array, void* const* value,
                                       unsigned int start)
{
    unsigned int result = 0xffffffffu;
    for (unsigned int index = start;
         index < array->base.size && result == 0xffffffffu; ++index) {
        if (static_cast<void**>(array->allocator.data)[index] == *value)
            result = index;
    }
    return result;
}
}   // namespace f4m_140f47020

// @f4 0x140f47070
namespace f4m_140f47070 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140f47070(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140f47070

// @f4 0x140f470c0
namespace f4m_140f470c0 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
} // namespace BSContainer

struct Actor;
extern Actor* DAT_145aa4388;
extern bool FUN_140e00a20(const Actor* actor, uint32_t equipIndex);

struct EquippedObject {
    uint8_t pad0[0x1a];
    uint8_t formType;
    uint8_t pad1B[0x2b4];
    uint8_t weaponType;
};

struct EquippedItem {
    EquippedObject* object;
    uint8_t pad8[0x10];
    uint32_t equipIndex;
    uint8_t pad1C[0xc];
};

struct CheckAttackingFunctor {
    const uint8_t* targetType;

    BSContainer::ForEachResult operator()(const EquippedItem& item) const {
        if (item.object->formType == *targetType) {
            EquippedObject* obj = item.object;
            if (obj && (obj->weaponType == 10 || obj->weaponType == 11)) {
                if (FUN_140e00a20(DAT_145aa4388, item.equipIndex)) {
                    return BSContainer::kStop;
                }
            }
        }
        return BSContainer::kContinue;
    }
};

struct EquippedItemArray {
    EquippedItem* data;
    uint32_t capacity;
    uint32_t padC;
    uint32_t size;

    struct const_iterator {
        const EquippedItem* ptr;
        const_iterator(const EquippedItem* p) : ptr(p) {}
        bool operator!=(const const_iterator& o) const { return ptr != o.ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        const EquippedItem& operator*() const { return *ptr; }
    };

    const_iterator begin() const {
        return const_iterator(size == 0 ? nullptr : data);
    }

    const_iterator end() const {
        return const_iterator(size == 0 ? nullptr : data + size);
    }

    // src: PC_PDB_2019 0x140f470c0
    BSContainer::ForEachResult FUN_140f470c0(const CheckAttackingFunctor& functor) const;
};

BSContainer::ForEachResult EquippedItemArray::FUN_140f470c0(
    const CheckAttackingFunctor& functor) const {
    BSContainer::ForEachResult result = BSContainer::kContinue;
    const_iterator it = begin();
    const_iterator last = end();
    for (; it != last; ++it) {
        if (functor(*it) == BSContainer::kStop) {
            result = BSContainer::kStop;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140f470c0

// @f4 0x140f47170
namespace f4m_140f47170 {
// FUN_140f47170: hands each item of an array whose object has the filter's type to FUN_140f46390 with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t FUN_140f46390(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? FUN_140f46390(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t FUN_140f47170(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::FUN_140f47170(TypeFilter& filter)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140f47170

// @f4 0x140f47210
namespace f4m_140f47210 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult_140d23300 : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct AIProcess_140d23300;

struct TESForm_140d23300 {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem_140d23300 {
	TESForm_140d23300* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray_140d23300 {
	EquippedItem_140d23300* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9_140d23300 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor;
};

BSSpinLock* __fastcall FUN_140e7ace0(AIProcess_140d23300* thisPtr);
EquippedItemArray_140d23300* __fastcall FUN_140e7ad00(AIProcess_140d23300* thisPtr);

BSContainer::ForEachResult_140d23300 __fastcall FUN_140f46390(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor,
	EquippedItem_140d23300* arItem);

BSContainer::ForEachResult_140d23300 __fastcall FUN_140f47210(
	AIProcess_140d23300* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9_140d23300& arFunctor)
{
	BSSpinLock* pLock = FUN_140e7ace0(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray_140d23300* pItems = FUN_140e7ad00(thisPtr);
	BSContainer::ForEachResult_140d23300 result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem_140d23300* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem_140d23300* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = FUN_140f46390(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace f4m_140f47210

// @f4 0x140f47300
namespace f4m_140f47300 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* FUN_140e7ace0(void* object);
void* FUN_140e7ad00(void* object);
void FUN_1400244d0(BSSpinLock* lock, const char* name);
uint32_t FUN_140f470c0(void* object, PointerPair* pair);

uint32_t FUN_140f47300(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140f470c0(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140f47300

// @f4 0x140f473b0
namespace f4m_140f473b0 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140f473b0 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_140f470c0(void*, void**);

int FUN_140f473b0(Rel140f473b0* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140f473b0* obj = (Rel140f473b0*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_140f470c0(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140f473b0

// @f4 0x140f47450
namespace f4m_140f47450 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140f47210(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140f47450(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140f47210(process, 0x2b, &slot);
}
}   // namespace f4m_140f47450

// @f4 0x140f47470
namespace f4m_140f47470 {
struct BSTEventSinkSpellAttack_Event;  // BSTEventSink<SpellAttack::Event>

// BSTArray<BSTEventSink<SpellAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<SpellAttack::Event>*, BSTEventSink<SpellAttack::Event>*>: tells whether two items are the same.
struct BSTEventSinkSpellAttack_EventEqualFunctor {
    bool operator()(const BSTEventSinkSpellAttack_Event* a, const BSTEventSinkSpellAttack_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkSpellAttack_EventPtrArray& array, BSTEventSinkSpellAttack_Event*& key, BSTEventSinkSpellAttack_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkSpellAttack_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140f47470

// @f4 0x140f474d0
namespace f4m_140f474d0 {
struct BSTEventSinkSpellAttack_Event;  // BSTEventSink<SpellAttack::Event>

// BSTArray<BSTEventSink<SpellAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkSpellAttack_EventPtrArray& array, BSTEventSinkSpellAttack_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkSpellAttack_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140f474d0

// @f4 0x140f47530
namespace f4m_140f47530 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a601b8;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a601d0;
Owner* FUN_140a04800(Pool* pool, Part* part);
void FUN_140f4b7f0(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140f47530(Item* item)
{
    if (!DAT_145a601b8)
        DAT_145a601b8 = FUN_140a04800(&DAT_145a601d0, &DAT_1458cec18->part);
    FUN_140f4b7f0(&DAT_145a601b8->part, item);
}
}   // namespace f4m_140f47530

// @f4 0x140f47590
namespace f4m_140f47590 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140f47590(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140f47590

// @f4 0x140f475b0
namespace f4m_140f475b0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140f475b0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140f475b0

// @f4 0x140f475d0
namespace f4m_140f475d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140f475d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140f475d0

// @f4 0x140f47670
namespace f4m_140f47670 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140F47670 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140F47670();
};

// Starts unlocked with empty lists.
LockedLists140F47670::LockedLists140F47670() : flag(false)
{
}
}   // namespace f4m_140f47670

// @f4 0x140f47790
namespace f4m_140f47790 {
class BSFixedString_FUN_141b41ca0
{
public:
    BSFixedString_FUN_141b41ca0(void* arg) throw();
    const char* data;
};

class AttackBlockHandler
{
public:
    AttackBlockHandler(void* owner);
    virtual ~AttackBlockHandler();

    bool enabled;                       // 0x08
    void* owner;                        // 0x10
    bool flag18;                        // 0x18
    char pad19[7];
    bool b20;
    bool b21;                    // 0x20
    char pad22[6];
    void* ptr28;                        // 0x28
    BSFixedString_FUN_141b41ca0 name;   // 0x30
    void* ptr38;
    void* ptr40;
    void* ptr48;
    uint32_t i50;
    uint32_t pad54;
    void* ptr58;
    uint32_t i60;
    float f64;
    void* ptr68;
    void* ptr70;
    bool b78;
};

AttackBlockHandler::AttackBlockHandler(void* o)
    : enabled(true), owner(o), flag18(false), b20(false), b21(false), ptr28(0), name(o),
      ptr38(0), ptr40(0), ptr48(0), i50(0), ptr58(0), i60(0), f64(-1.0f), ptr68(0), ptr70(0), b78(false)
{
}
}   // namespace f4m_140f47790

// @f4 0x140f47930
namespace f4m_140f47930 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    float m28; // +0x28
    float m2c; // +0x2c
    float m30; // +0x30
    float m34; // +0x34
    float m38; // +0x38
    float m3c; // +0x3c
    __int64 m40; // +0x40
    uint8_t m48;
    uint8_t m48_hi; // +0x48
};

extern float DAT_1438487e0;
extern float DAT_1438487e4;
extern float DAT_1438487e8;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern void* DAT_145c08fd8;

Object* FUN_140f47930(Object* apArg1)
{
    apArg1->m0 = DAT_145c08fd8;
    apArg1->m8 = DAT_145c08fd8;
    apArg1->m10 = DAT_145c08fd8;
    apArg1->m18 = DAT_145c08fd8;
    apArg1->m20 = DAT_145c08fd8;
    apArg1->m28 = DAT_145c08da0;
    apArg1->m2c = DAT_145c08da4;
    apArg1->m30 = DAT_145c08da8;
    apArg1->m34 = DAT_145c08da0;
    apArg1->m38 = DAT_145c08da4;
    (&apArg1->m3c)[0] = DAT_145c08da8;
    apArg1->m40 = 0x3f800000;
    apArg1->m48 = 0x0; apArg1->m48_hi = 0x0;
    apArg1->m28 = DAT_1438487e0;
    apArg1->m2c = DAT_1438487e4;
    apArg1->m30 = DAT_1438487e8;
    return apArg1;
}
}   // namespace f4m_140f47930

// @f4 0x140f479f0
namespace f4m_140f479f0 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned char u8;
	char pad09[0x7];
	unsigned __int64 u10;
	unsigned char u18;
};

extern void* DAT_142d49128[];

Object* FUN_140f479f0(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = 1;
	apThis->u10 = auiArg1;
	apThis->pVtable = DAT_142d49128;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_140f479f0

// @f4 0x140f47a10
namespace f4m_140f47a10 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned char u8;
	char pad09[0x7];
	unsigned __int64 u10;
	unsigned char u18;
	char pad19[0x7];
	unsigned char u20;
};

extern void* DAT_142d49b48[];

Object* FUN_140f47a10(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = 1;
	apThis->u10 = auiArg1;
	apThis->pVtable = DAT_142d49b48;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_140f47a10

// @f4 0x140f47a30
namespace f4m_140f47a30 {
struct PlayerControlsData;

class PlayerInputHandler
{
public:
    PlayerInputHandler(PlayerControlsData* d) : enabled(true), data(d) {}
    virtual ~PlayerInputHandler();

    bool                enabled; // 0x08
    PlayerControlsData* data;    // 0x10
};

// Reasoned: run handler constructor.
class RunHandler : public PlayerInputHandler
{
public:
    RunHandler(PlayerControlsData* d);
    virtual ~RunHandler();

    bool     active; // 0x18
    uint8_t  unk19[7];
    uint8_t  countLow;  // 0x20
    uint8_t  countHigh; // 0x21
    uint8_t  unk22[6];
    bool     extra;     // 0x28
};

RunHandler::RunHandler(PlayerControlsData* d) : PlayerInputHandler(d), active(false), countLow(0), countHigh(0), extra(false)
{
}
}   // namespace f4m_140f47a30

// @f4 0x140f47a60
namespace f4m_140f47a60 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned char u8;
	char pad09[0x7];
	unsigned __int64 u10;
	unsigned char u18;
};

extern void* DAT_142d49dc8[];

Object* FUN_140f47a60(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = 1;
	apThis->u10 = auiArg1;
	apThis->pVtable = DAT_142d49dc8;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_140f47a60

// @f4 0x140f47a80
namespace f4m_140f47a80 {
struct PlayerControlsData;

class PlayerInputHandler
{
public:
    PlayerInputHandler(PlayerControlsData* d) : enabled(true), data(d) {}
    virtual ~PlayerInputHandler();

    bool                enabled; // 0x08
    PlayerControlsData* data;    // 0x10
};

// Reasoned: sprint handler constructor.
class SprintHandler : public PlayerInputHandler
{
public:
    SprintHandler(PlayerControlsData* d);
    virtual ~SprintHandler();

    bool     active; // 0x18
    uint8_t  unk19[7];
    uint8_t  countLow;  // 0x20
    uint8_t  countHigh; // 0x21
};

SprintHandler::SprintHandler(PlayerControlsData* d) : PlayerInputHandler(d), active(false), countLow(0), countHigh(0)
{
}
}   // namespace f4m_140f47a80

// @f4 0x140f47aa0
namespace f4m_140f47aa0 {
struct PlayerControlsData;

// src: RTTI (class names and keys)
class BSInputEventUser
{
public:
    BSInputEventUser() : inputEventHandlingEnabled(true) {}
    virtual ~BSInputEventUser();

    bool inputEventHandlingEnabled;     // 0x08
};

struct PlayerInputHandler : public BSInputEventUser
{
    PlayerInputHandler(PlayerControlsData& data) : data(data), inhibited(false) {}

    PlayerControlsData& data;           // 0x10
    bool inhibited;                     // 0x18
};

// A pointer that starts out null.
struct Pointer_140f47aa0
{
    Pointer_140f47aa0() : pointer(0) {}
    void* pointer;
};

// src: RTTI
struct TogglePOVHandler : public PlayerInputHandler
{
    TogglePOVHandler(PlayerControlsData& data);

    bool a20; bool b21;                   // 0x20
    Pointer_140f47aa0 value28;                   // 0x28
    bool a30; bool b31;                   // 0x30
};

TogglePOVHandler::TogglePOVHandler(PlayerControlsData& data) : PlayerInputHandler(data), a20(false), b21(false), a30(false), b31(false)
{
}
}   // namespace f4m_140f47aa0

// @f4 0x140f47ad0
namespace f4m_140f47ad0 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned char u8;
	char pad09[0x7];
	unsigned __int64 u10;
	unsigned char u18;
};

extern void* DAT_142d49c98[];

Object* FUN_140f47ad0(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = 1;
	apThis->u10 = auiArg1;
	apThis->pVtable = DAT_142d49c98;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_140f47ad0

// @f4 0x140f47af0
namespace f4m_140f47af0 {
struct BSTEventSinkSpellAttack_Event;  // BSTEventSink<SpellAttack::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<SpellAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140f47af0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkSpellAttack_EventPtrArray::FUN_140f47af0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140f47af0

// @f4 0x140f47b30
namespace f4m_140f47b30 {
struct HeldStateHandler;  // HeldStateHandler
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<HeldStateHandler*, BSTArrayHeapAllocator>
struct HeldStateHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140f47b30();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void HeldStateHandlerPtrArray::FUN_140f47b30()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140f47b30

// @f4 0x140f47b70
namespace f4m_140f47b70 {
struct PlayerInputHandler;  // PlayerInputHandler
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<PlayerInputHandler*, BSTArrayHeapAllocator>
struct PlayerInputHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140f47b70();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void PlayerInputHandlerPtrArray::FUN_140f47b70()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140f47b70

// @f4 0x140f47c30
namespace f4m_140f47c30 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140f47c30(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140f47c30

// @f4 0x140f47d00
namespace f4m_140f47d00 {
extern "C" int FUN_141b22460(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c5fba8;
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct FUN_140f47d00_Struct
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

extern "C" void FUN_140f47d00(FUN_140f47d00_Struct* self)
{
    void* ptr = self->unk28;
    if (ptr != nullptr) {
        if (FUN_141b22460(ptr) == 0) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
        }
    }
    self->vtable = &DAT_142c5fba8;
}
}   // namespace f4m_140f47d00

// @f4 0x140f47d80
namespace f4m_140f47d80 {
void FUN_141b41e60(char*);
extern char DAT_142c5fba8[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140f47d80(char* arg0)
{
    FUN_141b41e60((arg0 + 0x30));
    *reinterpret_cast<char**>(arg0) = DAT_142c5fba8;
}
}   // namespace f4m_140f47d80

// @f4 0x140f47e80
namespace f4m_140f47e80 {
extern "C" int FUN_141b22460(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c5fba8;
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct FUN_140f47d00_Struct
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

extern "C" void FUN_140f47e80(FUN_140f47d00_Struct* self)
{
    void* ptr = self->unk28;
    if (ptr != nullptr) {
        if (FUN_141b22460(ptr) == 0) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
        }
    }
    self->vtable = &DAT_142c5fba8;
}
}   // namespace f4m_140f47e80
