// src/f4staging/f4blk_141cb0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x141cba000
namespace f4m_141cba000 {
struct Object;

struct Object
{
	char pad00[0x40];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
};



void FUN_141cba000(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->u40 = auiArg1;
	apThis->u48 = auiArg2;
	apThis->u50 = 0;
}
}   // namespace f4m_141cba000

// @f4 0x141cba020
namespace f4m_141cba020 {
// An owner of the hash table the lookup runs against.  src: reasoned name
struct TableOwner {
    uint64_t unknown00;             // 0x00
    unsigned char unknown08[0x18];  // 0x08
    void* table;                    // 0x20
};

extern "C" void FUN_141b10740(uint32_t* hash, const void* data, int32_t length, uint32_t seed);
extern "C" int32_t FUN_141cb1b00(TableOwner* owner, void* table, uint32_t hash, const void* key, void* value,
                                 void* entry);
extern "C" void FUN_140d10740(TableOwner* owner);

// Inserts or looks the key up, retrying after the owner flushes.  src: reasoned name
bool TableOwner_InsertOrFind(TableOwner* owner, const void* key, void* value)
{
    uint16_t entry;
    uint32_t hash;
    FUN_141b10740(&hash, key, 0xc, 0);
    uint32_t cachedHash = hash;
    int32_t status = FUN_141cb1b00(owner, owner->table, cachedHash, key, value, &entry);
    while (status == 0) {
        FUN_140d10740(owner);
        status = FUN_141cb1b00(owner, owner->table, cachedHash, key, value, &entry);
    }
    return status == 1;
}
}   // namespace f4m_141cba020

// @f4 0x141cba0d0
namespace f4m_141cba0d0 {
struct Object_141cba0d0
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Sets the 32-bit field at offset 0x18.
void FUN_141cba0d0(Object_141cba0d0* object, uint32_t value)
{
    object->value = value;
}
}   // namespace f4m_141cba0d0

// @f4 0x141cba0e0
namespace f4m_141cba0e0 {
struct Target_141cba0e0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void Call(); // slot 4
};

struct Object_141cba0e0
{
    void FUN_141cba0e0();

    Target_141cba0e0* target; // 0x00
};

// Forwards to the target.
void Object_141cba0e0::FUN_141cba0e0()
{
    target->Call();
}
}   // namespace f4m_141cba0e0

// @f4 0x141cba0f0
namespace f4m_141cba0f0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
};
void FUN_141cba0f0(UnknownRecord* record, int value)
{
    record->unk28 = value;
}
}   // namespace f4m_141cba0f0

// @f4 0x141cba100
namespace f4m_141cba100 {
// Sets or clears the low bit of the object's flag word.
struct FlagOwner
{
    char padding[0x38];
    unsigned __int64 flags;
};

void FUN_141cba100(FlagOwner* owner, bool enable)
{
    if (enable)
        owner->flags |= 1ULL;
    else
        owner->flags &= ~1ULL;
}
}   // namespace f4m_141cba100

// @f4 0x141cba110
namespace f4m_141cba110 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetQwordBitAt90Mask1(uint64_t* fields, bool enabled) {
    if (enabled) {
        fields[18] |= 0x1;
    } else {
        fields[18] &= ~0x1;
    }
}
}   // namespace f4m_141cba110

// @f4 0x141cba130
namespace f4m_141cba130 {
struct Target_141cba130
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void Call(); // slot 6
};

struct Object_141cba130
{
    void FUN_141cba130();

    Target_141cba130* target; // 0x00
};

// Forwards to the target.
void Object_141cba130::FUN_141cba130()
{
    target->Call();
}
}   // namespace f4m_141cba130

// @f4 0x141cba140
namespace f4m_141cba140 {
// mov qword ptr [rcx + 0x10], rdx. // src: reasoned name

void FUN_141cba140(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x10) = a2;
}
}   // namespace f4m_141cba140

// @f4 0x141cba150
namespace f4m_141cba150 {
// mov qword ptr [rcx + 0x10], rdx. // src: reasoned name

void FUN_141cba150(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x10) = a2;
}
}   // namespace f4m_141cba150

// @f4 0x141cba160
namespace f4m_141cba160 {
struct Obj {
    char m_pad_0x0[0x98];
    void* m_value;
};

void FUN_141cba160(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141cba160

// @f4 0x141cba170
namespace f4m_141cba170 {
// mov qword ptr [rcx + 0x18], rdx. // src: reasoned name

void FUN_141cba170(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x18) = a2;
}
}   // namespace f4m_141cba170

// @f4 0x141cba180
namespace f4m_141cba180 {
struct Obj {
    char m_pad_0x0[0xa0];
    void* m_value;
};

void FUN_141cba180(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141cba180

// @f4 0x141cba190
namespace f4m_141cba190 {
// mov qword ptr [rcx + 0x10], rdx. // src: reasoned name

void FUN_141cba190(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x10) = a2;
}
}   // namespace f4m_141cba190

// @f4 0x141cba1a0
namespace f4m_141cba1a0 {
struct Obj {
    char m_pad_0x0[0x98];
    void* m_value;
};

void FUN_141cba1a0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141cba1a0

// @f4 0x141cba1b0
namespace f4m_141cba1b0 {
struct Target_141cba1b0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void Call(); // slot 11
};

struct Object_141cba1b0
{
    void FUN_141cba1b0();

