// src/f4staging/f4blk_140f40000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "BSScrapArray.h"

// @f4 0x140f40020
namespace f4m_140f40020 {
// The array block used by the pathing stream saver.  The grow routine resizes
// the block to the requested byte count; offsets are byte offsets.
struct PathingStreamArray {
    void* reserved;
    void* data;
    uint32_t capacity;
    uint32_t bytesUsed;
};

// PathingStreamSaveGame (src: RTTI).  The array lives at offset 8.
struct PathingStreamSaveGame {
    void* reserved;
    PathingStreamArray* array;
};

// Grows the array block to hold at least the given number of bytes.
void FUN_140d0a110(PathingStreamArray* array, uint32_t minBytes);

bool FUN_140f40020(PathingStreamSaveGame* self, uint16_t value) {
    PathingStreamArray* a = self->array;
    uint32_t newUsed = a->bytesUsed + 2;
    if (newUsed > a->capacity) {
        FUN_140d0a110(a, newUsed);
    }
    *(uint16_t*)((char*)a->data + a->bytesUsed) = value;
    a->bytesUsed = newUsed;
    return true;
}
}   // namespace f4m_140f40020

// @f4 0x140f40080
namespace f4m_140f40080 {
extern "C" void FUN_140d0a110(void* self, uint32_t newCapacity);

struct Buffer_140f40080 {
    uint64_t unk00;
    uint32_t* data;
    uint32_t capacity;
    uint32_t size;
};

struct Owner_140f40080 {
    uint64_t unk00;
    Buffer_140f40080* buffer;
};

extern "C" bool FUN_140f40080(Owner_140f40080* self, uint32_t value)
{
    Buffer_140f40080* buf = self->buffer;
    uint32_t newSize = buf->size + 4;
    if (newSize > buf->capacity) {
        FUN_140d0a110(buf, newSize);
    }
    uint32_t offset = buf->size;
    uint32_t* data = buf->data;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(data) + offset) = value;
    buf->size = newSize;
    return true;
}
}   // namespace f4m_140f40080

// @f4 0x140f400d0
namespace f4m_140f400d0 {
extern "C" void FUN_140d0a110(void* self, uint32_t newCapacity);

struct Buffer_140f40080 {
    uint64_t unk00;
    uint32_t* data;
    uint32_t capacity;
    uint32_t size;
};

struct Owner_140f40080 {
    uint64_t unk00;
    Buffer_140f40080* buffer;
};

extern "C" bool FUN_140f400d0(Owner_140f40080* self, uint32_t value)
{
    Buffer_140f40080* buf = self->buffer;
    uint32_t newSize = buf->size + 4;
    if (newSize > buf->capacity) {
        FUN_140d0a110(buf, newSize);
    }
    uint32_t offset = buf->size;
    uint32_t* data = buf->data;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(data) + offset) = value;
    buf->size = newSize;
    return true;
}
}   // namespace f4m_140f400d0

// @f4 0x140f40120
namespace f4m_140f40120 {
extern "C" void FUN_140d0a110(void* self, uint32_t size);

struct Buffer_140f40120 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" bool FUN_140f40120(Buffer_140f40120* self, uint64_t value)
{
    Buffer_140f40120* buf = reinterpret_cast<Buffer_140f40120*>(self->data);
    uint32_t newSize = buf->size + 8;
    if (newSize > buf->capacity) {
        FUN_140d0a110(buf, newSize);
    }
    *reinterpret_cast<uint64_t*>(buf->data + buf->size) = value;
    buf->size = newSize;
    return true;
}
}   // namespace f4m_140f40120

// @f4 0x140f40180
namespace f4m_140f40180 {
extern "C" void FUN_140d0a110(void* self, uint32_t size);

struct Buffer_140f40120 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" bool FUN_140f40180(Buffer_140f40120* self, uint64_t value)
{
    Buffer_140f40120* buf = reinterpret_cast<Buffer_140f40120*>(self->data);
    uint32_t newSize = buf->size + 8;
    if (newSize > buf->capacity) {
        FUN_140d0a110(buf, newSize);
    }
    *reinterpret_cast<uint64_t*>(buf->data + buf->size) = value;
    buf->size = newSize;
    return true;
}
}   // namespace f4m_140f40180

