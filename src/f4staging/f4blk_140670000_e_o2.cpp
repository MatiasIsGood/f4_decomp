// src/f4staging/f4blk_140670000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "NiRefObject.h"

// @f4 0x14067e000
namespace f4m_14067e000 {
struct Object
{
    uint8_t unknown000[0xf];
    uint8_t unknown00f;
    uint8_t unknown010[0x50];
    uint8_t unknown060;
};

extern void* DAT_1458d08a0;

void FUN_141b6d1c0(void* manager, void* field, uint8_t flag);

void FUN_14067e000(Object* object)
{
    void* field = object ? &object->unknown060 : nullptr;
    FUN_141b6d1c0(DAT_1458d08a0, field, object->unknown00f);
}
}   // namespace f4m_14067e000

// @f4 0x14067e020
namespace f4m_14067e020 {
void FUN_14067c5c0(void* apThis, void* apOut);

void FUN_14067e020(char* apThis)
{
	char acBuffer[8];
	FUN_14067c5c0(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace f4m_14067e020

// @f4 0x14067e050
namespace f4m_14067e050 {
extern volatile long DAT_145fff094;
extern volatile long DAT_145fff098;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BSResource { template<class Traits> class EntryDB; }
namespace BSFaceGenDB { namespace TRI { struct DBTraits; } }
template<class Database, unsigned Capacity>
class BSQueuedResourceCollection {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x14067e050
template<>
void BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&DAT_145fff094);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&DAT_145fff098);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(4) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace f4m_14067e050

// @f4 0x14067e0a0
namespace f4m_14067e0a0 {
// src: reasoned name
struct Holder {
    const NiPoint3* point;

    void FUN_14067e0a0(NiPoint3* out) const;
};

// Copies the held point out.
void Holder::FUN_14067e0a0(NiPoint3* out) const
{
    *out = *point;
}
}   // namespace f4m_14067e0a0

// @f4 0x14067e0c0
namespace f4m_14067e0c0 {
struct TargetData
{
    uint32_t val00;
    uint32_t val04;
    uint32_t val08;
};

struct Context
{
    uint64_t base;
    uint64_t array_ptr;
};

extern "C" void FUN_14067e0c0(Context* self, uint64_t index, TargetData* out)
{
    uint64_t* array = (uint64_t*)self->array_ptr;
    uint64_t target_addr = self->base + (index * self->array_ptr);
    
    uint32_t* src = (uint32_t*)target_addr;

    out->val00 = src[0];
    out->val04 = src[1];
    out->val08 = src[2];
}
}   // namespace f4m_14067e0c0

// @f4 0x14067e0f0
namespace f4m_14067e0f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_14067e0f0(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_14067e0f0

// @f4 0x14067e100
namespace f4m_14067e100 {
// Reasoned: a 256-entry ring; the number of entries between the read (0x800) and write (0x900) positions.
struct FUN_14067e100_Ring
{
    int32_t FUN_14067e100() const;

    uint8_t  unk00[0x800];
    volatile uint32_t readPos;  // 0x800
    uint8_t  unkPad[0xfc];
    volatile uint32_t writePos; // 0x900
};

int32_t FUN_14067e100_Ring::FUN_14067e100() const
{
    uint32_t write = writePos;
    uint32_t read = readPos;
    int32_t r = (uint8_t)read;
    int32_t w = (uint8_t)write;
    if (w >= r)
        return w - r;
    return w - r + 0x100;
}
}   // namespace f4m_14067e100

// @f4 0x14067e130
namespace f4m_14067e130 {
// Reasoned: a 256-entry ring; the number of entries between the read (0x2400) and write (0x2500) positions.
struct FUN_14067e130_Ring
{
    int32_t FUN_14067e130() const;

    uint8_t  unk00[0x2400];
    volatile uint32_t readPos;  // 0x2400
    uint8_t  unkPad[0xfc];
    volatile uint32_t writePos; // 0x2500
};

int32_t FUN_14067e130_Ring::FUN_14067e130() const
{
    uint32_t write = writePos;
    uint32_t read = readPos;
    int32_t r = (uint8_t)read;
    int32_t w = (uint8_t)write;
    if (w >= r)
        return w - r;
    return w - r + 0x100;
}
}   // namespace f4m_14067e130

// @f4 0x14067e160
namespace f4m_14067e160 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

struct Part {
    char unknown000[0x60];
    Member member;
};

void* FUN_141b41fe0(Member* member);

// src: reasoned name
struct Object {
    char unknown000[0x698];
    Part* parts[1];

    void* FUN_14067e160(int index);
};

// The value of the indexed part's member, or null when the part is missing.
void* Object::FUN_14067e160(int index)
{
    Part* part = parts[index];
    if (part)
        return FUN_141b41fe0(&part->member);
    return 0;
}
}   // namespace f4m_14067e160

// @f4 0x14067e180
namespace f4m_14067e180 {
bool FUN_14067e180(uint64_t param_rcx, uint32_t param_edx)
{
    uint64_t mask = 0x40100000000000ULL;
    uint64_t shifted_mask = mask << param_edx;

    return (param_rcx & shifted_mask) != 0;
}
}   // namespace f4m_14067e180

// @f4 0x14067e1a0
namespace f4m_14067e1a0 {
// Reasoned: the distance from a to b around a ring of the given (power-of-two) size.
int32_t FUN_14067e1a0(int32_t a, int32_t b, int32_t size)
{
    int32_t mask = size - 1;
    int32_t from = a & mask;
    int32_t to = b & mask;
    if (to >= from)
        return to - from;
    return to - from + size;
}
}   // namespace f4m_14067e1a0

// @f4 0x14067e1c0
namespace f4m_14067e1c0 {
struct ObjectWithValues {
  uint64_t value0;
  uint64_t value8;
};

uint64_t FUN_14067e1c0(ObjectWithValues *object) {
  uint64_t value = object->value8;
  object->value0 += value;
  return value;
}
}   // namespace f4m_14067e1c0

// @f4 0x14067e1d0
namespace f4m_14067e1d0 {
// Lock-free ring of 256 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing14067e1d0 {
    void* slots[256];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer_14067e1d0(LockFreePointerRing14067e1d0* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0xff];
    ring->slots[reserved & 0xff] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0xff]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace f4m_14067e1d0

// @f4 0x14067e280
namespace f4m_14067e280 {
// Does nothing (an empty override or callback).
void FUN_14067e280()
{
}
}   // namespace f4m_14067e280

// @f4 0x14067e290
namespace f4m_14067e290 {
struct Obj { char m_pad[1]; };
Obj* FUN_14067e290(Obj* self) { return (Obj*)((char*)self + 0x1c00); }
}   // namespace f4m_14067e290

// @f4 0x14067e2a0
namespace f4m_14067e2a0 {
void FUN_14067e640();

void FUN_14067e2a0(void)
{
    FUN_14067e640();
    return;
}
}   // namespace f4m_14067e2a0

// @f4 0x14067e2b0
namespace f4m_14067e2b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1c00];
    unsigned char m8; // +0x8
};

void FUN_14067daf0(void*);

void FUN_14067e2b0(Object* apArg1)
{
    FUN_14067daf0(&apArg1->m8);
}
}   // namespace f4m_14067e2b0

