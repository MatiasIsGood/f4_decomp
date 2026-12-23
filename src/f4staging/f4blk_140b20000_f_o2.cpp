// src/f4staging/f4blk_140b20000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140b2f160
namespace f4m_140b2f160 {
struct BGSComponent;  // BGSComponent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSComponent*, BSTArrayHeapAllocator>
struct BGSComponentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140b2f160();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSComponentPtrArray::FUN_140b2f160()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140b2f160

// @f4 0x140b2f1a0
namespace f4m_140b2f1a0 {
struct BSTTupleBGSComponentUchar;  // BSTTuple<BGSComponent*,uchar>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BGSComponent*,uchar>, BSTArrayHeapAllocator>
struct BSTTupleBGSComponentUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140b2f1a0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBGSComponentUcharArray::FUN_140b2f1a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140b2f1a0

// @f4 0x140b2f1e0
namespace f4m_140b2f1e0 {
struct BSTTupleNiAVObjectBGSKeyword;  // BSTTuple<NiAVObject*,BGSKeyword*>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<NiAVObject*,BGSKeyword*>, BSTArrayHeapAllocator>
struct BSTTupleNiAVObjectBGSKeywordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140b2f1e0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleNiAVObjectBGSKeywordArray::FUN_140b2f1e0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140b2f1e0

// @f4 0x140b2f220
namespace f4m_140b2f220 {
struct BSTTupleTESFormUint;  // BSTTuple<TESForm*,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<TESForm*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESFormUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140b2f220();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleTESFormUintArray::FUN_140b2f220()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140b2f220

// @f4 0x140b2f2b0
namespace f4m_140b2f2b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_140b2f650(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b2f2b0(char* arg0)
{
    FUN_140b2f650((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>(arg0);
    if (value2 != 0) {
        int value3 = DAT_1438cce00;
        if (value3 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value2, false);
        *reinterpret_cast<char**>(arg0) = 0;
    }
}
}   // namespace f4m_140b2f2b0

// @f4 0x140b2f310
namespace f4m_140b2f310 {
extern "C" void* DAT_142d1c140[];
extern "C" void* DAT_142d1c128[];
extern "C" uint8_t* DAT_145a61ba8;
extern "C" void FUN_140b31780(void* mgr, void* sink);
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t arg);
extern "C" void FUN_140b306c0(void* self);

struct AutoSpinLock_140b2f310 {
    BSSpinLock* lock;
    AutoSpinLock_140b2f310(BSSpinLock* l) : lock(l) {
        FUN_1400244d0(l, 0);
    }
    ~AutoSpinLock_140b2f310() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap_140b2f310 {
    uint8_t val;
    ~FlagWrap_140b2f310() {
        if (val) val = 0;
    }
};

struct EventSink_140b2f310 {
    void* vtbl;
    ~EventSink_140b2f310() {
        vtbl = DAT_142d1c128;
    }
};

struct EventSource_140b2f310 : EventSink_140b2f310 {
    uint8_t pad08[0x1];
    FlagWrap_140b2f310 flag28;
    uint8_t padMid[0x2];
    BSSpinLock lock;

    ~EventSource_140b2f310();
};

// Unregisters and clears the VShowingFeaturedItemVaultBoyEvent value event source under spin-lock.
// src: reasoned name
EventSource_140b2f310::~EventSource_140b2f310()
{
    vtbl = DAT_142d1c140;
    if (DAT_145a61ba8) {
        FUN_140b31780(DAT_145a61ba8 + 0x10, this);
    }
    {
        AutoSpinLock_140b2f310 guard(&lock);
        if (flag28.val) flag28.val = 0;
        FUN_140b306c0(this);
    }
}
}   // namespace f4m_140b2f310

// @f4 0x140b2f3e0
namespace f4m_140b2f3e0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140b2f3e0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140b2f3e0

// @f4 0x140b2f420
namespace f4m_140b2f420 {
// src: PC_PDB_2019 0x140b2f420 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d1c0c0[];
void FUN_1420b9c80(uint8_t*, uint8_t*, uint8_t*);

void FUN_140b2f420(uint8_t* a0)
{
    if (((uint8_t)((uint8_t)(*(uint32_t*)(a0 + 0x38) >> (uint8_t)0x6) & (uint8_t)0x1) != (uint8_t)0x0)) {
        FUN_1420b9c80((uint8_t*)*(uint64_t*)(a0 + 0x30), (a0 + 0x30), (uint8_t*)*(uint64_t*)(a0 + 0x40));
        *(uint64_t*)(a0 + 0x30) = (uint64_t)0;
    }
    *(uint32_t*)(a0 + 0x38) = 0;
    if (((uint8_t)((uint8_t)(((uint32_t*)(a0 + 0x18))[0] >> (uint8_t)0x6) & (uint8_t)0x1) != (uint8_t)0x0)) {
        FUN_1420b9c80((uint8_t*)*(uint64_t*)(a0 + 0x10), (a0 + 0x10), (uint8_t*)*(uint64_t*)(a0 + 0x20));
        *(uint64_t*)(a0 + 0x10) = (uint64_t)0;
    }
    ((uint32_t*)(a0 + 0x18))[0] = 0;
    *(uint64_t*)(a0) = (uint64_t)DAT_142d1c0c0;
}
}   // namespace f4m_140b2f420

// @f4 0x140b2f570
namespace f4m_140b2f570 {
// FUN_140b2f570: runs FUN_1420f16d0 on its part at +0xB0, then FUN_1420f16d0 on itself.
// src: reasoned (name unknown)
struct Inner_140b2f570 {
    uint64_t unk00;  // 00

    void FUN_1420f16d0();
};

struct Object_140b2f570 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    Inner_140b2f570 part;  // B0

    void FUN_1420f16d0();
    void FUN_140b2f570();
};

void Object_140b2f570::FUN_140b2f570()
{
    part.FUN_1420f16d0();
    FUN_1420f16d0();
}
}   // namespace f4m_140b2f570

// @f4 0x140b2f5a0
namespace f4m_140b2f5a0 {
namespace Scaleform {
namespace GFx {

// A Scaleform script value: the object interface, the type bits, then the payload.  src: RTTI (class key), Scaleform SDK layout
class Value {
public:
    class ObjectInterface {
    public:
        // Visits the elements of an array value.  src: RTTI
        class ArrVisitor {
        public:
            virtual ~ArrVisitor() {}
            virtual void Visit(uint32_t index, const Value& value) = 0;
        };
    };

    ~Value();

    bool IsManaged() const
    {
        return (type >> 6) & 1;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* data;
};

}  // namespace GFx
}  // namespace Scaleform

// Releases a managed value's object.  src: reasoned name (Scaleform ObjectInterface::ObjectRelease)
void FUN_1420b9c80(Scaleform::GFx::Value::ObjectInterface* objectInterface, Scaleform::GFx::Value* value, void* data);

// Drops the managed reference (type bit 0x40), then clears the type.
inline Scaleform::GFx::Value::~Value()
{
    if (IsManaged()) {
        FUN_1420b9c80(objectInterface, this, data);
        objectInterface = 0;
    }
    type = 0;
}

// An array visitor that holds one value.  src: reasoned name
class ValueArrVisitor : public Scaleform::GFx::Value::ObjectInterface::ArrVisitor {
public:
    void Visit(uint32_t index, const Scaleform::GFx::Value& value);
    void FUN_140b2f5a0();

    Scaleform::GFx::Value value;
};

// The visitor's teardown: destroys the held value, then the ArrVisitor base.
void ValueArrVisitor::FUN_140b2f5a0()
{
    value.~Value();
    this->ArrVisitor::~ArrVisitor();
}
}   // namespace f4m_140b2f5a0

// @f4 0x140b2f600
namespace f4m_140b2f600 {
void FUN_142107210(char*);
void FUN_141b114b0(char*);
void FUN_141b10fc0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b2f600(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x30));
    if (value1 != 0) {
        FUN_142107210(value1);
    }
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value3 != 0) {
        FUN_141b114b0(arg0);
        *reinterpret_cast<uint32_t*>((arg0 + 0x18)) = 0;
    }
    FUN_141b10fc0((arg0 + 0x18));
}
}   // namespace f4m_140b2f600

// @f4 0x140b2f650
namespace f4m_140b2f650 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b2f650(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value1 != 0) {
        int value2 = DAT_1438cce00;
        if (value2 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value1, false);
        *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    }
    char* value5 = *reinterpret_cast<char**>(arg0);
    if (value5 != 0) {
        int value6 = DAT_1438cce00;
        if (value6 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value5, false);
        *reinterpret_cast<char**>(arg0) = 0;
    }
}
}   // namespace f4m_140b2f650

// @f4 0x140b2f6f0
namespace f4m_140b2f6f0 {
namespace Scaleform {
namespace GFx {

// A value handed between the game and a movie.  src: RTTI (nested class names), GFx SDK naming
class Value {
public:
    class ObjectInterface {
    public:
        // Visits the elements of an array value.
        class ArrVisitor {
        public:
            virtual ~ArrVisitor() throw() {}
            virtual void Visit(uint32_t index, const Value& value) = 0;
        };

