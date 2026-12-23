// src/f4staging/f4blk_1401a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1401a5350
namespace f4m_1401a5350 {
void FUN_141b10d10( void* base, void* data, uint32_t dstIndex, uint32_t srcIndex, uint32_t count, uint32_t elemSize );

struct Entry12 // src: reasoned
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct BSTArrayBase // src: RTTI
{
    uint32_t size;
};

struct BSTArrayHeapAllocator12 // src: reasoned
{
    Entry12* data;
    uint32_t capacity;
};

struct Array12 : BSTArrayHeapAllocator12 // src: reasoned
{
    BSTArrayBase base;

    void FUN_1401a5350( uint32_t pos, uint32_t count );
};

void Array12::FUN_1401a5350( uint32_t pos, uint32_t count )
{
    if ( count == base.size )
    {
        if ( data != nullptr )
        {
            base.size = 0;
        }
    }
    else
    {
        FUN_141b10d10( &base, data, pos, pos + count, base.size - pos - count, sizeof( Entry12 ) );
        base.size -= count;
    }
}
}   // namespace f4m_1401a5350

// @f4 0x1401a53b0
namespace f4m_1401a53b0 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1401a53b0(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::FUN_1401a53b0(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkInventoryInterface_FavoriteChangedEvent*));
    size -= count;
}
}   // namespace f4m_1401a53b0

// @f4 0x1401a5410
namespace f4m_1401a5410 {
// Always false (a trivial override).
bool FUN_1401a5410()
{
    return false;
}
}   // namespace f4m_1401a5410

