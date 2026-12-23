// src/f4staging/f4blk_141b00000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <type_traits>
#include <atomic>
#include "MemoryManager.h"
#include <vector>

// @f4 0x141b0b220
namespace f4m_141b0b220 {
extern "C" __declspec(dllimport) int ReleaseSemaphore(void* semaphore, long releaseCount,
                                                     long* previousCount);

struct QueueLock
{
    long owner;
    long count;
};

void FUN_1400244d0(QueueLock* lock, uint32_t spinCount);

struct QueueGuard
{
    QueueLock* lock;

    void Enter(QueueLock* queueLock)
    {
        lock = queueLock;
        FUN_1400244d0(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            long current = lock->count;
            long remaining = current - 1;
            if (!remaining)
            {
                lock->owner = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->count, remaining, current);
            }
            else
            {
                _InterlockedDecrement(&lock->count);
            }
        }
    }
};

struct Request;
struct RequestContext;
struct RequestNode;

struct WorkRequest
{
    Request* request;
    RequestContext* context;
    bool highPriority;
    bool canceled;
};

struct RequestQueue
{
    void* vtable;
    void* workerThread;
    void* shutdownEvent;
    QueueLock lock;
    RequestNode* pending;
    RequestNode* completed;
    void* completionEvent;
    void* pendingSemaphore;
};

bool FUN_141b0bf50(RequestNode** pending, const WorkRequest* request);

int FUN_141b0b220(RequestQueue* queue, Request* request, RequestContext* context,
                  bool highPriority)
{
    QueueGuard guard;
    guard.Enter(&queue->lock);
    {
        WorkRequest entry = {request, context, highPriority, false};
        FUN_141b0bf50(&queue->pending, &entry);
    }
    guard.Leave();
    return ReleaseSemaphore(queue->pendingSemaphore, 1, 0);
}
}   // namespace f4m_141b0b220

// @f4 0x141b0b2d0
namespace f4m_141b0b2d0 {
struct ItemBuffer_141b0b2d0
{
    uint32_t unk00;                   
    uint8_t unk04;                    
};

struct BufferHolder_141b0b2d0
{
    ItemBuffer_141b0b2d0* unk00;      
};

struct Object_141b0b2d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(void* data, uint64_t size);
};

void FUN_141b0ecc0(BufferHolder_141b0b2d0* holder, uint32_t count, uint32_t itemSize);
void FUN_141b0ed40(BufferHolder_141b0b2d0* holder);

void FUN_141b0b2d0(Object_141b0b2d0* object, void* data, uint64_t size, uint8_t flag)
{
    BufferHolder_141b0b2d0 holder;
    FUN_141b0ecc0(&holder, 5, 8);
    ItemBuffer_141b0b2d0* __restrict buffer = holder.unk00;
    uint32_t packed;
    buffer->unk04 = flag;
    packed = (uint32_t)size;
    memcpy_s(buffer, 5, &packed, 4);
    object->unk28(buffer, 5);
    if (size != 0 && data != 0)
        object->unk28(data, size);
    FUN_141b0ed40(&holder);
}
}   // namespace f4m_141b0b2d0

// @f4 0x141b0b380
namespace f4m_141b0b380 {
// Takes the spin lock (spins, then sleeps, until this thread owns it).
void FUN_1400244d0(BSSpinLock* a_lock, int a_unused);

// Holds a spin lock for its lifetime.
struct SpinLockGuardb0b380
{
	BSSpinLock* m_lock;

	explicit SpinLockGuardb0b380(BSSpinLock* a_lock) : m_lock(a_lock) { FUN_1400244d0(a_lock, 0); }
	~SpinLockGuardb0b380()
	{
		if (m_lock) {
			uint32_t count = m_lock->lockCount;
			uint32_t next = count - 1;
			if (next == 0) {
				m_lock->owningThread = 0;
				_mm_mfence();
				_InterlockedCompareExchange((long*)&m_lock->lockCount, next, count);
			} else {
				_InterlockedDecrement((long*)&m_lock->lockCount);
			}
		}
	}
};

// A node of a circular list: the next node first.
struct ListNodeb0b380
{
	ListNodeb0b380* m_next;  // 00
};

// An object with a spin lock at +0x28 and a circular list at +0x30.
struct LockedListb0b380
{
	void*            unk00;   // 00
	void*            unk08;   // 08
	void*            unk10;   // 10
	void*            unk18;   // 18
	void*            unk20;   // 20
	BSSpinLock       m_lock;  // 28
	ListNodeb0b380*  m_head;  // 30

