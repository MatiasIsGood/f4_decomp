// src/f4staging/f4blk_140be0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x140be4020
namespace f4m_140be4020 {
// src: PC_PDB_2019 0x140be4020
// BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>, BSTSmallArrayHeapAllocator<128> >::~BSTArray()
// (Game/Interface/Menus/VATSMenu.cpp): deletes the part infos, frees the storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);

namespace VATSMenuPrivate {

// src: PC_PDB_2019 (VATSMenuPrivate::VatsMenuObj)
class VatsMenuObj
{
public:
    // src: PC_PDB_2019 (VATSMenuPrivate::VatsMenuObj::FXPartInfo, reduced)
    class FXPartInfo
    {
    public:
        virtual ~FXPartInfo();
    };
};

}   // namespace VATSMenuPrivate

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
};

template class BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>, BSTSmallArrayHeapAllocator<128> >;
}   // namespace f4m_140be4020

// @f4 0x140be40b0
namespace f4m_140be40b0 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x378];
    uint32_t value;
};

void FUN_140be6700(Object* object, uint32_t index, uint32_t value);
void FUN_141b11be0(Object* object);
void FUN_141b10fc0(uint32_t* value);

void FUN_140be40b0(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        FUN_140be6700(object, 0, object->value);
        FUN_141b11be0(object);
        object->value = 0;
    }
    FUN_141b10fc0(&object->value);
}
}   // namespace f4m_140be40b0

// @f4 0x140be4100
namespace f4m_140be4100 {
// FUN_140be4100: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140be4100 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140be4100 {
    void FUN_140be4100();

    SmallArrayAllocator_140be4100 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_140be4100::FUN_140be4100()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140be4100

// @f4 0x140be42d0
namespace f4m_140be42d0 {
// FUN_140be42d0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140be42d0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140be42d0 {
    void FUN_140be42d0();

    SmallArrayAllocator_140be42d0 allocator;  // 00
    BSTArrayBase              base;       // 48
};

void SmallArray_140be42d0::FUN_140be42d0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140be42d0

// @f4 0x140be4310
namespace f4m_140be4310 {
void FUN_141b10fc0(BSTArrayBase* base);

struct EntryList
{
    uint8_t unk00[0xb0];
    BSTArrayBase entriesBase;  // 0xb0

    void FUN_140be5f20(bool freeMemory);
    void FUN_140be4310();
};

// Clears the list and frees its memory, then tears down the array base.
void EntryList::FUN_140be4310()
{
    FUN_140be5f20(true);
    FUN_141b10fc0(&entriesBase);
}
}   // namespace f4m_140be4310

// @f4 0x140be4340
namespace f4m_140be4340 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0xb78];
    uint32_t value;
};

void FUN_140be6580(Object* object, int zero, uint32_t value);
void FUN_141b11be0(Object* object);
void FUN_141b10fc0(uint32_t* value);

void FUN_140be4340(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        FUN_140be6580(object, 0, object->value);
        FUN_141b11be0(object);
        object->value = 0;
    }
    FUN_141b10fc0(&object->value);
}
}   // namespace f4m_140be4340

// @f4 0x140be43a0
namespace f4m_140be43a0 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x378];
    uint32_t value;
};

void FUN_140be6700(Object* object, uint32_t index, uint32_t value);
void FUN_141b11be0(Object* object);
void FUN_141b10fc0(uint32_t* value);

void FUN_140be43a0(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        FUN_140be6700(object, 0, object->value);
        FUN_141b11be0(object);
        object->value = 0;
    }
    FUN_141b10fc0(&object->value);
}
}   // namespace f4m_140be43a0

// @f4 0x140be43f0
namespace f4m_140be43f0 {
// FUN_140be43f0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140be43f0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140be43f0 {
    void FUN_140be43f0();