// @f4 0x1401a5420
namespace f4m_1401a5420 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void FUN_141b109b0(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        FUN_141b109b0(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Obj_1401a5420 {
    uint8_t unk00[0x10];
    uint8_t flag10;
};

struct LockTarget_1401a5420 {
    uint8_t unk00[8];
    uint8_t data08[0x18];
    BSReadWriteLock lock20;
};

struct Arg3_1401a5420 {
    uint8_t unk00[0x18];
    LockTarget_1401a5420* target18;
};

extern "C" void FUN_1400804c0(void* p, uint8_t flag);

void FUN_1401a5420(Obj_1401a5420* self, void*, Arg3_1401a5420* arg3) {
    LockTarget_1401a5420* t = arg3->target18;
    uint8_t flag = self->flag10;
    AutoWriteLock guard(&t->lock20);
    FUN_1400804c0(t->data08, flag);
}
}   // namespace f4m_1401a5420

// @f4 0x1401a5470
namespace f4m_1401a5470 {
class ExtraDataList;
class TESBoundObject;
struct InventoryStack
{
    virtual ~InventoryStack();
    uint32_t refCount;
    InventoryStack* nextStack;
    ExtraDataList* extra;
};

class StackDataWriteFunctor
{
public:
    virtual void WriteDataImpl(TESBoundObject& baseObject, InventoryStack& stack) = 0;
private:
    bool shouldSplitStacks;
    bool transferEquippedToSplitStack;
};

extern void FUN_1400983b0(ExtraDataList* extra, uint32_t flag, bool enabled);

class SetPlayerHasTakenStackFunctor : public StackDataWriteFunctor
{
public:
    void FUN_1401a5470(TESBoundObject&, InventoryStack& stack);
};

void SetPlayerHasTakenStackFunctor::FUN_1401a5470(TESBoundObject&, InventoryStack& stack)
{
    FUN_1400983b0(stack.extra, 0x20, true);
}
}   // namespace f4m_1401a5470

// @f4 0x1401a5490
namespace f4m_1401a5490 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1401a5490 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_1401a5490(Owner_1401a5490* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1401a5490

// @f4 0x1401a54b0
namespace f4m_1401a54b0 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1401a54b0 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_1401a54b0(Owner_1401a54b0* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1401a54b0

// @f4 0x1401a54d0
namespace f4m_1401a54d0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_1401a54d0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_1401a54d0

// @f4 0x1401a5500
namespace f4m_1401a5500 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	unsigned int u10;
};

struct Arg1
{
	unsigned __int64 u0;
};



Arg1* FUN_1401a5500(Object* apThis, Arg1* apArg1)
{
	if (!apThis->u10)
	{
	apArg1->u0 = 0;
	return apArg1;
	}
	apArg1->u0 = apThis->u0 + (((unsigned __int64)apThis->u10 * 3) * 4);
	return apArg1;
}
}   // namespace f4m_1401a5500

// @f4 0x1401a5530
namespace f4m_1401a5530 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1401a5530(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1401a5530

// @f4 0x1401a5550
namespace f4m_1401a5550 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1401a5550(void **item);
};

bool HolderStub::FUN_1401a5550(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1401a5550

// @f4 0x1401a5590
namespace f4m_1401a5590 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1401a5590(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1401a5590

// @f4 0x1401a55a0
namespace f4m_1401a55a0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401a55a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401a55a0

// @f4 0x1401a55f0
namespace f4m_1401a55f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401a55f0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401a55f0

// @f4 0x1401a5640
namespace f4m_1401a5640 {
struct InventoryExtraData {
  long references;
};
struct BSIntrusiveRefCounted {
  BSIntrusiveRefCounted() : references(0) {}
  uint32_t references;
};
class BGSInventoryItem {
public:
  class Stack : public BSIntrusiveRefCounted {
  public:
    Stack(InventoryExtraData *extra, uint32_t count, uint16_t flags);
    virtual ~Stack();
    void *next;
    InventoryExtraData *extra;
    uint32_t count;
    uint16_t flags;
  };
};

// src: RTTI and modding community BGSInventoryItem::Stack; construction retaining its extra data.
BGSInventoryItem::Stack::Stack(InventoryExtraData *extra, uint32_t count,
                                uint16_t flags)
    : BSIntrusiveRefCounted(), next(0), extra(extra) {
  if (extra)
    _InterlockedIncrement(&extra->references);
  this->count = count;
  this->flags = flags;
}
}   // namespace f4m_1401a5640

// @f4 0x1401a5680
namespace f4m_1401a5680 {
// src: RTTI (base of BGSInventoryItem::Stack)
struct BSIntrusiveRefCounted
{
    uint32_t refCount;

    BSIntrusiveRefCounted() : refCount(0) {}
};

class ExtraDataList : public BSIntrusiveRefCounted
{
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& other) : object(other.object)
    {
        if (other.object)
            _InterlockedIncrement(reinterpret_cast<long*>(&other.object->refCount));
    }

    T* object;
};

class BGSInventoryItem
{
public:
    // src: RTTI
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        Stack(const Stack& other);
        virtual void* DeleteThis(uint32_t flags);

        Stack* nextStack;
        BSTSmartPointer<ExtraDataList> extra;
        uint32_t count;
        uint16_t flags;
    };
};

// src: RTTI (copy constructor of BGSInventoryItem::Stack; the copy starts unlinked with no references)
BGSInventoryItem::Stack::Stack(const Stack& other)
    : nextStack(0), extra(other.extra), count(other.count), flags(other.flags)
{
}
}   // namespace f4m_1401a5680

// @f4 0x1401a56d0
namespace f4m_1401a56d0 {
extern "C" void FUN_140080790(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool a);
extern "C" void* DAT_142c5cad8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_1401a56d0 {
    volatile long refCount;
};

struct RefCounted2_1401a56d0 {
    void** vtbl;
    volatile long refCount;
};

struct Cls_1401a56d0 {
    void** vtbl;
    uint8_t unk08[8];
    RefCounted2_1401a56d0* unk10;
    RefCounted2_1401a56d0* unk18;
};

extern "C" void FUN_1401a56d0(Cls_1401a56d0* self)
{
    RefCounted_1401a56d0* rdi = reinterpret_cast<RefCounted_1401a56d0*>(self->unk18);
    self->vtbl = &DAT_142c5cad8;
    if (rdi != nullptr) {
        if (_InterlockedDecrement(&rdi->refCount) == 0) {
            FUN_140080790(rdi);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rdi, false);
        }
    }
    RefCounted2_1401a56d0* rcx = self->unk10;
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&rcx->refCount) == 0) {
            void** vtbl = rcx->vtbl;
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
        }
    }
}
}   // namespace f4m_1401a56d0

// @f4 0x1401a5760
namespace f4m_1401a5760 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct Object_1401a5760;
struct Stack;
struct Object3_1401a5760;
struct Object4_1401a5760;
struct Object5_1401a5760;
struct Object6_1401a5760;
struct Object7_1401a5760;
struct Object8_1401a5760;
struct Object9_1401a5760;
struct Object10_1401a5760;