	bool FUN_141b0b380();
};

// Under the lock: true when the list has no node or only the head that points back at itself.
bool LockedListb0b380::FUN_141b0b380()
{
	SpinLockGuardb0b380 guard(&m_lock);
	return !m_head || m_head->m_next == m_head;
}
}   // namespace f4m_141b0b380

// @f4 0x141b0b3f0
namespace f4m_141b0b3f0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock
void FUN_141489a10(void* dst, void* src) throw();
void FUN_141b0c7a0(void* p) throw();

struct BSAutoLock_141b0b3f0
{
    explicit BSAutoLock_141b0b3f0(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_141b0b3f0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Holder_141b0b3f0
{
    char* data;
};

struct Owner_141b0b3f0
{
    void* FUN_141b0b3f0(void* out);

    char pad[0x28];
    BSSpinLock lock;            // 0x28
    Holder_141b0b3f0* holder;   // 0x30
};

void* Owner_141b0b3f0::FUN_141b0b3f0(void* out)
{
    BSAutoLock_141b0b3f0 guard(&lock);
    FUN_141489a10(out, *(char**)holder + 0x10);
    FUN_141b0c7a0(&holder);
    return out;
}
}   // namespace f4m_141b0b3f0

// @f4 0x141b0b480
namespace f4m_141b0b480 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock
void FUN_141b0c2b0(void* member) throw();

// Holds the spin lock for its scope.
struct BSAutoLock_141b0b480
{
    explicit BSAutoLock_141b0b480(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_141b0b480() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Locked_141b0b480
{
    char pad00[0x28];
    BSSpinLock lock;        // 0x28
    char member[8];         // 0x30

    void FUN_141b0b480();
};

void Locked_141b0b480::FUN_141b0b480()
{
    BSAutoLock_141b0b480 guard(&lock);
    FUN_141b0c2b0(member);
}
}   // namespace f4m_141b0b480

// @f4 0x141b0b4e0
namespace f4m_141b0b4e0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 32-bit value followed by a tag byte
struct Tagged_141b0b4e0 {
    unsigned char value[4];  // 00
    unsigned char tag;       // 04
};

// src: CRT import (memcpy_s); writes the tag and copies the 32-bit value in front of it. Name unknown.
int FUN_141b0b4e0(void* unused, unsigned char tag, unsigned int value, Tagged_141b0b4e0* out)
{
    out->tag = tag;
    unsigned int local = value;
    return memcpy_s(out, 5, &local, 4);
}
}   // namespace f4m_141b0b4e0

// @f4 0x141b0b510
namespace f4m_141b0b510 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void FUN_141b0b510(void* unused, uint8_t* src, uint64_t* out, uint8_t* flag)
{
    *flag = src[4];
    uint32_t value;
    memcpy_s(&value, 8, src, 4);
    *out = value;
}
}   // namespace f4m_141b0b510

// @f4 0x141b0b550
namespace f4m_141b0b550 {
struct JsonValue
{
    uint64_t payload;
    uint32_t typeAndFlags;
    void* comments;
    int64_t startOffset;
    int64_t endOffset;
};

struct JsonReader
{
    std::aligned_storage<0xc0, 8>::type parserState;
};

struct RecursiveSpinLock
{
    uint32_t owner;
    long depth;