// @f4 0x14067e2c0
namespace f4m_14067e2c0 {
// BSFaceGenManager::PendingCustomizationData  // src: PDB 1.10.155
struct PendingCustomizationData;

// BSTLocklessQueue::PtrMultiProdCons<...>::Next  // src: PDB 1.10.155
extern "C" PendingCustomizationData* FUN_14067e1d0(unsigned char* arQueue);

// BSFaceGenManager::PendingCustomizationData::PendingCustomizationData  // src: PDB 1.10.155
extern "C" PendingCustomizationData* FUN_14067a350(PendingCustomizationData* apDest, const PendingCustomizationData* apSrc);

// BSTLocklessQueue::PtrMultiProdCons<...>::Add  // src: PDB 1.10.155
extern "C" void FUN_14067daf0(unsigned char* arQueue, PendingCustomizationData* apNode);

// BSTCommonStaticMessageQueue<PendingCustomizationData,128>  // src: PDB 1.10.155
struct StaticMessageQueue
{
    unsigned char pad[0x3080];
    unsigned char* pLLQueue;
};

// BSTCommonStaticMessageQueue<...>::Push  // src: PDB 1.10.155
extern "C" bool FUN_14067e2c0(StaticMessageQueue* this_, const PendingCustomizationData* aMessage)
{
    unsigned char* queues = this_->pLLQueue;
    PendingCustomizationData* node = FUN_14067e1d0(queues + 0x2600);
    bool pushed = node != nullptr;
    if (pushed)
    {
        PendingCustomizationData* placed = node ? FUN_14067a350(node, aMessage) : node;
        FUN_14067daf0(this_->pLLQueue + 0x1c00, placed);
    }
    return pushed;
}
}   // namespace f4m_14067e2c0