struct Object_1401a5760
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    Object9_1401a5760* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    unsigned short m24; // +0x24
};

struct Stack
{
    void MakeDeepCopy(Object4_1401a5760* arspOutCopy) const;
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    Object3_1401a5760* m18; // +0x18
    int m20; // +0x20
    unsigned short m24; // +0x24
};

struct Object3_1401a5760
{
    int m0; // +0x0
};

struct Object4_1401a5760
{
    Object5_1401a5760* m0; // +0x0
};

struct Object5_1401a5760
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct Object6_1401a5760
{
    Object7_1401a5760* m0; // +0x0
};

struct Object7_1401a5760
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    Object8_1401a5760* m18; // +0x18
    int m20; // +0x20
    unsigned short m24; // +0x24
};

struct Object8_1401a5760
{
    int m0; // +0x0
};

struct Object9_1401a5760
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct Object10_1401a5760
{
    void* m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c5cad8[];
extern unsigned char DAT_1438cc980[];
Object_1401a5760* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);

// src: PC_PDB_2019 0x1401a5760
void Stack::MakeDeepCopy(Object4_1401a5760* arspOutCopy) const
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Object_1401a5760* result2 = (Object_1401a5760*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x28, 0, 0));
    Object_1401a5760* value5;
    if (result2 != 0)
    {
        result2->m8 = 0;
        result2->m0 = DAT_142c5cad8;
        result2->m10 = 0;
        result2->m18 = this->m18;
        if (this->m18 != 0)
        {
            _InterlockedIncrement((long*)&this->m18->m0);
        }
        result2->m20 = this->m20;
        result2->m24 = this->m24;
        value5 = result2;
    }
    else
    {
        value5 = 0;
    }
    if ((void*)value5 != (void*)arspOutCopy->m0)
    {
        Object5_1401a5760* value7 = arspOutCopy->m0;
        if (value5 != 0)
        {
            void* value6 = arspOutCopy->m0;
            _InterlockedIncrement((long*)&value5->m8);
            value7 = (Object5_1401a5760*)value6;
        }
        arspOutCopy->m0 = (Object5_1401a5760*)value5;
        if (value7 != 0)
        {
            if (_InterlockedDecrement((long*)&value7->m8) == 0)
            {
                value7->vf0(1);
            }
        }
    }
    Object6_1401a5760* sub = (Object6_1401a5760*)&this->m10;
    Object_1401a5760* cur = value5;
    Object6_1401a5760* cur2 = sub;
    while (cur2->m0 != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        Object_1401a5760* result5 = (Object_1401a5760*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x28, 0, 0));
        Object_1401a5760* value17;
        if (result5 != 0)
        {
            Object7_1401a5760* value14 = cur2->m0;
            result5->m8 = 0;
            result5->m0 = DAT_142c5cad8;
            result5->m10 = 0;
            result5->m18 = value14->m18;
            if (value14->m18 != 0)
            {
                _InterlockedIncrement((long*)&value14->m18->m0);
            }
            result5->m20 = value14->m20;
            result5->m24 = value14->m24;
            value17 = result5;
        }
        else
        {
            value17 = 0;
        }
        if ((void*)value17 != (void*)cur->m10)
        {
            Object9_1401a5760* value19 = cur->m10;
            if (value17 != 0)
            {
                void* value18 = cur->m10;
                _InterlockedIncrement((long*)&value17->m8);
                value19 = (Object9_1401a5760*)value18;
            }
            cur->m10 = (Object9_1401a5760*)value17;
            if (value19 != 0)
            {
                if (_InterlockedDecrement((long*)&value19->m8) == 0)
                {
                    value19->vf0(1);
                }
            }
        }
        Object10_1401a5760* sub2 = (Object10_1401a5760*)&cur2->m0->m10;
        cur = (Object_1401a5760*)cur->m10;
        cur2 = (Object6_1401a5760*)sub2;
    }
}
}   // namespace f4m_1401a5760

// @f4 0x1401a5900
namespace f4m_1401a5900 {
struct InventoryStackState {
  bool HaveCompatibleStackData(const InventoryStackState *other) const;
  uint8_t unknown00[0x18];
  void *extraData;
  uint32_t count;
  uint16_t flags;
};
extern bool FUN_1400828b0(void *first, void *second);
// src: reasoned comparison of stack flags and their extra-data equivalence.
bool InventoryStackState::HaveCompatibleStackData(
    const InventoryStackState *other) const {
  if (((flags ^ other->flags) & ~0x17) == 0 &&
      !FUN_1400828b0(extraData, other->extraData))
    return true;
  return false;
}
}   // namespace f4m_1401a5900