        void FUN_1420b9c80(Value* value, void* data) throw();
    };

    enum { ManagedBit = 6 };

    Value() : objectInterface(0), type(0) {}
    ~Value() throw()
    {
        if (IsManaged()) {
            objectInterface->FUN_1420b9c80(this, data);
            objectInterface = 0;
        }
        type = 0;
    }

    bool IsManaged() const { return (type >> ManagedBit) & 1; }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* data;
    uint64_t unk18;
};

}  // namespace GFx
}  // namespace Scaleform

// An array visitor that keeps two values.  Its destructor is the one the compiler writes: it releases the second
// value, then the first, then ends the visitor base.  The class is a template here only so that this implicit
// destructor is emitted as a function of its own; the tag parameter stands for nothing.
template <class Tag>
class TwoValueVisitor : public Scaleform::GFx::Value::ObjectInterface::ArrVisitor {
public:
    TwoValueVisitor() {}

    Scaleform::GFx::Value first;
    Scaleform::GFx::Value second;
};

template class TwoValueVisitor<int>;
}   // namespace f4m_140b2f6f0

// @f4 0x140b2f890
namespace f4m_140b2f890 {
// The event the handler receives.  src: reasoned name
struct Event {
    unsigned char pad00[0x1a];  // 0x00
    uint8_t type;               // 0x1a
};

// The handler's owning object.  src: reasoned name
struct Handler {
    unsigned char pad00[0x18];  // 0x00
    void* field18;              // 0x18
    uint32_t field20;           // 0x20
};

extern "C" bool FUN_140344ce0(void* object);
extern "C" void FUN_140b299b0(Handler* self, Event* event, bool result);

// Handles an event and marks the handler as fired.  src: reasoned name
int FUN_140b2f890(Handler* self, Event* event)
{
    if (event->type == 8) {
        FUN_140b299b0(self, event, FUN_140344ce0(self->field18));
        if (!self->field20)
            self->field20 = 1;
    }
    return 1;
}
}   // namespace f4m_140b2f890

// @f4 0x140b2ff00
namespace f4m_140b2ff00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ShowingFeaturedItemVaultBoyEvent;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VShowingFeaturedItemVaultBoyEvent@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b2ff00

// @f4 0x140b2ff50
namespace f4m_140b2ff50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ShowingFeaturedItemVaultBoyEvent;

template <class T> class BSTValueEventSource;

void FUN_140b2f310(BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>* object);  // BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>'s destructor

// src: RTTI (slot 0 of BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>'s vtable, .?AV?$BSTValueEventSource@VShowingFeaturedItemVaultBoyEvent@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>* object, unsigned int flags)
{
    FUN_140b2f310(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b2ff50

// @f4 0x140b2ffb0
namespace f4m_140b2ffb0 {
struct OwnedObject;

// The event sink's virtual table.
extern const void* const DAT_142d1c0c0[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t*,OwnedObject*,int);

void* FUN_140b2ffb0(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = DAT_142d1c0c0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)sink, 0);
    }
    return sink;
}
}   // namespace f4m_140b2ffb0