    void Release()
    {
        const long previous = depth;
        const long remaining = previous - 1;
        if (!remaining)
        {
            owner = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, previous);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

struct SettingsTree
{
    void* root;
};

struct JsonSettings
{
    std::aligned_storage<0x28, 8>::type settingsState;
    RecursiveSpinLock lock;
    SettingsTree tree;
};

void FUN_141489d80(JsonValue* value, uint32_t type);
JsonReader* FUN_141489630(JsonReader* reader);
bool FUN_141499e40(JsonReader* reader, const char* begin, const char* end,
                   JsonValue* root, bool collectComments);
void FUN_1401d1640(JsonReader* reader);
void FUN_1400244d0(RecursiveSpinLock* lock, uint32_t spinCount);
void FUN_141b0c080(SettingsTree* tree, const JsonValue* root);
void FUN_14148a8b0(JsonValue* value);

void FUN_141b0b550(JsonSettings* settings, const char* begin, const char* end)
{
    struct ParseState
    {
        JsonValue root;
        JsonReader reader;
    };
    ParseState parse;
    FUN_141489d80(&parse.root, 0);
    const bool parsed = FUN_141499e40(FUN_141489630(&parse.reader), begin, end, &parse.root, true);
    FUN_1401d1640(&parse.reader);
    if (parsed)
    {
        RecursiveSpinLock* lock = &settings->lock;
        FUN_1400244d0(lock, 0);
        FUN_141b0c080(&settings->tree, &parse.root);
        if (lock)
        {
            lock->Release();
        }
    }
    FUN_14148a8b0(&parse.root);
}
}   // namespace f4m_141b0b550

// @f4 0x141b0b610
namespace f4m_141b0b610 {
extern float DAT_143844268;
extern unsigned DAT_143844280;
extern float DAT_143845850;

extern "C" {
bool FUN_141b0a650(void* aBuffer, void* aFunction, uint64_t aSize);       // BSByteBuffer::Write  // src: PDB 1.10.155
void FUN_141b0a790(void* aBuffer);                                        // BSByteBuffer::Clear  // src: PDB 1.10.155
void FUN_141b0b550(void* aConnection, const unsigned char* aBegin, const unsigned char* aEnd); // QueueReceivedMessage  // src: PDB 1.10.155
void* FUN_141b0bc30(void* aDestination, void* aSource);                   // std::function copy  // src: PDB 1.10.155
int64_t FUN_141b158f0();                                                  // BSPrecisionTimer::GetTimer  // src: PDB 1.10.155
}

struct FuncCopyVTable
{
    void* (*Copy)(void* aSelf, void* aDestination);
};

struct FuncImpl
{
    FuncCopyVTable* VTable; // 0x00
};

struct FunctionObject // src: PDB 1.10.155
{
    char Storage[0x18]; // 0x00
    void* Impl;         // 0x18
};

union MessageSizeStorage
{
    uint64_t Full;
    uint32_t Low;
};

struct BSByteBuffer // src: PDB 1.10.155
{
    char Pad00[0x18];         // 0x00
    unsigned char* pData;     // 0x18
    char Pad20[0x8];          // 0x20
    uint64_t Offset;          // 0x28
};

struct BSCompanionConnection // src: PDB 1.10.155
{
    void** VTable;                    // 0x00
    int64_t StartTime;                // 0x08
    int64_t TargetTime;               // 0x10
    char Pad18[0x30];                 // 0x18
    BSByteBuffer ReceiveBuffer;       // 0x48
    FunctionObject ReceiveCoreFunc;   // 0x78
};

void FUN_141b0b610(BSCompanionConnection* apConnection) // src: PC_PDB_2019 0x141b0b610
{
    FUN_141b0a790(&apConnection->ReceiveBuffer);

    FunctionObject* coreFunc = &apConnection->ReceiveCoreFunc;
    FuncImpl* impl = (FuncImpl*)coreFunc->Impl;
    FunctionObject source;
    if (impl == nullptr)
    {
        source.Impl = nullptr;
    }
    else if (impl == (FuncImpl*)coreFunc)
    {
        source.Impl = impl->VTable->Copy(impl, &source);
    }
    else
    {
        source.Impl = impl->VTable->Copy(impl, nullptr);
    }

    if (!FUN_141b0a650(&apConnection->ReceiveBuffer, &source, 5))
        return;

    unsigned char* pData = apConnection->ReceiveBuffer.pData;
    unsigned char messageType = pData[4];
    MessageSizeStorage sizeStorage;
    memcpy_s(&sizeStorage, sizeof(sizeStorage), pData, 4);
    size_t messageSize = sizeStorage.Low;

    if (messageSize > DAT_143844280)
    {
        ((void (**)(BSCompanionConnection*))apConnection->VTable)[2](apConnection);
        return;
    }

    float timeout = DAT_143844268;
    apConnection->StartTime = FUN_141b158f0();
    apConnection->TargetTime = (int64_t)(float)(DAT_143845850 * timeout);

    if (messageType == 0)
        return;

    if (messageType == 5)
    {
        FUN_141b0a790(&apConnection->ReceiveBuffer);
        void* copied = FUN_141b0bc30(&source, &apConnection->ReceiveCoreFunc);
        if (FUN_141b0a650(&apConnection->ReceiveBuffer, copied, messageSize))
        {
            FUN_141b0b550(apConnection, apConnection->ReceiveBuffer.pData,
                          apConnection->ReceiveBuffer.pData + apConnection->ReceiveBuffer.Offset);
            return;
        }
    }

    ((void (**)(BSCompanionConnection*))apConnection->VTable)[2](apConnection);
}
}   // namespace f4m_141b0b610

// @f4 0x141b0b870
namespace f4m_141b0b870 {
// Takes the spin lock (spins, then sleeps, until this thread owns it).
void FUN_1400244d0(BSSpinLock* a_lock, int a_unused);

// Holds a spin lock for its lifetime.
struct SpinLockGuardb0b870
{
	BSSpinLock* m_lock;