// @f4 0x1401a5940
namespace f4m_1401a5940 {
struct InventoryStackState {
  bool HaveEquivalentStackData(const InventoryStackState *other) const;
  uint8_t unknown00[0x18];
  void *extraData;
  uint32_t count;
  uint16_t flags;
};
extern bool FUN_1400828d0(void *first, void *second);
// src: reasoned comparison of stack flags and their extra-data equivalence.
bool InventoryStackState::HaveEquivalentStackData(
    const InventoryStackState *other) const {
  if (((flags ^ other->flags) & ~0x17) == 0 &&
      !FUN_1400828d0(extraData, other->extraData))
    return true;
  return false;
}
}   // namespace f4m_1401a5940

// @f4 0x1401a5980
namespace f4m_1401a5980 {
class BGSKeyword;
class TBO_InstanceData;
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {};
class ExtraDataList {
public:
    bool HasKeyWordOnAlias(const BGSKeyword*) const;
    TBO_InstanceData* GetInstanceData() const;
};
class BGSInventoryItem {
public:
    class Stack {
    public:
        virtual ~Stack();
        uint32_t refCount;
        Stack* nextStack;
        ExtraDataList* extra;
        bool HasKeyword(const BGSKeyword* keyword, const BGSKeywordForm* form) const;
    };
};

// src: PC_PDB_2019 0x1401a5980
bool BGSInventoryItem::Stack::HasKeyword(const BGSKeyword* keyword, const BGSKeywordForm* form) const
{
    return extra->HasKeyWordOnAlias(keyword) || (form && form->HasKeyword(keyword, extra->GetInstanceData()));
}
}   // namespace f4m_1401a5980

// @f4 0x1401a5a00
namespace f4m_1401a5a00 {
extern "C" void FUN_14009bfa0(void* self, void* writer);
extern "C" void FUN_140d0a110(void* self, uint32_t size);

struct Writer_1401a5a00 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t pos;
};

struct Node_1401a5a00 {
    uint8_t unk00[0x10];
    Node_1401a5a00* next;
    void* unk18;
    uint32_t unk20;
    uint16_t unk24;
};

extern "C" void FUN_1401a5a00(Node_1401a5a00* self, Writer_1401a5a00* writer)
{
    do {
        FUN_14009bfa0(self->unk18, writer);
        uint32_t edi = writer->pos + 4;
        uint32_t ebp = self->unk20;
        if (edi > writer->capacity) {
            FUN_140d0a110(writer, edi);
        }
        *reinterpret_cast<uint32_t*>(writer->data + writer->pos) = ebp;
        writer->pos = edi;
        uint16_t bp = self->unk24;
        edi += 2;
        if (edi > writer->capacity) {
            FUN_140d0a110(writer, edi);
        }
        *reinterpret_cast<uint16_t*>(writer->data + writer->pos) = bp;
        writer->pos = edi;
        self = self->next;
    } while (self != nullptr);
}
}   // namespace f4m_1401a5a00

// @f4 0x1401a5aa0
namespace f4m_1401a5aa0 {
// src: PC_PDB_2019 0x1401a5aa0

class BGSLoadFormBuffer;
class BSExtraData;
class ExtraDataList;

extern uint8_t DAT_1438cc980[];        // the memory manager instance
extern unsigned int DAT_1438cce00;     // its init fence

extern "C" void FUN_140080480(void* apBaseExtraList, void* apExtra, bool abArg);
extern "C" void* FUN_14008b230(void* apExtraList);
extern "C" void FUN_14009d540(void* apExtraList, BGSLoadFormBuffer* apLoadGameBuffer);
extern "C" void* FUN_140152c90(unsigned int auiFormID);
extern "C" void FUN_140d06e20(BGSLoadFormBuffer* apLoadGameBuffer, void* apData, unsigned int auiSize, unsigned int auiCount);
extern "C" void* FUN_141b0efd0(void* apManager, unsigned __int64 auiSize, unsigned int auiAlignment, bool abZero);
extern "C" void FUN_141b0f450(void* apManager, unsigned int* apuiInitFence);
extern "C" void FUN_141b109b0(void* apLock);
extern "C" void FUN_141b10c00(void* apLock);

// The engine's read/write lock, 8 bytes: owner thread, then the reader count.
class BSReadWriteLock
{
public:
    uint32_t m_uiWriterThread;
    uint32_t m_uiReaderCount;
};

// The list of extra data attached to an item.
class BaseExtraList
{
public:
    virtual void Unk_00();