// @f4 0x140f401e0
namespace f4m_140f401e0 {
// Container: data@8, capacity-bytes@0x10, length-bytes@0x14.
struct Cont97 {
    uint64_t unk00;         // +0x00
    void* f08;              // +0x08 data
    uint32_t f10;           // +0x10 capacity (bytes)
    uint32_t f14;           // +0x14 length (bytes)
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls140f401e0 {
public:
    uint64_t unk00;         // +0x00
    Cont97* f08;            // +0x08

    bool FUN_140f401e0(float v);
};

extern void FUN_140d0a110(Cont97*, uint32_t);

bool Cls140f401e0::FUN_140f401e0(float v)
{
    Cont97* c = f08;
    uint32_t newlen = c->f14 + 4;
    if (newlen > c->f10) {
        FUN_140d0a110(c, newlen);
    }
    uint32_t off = c->f14;
    *(float*)((char*)c->f08 + off) = v;
    c->f14 = newlen;
    return true;
}
}   // namespace f4m_140f401e0

// @f4 0x140f40240
namespace f4m_140f40240 {
void FUN_140d09a20(char*, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint8_t FUN_140f40240(char* p0, void* p1)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x8));
    FUN_140d09a20(v1, p1, 0);
    return 1;
}
}   // namespace f4m_140f40240

// @f4 0x140f40260
namespace f4m_140f40260 {
uint64_t FUN_141b41fe0(uint64_t);
uint64_t FUN_140d09b30(uint64_t, uint64_t, uint32_t);

uint8_t FUN_140f40260(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_141b41fe0(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    FUN_140d09b30(value2, callResult1, 0);
    return 1;
}
}   // namespace f4m_140f40260

// @f4 0x140f40290
namespace f4m_140f40290 {
// The thread-local pathing object at .tls offset 0x8d8.  src: reasoned name
extern "C" { extern __declspec(thread) void* DAT_146a8c8d8; }

// Starts the pathing save on the thread's object.  src: traced callee
extern "C" void FUN_140f41e20(void* pObject, void* pThis, void* pArg);

// Forwards the call to the thread's pathing object.
// src: RTTI (PathingStreamSaveGame, virtual function slot 12)
void FUN_140f40290(void* pThis, void* pArg)
{
    void* pObject = DAT_146a8c8d8;
    FUN_140f41e20(pObject ? pObject : NULL, pThis, pArg);
}
}   // namespace f4m_140f40290

// @f4 0x140f402c0
namespace f4m_140f402c0 {
// src: PDB 1.10.155
// PathingStreamSaveGame::DoWritePathingSolution writes one pathing solution
// through the pathing solution map of the thread's save-game state.
// Variant: the thread-local object pointer is taken into a local first.


class BSPathingSolution;
class BSPathingStreamWrite;

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class TRefCount>
class BSTSmartPointer
{
};

template <class T, int N>
class BSTSmartPointerPathingFactoryManager
{
};

class BSScrapArrayAllocator
{
};

template <class T, class TFactory, class TAllocator>
class BSTPathingSmartPointerMap
{
public:
    bool Write(BSPathingStreamWrite& aWrite,
               const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aSolution);
};

class PathingStreamSaveGame
{
public:
    static bool DoWritePathingSolution(
        BSPathingStreamWrite& aWrite,
        const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aSolution);

    uint8_t unk_00[0x20];
    BSTPathingSmartPointerMap<BSPathingSolution,
                              BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64>,
                              BSScrapArrayAllocator>
        pathingSolutionMap;
};

// The thread's save-game state; .tls starts at 0x146a8c000 (offset 0x8d8).
extern __declspec(thread) PathingStreamSaveGame* DAT_146a8c8d8;

bool PathingStreamSaveGame::DoWritePathingSolution(
    BSPathingStreamWrite& aWrite,
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aSolution)
{
    PathingStreamSaveGame* saveGame = DAT_146a8c8d8;
    return saveGame->pathingSolutionMap.Write(aWrite, aSolution);
}
}   // namespace f4m_140f402c0

// @f4 0x140f40300
namespace f4m_140f40300 {
class BSPathingStreamWrite;
class IMovementPlayIdleResult;
struct IMovementPlayIdleResultDummyFactory;
class BSScrapArrayAllocator;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer;

template <class T, class Factory, class Allocator>
struct BSTPathingSmartPointerMap {
    bool Write(BSPathingStreamWrite& stream,
               const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& value);
};

typedef BSTPathingSmartPointerMap<IMovementPlayIdleResult,
                                  IMovementPlayIdleResultDummyFactory,
                                  BSScrapArrayAllocator> PlayIdleResultMap;

struct ThreadContextPrefix {
    uint64_t slot0, slot1, slot2, slot3;
    uint64_t slot4, slot5, slot6, slot7;
};

struct PlayIdleThreadContext {
    ThreadContextPrefix prefix;
    PlayIdleResultMap results;
    PlayIdleResultMap& GetMap() { return results; }
};

extern __declspec(thread) PlayIdleThreadContext* DAT_146a8c8d8;

// src: PDB 1.10.155 PathingStreamSaveGame::DoWritePlayIdleResult
bool FUN_140f40300(BSPathingStreamWrite* self,
                   const BSTSmartPointer<IMovementPlayIdleResult,
                                         BSTSmartPointerIntrusiveRefCount>& value) {
    return DAT_146a8c8d8->GetMap().Write(*self, value);
}
}   // namespace f4m_140f40300

// @f4 0x140f40330
namespace f4m_140f40330 {
class VirtualRefCounted
{
public:
    virtual ~VirtualRefCounted();
    virtual void Unknown08();
    virtual void IncRef();
};

class VirtualRefPointer
{
public:
    VirtualRefCounted* ptr;