// @f4 0x14067e340
namespace f4m_14067e340 {
struct Inner
{
    unsigned char pad00[0x2400];
    volatile unsigned int f2400;
    unsigned char pad01[0x2500 - 0x2404];
    volatile unsigned int f2500;
};

struct Outer
{
    unsigned char pad00[0x3080];
    Inner* inner;
};

// Wrap-around byte distance from f2400 to f2500 (result in 0..255).
int FUN_14067e340(Outer* self)
{
    Inner* p = self->inner;
    int a = p->f2500;
    int b = p->f2400;
    b &= 0xFF;
    a &= 0xFF;
    if (a >= b)
        return a - b;
    return a - b + 256;
}
}   // namespace f4m_14067e340

// @f4 0x14067e370
namespace f4m_14067e370 {
// FUN_14067e370: whether the 32-bit value at +0x30 is zero.
// src: reasoned (name unknown)
struct Object_14067e370 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint32_t value;  // 30

    bool FUN_14067e370();
};

bool Object_14067e370::FUN_14067e370()
{
    return value == 0;
}
}   // namespace f4m_14067e370

// @f4 0x14067e380
namespace f4m_14067e380 {
struct Obj {
    char m_pad_0x0[0x248];
    char* m_value;
};

void* FUN_14067e380(Obj* self) { return self->m_value ? *(void**)(self->m_value + 0x10) : 0; }
}   // namespace f4m_14067e380

// @f4 0x14067e3a0
namespace f4m_14067e3a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* FUN_14067e3a0(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_14067e3a0

// @f4 0x14067e3b0
namespace f4m_14067e3b0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14067e3b0 {
    uint8_t unknown0[48];
    int value;
};

// Reads the value through argument 1.
int FUN_14067e3b0(Owner_14067e3b0* p) { return p->value; }
}   // namespace f4m_14067e3b0

// @f4 0x14067e3c0
namespace f4m_14067e3c0 {
// Reasoned: bit 5 of the signed flag byte at 0x70.
struct FUN_14067e3c0_Object
{
    uint32_t FUN_14067e3c0() const;

    uint8_t unk00[0x70];
    char    flags; // 0x70
};

uint32_t FUN_14067e3c0_Object::FUN_14067e3c0() const
{
    return ((uint32_t)flags & 0x20) >> 5;
}
}   // namespace f4m_14067e3c0

// @f4 0x14067e3d0
namespace f4m_14067e3d0 {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x28];
    volatile long refCount;
};

// Drops one reference to the object.
void FUN_14067e3d0(RefObject* object)
{
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;
}
}   // namespace f4m_14067e3d0

// @f4 0x14067e3f0
namespace f4m_14067e3f0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_14067d160();
void FUN_141b0f2e0(__int64, __int64, int);
void FUN_141b0f450(__int64, __int64);

// BSTSmartPointerIntrusiveRefCount<BSFaceGenUtils::FaceGenData>::Release  // src: PDB 1.10.155
void FUN_14067e3f0(long* apPtr)
{
    if (apPtr != nullptr && _InterlockedDecrement(apPtr) == 0)
    {
        FUN_14067d160();
        if (DAT_1438cce00 != 2)
            FUN_141b0f450((__int64)&DAT_1438cc980, (__int64)&DAT_1438cce00);
        FUN_141b0f2e0((__int64)&DAT_1438cc980, (__int64)apPtr, 0);
    }
}
}   // namespace f4m_14067e3f0