    void* m_pExtra;      // +0x08
    void* m_pUnk10;      // +0x10
};

// The reference-counting policy of the engine's smart pointer.
struct BSTSmartPointerIntrusiveRefCount
{
};

// A reference-counted pointer to an engine object.
template <class T, class TRefCountPolicy>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(T* apObject);   // declared only

    T* m_pObject;
};

// An owned list of extra data entries, 0x28 bytes.
class ExtraDataList
{
public:
    __declspec(nothrow) ExtraDataList();

    static void* operator new(size_t auiSize)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, auiSize, 0, false);
    }

    virtual void Unk_00();

    BaseExtraList m_extraList;      // +0x08
    BSReadWriteLock m_lock;         // +0x20
};

// The extra data entry holding an outfit form id.
class BSExtraData
{
public:
    virtual void Unk_00();

    void* m_pNext;         // +0x08
    void* m_pUnk10;        // +0x10
    uint32_t m_uiFormID;   // +0x18
};

// Write access to a read/write lock: enter with the lock, leave once the work is done.
class ExtraDataWriteLock
{
public:
    void Enter(BSReadWriteLock& arLock)
    {
        m_pLock = &arLock;
        FUN_141b109b0(m_pLock);
    }

    void Leave()
    {
        if (m_pLock)
            FUN_141b10c00(m_pLock);
    }

    BSReadWriteLock* m_pLock;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual void Unk_00();
        void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

        uint32_t m_uiRefCount;      // +0x08
        void* m_spNextStack;        // +0x10
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> m_spExtra;   // +0x18
        uint32_t m_uiCount;         // +0x20
        uint16_t m_usFlags;         // +0x24
    };
};

void BGSInventoryItem::Stack::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (!m_spExtra.m_pObject)
        m_spExtra = new ExtraDataList;

    FUN_14009d540(m_spExtra.m_pObject, apLoadGameBuffer);
    FUN_140d06e20(apLoadGameBuffer, &m_uiCount, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &m_usFlags, 2, 2);

    BSExtraData* pOutfit = (BSExtraData*)FUN_14008b230(m_spExtra.m_pObject);
    if (pOutfit)
    {
        if (!FUN_140152c90(pOutfit->m_uiFormID))
        {
            ExtraDataList* pExtra = m_spExtra.m_pObject;
            ExtraDataWriteLock writeLock;
            writeLock.Enter(pExtra->m_lock);
            FUN_140080480(&pExtra->m_extraList, pOutfit, true);
            writeLock.Leave();

            --m_uiCount;
        }
    }
}
}   // namespace f4m_1401a5aa0

// @f4 0x1401a5ca0
namespace f4m_1401a5ca0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Extra data shared between stacks; the reference count is its first member.
struct ExtraDataList
{
    volatile long refCount;
};

struct ExtraDataPointer
{
    ExtraDataList* list;

    ExtraDataPointer(const ExtraDataPointer& other) : list(other.list)
    {
        if (other.list)
            _InterlockedIncrement(&other.list->refCount);
    }
};

void FUN_140125130(ExtraDataPointer* target, const ExtraDataPointer* source);

// Base of objects shared through intrusive smart pointers.
struct BSIntrusiveRefCounted
{
    long refCount;

    BSIntrusiveRefCounted() : refCount(0) {}
};

template <class T>
struct BSTSmartPointer
{
    T* ptr;

    BSTSmartPointer() : ptr(0) {}

    BSTSmartPointer& operator=(T* object)
    {
        T* previous = ptr;
        if (object != previous)
        {
            if (object)
                object->IncRef();
            ptr = object;
            if (previous)
                previous->DecRef();
        }
        return *this;
    }
};

struct BGSInventoryItem
{
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Stack();

        static void* operator new(size_t size) { return Allocate(size); }
        static void operator delete(void* memory);