    VirtualRefPointer(const VirtualRefPointer& other);
};

// src: reasoned name (copy constructor of a smart pointer whose object counts references through virtuals)
VirtualRefPointer::VirtualRefPointer(const VirtualRefPointer& other)
{
    ptr = other.ptr;
    if (other.ptr)
        other.ptr->IncRef();
}
}   // namespace f4m_140f40330

// @f4 0x140f40550
namespace f4m_140f40550 {
// addr: 0x140f40550
// src: reasoned name, PC_PDB_2019 0x140f40550

class BSScrapArrayAllocator;

class IMovementPlayIdleResult_140f40550
{
public:
    virtual void Destroy(uint32_t flags);
    virtual void slot1();
    virtual void IncRef();
    virtual int DecRef();
};

struct IdleResultPtr_140f40550
{
    IMovementPlayIdleResult_140f40550* pPtr;
};

struct IdleResultTuple_140f40550
{
    IMovementPlayIdleResult_140f40550* first;
    IMovementPlayIdleResult_140f40550* second;
};

struct IdleResultArray_140f40550
{
    void* heap;                         // 0x00
    IdleResultTuple_140f40550* data;    // 0x08
    uint32_t capacity;                  // 0x10
    uint32_t pad14;
    BSTArrayBase base;                  // 0x18
};

// BSTArray Add of a pointer key and an intrusive smart pointer passed by value
uint32_t FUN_140f40550(IdleResultArray_140f40550* array, IMovementPlayIdleResult_140f40550* aP0, IdleResultPtr_140f40550* aP1)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(
        reinterpret_cast<BSScrapArrayAllocator*>(array));
    uint32_t index = array->base.AddUninitialized(functor, array->capacity, sizeof(IdleResultTuple_140f40550));
    if (index != 0xffffffff)
    {
        IMovementPlayIdleResult_140f40550* tmp = aP1->pPtr;
        if (tmp)
            tmp->IncRef();
        IdleResultTuple_140f40550 temp;
        temp.first = aP0;
        temp.second = tmp;
        IdleResultTuple_140f40550* slot = array->data + index;
        if (slot)
        {
            *slot = temp;
            if (tmp)
                tmp->IncRef();
        }
        if (tmp && tmp->DecRef() == 0)
            tmp->Destroy(1);
    }
    IMovementPlayIdleResult_140f40550* p = aP1->pPtr;
    if (p && p->DecRef() == 0)
        p->Destroy(1);
    return index;
}
}   // namespace f4m_140f40550

// @f4 0x140f40690
namespace f4m_140f40690 {
extern "C" void FUN_14249c4f0(void* object);
extern "C" void FUN_141b0f450(void* manager, void* state);
extern "C" void FUN_141b0f2e0(void* manager, void* object, bool unk);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

// A reference-counted object.  src: reasoned name
struct RefObject
{
    volatile long m_uRefCount;  // 0x00
};

// A smart pointer to a reference-counted object.  src: reasoned name
struct SmartPointer
{
    RefObject* m_pObject;  // 0x00

    SmartPointer(const SmartPointer& other) : m_pObject(other.m_pObject)
    {
        if (other.m_pObject)
            _InterlockedIncrement(&other.m_pObject->m_uRefCount);
    }

    ~SmartPointer()
    {
        RefObject* object = m_pObject;
        if (object)
        {
            if (_InterlockedDecrement(&object->m_uRefCount) == 0)
            {
                FUN_14249c4f0(object);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, object, false);
            }
        }
    }
};