    Target_141cba1b0* target; // 0x00
};

// Forwards to the target.
void Object_141cba1b0::FUN_141cba1b0()
{
    target->Call();
}
}   // namespace f4m_141cba1b0

// @f4 0x141cba1c0
namespace f4m_141cba1c0 {
// mov qword ptr [rcx + 0x20], rdx. // src: reasoned name

void FUN_141cba1c0(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x20) = a2;
}
}   // namespace f4m_141cba1c0

// @f4 0x141cba1d0
namespace f4m_141cba1d0 {
struct Object;

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
};



void FUN_141cba1d0(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u38 = apThis->u38 & 1;
	apThis->u38 = apThis->u38 | auiArg1;
}
}   // namespace f4m_141cba1d0

// @f4 0x141cba1e0
namespace f4m_141cba1e0 {
struct Object;

struct Object
{
	char pad00[0x90];
	unsigned __int64 u90;
};



void FUN_141cba1e0(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u90 = apThis->u90 & 1;
	apThis->u90 = apThis->u90 | auiArg1;
}
}   // namespace f4m_141cba1e0

// @f4 0x141cba1f0
namespace f4m_141cba1f0 {
void FUN_141cba1f0(void *object, uint8_t value) {
  uint64_t *flags =
      reinterpret_cast<uint64_t *>(static_cast<char *>(object) + 0x38);
  if (value) {
    *flags &= ~1ULL;
  } else {
    *flags |= 1;
  }
}
}   // namespace f4m_141cba1f0

// @f4 0x141cba200
namespace f4m_141cba200 {
struct Object_141cba200 {
    char unk00[0x90];
    unsigned long long flags;  // 90
};

// src: reasoned; clears bit 0 of the flags when the argument is true, sets it otherwise. Name unknown.
void FUN_141cba200(Object_141cba200* object, bool clear)
{
    if (clear) {
        object->flags &= ~1ull;
        return;
    }
    object->flags |= 1;
}
}   // namespace f4m_141cba200

// @f4 0x141cba220
namespace f4m_141cba220 {
// mov qword ptr [rcx + 0x18], rdx. // src: reasoned name

void FUN_141cba220(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x18) = a2;
}
}   // namespace f4m_141cba220