	explicit SpinLockGuardb0b870(BSSpinLock* a_lock) : m_lock(a_lock) { FUN_1400244d0(a_lock, 0); }
	~SpinLockGuardb0b870()
	{
		if (m_lock) {
			uint32_t count = m_lock->lockCount;
			uint32_t next = count - 1;
			if (next == 0) {
				m_lock->owningThread = 0;
				_mm_mfence();
				_InterlockedCompareExchange((long*)&m_lock->lockCount, next, count);
			} else {
				_InterlockedDecrement((long*)&m_lock->lockCount);
			}
		}
	}
};

// A node of a circular list: the next node first.
struct ListNodeb0b870
{
	ListNodeb0b870* m_next;  // 00
};

// An object with a spin lock at +0x18 and a circular list at +0x20.
struct LockedListb0b870
{
	void*            unk00;   // 00
	void*            unk08;   // 08
	void*            unk10;   // 10
	BSSpinLock       m_lock;  // 18
	ListNodeb0b870*  m_head;  // 20

	bool FUN_141b0b870();
};

// Under the lock: true when the list has no node or only the head that points back at itself.
bool LockedListb0b870::FUN_141b0b870()
{
	SpinLockGuardb0b870 guard(&m_lock);
	return !m_head || m_head->m_next == m_head;
}
}   // namespace f4m_141b0b870

// @f4 0x141b0b980
namespace f4m_141b0b980 {
extern "C" void* DAT_142e0a6a8;

struct Cls_141b0b980 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* ptr18;
};

extern "C" Cls_141b0b980* FUN_141b0b980(Cls_141b0b980* self, void** src)
{
    void* p = self->ptr18;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        bool flag = (p != self) ? true : false;
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(p, flag);
        self->ptr18 = nullptr;
    }
    self->vtable = &DAT_142e0a6a8;
    self->unk08 = *reinterpret_cast<uint64_t*>(src);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->ptr18 = self;
    return self;
}
}   // namespace f4m_141b0b980