// One array element.  src: reasoned name
struct Element
{
    void* m_pValue;         // 0x00
    SmartPointer m_kPointer; // 0x08

    Element(void* value, const SmartPointer& pointer)
        : m_pValue(value), m_kPointer(pointer)
    {
    }
};

// The array object.  src: reasoned name
struct ElementArray
{
    uint8_t m_auGap00[8];
    Element* m_pData;  // 0x08
};

// src: reasoned name — fills the array with element copies.
void FUN_140f40690(ElementArray* self, uint32_t index, uint32_t count,
                   void* value, SmartPointer pointer)
{
    Element* element = &self->m_pData[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        new (element) Element(value, pointer);
        ++element;
    }
}
}   // namespace f4m_140f40690

// @f4 0x140f40890
namespace f4m_140f40890 {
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
bool FUN_140f40890(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace f4m_140f40890

// @f4 0x140f40900
namespace f4m_140f40900 {
typedef void (*VisitFn)(void* key, void* val);

void FUN_140f40900(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0x618);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0x618) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace f4m_140f40900

// @f4 0x140f40a60
namespace f4m_140f40a60 {
class VirtualRefCounted
{
public:
    virtual ~VirtualRefCounted();
    virtual void Unknown08();
    virtual void IncRef();
};

class VirtualRefPointer_140f40a60
{
public:
    VirtualRefCounted* ptr;

    VirtualRefPointer_140f40a60(const VirtualRefPointer_140f40a60& other);
};

// src: reasoned name (copy constructor of a smart pointer whose object counts references through virtuals)
VirtualRefPointer_140f40a60::VirtualRefPointer_140f40a60(const VirtualRefPointer_140f40a60& other)
{
    ptr = other.ptr;
    if (other.ptr)
        other.ptr->IncRef();
}
}   // namespace f4m_140f40a60

// @f4 0x140f40b00
namespace f4m_140f40b00 {
class DispatchInterface140f40b00_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_140f40b00(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value3;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg3);
    if (value5 == 0) {
        return arg1;
    }
    reinterpret_cast<DispatchInterface140f40b00_21*>(value5)->Invoke();
    return arg1;
}
}   // namespace f4m_140f40b00

// @f4 0x140f40bc0
namespace f4m_140f40bc0 {
void FUN_140f41390(char* entry, void** value);

// Destroys every occupied entry and resets the hash map to empty.
void FUN_140f40bc0(char* map)
{
    char* entry = *(char**)(map + 0x618);
    if (entry)
    {
        unsigned int count = *(unsigned int*)(map + 4);
        while (count)
        {
            --count;
            if (*(void**)(entry + 0x10))
            {
                FUN_140f41390(entry, (void**)(entry + 8));
                *(void**)(entry + 0x10) = 0;
            }
            entry += 0x18;
        }
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(char**)(map + 0x618) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
    else
    {
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
}
}   // namespace f4m_140f40bc0

// @f4 0x140f40ca0
namespace f4m_140f40ca0 {
class IMovementPlayIdleResult {
public:
    virtual ~IMovementPlayIdleResult();
    virtual void GetResult() = 0;
    virtual unsigned IncRef() = 0;
    virtual unsigned DecRef() = 0;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs);
    T* pPtr;
};

typedef BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> IdleResultPtr;

// src: PC_PDB_2019 0x140f40ca0
template <>
const IdleResultPtr& IdleResultPtr::operator=(const IdleResultPtr& aRhs) {
    IMovementPlayIdleResult* next = aRhs.pPtr;
    if (next != pPtr) {
        IMovementPlayIdleResult* previous = pPtr;
        if (next)
            next->IncRef();
        pPtr = next;
        if (previous && previous->DecRef() == 0)
            delete previous;
    }
    return *this;
}
}   // namespace f4m_140f40ca0

// @f4 0x140f40d90
namespace f4m_140f40d90 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_140f40d90(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140f40d90

// @f4 0x140f40de0
namespace f4m_140f40de0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSPathingStreamRead, vtable slot 0 is its scalar deleting destructor)
class BSPathingStreamRead
{
public:
	virtual ~BSPathingStreamRead() {}

	void* FUN_140f40de0(unsigned int flags);
};

void* BSPathingStreamRead::FUN_140f40de0(unsigned int flags)
{
	this->BSPathingStreamRead::~BSPathingStreamRead();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140f40de0

// @f4 0x140f40e30
namespace f4m_140f40e30 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSPathingStreamWrite, vtable slot 0 is its scalar deleting destructor)
class BSPathingStreamWrite
{
public:
	virtual ~BSPathingStreamWrite() {}