// @f4 0x141cba230
namespace f4m_141cba230 {
struct Obj {
    char m_pad_0x0[0xa0];
    void* m_value;
};

void FUN_141cba230(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141cba230

// @f4 0x141cba240
namespace f4m_141cba240 {
// mov qword ptr [rcx + 0x20], rdx. // src: reasoned name

void FUN_141cba240(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x20) = a2;
}
}   // namespace f4m_141cba240

// @f4 0x141cba250
namespace f4m_141cba250 {
struct Obj {
    char m_pad_0x0[0xa8];
    void* m_value;
};

void FUN_141cba250(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141cba250

// @f4 0x141cba260
namespace f4m_141cba260 {
void FUN_141cba260(__int64* destination, __int64 value)
{
    *destination = value;
}
}   // namespace f4m_141cba260

// @f4 0x141cba270
namespace f4m_141cba270 {
struct ObjectWithWritablePointer10 {
  void *unk00;
  void *unk08;
  void *pointer10;
};

void FUN_141cba270(ObjectWithWritablePointer10 *object, void *value) {
  object->pointer10 = value;
}
}   // namespace f4m_141cba270

// @f4 0x141cba280
namespace f4m_141cba280 {
struct Obj {
    char m_pad_0x0[0x98];
    void* m_value;
};

void FUN_141cba280(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141cba280

// @f4 0x141cba290
namespace f4m_141cba290 {
// mov qword ptr [rcx + 0x18], rdx. // src: reasoned name

void FUN_141cba290(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x18) = a2;
}
}   // namespace f4m_141cba290

// @f4 0x141cba2a0
namespace f4m_141cba2a0 {
struct Obj {
    char m_pad_0x0[0xa0];
    void* m_value;
};

void FUN_141cba2a0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141cba2a0

// @f4 0x141cba2b0
namespace f4m_141cba2b0 {
struct Target_141cba2b0
{
    virtual void unk00();
    virtual void unk01();
    virtual void Call(); // slot 2
};

struct Object_141cba2b0
{
    void FUN_141cba2b0();

    Target_141cba2b0* target; // 0x00
};

// Forwards to the target.
void Object_141cba2b0::FUN_141cba2b0()
{
    target->Call();
}
}   // namespace f4m_141cba2b0

// @f4 0x141cba2c0
namespace f4m_141cba2c0 {
struct Object_141cba2c0
{
    uint8_t unk00[0x2C];
    uint32_t value; // 0x2C
};

// Sets the 32-bit field at offset 0x2C.
void FUN_141cba2c0(Object_141cba2c0* object, uint32_t value)
{
    object->value = value;
}
}   // namespace f4m_141cba2c0

// @f4 0x141cba2d0
namespace f4m_141cba2d0 {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dest, size_t destSize, const void* src, size_t count);

struct Elem_141cba2d0
{
    char data[0x80];
};

struct Table_141cba2d0
{
    Elem_141cba2d0 items[1];

    void FUN_141cba2d0(uint32_t index, uint32_t end);
};

void Table_141cba2d0::FUN_141cba2d0(uint32_t index, uint32_t end)
{
    uint32_t count = end - index;
    if (count)
    {
        uint32_t bytes = count * sizeof(Elem_141cba2d0);
        memmove_s(items + index, bytes, items + index + 1, bytes);
    }
}
}   // namespace f4m_141cba2d0

// @f4 0x141cba300
namespace f4m_141cba300 {
// Removes entry a_index from two parallel arrays (12-byte entries at +0x000, 8-byte entries at +0x998) by shifting the
// entries up to a_end down by one.

struct Entry12
{
	uint32_t unk00;  // 00
	uint32_t unk04;  // 04
	uint32_t unk08;  // 08
};

struct ParallelArrays
{
	void FUN_141cba300(uint32_t a_index, uint32_t a_end);

	Entry12 entries[204];  // 000
	uint64_t unk990;  // 990
	uint64_t values[1];    // 998
};

void ParallelArrays::FUN_141cba300(uint32_t a_index, uint32_t a_end)
{
	uint32_t count = a_end - a_index;
	if (count) {
		uint32_t entryBytes = count * 12;
		uint32_t valueBytes = count * 8;
		memmove_s(&entries[a_index], entryBytes, &entries[a_index] + 1, entryBytes);
		memmove_s(&values[a_index], valueBytes, &values[a_index] + 1, valueBytes);
	}
}
}   // namespace f4m_141cba300

// @f4 0x141cba3c0
namespace f4m_141cba3c0 {
class BSEventFlag {
public:
    void* hEvent;
};

class BSReadWriteLock {
public:
    void LockForRead() throw();
    void UnlockRead() throw();
    unsigned writerThread;
    volatile unsigned lockCount;
};
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) throw() { lock.LockForRead(); }
    static void Unlock(T& lock) throw() { lock.UnlockRead(); }
};

namespace BSResource {
class Stream {
public:
    virtual ~Stream() throw();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual unsigned DoPrefetchAt(unsigned __int64 uiBytes, unsigned __int64 uiOffset, unsigned uiPriority) const;
    virtual unsigned DoStartTaggedPrioritizedRead(void* apBuffer, unsigned __int64 uiBytes, unsigned __int64 uiOffset, unsigned uiPriority,
                                                  volatile unsigned* apCompletionTagOut, unsigned& arCompletionTagWaitValue,
                                                  BSEventFlag* apEventFlag) const throw();

    unsigned uiTotalSize;
    long uiFlags;

    bool IsWritable() const { return (uiFlags & 1) != 0; }
    unsigned StartTaggedPrioritizedRead(void* apBuffer, unsigned __int64 uiBytes, unsigned __int64 uiOffset, unsigned uiPriority,
                                        volatile unsigned* apCompletionTagOut, unsigned& arCompletionTagWaitValue,
                                        BSEventFlag* apEventFlag) const throw() {
        if (IsWritable())
            return 8;
        return DoStartTaggedPrioritizedRead(apBuffer, uiBytes, uiOffset, uiPriority, apCompletionTagOut, arCompletionTagWaitValue, apEventFlag);
    }
    void IncRef() throw() {
        long current = uiFlags;
        long expected;
        do {
            expected = current;
            current = _InterlockedCompareExchange(&uiFlags, expected + 0x1000, expected);
        } while (current != expected);
    }
    void DecRef() throw() {
        long current = uiFlags;
        long expected, updated;
        do {
            expected = current;
            updated = current - 0x1000;
            current = _InterlockedCompareExchange(&uiFlags, updated, expected);
        } while (current != expected);
        if ((updated & 0xfffff000) == 0)
            delete this;
    }
};
}
template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() throw() {
        if (ptr)
            ptr->DecRef();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) throw() {
        T* old = ptr;
        if (old != rhs.ptr) {
            ptr = rhs.ptr;
            if (ptr)
                ptr->IncRef();
            if (old)
                old->DecRef();
        }
        return *this;
    }
    T* operator->() const { return ptr; }
};

struct RenderGlobals {
    char pad00[0x108];
    unsigned uiFrameTag;
};
extern RenderGlobals* DAT_1458d0800;

namespace BSTextureStreamer {
struct ChunkDesc {
    unsigned __int64 uiOffset;
    unsigned uiSize;
    char pad0c[0xc];
};
struct RequestDesc {
    char pad00[0xc];
    unsigned char ucDataFileIndex;
    unsigned char pad0d;
    unsigned short usChunkOffset;
    char pad10[0x70];
};
struct TextureRequest {
    RequestDesc Desc;
    unsigned uiUncompressedSizesA[4];
    uintptr_t uiParentAndBlack;
    TextureRequest *pLeft, *pRight, **ppRoot, *pNext, *pAuxBatchLink;
    void* Handle;
    void* spTexture;
    const char* Name;
    volatile unsigned* puiUserTag;
    void* pInputBuffer;
    unsigned uiMinLODOrSlice, uiPriority, uiReqID, uiTotalLoadSize;
    volatile unsigned uiIoTag;
    unsigned uiIoTagValue;
    unsigned short usFirstDesiredChunk, usLastDesiredChunk;
    int eType;
    bool bForceSRGB, bAllowDegrade, bEscalated, bQueueAllocated, bNeedTagSignal, bDegradeInProgress;