// @f4 0x14067e480
namespace f4m_14067e480 {
// BSTObjectArena<BSFaceGenManager::PendingCustomizationData,BSTObjectArenaHeapAlloc,128>::RemoveHeadPage  // src: PDB 1.10.155

void FUN_141b137e0(__int64, __int64);  // BSTObjectArenaHeapAlloc::Deallocate

struct BSTObjectArenaHeapAlloc
{
    void FUN_141b137e0(void* page);
};

// Arena of 128 PendingCustomizationData objects per page; the page links its next page after the buffer.
struct BSTObjectArena : public BSTObjectArenaHeapAlloc
{
    struct Page
    {
        char cBuffer[0x1c00];
        Page* pNext;
    };

    Page* pHead;          // 00
    Page** ppTail;        // 08
    Page* pCurr;          // 10
    Page* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30

    void FUN_14067e480(bool abFreeMemory);
};

void BSTObjectArena::FUN_14067e480(bool abFreeMemory)
{
    Page* pHead = this->pHead;
    Page* pNext = pHead->pNext;
    if (pHead == this->pCurr)
    {
        this->ppTail = (Page**)this;
        this->pCurrAddPos = nullptr;
        this->pCurrHeadPos = nullptr;
        this->pCurr = nullptr;
    }
    else
    {
        this->pCurrHeadPos = (char*)pNext;
    }
    if (abFreeMemory)
    {
        this->FUN_141b137e0(pHead);
        this->pHead = pNext;
    }
    else
    {
        pHead->pNext = this->pAvail;
        Page* oldHead = this->pHead;
        this->pHead = pNext;
        this->pAvail = oldHead;
    }
}
}   // namespace f4m_14067e480

// @f4 0x14067e500
namespace f4m_14067e500 {
// Arena block: next link stored at +0x1c00 (total 0x1c08 bytes).
struct Blk132 {
    char pad1[0x1C00];      // Q4 debt
    Blk132* next;           // +0x1c00
};

extern void* FUN_141b13790(void*, size_t);

// Stand-in (Q5 flagged until include/ has the class).
class Cls14067e500 {
public:
    char pad1[8];           // Q4 debt (0x00-0x07)
    Blk132** f08;           // +0x08 tail-link pointer
    Blk132* f10;            // +0x10 current block
    Blk132* f18;            // +0x18 freelist head
    void* f20;              // +0x20 cursor
    void* f28;              // +0x28 first block
    uint32_t f30;           // +0x30 count

    void* FUN_14067e500();
};

void* Cls14067e500::FUN_14067e500()
{
    if (f10 == 0 || f20 == (void*)((char*)f10 + 0x1c00)) {
        Blk132* b = f18;
        if (b) {
            f18 = b->next;
        } else {
            b = (Blk132*)FUN_141b13790(this, sizeof(Blk132));
        }
        if (b) {
            b->next = 0;
            *f08 = b;
            f08 = &b->next;
        }
        f10 = b;
        f20 = b;
        if (f28 == 0) {
            f28 = b;
        }
    }
    void* cur = f20;
    f30++;
    f20 = (char*)cur + 0x38;
    return cur;
}
}   // namespace f4m_14067e500