	void* FUN_140f40e30(unsigned int flags);
};

void* BSPathingStreamWrite::FUN_140f40e30(unsigned int flags)
{
	this->BSPathingStreamWrite::~BSPathingStreamWrite();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140f40e30

// @f4 0x140f40e80
namespace f4m_140f40e80 {
struct Self_142518ff0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Notify();
};

// Calls the object's third virtual function when the object is not null; returns the object.
Self_142518ff0* FUN_140f40e80(Self_142518ff0* object)
{
    if (object) {
        object->Notify();
    }
    return object;
}
}   // namespace f4m_140f40e80

// @f4 0x140f40ea0
namespace f4m_140f40ea0 {
struct BSTTupleBSPathingRequestBSTSmartPointerBSPathingRequestBSTSmartPointerIntrusiveRefCount;  // BSTTuple<BSPathingRequest*,BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>>
class ScrapHeap;

// BSTArray<BSTTuple<BSPathingRequest*,BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>
struct BSTTupleBSPathingRequestBSTSmartPointerBSPathingRequestBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSPathingRequestBSTSmartPointerBSPathingRequestBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BSPathingRequest*,BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>>) */);
}
}   // namespace f4m_140f40ea0

// @f4 0x140f40ee0
namespace f4m_140f40ee0 {
struct BSTTupleBSPathingSolutionBSTSmartPointerBSPathingSolutionBSTSmartPointerIntrusiveRefCount;  // BSTTuple<BSPathingSolution*,BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>>
class ScrapHeap;

// BSTArray<BSTTuple<BSPathingSolution*,BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>
struct BSTTupleBSPathingSolutionBSTSmartPointerBSPathingSolutionBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSPathingSolutionBSTSmartPointerBSPathingSolutionBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BSPathingSolution*,BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>>) */);
}
}   // namespace f4m_140f40ee0

// @f4 0x140f40f20
namespace f4m_140f40f20 {
struct BSTTupleIMovementPlayIdleResultBSTSmartPointerIMovementPlayIdleResultBSTSmartPointerIntrusiveRefCount;  // BSTTuple<IMovementPlayIdleResult*,BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount>>
class ScrapHeap;

// BSTArray<BSTTuple<IMovementPlayIdleResult*,BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>
struct BSTTupleIMovementPlayIdleResultBSTSmartPointerIMovementPlayIdleResultBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleIMovementPlayIdleResultBSTSmartPointerIMovementPlayIdleResultBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<IMovementPlayIdleResult*,BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount>>) */);
}
}   // namespace f4m_140f40f20

// @f4 0x140f40f60
namespace f4m_140f40f60 {
class BSFixedString;
class FactoryManager_140f40f60;

class FactoryCreator_140f40f60
{
public:
    virtual ~FactoryCreator_140f40f60();
    virtual void* Create();
};

FactoryManager_140f40f60* FUN_140f413a0();
FactoryCreator_140f40f60* FUN_140f412b0(FactoryManager_140f40f60* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_140f40f60(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_140f40f60* creator = FUN_140f412b0(FUN_140f413a0(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_140f40f60

// @f4 0x140f40fd0
namespace f4m_140f40fd0 {
struct Cls_140f40fd0 {
    uint8_t unk00[8];
    void** data;
    uint8_t unk10[8];
    uint32_t count;
};

struct RefCounted_140f40fd0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool FUN_140f40fd0(Cls_140f40fd0* self, void** key, void** out)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t off = 0;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            void* item = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->data) + off);
            if (*key == item) {
                idx = i;
            }
            ++i;
            off += 0x10;
        } while (i < count);
    }
    bool found = idx != 0xFFFFFFFF;
    if (found) {
        void** arr = self->data;
        uint64_t slot = static_cast<uint64_t>(idx) * 2 + 1;
        void* newPtr = arr[slot];
        void* oldPtr = *out;
        if (newPtr != oldPtr) {
            if (newPtr != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted_140f40fd0*>(newPtr)->refCount);
            }
            *out = newPtr;
            if (oldPtr != nullptr) {
                if (_InterlockedDecrement(&reinterpret_cast<RefCounted_140f40fd0*>(oldPtr)->refCount) == 0) {
                    void** vtbl = *reinterpret_cast<void***>(oldPtr);
                    reinterpret_cast<void(*)(void*, int)>(vtbl[0])(oldPtr, 1);
                }
            }
        }
    }
    return found;
}
}   // namespace f4m_140f40fd0