    const ChunkDesc& GetChunk(unsigned auiIndex) const {
        return *reinterpret_cast<const ChunkDesc*>(reinterpret_cast<const char*>(this) + (Desc.usChunkOffset + static_cast<size_t>(auiIndex) * sizeof(ChunkDesc)));
    }
};

class Manager {
public:
    virtual unsigned ThreadProc();

    char pad08[0x98d80 - 8];
    void* pThreadZStream;
    void* pThreadShadowBuffer;
    TextureRequest* pRootRequest;
    TextureRequest* pLowestRequest;
    BSEventFlag HasWork;
    BSEventFlag AnyTextureComplete;
    BSReadWriteLock StreamArrayLock;
    void* Pg;
    char pad98dc0[0x20];
    BSTSmartPointer<BSResource::Stream>* pStreams;
    unsigned uiStreamCapacity;
    unsigned pad98dec;
    unsigned uiStreamCount;

    void StartStreamingChunks(TextureRequest* apReq);
    bool GetStream(unsigned auiIndex, BSTSmartPointer<BSResource::Stream>& aspStream) throw() {
        bool bFound = auiIndex < uiStreamCount;
        if (bFound)
            aspStream = pStreams[auiIndex];
        return bFound;
    }
};
}
using namespace BSTextureStreamer;

// src: PC_PDB_2019 0x141cba3c0
void Manager::StartStreamingChunks(TextureRequest* apReq)
{
    BSTSmartPointer<BSResource::Stream> spStream;
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(StreamArrayLock);
    if (GetStream(apReq->Desc.ucDataFileIndex, spStream)) {
        char* pBuffer = static_cast<char*>(apReq->pInputBuffer);
        apReq->uiIoTag = 0;
        apReq->uiIoTagValue = 0;
        unsigned uiPriority = apReq->bEscalated ? 0 : (apReq->uiPriority << 8) | DAT_1458d0800->uiFrameTag;
        unsigned uiError = 0;
        unsigned uiLast = apReq->usLastDesiredChunk;
        for (unsigned uiChunk = apReq->usFirstDesiredChunk; uiChunk <= uiLast && uiError == 0; ++uiChunk) {
            const ChunkDesc& chunk = apReq->GetChunk(uiChunk);
            uiError = spStream->StartTaggedPrioritizedRead(pBuffer, chunk.uiSize, chunk.uiOffset, uiPriority, &apReq->uiIoTag, apReq->uiIoTagValue, &HasWork);
            pBuffer += chunk.uiSize;
        }
        apReq->bEscalated = false;
    }
}
}   // namespace f4m_141cba3c0

// @f4 0x141cba5c0
namespace f4m_141cba5c0 {
extern "C" void FUN_141cb3f90(void* self, void* ptr);
extern "C" void* DAT_142c17500;

struct Cls_141cba5c0 {
    uint8_t unk00[0x98da0];
    void* event;
};

struct Node_141cba5c0 {
    uint64_t unk00;
    void* ptr;
    void* unk10;
};

extern "C" bool FUN_141cba5c0(Cls_141cba5c0* self, Node_141cba5c0* node)
{
    void** slot = &node->ptr;
    if (node->ptr != nullptr) {
        FUN_141cb3f90(reinterpret_cast<uint8_t*>(self) + 0x88080, node->ptr);
        node->unk10 = slot;
        *slot = nullptr;
        reinterpret_cast<int(__stdcall*)(void*)>(DAT_142c17500)(self->event);
    }
    return true;
}
}   // namespace f4m_141cba5c0

// @f4 0x141cbad00
namespace f4m_141cbad00 {
// src: PC_PDB_2019 0x141cbad00 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_141b41ed0(uint8_t*, uint8_t*);

bool FUN_141cbad00(uint8_t* self, uint8_t* a1, uint8_t* a2, uint8_t* a3, uint32_t a4)
{
    uint64_t t0;
    uint64_t r1;
    uint8_t* t2;
    uint64_t t3;
    int32_t r4;
    if (((uint64_t)a2 != (uint64_t)0)) {
        t0 = *(uint64_t*)(a1);
        r1 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x8))(a1);
        t2 = *(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x8);
        if ((r1 != (uint64_t)0)) {
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)r1 + 0xc8);
            if ((t3 != (uint64_t)a2)) {
                _InterlockedIncrement((long*)(a2 + 0x8));
                *(uint64_t*)((uint8_t*)(uint8_t*)r1 + 0xc8) = (uint64_t)a2;
                if ((t3 != (uint64_t)0)) {
                    r4 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
                    if ((r4 == 0)) {
                        ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))();
                    }
                }
            }
            *(uint32_t*)((uint8_t*)(uint8_t*)r1 + 0x104) = 0;
            *(uint32_t*)((uint8_t*)(uint8_t*)r1 + 0xec) = (a4 + 9);
            FUN_141b41ed0((uint8_t*)(r1 + (uint64_t)0xd0), (a2 + 0x10));
            *(uint64_t*)((uint8_t*)(uint8_t*)r1 + 0xd8) = (uint64_t)a3;
            *(uint8_t*)((uint8_t*)(uint8_t*)r1 + 0x10c) = (uint8_t)0x1;
            *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1 + 0x10)) = r1;
            *(uint64_t*)(a1 + 0x10) = (r1 + (uint64_t)0xb0);
            *(uint64_t*)((uint8_t*)(uint8_t*)(r1 + (uint64_t)0xb0)) = (uint64_t)0;
            return true;
        } else {
            return false;
        }
    } else {
        return false;
    }
}
}   // namespace f4m_141cbad00