// @f4 0x14067e590
namespace f4m_14067e590 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_14067e590(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14067e590(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_14067e590

// @f4 0x14067e640
namespace f4m_14067e640 {
extern "C" void* FUN_14067e1d0(void* ring);
extern "C" void FUN_14067daf0(void* ring, void* ptr);
extern "C" void FUN_14067a470(void* a, void* b);
extern "C" void FUN_14067a3d0(void* a);

struct Cls_14067e640 {
    uint8_t unk00[0x3080];
    uint8_t* unk3080;
};

extern "C" bool FUN_14067e640(Cls_14067e640* self, void* arg)
{
    void* rbx;
    if (self->unk3080 != nullptr) {
        rbx = FUN_14067e1d0(self->unk3080 + 0x1c00);
    } else {
        rbx = nullptr;
    }
    bool dil = rbx != nullptr;
    if (dil) {
        FUN_14067a470(arg, rbx);
        FUN_14067a3d0(rbx);
        FUN_14067daf0(self->unk3080 + 0x2600, rbx);
    }
    return dil;
}
}   // namespace f4m_14067e640

// @f4 0x14067e6d0
namespace f4m_14067e6d0 {
extern "C" void* FUN_14067e1d0(void* self);
extern "C" void* FUN_14067a350(void* self, void* arg);
extern "C" void FUN_14067daf0(void* self, void* arg);

struct Cls_14067e6d0 {
    uint8_t unk00[0x3080];
    uint8_t* unk3080;
};

extern "C" bool FUN_14067e6d0(Cls_14067e6d0* self, void* arg)
{
    void* rax = FUN_14067e1d0(self->unk3080 + 0x2600);
    bool bl = rax != nullptr;
    if (bl) {
        if (rax != nullptr) {
            rax = FUN_14067a350(rax, arg);
        }
        FUN_14067daf0(self->unk3080 + 0x1c00, rax);
    }
    return bl;
}
}   // namespace f4m_14067e6d0

// @f4 0x14067e7f0
namespace f4m_14067e7f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14067e7f0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14067e7f0

// @f4 0x14067e840
namespace f4m_14067e840 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_14067e840(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14067e840

// @f4 0x14067e890
namespace f4m_14067e890 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18And20_14067e890(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    return fields;
}
}   // namespace f4m_14067e890

// @f4 0x14067e970
namespace f4m_14067e970 {
extern uint8_t DAT_142c4cc38[];
extern uint8_t DAT_142ceacf0[];
extern uint32_t DAT_145c08e70;

uint64_t * FUN_14067e970(uint64_t *argument1)

{
  *argument1 = (uint64_t)DAT_142c4cc38;
  *(uint32_t *)(argument1 + 1) = 0;
  _InterlockedIncrement((long *)(&DAT_145c08e70));
  *argument1 = (uint64_t)DAT_142ceacf0;
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  return argument1;
}
}   // namespace f4m_14067e970

// @f4 0x14067ea90
namespace f4m_14067ea90 {
struct RefCounted_14067ea90
{
    long refCount;   
};

// src: RTTI
struct BSFaceGenModel
{
    void* vtable;              
    uint32_t unk08;            
    uint32_t unk0c;            
    RefCounted_14067ea90* unk10;         
    uint32_t unk18;            
};

extern void* DAT_142c4cc38;
extern void* DAT_142ceacf0;
extern long DAT_145c08e70;

BSFaceGenModel* FUN_14067ea90(BSFaceGenModel* self, BSFaceGenModel* source)
{
    self->vtable = &DAT_142c4cc38;
    self->unk08 = 0;
    _InterlockedIncrement(&DAT_145c08e70);

    self->vtable = &DAT_142ceacf0;

    self->unk10 = source->unk10;
    RefCounted_14067ea90* ref = source->unk10;
    if (ref)
        _InterlockedIncrement(&ref->refCount);

    self->unk18 = 0;
    return self;
}
}   // namespace f4m_14067ea90

// @f4 0x14067eae0
namespace f4m_14067eae0 {
void FUN_14067f950(unsigned __int64, unsigned __int64);

unsigned __int64 FUN_14067eae0(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	FUN_14067f950(auiArg0 + 0x10, auiArg1 + 0x10);
	return auiArg0;
}
}   // namespace f4m_14067eae0

// @f4 0x14067eb10
namespace f4m_14067eb10 {
class NiObject : public NiRefObject
{
};

namespace BSSkin
{
    // src: modding community skin instance type
    class Instance : public NiObject
    {
    };
}

// src: PC_PDB_2019 smart pointer layout and reasoned ownership operations
template <class T>
class NiPointer
{
public:
    T* get() const { return m_pObject; }

    NiPointer& operator=(T* object)
    {
        if (m_pObject == object) {
            return *this;
        }

        T* previous = m_pObject;
        if (object) {
            object->IncRefCount();
        }
        m_pObject = object;
        if (previous) {
            previous->DecRefCount();
        }
        return *this;
    }

private:
    T* m_pObject;
};

class NiNode;
class NiTimeController;
class NiExtraData;
class NiCollisionObject;
class NiProperty;

// src: modding community scene object layouts
class NiObjectNET : public NiObject
{
    BSFixedString name;
    NiPointer<NiTimeController> controllers;
    NiExtraData** extraData;
    uint16_t extraDataSize;
    uint16_t maxExtraDataSize;
};

class NiMatrix3
{
    float entries[3][4];
};

class NiTransform
{
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

class NiBound
{
    NiPoint3 center;
    float radius;
};

class NiAVObject : public NiObjectNET
{
    NiNode* parent;
    NiPointer<NiCollisionObject> collisionObject;
    NiTransform local;
    NiTransform world;
    NiTransform previousWorld;
    NiBound worldBound;
    uint64_t flags;
    uint64_t updateState; // src: reasoned name for scene object state
};

class BSGeometry : public NiAVObject
{
    NiBound modelBound;
    NiPointer<NiProperty> properties[2];

public:
    NiPointer<BSSkin::Instance> skinInstance; // src: reasoned from the geometry's skin accessor
};

// src: reasoned mesh data layout from ownership and the mesh access chain
class BSFaceGenModelMeshData
{
    uint32_t refCount;
    NiRefObject* morphData;

public:
    BSGeometry* mesh;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 smart pointer type and single-pointer representation
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019 lock type and reasoned state based on acquisition and release
class BSNonReentrantSpinLock
{
public:
    bool TryLock()
    {
        bool acquired = _InterlockedCompareExchange(&lockState, 1, 0) == 0;
        if (acquired) {
            _mm_mfence();
        }
        return acquired;
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lockState, 0);
    }

private:
    long lockState;
};

// src: PC_PDB_2019 class layout
class BSFaceGenModel : public NiRefObject
{
public:
    bool GetSkinInstance(NiPointer<BSSkin::Instance>& arspResult) const;

private:
    BSTSmartPointer<BSFaceGenModelMeshData, BSTSmartPointerIntrusiveRefCount> spMeshData;
    mutable BSNonReentrantSpinLock MeshProtect;
};

// src: PC_PDB_2019 0x14067eb10
bool BSFaceGenModel::GetSkinInstance(NiPointer<BSSkin::Instance>& arspResult) const
{
    const bool locked = MeshProtect.TryLock();
    arspResult = nullptr;

    if (locked && spMeshData.get() && spMeshData.get()->mesh) {
        arspResult = spMeshData.get()->mesh->skinInstance.get();
    }

    const bool found = arspResult.get() != nullptr;
    if (locked) {
        MeshProtect.Unlock();
    }
    return found;
}
}   // namespace f4m_14067eb10

// @f4 0x14067ebd0
namespace f4m_14067ebd0 {
// src: RTTI and the intrusive reference-count operations.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

// src: RTTI.
class BSFaceGenMorphData : public NiRefObject {};

// src: PC_PDB_2019 0x14067ebd0
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}

    ~NiPointer() {
        T* previous = m_pObject;
        if (previous && _InterlockedExchangeAdd(&previous->refCount, -1) - 1 == 0)
            previous->DeleteThis();
    }

    NiPointer& operator=(NiPointer&& other) {
        if (m_pObject != other.m_pObject) {
            T* previous = m_pObject;
            m_pObject = other.m_pObject;
            other.m_pObject = previous;
        }
        return *this;
    }

    NiPointer& operator=(T* object) {
        T* previous = m_pObject;
        if (previous != object) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            m_pObject = object;
            if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                previous->DeleteThis();
        }
        return *this;
    }

    operator bool() const { return m_pObject != nullptr; }

private:
    T* m_pObject;
};

// src: PC_PDB_2019 0x140004c90, with the flag identified by the lock operations.
class BSNonReentrantSpinLock {
public:
    bool TryLock() {
        long expected = 0;
        const bool acquired = CompareExchange(expected, 1);
        if (acquired)
            _mm_mfence();
        return acquired;
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&locked, 0);
    }

private:
    bool CompareExchange(long& expected, long desired) {
        const long comparand = expected;
        expected = _InterlockedCompareExchange(&locked, desired, comparand);
        return expected == comparand;
    }

    long locked;
};