// @f4 0x141b0b9d0
namespace f4m_141b0b9d0 {
// FUN_141b0b9d0: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_141b0b9d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_141b0b9d0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_141b0b9d0* FUN_141b0b9d0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_141b0b9d0) < a_count ||
               (block = HeapAllocate_141b0b9d0(a_count * sizeof(Item_141b0b9d0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_141b0b9d0*>(block);
}
}   // namespace f4m_141b0b9d0

// @f4 0x141b0bc30
namespace f4m_141b0bc30 {
// A reference-counted object with a cloning virtual.  src: reasoned name
class SharedObject
{
public:
    virtual SharedObject* Clone(SharedObject* pDst);  // 0x00

    uint8_t m_auUnk008[0x10];                          // 0x08
    SharedObject* m_pObject;                           // 0x18
};

// Clones the source object into a fresh holder.  src: reasoned name
SharedObject* FUN_141b0bc30(SharedObject* pDst, SharedObject* pSrc)
{
    SharedObject* pObject = pSrc->m_pObject;
    if (pObject == NULL)
    {
        pDst->m_pObject = NULL;
        return pDst;
    }
    if (pObject == pSrc)
    {
        pDst->m_pObject = pObject->Clone(pDst);
        return pDst;
    }
    pDst->m_pObject = pObject->Clone(NULL);
    return pDst;
}
}   // namespace f4m_141b0bc30

// @f4 0x141b0bc90
namespace f4m_141b0bc90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0c230(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141b0bc90(void* apArg1)
{
    FUN_141b0c230(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_141b0bc90

// @f4 0x141b0bcf0
namespace f4m_141b0bcf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0c2b0(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141b0bcf0(void* apArg1)
{
    FUN_141b0c2b0(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_141b0bcf0

// @f4 0x141b0bdc0
namespace f4m_141b0bdc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e0a668[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141b0bdc0(void** self, uint32_t flags) {
    *self = DAT_142e0a668;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b0bdc0

// @f4 0x141b0be10
namespace f4m_141b0be10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e0a668[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141b0be10(void** self, uint32_t flags) {
    *self = DAT_142e0a668;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b0be10

// @f4 0x141b0be60
namespace f4m_141b0be60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSCompanionConnection;

void FUN_141b0ac70(BSCompanionConnection* object);  // BSCompanionConnection's destructor

// src: RTTI (slot 0 of BSCompanionConnection's vtable, .?AVBSCompanionConnection@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSCompanionConnection* object, unsigned int flags)
{
    FUN_141b0ac70(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b0be60

// @f4 0x141b0bec0
namespace f4m_141b0bec0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14148a8b0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141b0bec0(void* apArg1, int apArg2)
{
    FUN_14148a8b0(apArg1, apArg2);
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
}   // namespace f4m_141b0bec0

// @f4 0x141b0bf50
namespace f4m_141b0bf50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);

struct BSCompanionMessage
{
    uint64_t field0;
    uint64_t field8;
    uint64_t field10;
};

struct BSTListNode
{
    BSTListNode* next;
    BSTListNode* prev;
    BSCompanionMessage value;
};

static inline void* AllocateListNode()
{
    uint32_t alignment = 0;
    void* allocator = DAT_1438cc980;
    uint32_t flags = 0;
    uint32_t size = alignment + 0x28;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(allocator, size, flags, alignment);
}

struct BSTListBSCompanionMessage
{
    BSTListNode* pList;

    bool FUN_141b0bf50(const BSCompanionMessage& aValue);
};

bool BSTListBSCompanionMessage::FUN_141b0bf50(const BSCompanionMessage& aValue)
{
    bool result = false;
    if (pList == 0)
    {
        pList = (BSTListNode*)AllocateListNode();
        if (pList != 0)
        {
            pList->next = pList;
            pList->prev = pList;
        }
    }
    if (pList != 0)
    {
        BSTListNode* node = (BSTListNode*)AllocateListNode();
        if (node != 0)
        {
            BSCompanionMessage* value = (BSCompanionMessage*)((uint8_t*)node + 0x10);
            if (value != 0)
                *value = aValue;
            node->next = pList;
            node->prev = pList->prev;
            pList->prev->next = node;
            (&pList->prev)[0] = node;
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_141b0bf50