// @f4 0x141cbade0
namespace f4m_141cbade0 {
struct Element_141cbade0
{
    char data[0x80];
};

struct Source_141cbade0;

void FUN_141cb1fb0(Element_141cbade0* element, const Source_141cbade0* source) throw();

struct Table_141cbade0
{
    bool FUN_141cbade0(const Source_141cbade0* source, uint32_t index);

    Element_141cbade0 elements[0x1f];   // 0x00
    char pad[0x7c];
    uint32_t count : 31;                // 0xffc
    uint32_t flag : 1;
};

bool Table_141cbade0::FUN_141cbade0(const Source_141cbade0* source, uint32_t index)
{
    uint32_t used = count;
    if (used < 30)
    {
        uint32_t tail = used - index;
        if (tail != 0)
        {
            Element_141cbade0* from = &elements[index];
            memmove_s(from + 1, tail << 7, from, tail << 7);
        }
        Element_141cbade0* slot = &elements[index];
        if (slot)
            FUN_141cb1fb0(slot, source);
        count = used + 1;
        flag = 1;
        return true;
    }
    return false;
}
}   // namespace f4m_141cbade0

// @f4 0x141cbae70
namespace f4m_141cbae70 {
// src: PC_PDB_2019 0x141cbae70

namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;

    __forceinline uint64_t GetValue64() const {
        return (static_cast<uint64_t>(uiExt) << 32) | uiFile;
    }
    __forceinline void SetValue64(uint64_t aVal) {
        uiFile = static_cast<uint32_t>(aVal);
        uiExt = static_cast<uint32_t>(aVal >> 32);
    }
    __forceinline FileID& operator=(const FileID& arOther) {
        SetValue64(arOther.GetValue64());
        return *this;
    }
    __forceinline bool operator==(const FileID& arOther) const {
        return GetValue64() == arOther.GetValue64();
    }
    __forceinline bool operator<(const FileID& arOther) const {
        return GetValue64() < arOther.GetValue64();
    }
    __forceinline bool operator>(const FileID& arOther) const {
        return GetValue64() > arOther.GetValue64();
    }
};

struct ID : FileID {
    uint32_t uiDir;

    __forceinline ID& operator=(const ID& arOther) {
        uiDir = arOther.uiDir;
        FileID::operator=(arOther);
        return *this;
    }
    __forceinline bool operator==(const ID& arOther) const {
        return (uiDir == arOther.uiDir) & FileID::operator==(arOther);
    }
    __forceinline bool operator<(const ID& arOther) const {
        return (uiDir < arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator<(arOther));
    }
    __forceinline bool operator>(const ID& arOther) const {
        return (uiDir > arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator>(arOther));
    }
};