        Stack(const Stack& other)
            : BSIntrusiveRefCounted(), next(), extraData(other.extraData), count(other.count), flags(other.flags)
        {
        }

        void IncRef() { _InterlockedIncrement(&refCount); }
        void DecRef()
        {
            if (_InterlockedDecrement(&refCount) == 0)
                delete this;
        }

        Stack& FUN_1401a5ca0(const Stack& other);

        BSTSmartPointer<Stack> next;
        ExtraDataPointer extraData;
        int32_t count;
        uint16_t flags;

    };
};

// Copies the stack's extra data, count and flags, and gives this stack its own copy of the following stack.
BGSInventoryItem::Stack& BGSInventoryItem::Stack::FUN_1401a5ca0(const Stack& other)
{
    FUN_140125130(&extraData, &other.extraData);
    count = other.count;
    flags = other.flags;
    if (other.next.ptr)
        next = new Stack(*other.next.ptr);
    else
        next = 0;
    return *this;
}
}   // namespace f4m_1401a5ca0

// @f4 0x1401a5e80
namespace f4m_1401a5e80 {
uint64_t FUN_1401a5760(uint64_t, uint64_t);

uint64_t FUN_1401a5e80(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
    FUN_1401a5760(arg3, arg1 + 0x8);
    return arg1;
}
}   // namespace f4m_1401a5e80

// @f4 0x1401a5eb0
namespace f4m_1401a5eb0 {
class TESBoundObject;

// A counted reference to an object.  src: modding community (Buffout 4 PDB)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(0) {}

    T* object;
};

// An item in an inventory: its form and its stacks.  src: modding community (Buffout 4 PDB)
class BGSInventoryItem {
public:
    // One stack of the item.  src: modding community (Buffout 4 PDB)
    class Stack {
    public:
        // BGSInventoryItem::Stack::MakeDeepCopy  // src: modding community (Buffout 4 PDB)
        void FUN_1401a5760(BSTSmartPointer<Stack>& copy);
    };

    BGSInventoryItem(BGSInventoryItem& other);

    TESBoundObject* object;  // src: modding community
    BSTSmartPointer<Stack> stacks;  // src: modding community
};

// Copies the item with deep copies of its stacks.  src: modding community (Buffout 4 PDB, name); body src: reasoned
BGSInventoryItem::BGSInventoryItem(BGSInventoryItem& other) : object(other.object)
{
    other.stacks.object->FUN_1401a5760(stacks);
}
}   // namespace f4m_1401a5eb0

// @f4 0x1401a5ef0
namespace f4m_1401a5ef0 {
class EntryReferencedState {
public:
  virtual ~EntryReferencedState();
  long referenceCount;
};
struct EntryStatePointer {
  EntryReferencedState *value;
  EntryStatePointer(const EntryStatePointer &source) : value(source.value) {
    if (source.value)
      _InterlockedIncrement(&source.value->referenceCount);
  }
  void Reset() {
    EntryReferencedState *previous = value;
    if (previous) {
      value = 0;
      if (_InterlockedDecrement(&previous->referenceCount) == 0)
        delete previous;
    }
  }
};
// src: reasoned — transfers an entry key and its intrusive state reference.
struct TransferredStateEntry {
  void *key;
  EntryStatePointer state;
  TransferredStateEntry(TransferredStateEntry &&source);
};
TransferredStateEntry::TransferredStateEntry(TransferredStateEntry &&source)
    : key(source.key), state(source.state) {
  source.key = 0;
  source.state.Reset();
}
}   // namespace f4m_1401a5ef0

// @f4 0x1401a5f50
namespace f4m_1401a5f50 {
struct RefCountedObject_1401a5f50 {
    void* vtable;
    volatile long refCount;
};

extern "C" {
    typedef void (*FUN_1401a5f50_VirtualCall)(void*, int);
}

extern "C" void FUN_1401a5f50(void** obj_ptr_container)
{
    void** container = obj_ptr_container;
    RefCountedObject_1401a5f50* obj = (RefCountedObject_1401a5f50*)container[1];

    if (obj != nullptr)
    {
        if (_InterlockedDecrement(&obj->refCount) == 0)
        {
            void** vtable = (void**)obj->vtable;
            FUN_1401a5f50_VirtualCall func = (FUN_1401a5f50_VirtualCall)vtable[0];
            func(obj, 1);
        }
    }
}
}   // namespace f4m_1401a5f50