    SmallArrayAllocator_140be43f0 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_140be43f0::FUN_140be43f0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140be43f0

// @f4 0x140be4430
namespace f4m_140be4430 {
extern "C" void* DAT_142d27af8[];
extern "C" void* DAT_142d27ae0[];
extern "C" uint8_t* DAT_145a65380;
extern "C" void FUN_140be8c80(void* mgr, void* sink);
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t arg);
extern "C" void FUN_140be5da0(void* self);

struct AutoSpinLock_140be4430 {
    BSSpinLock* lock;
    AutoSpinLock_140be4430(BSSpinLock* l) : lock(l) {
        FUN_1400244d0(l, 0);
    }
    ~AutoSpinLock_140be4430() {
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

struct FlagWrap_140be4430 {
    uint8_t val;
    ~FlagWrap_140be4430() {
        if (val) val = 0;
    }
};

struct EventSink_140be4430 {
    void* vtbl;
    ~EventSink_140be4430() {
        vtbl = DAT_142d27ae0;
    }
};

struct EventSource_140be4430 : EventSink_140be4430 {
    uint8_t pad08[0x1];
    FlagWrap_140be4430 flag28;
    uint8_t padMid[0x2];
    BSSpinLock lock;

    ~EventSource_140be4430();
};

// Unregisters and clears the VShowingVATSCritAnim value event source under spin-lock.
// src: reasoned name
EventSource_140be4430::~EventSource_140be4430()
{
    vtbl = DAT_142d27af8;
    if (DAT_145a65380) {
        FUN_140be8c80(DAT_145a65380 + 0x10, this);
    }
    {
        AutoSpinLock_140be4430 guard(&lock);
        if (flag28.val) flag28.val = 0;
        FUN_140be5da0(this);
    }
}
}   // namespace f4m_140be4430

// @f4 0x140be4560
namespace f4m_140be4560 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void FUN_140be4560(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        long count0 = _InterlockedDecrement((long*)&apArg1->m10->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    int value4 = -1;
    if (apArg1->m0 != 0)
    {
        Object4* sub = (Object4*)&apArg1->m0->m20;
        long result = _InterlockedDecrement((long*)&sub->m8);
        if (((result) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value4 = result;
    }
}
}   // namespace f4m_140be4560

// @f4 0x140be45c0
namespace f4m_140be45c0 {
// FUN_140be45c0: tears down the three 0xb0-byte parts of a record, last to first.

struct RecordPart
{
    void FUN_1420f16d0();

    unsigned char pad00[0xb0];
};

struct ThreePartRecord
{
    void FUN_140be45c0();

    RecordPart parts[3];
};

void ThreePartRecord::FUN_140be45c0()
{
    parts[2].FUN_1420f16d0();
    parts[1].FUN_1420f16d0();
    parts[0].FUN_1420f16d0();
}
}   // namespace f4m_140be45c0

// @f4 0x140be4670
namespace f4m_140be4670 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_1401e7e60(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140be4670(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_1401e7e60(value1);
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
    }
    char* value8 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value8 != 0) {
        long value9 = _InterlockedDecrement(reinterpret_cast<long*>((value8 + 0x8)));
        if (value9 == 0) {
            char* value10 = *reinterpret_cast<char**>(value8);
            (*reinterpret_cast<void (***)(char*)>(value8))[1](value8);
        }
    }
}
}   // namespace f4m_140be4670

// @f4 0x140be46f0
namespace f4m_140be46f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xe0];
    unsigned char me0; // +0xe0
    uint8_t pade1[0x7];
    unsigned char me8; // +0xe8
    uint8_t pade9[0xf];
    void* mf8; // +0xf8
    void* m100; // +0x100
    uint8_t pad108[0x8];
    unsigned char m110; // +0x110
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
void FUN_140a08eb0(void*, void*);
void FUN_141b41e60(void*);
void FUN_141b427e0(void*);

void FUN_140be46f0(Object* apArg1)
{
    FUN_141b41e60(&apArg1->m110);
    FUN_140a08eb0(apArg1->mf8, apArg1->m100);
    if (apArg1->mf8 != 0)
    {
        DAT_146577eb0->vf12(apArg1->mf8);
    }
    FUN_141b427e0(&apArg1->me8);
    FUN_141b427e0(&apArg1->me0);
}
}   // namespace f4m_140be46f0

// @f4 0x140be4750
namespace f4m_140be4750 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_1401e7e60(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140be4750(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_1401e7e60(value1);
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_140be4750

// @f4 0x140be4800
namespace f4m_140be4800 {
void FUN_1402bfcd0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140be4800(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    if (value1 != value2) {
        if (value1 != 0) {
            long value3 = _InterlockedIncrement(reinterpret_cast<long*>(value1));
        }
        *reinterpret_cast<char**>(arg0) = value1;
        FUN_1402bfcd0(value2);
    }
    return arg0;
}
}   // namespace f4m_140be4800

// @f4 0x140be4830
namespace f4m_140be4830 {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void FUN_1402bfcd0(RefObject* object);

RefPtr* FUN_140be4830(RefPtr* self, RefObject* source)
{
    RefObject* previous = self->object;
    if (source != previous)
    {
        if (source != NULL)
            _InterlockedIncrement(&source->refCount);
        self->object = source;
        FUN_1402bfcd0(previous);
    }
    return self;
}
}   // namespace f4m_140be4830

// @f4 0x140be4860
namespace f4m_140be4860 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_1401e7e60(Counted* object);
void FUN_141b0f450(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* FUN_140be4860(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_1401e7e60(previous);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_140be4860

// @f4 0x140be48e0
namespace f4m_140be48e0 {
struct _140be48e0_Base {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct _140be48e0_Ptr {
    _140be48e0_Base* p;

    // src: reasoned name
    _140be48e0_Ptr* __fastcall MoveAssign(_140be48e0_Ptr* rhs);
};

_140be48e0_Ptr* __fastcall _140be48e0_Ptr::MoveAssign(_140be48e0_Ptr* rhs) {
    if (this != rhs) {
        _140be48e0_Base* np = rhs->p;
        rhs->p = 0;
        _140be48e0_Base* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}
}   // namespace f4m_140be48e0

// @f4 0x140be4e30
namespace f4m_140be4e30 {
struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state) throw();  // one-time singleton setup
	void Deallocate(void* a_block, bool a_aligned) throw();

	static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;  // the MemoryManager singleton
extern int32_t DAT_1438cce00;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
	return DAT_1438cc980;
}

// src: reasoned - vector deleting destructor of a 16-byte element type (count stored 8 bytes before the array).
struct PooledElement
{
	~PooledElement() { FUN_14210ead0(); }

	void FUN_14210ead0() throw();  // destructor body
	void* FUN_140be4e30(uint32_t a_flags);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
};

void* PooledElement::FUN_140be4e30(uint32_t a_flags)
{
	if (a_flags & 2) {
		int32_t* header = reinterpret_cast<int32_t*>(this) - 2;
		int32_t count = *header;
		PooledElement* element = this + count;
		while (--count >= 0)
			(--element)->~PooledElement();
		if (a_flags & 1)
			MemoryManager::GetSingleton().Deallocate(header, false);
		return header;
	}
	this->~PooledElement();
	if (a_flags & 1)
		MemoryManager::GetSingleton().Deallocate(this, false);
	return this;
}
}   // namespace f4m_140be4e30

// @f4 0x140be4f70
namespace f4m_140be4f70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140be4f70(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140be4f70

// @f4 0x140be4fc0
namespace f4m_140be4fc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140be4fc0(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140be4fc0