class Stream {
public:
    virtual ~Stream();
    uint32_t pad08;
    long uiRefCount;

    __forceinline void DecRef() {
        long expected = uiRefCount;
        long oldVal;
        long newVal;
        do {
            oldVal = expected;
            newVal = oldVal - 0x1000;
            expected = _InterlockedCompareExchange(&uiRefCount, newVal, oldVal);
        } while (expected != oldVal);
        if ((newVal & 0xfffff000) == 0) {
            delete this;
        }
    }
};

namespace Archive2 {
namespace Index {
class Pager;
struct EntryHeader {
    BSResource::ID NameID;
    uint8_t DataFileIndex;
    uint8_t ChunkCount;
    uint16_t ChunkOffsetOrType;
};
class Entry : public EntryHeader {
public:
    char Buffer[16];
    void* StringName;

    Entry(const Entry& arOther);
    ~Entry();
    Entry& operator=(const Entry& arOther);
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

} // namespace BSResource

namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    uint64_t HighBits;
    uint64_t LowBits;

    __forceinline const CDXInfoKey& GetKey() const { return *this; }
    __forceinline bool operator==(const CDXInfoKey& o) const {
        return HighBits == o.HighBits && LowBits == o.LowBits;
    }
    __forceinline bool operator<(const CDXInfoKey& o) const {
        return HighBits < o.HighBits || (HighBits == o.HighBits && LowBits < o.LowBits);
    }
    __forceinline bool operator>(const CDXInfoKey& o) const {
        return HighBits > o.HighBits || (HighBits == o.HighBits && LowBits > o.LowBits);
    }
};
namespace CDX { class Pager; }
} // namespace BGSCombinedCellGeometryDB

namespace BSTextureArray {
class PagerType;
class MasterTexture;

struct Info {
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiFormat;
    uint32_t uiUserKey;

    __forceinline uint64_t Low64() const {
        return (static_cast<uint64_t>(uiHeight) << 32) | uiWidth;
    }
    __forceinline uint64_t High64() const {
        return (static_cast<uint64_t>(uiUserKey) << 32) | uiFormat;
    }
    __forceinline bool operator==(const Info& o) const {
        return Low64() == o.Low64() && High64() == o.High64();
    }
    __forceinline bool operator<(const Info& o) const {
        return Low64() <= o.Low64() && (Low64() != o.Low64() || High64() < o.High64());
    }
    __forceinline bool operator>(const Info& o) const {
        return o < *this;
    }
};

namespace MasterTextureDB {
struct Entry {
    Info Key;
    MasterTexture* pValue;

    __forceinline const Info& GetKey() const { return Key; }
};
}

class MasterTexture {
public:
    struct IDToVirtualEntry {
        BSResource::ID ID;
        uint32_t uiVirtualIndex;

        __forceinline const BSResource::ID& GetKey() const { return ID; }
    };
};

} // namespace BSTextureArray

namespace BSGraphics {
struct TextureHeader {
    uint64_t ui64;
};
}

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSTextureStreamer {
class Pager;
struct TextureDescHeader {
    BSResource::ID ID;
    uint8_t ucDataFileIndex;
    uint8_t ucChunkCount;
    uint16_t usChunkOffset;
};
struct ChunkDesc {
    uint64_t uiDataFileOffset;
    uint32_t uiSize;
    uint32_t uiUncompressedSize;
    uint16_t usMipFirst;
    uint16_t usMipLast;
    uint32_t uiPadding;
};
template <class Hdr>
struct NativeDesc : TextureDescHeader {
    Hdr Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;

    NativeDesc(const NativeDesc& arOther);
    const NativeDesc& operator=(const NativeDesc& arOther);

    __forceinline const BSResource::ID& GetKey() const { return ID; }
};
}

namespace BSStaticTriShapeDB {
namespace Index {
class Pager;
struct Entry {
    BSResource::ID NameID;
    uint32_t BaseOffset;
    BSResource::Stream* Stream;
    uint64_t VertexDesc;
    uint32_t VertexCount;
    uint32_t IndexCount;

    Entry(const Entry& arOther);
    __forceinline ~Entry() {
        if (Stream) {
            Stream->DecRef();
        }
    }
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

namespace BSBTreeFile {

template <class Pager, class NodePolicy, uint32_t MAX_DEPTH>
class BPTree {
public:
    struct NOOPFunctor {
        template <class T>
        __forceinline void operator()(T&) {}
    };
};

template <class Key, uint32_t PAGE_SIZE>
struct PageBasics {
    static const uint32_t FooterOffset = PAGE_SIZE - sizeof(uint32_t);
    static const uint32_t MaxInteriorKeys = ((PAGE_SIZE - 12U) / (sizeof(Key) + sizeof(uint64_t))) & ~1U;
    static const uint32_t HalfInteriorKeys = MaxInteriorKeys / 2;