// src: PC_PDB_2019 0x14066ba30 and the resource lookup in GetMorph.
namespace BSFaceGenDB {
namespace TRI {
class TriData {
    // The fields preceding the morph are opaque here.
    uint64_t resourceState;
    uint64_t fileHeader;
    uint64_t vertexState;
    uint64_t triangleState;
    uint64_t textureState;
    uint64_t morphState;
    uint64_t modifierState;
    uint64_t vertexData;
    uint64_t triangleData;
    uint64_t textureData;
    uint64_t modifierData;

public:
    BSFaceGenMorphData* morph;
};
}
}

// src: PC_PDB_2019 0x14067fa80, with members named for the lookup in GetMorph.
struct FaceGenTriEntry {
    uint64_t resourceID;
    uint64_t cacheState;
    uint64_t streamState;
    uint64_t entryState;
    BSFaceGenDB::TRI::TriData* triData;
};

// src: PC_PDB_2019 0x14067e890, with members named for the mesh and TRI resources.
class BSFaceGenModelMeshData {
    long refCount;
    void* mesh;
    void* meshEntry;

public:
    FaceGenTriEntry* triEntry;

    BSFaceGenDB::TRI::TriData* GetTriData() const {
        return triEntry ? triEntry->triData : nullptr;
    }
};

