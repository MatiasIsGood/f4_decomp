// src/f4staging/f4blk_140e00000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140e0c030
namespace f4m_140e0c030 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140e0c030 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_140e0a240(void*, void**);

int FUN_140e0c030(Rel140e0c030* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140e0c030* obj = (Rel140e0c030*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_140e0a240(t, pr);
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
}   // namespace f4m_140e0c030

// @f4 0x140e0c0d0
namespace f4m_140e0c0d0 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140e0b430(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140e0c0d0(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140e0b430(process, 0x2b, &slot);
}
}   // namespace f4m_140e0c0d0

// @f4 0x140e0c0f0
namespace f4m_140e0c0f0 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140e0c0f0 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_140e0a160(void*, void**);

int FUN_140e0c0f0(Rel140e0c0f0* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140e0c0f0* obj = (Rel140e0c0f0*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_140e0a160(t, pr);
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
}   // namespace f4m_140e0c0f0

// @f4 0x140e0c190
namespace f4m_140e0c190 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140e0c190 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_140e0a480(void*, void**);

int FUN_140e0c190(Rel140e0c190* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140e0c190* obj = (Rel140e0c190*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_140e0a480(t, pr);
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
}   // namespace f4m_140e0c190

// @f4 0x140e0c230
namespace f4m_140e0c230 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140e0c230 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_140e0a080(void*, void**);

int FUN_140e0c230(Rel140e0c230* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140e0c230* obj = (Rel140e0c230*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_140e0a080(t, pr);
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
}   // namespace f4m_140e0c230

// @f4 0x140e0c2d0
namespace f4m_140e0c2d0 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140e0c2d0 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_140e0a8d0(void*, void**);

int FUN_140e0c2d0(Rel140e0c2d0* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140e0c2d0* obj = (Rel140e0c2d0*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_140e0a8d0(t, pr);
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
}   // namespace f4m_140e0c2d0

// @f4 0x140e0c960
namespace f4m_140e0c960 {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140e0c960(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140e0c960

// @f4 0x140e0c9c0
namespace f4m_140e0c9c0 {
struct BSTEventSinkBleedout_Event;  // BSTEventSink<Bleedout::Event>

// BSTArray<BSTEventSink<Bleedout::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBleedout_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBleedout_EventPtrArray& array, BSTEventSinkBleedout_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBleedout_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140e0c9c0

// @f4 0x140e0ca20
namespace f4m_140e0ca20 {
struct BSTEventSinkContractedDisease_Event;  // BSTEventSink<ContractedDisease::Event>

// BSTArray<BSTEventSink<ContractedDisease::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkContractedDisease_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ContractedDisease::Event>*, BSTEventSink<ContractedDisease::Event>*>: tells whether two items are the same.
struct BSTEventSinkContractedDisease_EventEqualFunctor {
    bool operator()(const BSTEventSinkContractedDisease_Event* a, const BSTEventSinkContractedDisease_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkContractedDisease_EventPtrArray& array, BSTEventSinkContractedDisease_Event*& key, BSTEventSinkContractedDisease_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkContractedDisease_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140e0ca20

// @f4 0x140e0ca80
namespace f4m_140e0ca80 {
struct BSTEventSinkContractedDisease_Event;  // BSTEventSink<ContractedDisease::Event>

// BSTArray<BSTEventSink<ContractedDisease::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkContractedDisease_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkContractedDisease_EventPtrArray& array, BSTEventSinkContractedDisease_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkContractedDisease_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140e0ca80

// @f4 0x140e0cae0
namespace f4m_140e0cae0 {
void FUN_1402f7bf0(void* apThis);

void* FUN_140e0cae0(void* apThis)
{
	FUN_1402f7bf0(apThis);
	return apThis;
}
}   // namespace f4m_140e0cae0

// @f4 0x140e0cb00
namespace f4m_140e0cb00 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void FUN_1402f7b50(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 FUN_140e0cb00(unsigned __int64 auiArg0, Arg1* apArg1)
{
	FUN_1402f7b50(auiArg0, apArg1->u0, apArg1->u8);
	return auiArg0;
}
}   // namespace f4m_140e0cb00

// @f4 0x140e0cb20
namespace f4m_140e0cb20 {
void FUN_1402f7b50(void* apThis);

void* FUN_140e0cb20(void* apThis)
{
	FUN_1402f7b50(apThis);
	return apThis;
}
}   // namespace f4m_140e0cb20

// @f4 0x140e0cb40
namespace f4m_140e0cb40 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140e0cb40(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140e0cb40

// @f4 0x140e0cb60
namespace f4m_140e0cb60 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140e0cb60(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140e0cb60

// @f4 0x140e0cbc0
namespace f4m_140e0cbc0 {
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
struct LockedLists140E0CBC0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140E0CBC0();
};

// Starts unlocked with empty lists.
LockedLists140E0CBC0::LockedLists140E0CBC0() : flag(false)
{
}
}   // namespace f4m_140e0cbc0

// @f4 0x140e0cc30
namespace f4m_140e0cc30 {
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
struct LockedLists140E0CC30 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140E0CC30();
};

// Starts unlocked with empty lists.
LockedLists140E0CC30::LockedLists140E0CC30() : flag(false)
{
}
}   // namespace f4m_140e0cc30

// @f4 0x140e0ccc0
namespace f4m_140e0ccc0 {
struct Holder {
    void* value;
};

void FUN_1408a22e0(void* value);

Holder* FUN_140e0ccc0(Holder* object, void* value)
{
    object->value = value;
    FUN_1408a22e0(value);
    return object;
}
}   // namespace f4m_140e0ccc0

// @f4 0x140e0cd20
namespace f4m_140e0cd20 {
struct Object;
struct Localm18;
class Type2_8;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	float f1c;
};

struct Localm18
{
	char pad00[0x8];
	Type2_8* p8;
};

class Type2_8
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

void FUN_140e0c880(unsigned __int64, void*, unsigned int);
float FUN_140dfcc00(unsigned __int64, void*);

Object* FUN_140e0cd20(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4)
{
	Localm18 kLocalm18;
	apThis->u8 = auiArg2;
	apThis->u0 = auiArg1;
	apThis->u10 = auiArg3;
	apThis->u18 = (unsigned int)auiArg4;
	FUN_140e0c880(auiArg1, &kLocalm18, (unsigned int)auiArg4);
	float r1 = FUN_140dfcc00(apThis->u0, &kLocalm18);
	Type2_8* v0 = kLocalm18.p8;
	apThis->f1c = r1;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	return apThis;
}
}   // namespace f4m_140e0cd20

// @f4 0x140e0cea0
namespace f4m_140e0cea0 {
struct BSTEventSinkBleedout_Event;  // BSTEventSink<Bleedout::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Bleedout::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBleedout_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140e0cea0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBleedout_EventPtrArray::FUN_140e0cea0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140e0cea0

// @f4 0x140e0cee0
namespace f4m_140e0cee0 {
struct BSTEventSinkContractedDisease_Event;  // BSTEventSink<ContractedDisease::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ContractedDisease::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkContractedDisease_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140e0cee0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkContractedDisease_EventPtrArray::FUN_140e0cee0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140e0cee0

// @f4 0x140e0cf60
namespace f4m_140e0cf60 {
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
void FUN_140e0cf60(Object* object) {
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
}   // namespace f4m_140e0cf60