    struct InteriorNode {
        Key KeyA[MaxInteriorKeys];
        uint64_t uiPageIndexA[MaxInteriorKeys + 1];
    };

    static __forceinline uint32_t GetInteriorCount(const InteriorNode* apNode) {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(apNode) + FooterOffset);
    }
    static __forceinline void SetInteriorCount(InteriorNode* apNode, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(apNode) + FooterOffset) = auiCount;
    }
    static __forceinline uint32_t GetLeafCount(const void* apPage) {
        return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(apPage) + FooterOffset) & 0x7fffffffU;
    }
    static __forceinline void SetLeafCount(void* apPage, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(static_cast<char*>(apPage) + FooterOffset) = auiCount | 0x80000000U;
    }

    static void MoveToNode(InteriorNode* __restrict apDest, uint32_t auiDestPos, InteriorNode* __restrict apSrc, uint32_t auiSourcePos, uint32_t auiCount);
    static void ShiftRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void ShiftLeft(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void MoveLeft(InteriorNode* apNode, uint32_t auiDest, uint32_t auiStart, uint32_t auiCount);
    static void MoveRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiDest, uint32_t auiCount);
    static bool TryInsertAt(InteriorNode* apNode, const Key& arKey, uint64_t auiPageIndex, uint32_t auiPos);
    static uint32_t QPosForKey(const InteriorNode* apNode, const Key& arKey);
    static void InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, Key& arKeySplit, uint64_t auiPageIndex, uint32_t auiPos);
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : PageBasics<Key, PAGE_SIZE> {
    static const uint32_t MaxLeafEntries = ((PAGE_SIZE - sizeof(uint32_t)) / sizeof(Entry)) & ~1U;
    static const uint32_t HalfEntries = MaxLeafEntries / 2;

    struct LeafNode {
        Entry EntryA[MaxLeafEntries];
    };

private:
    static inline void MoveToNode(LeafNode* __restrict apDest, uint32_t auiDestPos, LeafNode* __restrict apSrc, uint32_t auiSrcPos, uint32_t auiCount) {
        if (auiCount != 0) {
            Entry* pDest = apDest->EntryA + auiDestPos;
            Entry* pSrc = apSrc->EntryA + auiSrcPos;
            size_t bytes = uint32_t(auiCount * uint32_t(sizeof(Entry)));
            memcpy_s(pDest, bytes, pSrc, bytes);
        }
    }
    static __forceinline void ShiftRight(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p + 1, bytes, p, bytes);
        }
    }
    static __forceinline void ShiftLeft(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p, bytes, p + 1, bytes);
        }
    }

public:
    template <class Functor>
    static void ClearEach(LeafNode* apNode, Functor& arFunctor);
    static bool TryRemoveAt(LeafNode* __restrict apNode, Entry& arPrev, uint32_t auiPos, uint32_t& aruiUnderflow);
    static bool Search(const LeafNode* apNode, const Key& arKey, uint32_t& aruiPos);
};

} // namespace BSBTreeFile

namespace BSBTreeFile {
template <>
bool PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::TryRemoveAt(LeafNode* __restrict apNode, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arPrev, uint32_t auiPos, uint32_t& aruiUnderflow) {
    typedef BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> EntryT;
    uint32_t count = GetLeafCount(apNode);
    if (auiPos < count) {
        --count;
        EntryT* p = apNode->EntryA + auiPos;
        arPrev = *p;
        p->~EntryT();
        ShiftLeft(apNode, auiPos, count);
        SetLeafCount(apNode, count);
        aruiUnderflow = count < HalfEntries ? 1U : 0U;
        return true;
    }
    return false;
}
}
}   // namespace f4m_141cbae70

// @f4 0x141cbaf20
namespace f4m_141cbaf20 {
struct Slot_141cbaf20
{
    char data[128];
};

void FUN_141cb3770(void* dst, void* src);

bool FUN_141cbaf20(Slot_141cbaf20* slots, void* first, uint32_t index, void* second)
{
    Slot_141cbaf20* slot = slots + index;
    FUN_141cb3770(second, slot);
    FUN_141cb3770(slot, first);
    return true;
}
}   // namespace f4m_141cbaf20