class BSFaceGenModel : public NiRefObject {
public:
    bool GetMorph(NiPointer<BSFaceGenMorphData>& arspResult) const;

private:
    // src: PC_PDB_2019 0x14067ebd0
    BSFaceGenModelMeshData* spMeshData;
    mutable BSNonReentrantSpinLock MeshProtect;
};

// src: PC_PDB_2019 0x14067ebd0
bool BSFaceGenModel::GetMorph(NiPointer<BSFaceGenMorphData>& arspResult) const {
    const bool acquired = MeshProtect.TryLock();
    arspResult = NiPointer<BSFaceGenMorphData>();
    if (acquired && spMeshData) {
        const BSFaceGenDB::TRI::TriData* triData = spMeshData->GetTriData();
        arspResult = triData ? triData->morph : nullptr;
    }
    const bool hasMorph = static_cast<bool>(arspResult);
    if (acquired)
        MeshProtect.Unlock();
    return hasMorph;
}
}   // namespace f4m_14067ebd0

// @f4 0x14067eca0
namespace f4m_14067eca0 {
void FUN_14067f110(void* a, void* b, void* c, void* d, bool e);

// Reasoned: forwards to FUN_14067f110.
void FUN_14067eca0(void* a, void* b, void* c, void* d, bool e)
{
    FUN_14067f110(a, b, c, d, e);
}
}   // namespace f4m_14067eca0

// @f4 0x14067eeb0
namespace f4m_14067eeb0 {
struct ActionContext;
struct ActionSource;
struct ActionTarget;
struct ActionName;

// Argument whose name decides whether the action can run.
struct ActionArgument
{
    void* vtable;
    ActionName* name;  // 0x08
};

bool FUN_14067ecc0(ActionContext* context, ActionTarget* target);
int FUN_141b42170(ActionName** name);
bool FUN_14067ef30(ActionContext* context, ActionSource* source, ActionArgument* argument, ActionTarget* target,
                   float value, bool immediate);

// Runs the action right away when the target accepts it and the argument is named.
bool FUN_14067eeb0(ActionContext* context, ActionSource* source, ActionArgument* argument, ActionTarget* target,
                   float value)
{
    if (FUN_14067ecc0(context, target) && FUN_141b42170(&argument->name))
        return FUN_14067ef30(context, source, argument, target, value, true);
    return false;
}
}   // namespace f4m_14067eeb0