// @f4 0x141cbaf60
namespace f4m_141cbaf60 {
namespace BSResource {
struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID : public FileID {
    ID& operator=(const ID& arID) {
        uiDir = arID.uiDir;
        const uint64_t uiKey = (static_cast<uint64_t>(arID.uiExt) << 32) | arID.uiFile;
        uiFile = static_cast<uint32_t>(uiKey);
        uiExt = static_cast<uint32_t>(uiKey >> 32);
        return *this;
    }

    uint32_t uiDir;
};
}  // namespace BSResource

namespace BSGraphics {
struct TextureHeader {
    uint8_t Data[0x60];
};
}  // namespace BSGraphics

namespace BSTextureStreamer {
template <class T>
struct NativeDesc {
    BSResource::ID kID;
    uint32_t uiReserved;
    T kHeader;
    uint64_t uiReserved2;
    const char* pName;
};
}  // namespace BSTextureStreamer

namespace BSBTreeFile {

template <class Key, uint32_t PAGE_SIZE>
struct PageBasics {
    // An interior page: the separating keys, then the child pages, then the key count.
    struct InteriorNode {
        Key KeyA[(PAGE_SIZE - 16) / (sizeof(Key) + 8)];
        uint64_t ChildA[(PAGE_SIZE - 16) / (sizeof(Key) + 8) + 1];
        uint32_t uiReserved;
        uint32_t uiFlags;
    };
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : public PageBasics<Key, PAGE_SIZE> {
    typedef typename PageBasics<Key, PAGE_SIZE>::InteriorNode InteriorNode;
    typedef Entry EntryType;

    enum {
        MAX_ENTRIES = (PAGE_SIZE - 4) / sizeof(Entry),
        MIN_ENTRIES = MAX_ENTRIES / 2
    };

    // A leaf page: the entries, then the entry count with the leaf bit on top.
    struct LeafNode {
        uint32_t GetCount() const { return uiFlags & 0x7FFFFFFF; }
        void SetCount(uint32_t auiCount) { uiFlags = auiCount | 0x80000000; }

        Entry EntryA[MAX_ENTRIES];
        uint8_t Pad[PAGE_SIZE - 4 - MAX_ENTRIES * sizeof(Entry)];
        uint32_t uiFlags;
    };

    static LeafNode* Underflow(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
                               InteriorNode* __restrict apParent, uint32_t auiPos, uint32_t& aruiRemoved);

private:
    static void MoveToNode(LeafNode* __restrict apDest, uint32_t auiDestPos, LeafNode* __restrict apSource, uint32_t auiSourcePos,
                           uint32_t auiCount) {
        if (auiCount) {
            const uint32_t uiSize = auiCount * sizeof(Entry);
            memcpy_s(&apDest->EntryA[auiDestPos], uiSize, &apSource->EntryA[auiSourcePos], uiSize);
        }
    }
};

}  // namespace BSBTreeFile

typedef BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096> TexturePolicy;

// src: PC_PDB_2019 0x141cbaf60
// Rebalances a leaf that fell below half full: borrow an entry from a sibling with spares, or merge with one and return
// the emptied page.
template <>
TexturePolicy::LeafNode* TexturePolicy::Underflow(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
                                                  InteriorNode* __restrict apParent, uint32_t auiPos, uint32_t& aruiRemoved) {
    uint32_t uiLeft = apLeft ? apLeft->GetCount() : 0;
    uint32_t uiRight = apRight ? apRight->GetCount() : 0;
    uint32_t uiNode = apNode->GetCount();
    LeafNode* pResult = nullptr;
    if (uiRight > MIN_ENTRIES) {
        apParent->KeyA[auiPos] = apRight->EntryA[0].kID;
        MoveToNode(apNode, uiNode, apRight, 0, 1);
        const uint32_t uiRightCount = uiRight - 1;
        if (uiRightCount) {
            const uint32_t uiSize = uiRightCount * sizeof(EntryType);
            memmove_s(&apRight->EntryA[0], uiSize, &apRight->EntryA[1], uiSize);
        }
        apRight->SetCount(uiRightCount);
        apNode->SetCount(uiNode + 1);
        aruiRemoved = 2;
    } else if (uiLeft > MIN_ENTRIES) {
        const uint32_t uiLeftCount = uiLeft - 1;
        if (uiNode) {
            const uint32_t uiSize = uiNode * sizeof(EntryType);
            memmove_s(&apNode->EntryA[1], uiSize, &apNode->EntryA[0], uiSize);
        }
        MoveToNode(apNode, 0, apLeft, uiLeftCount, 1);
        apLeft->SetCount(uiLeftCount);
        apNode->SetCount(uiNode + 1);
        apParent->KeyA[auiPos - 1] = apLeft->EntryA[uiLeftCount - 1].kID;
        aruiRemoved = 1;
    } else if (uiRight) {
        MoveToNode(apNode, uiNode, apRight, 0, uiRight);
        apNode->SetCount(uiNode + uiRight);
        pResult = apRight;
    } else if (uiLeft) {
        MoveToNode(apLeft, uiLeft, apNode, 0, uiNode);
        apLeft->SetCount(uiNode + uiLeft);
        aruiRemoved = 1;
        pResult = apNode;
    }
    return pResult;
}
}   // namespace f4m_141cbaf60
