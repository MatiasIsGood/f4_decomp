// src/f4staging/f4blk_1403d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <string.h>

// @f4 0x1403db070
namespace f4m_1403db070 {
struct BSReadWriteLock
{
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoReadLock_1403db070
{
    explicit BSAutoReadLock_1403db070(BSReadWriteLock* l) throw() : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock_1403db070() throw() { lock->UnlockRead(); }

    BSReadWriteLock* lock;
};

class NavMesh
{
public:
    char pad00[0x30];
    volatile long refCount;     // 0x30
};

struct NavMeshPtr_1403db070
{
    NavMeshPtr_1403db070() throw() : pPtr(0) {}
    explicit NavMeshPtr_1403db070(NavMesh* p) throw() : pPtr(p)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->refCount);
    }
    NavMesh* pPtr;
};

extern BSReadWriteLock DAT_145a05fd0;

class NavMeshArray
{
public:
    NavMesh** data;         // 0x00
    uint32_t capacity;      // 0x08
    uint32_t pad0c;
    uint32_t size;          // 0x10

    // src: PC_PDB_2019 0x1403db070
    NavMeshPtr_1403db070 GetNavMeshByIndex(uint32_t aiNavMeshIndex);
};

NavMeshPtr_1403db070 NavMeshArray::GetNavMeshByIndex(uint32_t aiNavMeshIndex)
{
    BSAutoReadLock_1403db070 guard(&DAT_145a05fd0);
    if (aiNavMeshIndex >= size)
        return NavMeshPtr_1403db070();
    return NavMeshPtr_1403db070(data[aiNavMeshIndex]);
}
}   // namespace f4m_1403db070

// @f4 0x1403db0f0
namespace f4m_1403db0f0 {
// BSTScatterTableEntry<NiNode*, TESObjectREFR*>: one slot of the hash table.
struct NiNodeTESObjectREFREntry {
    void* key;
    void* value;
    NiNodeTESObjectREFREntry* next;
};

// BSTScatterTableKernel for keys NiNode* and values TESObjectREFR*: the counts of a hash table.
struct NiNodeTESObjectREFREntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    NiNodeTESObjectREFREntry* FUN_1403db0f0(NiNodeTESObjectREFREntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
NiNodeTESObjectREFREntry* NiNodeTESObjectREFREntryKernel::FUN_1403db0f0(NiNodeTESObjectREFREntry* entries)
{
    NiNodeTESObjectREFREntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1403db0f0

// @f4 0x1403db150
namespace f4m_1403db150 {
// BSTScatterTableEntry<bhkPhysicsSystem*, bhkPhysicsSystem*>: one slot of the hash table.
struct BhkPhysicsSystemBhkPhysicsSystemEntry {
    void* key;
    void* value;
    BhkPhysicsSystemBhkPhysicsSystemEntry* next;
};

// BSTScatterTableKernel for keys bhkPhysicsSystem* and values bhkPhysicsSystem*: the counts of a hash table.
struct BhkPhysicsSystemBhkPhysicsSystemEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BhkPhysicsSystemBhkPhysicsSystemEntry* FUN_1403db150(BhkPhysicsSystemBhkPhysicsSystemEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BhkPhysicsSystemBhkPhysicsSystemEntry* BhkPhysicsSystemBhkPhysicsSystemEntryKernel::FUN_1403db150(BhkPhysicsSystemBhkPhysicsSystemEntry* entries)
{
    BhkPhysicsSystemBhkPhysicsSystemEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1403db150

// @f4 0x1403db1b0
namespace f4m_1403db1b0 {
struct HashEntry_1403db1b0
{
    uint64_t value;     // 00
    HashEntry_1403db1b0* next;    // 08
};

struct HashTable_1403db1b0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1403db1b0* FUN_1403db1b0(HashTable_1403db1b0* table, HashEntry_1403db1b0* entries)
{
    HashEntry_1403db1b0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1403db1b0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1403db1b0

// @f4 0x1403db200
namespace f4m_1403db200 {
// A chain of fixed nodes whose head pointer lives inside another object, so this function is
// handed the address of that pointer rather than the pointer itself. Only the first link slot is
// followed and only the address of the payload is handed back, so nothing here claims what the
// other slot holds or what the payload is; the first argument is never consulted either.
struct Node
{
    Node* links[2];
    unsigned long long payload;
};

void* FUN_1403db200(void* context, Node** head)
{
    void* result = &(*head)->payload;
    Node* next = (*head)->links[0];
    *head = next;
    return result;
}
}   // namespace f4m_1403db200

// @f4 0x1403db210
namespace f4m_1403db210 {
extern void* DAT_1459d6470;

void* FUN_1403db210()
{
    return DAT_1459d6470;
}
}   // namespace f4m_1403db210

// @f4 0x1403db220
namespace f4m_1403db220 {
float FUN_1403db220(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x2b8);
}
}   // namespace f4m_1403db220

// @f4 0x1403db230
namespace f4m_1403db230 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_1403db230(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_1403db230

// @f4 0x1403db250
namespace f4m_1403db250 {
// FUN_1403db250: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1403db250 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1403db250(const Entry_1403db250* a_it, const Entry_1403db250* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1403db250* FUN_1403db250(Entry_1403db250* a_begin, Entry_1403db250* a_end)
{
    while (IsEmpty_1403db250(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1403db250

// @f4 0x1403db270
namespace f4m_1403db270 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_1403db270(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_1403db270

// @f4 0x1403db290
namespace f4m_1403db290 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_1403db290(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_1403db290

// @f4 0x1403db2b0
namespace f4m_1403db2b0 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_1403db2b0(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_1403db2b0

// @f4 0x1403db2d0
namespace f4m_1403db2d0 {
// FUN_1403db2d0: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1403db2d0 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1403db2d0(const Entry_1403db2d0* a_it, const Entry_1403db2d0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1403db2d0* FUN_1403db2d0(Entry_1403db2d0* a_begin, Entry_1403db2d0* a_end)
{
    while (IsEmpty_1403db2d0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1403db2d0

// @f4 0x1403db2f0
namespace f4m_1403db2f0 {
struct RefCounted_1403db2f0
{
    virtual void unk00();
    virtual void release();

    long refCount;   
};

struct Holder_1403db2f0
{
    char unk00[0x60];
    RefCounted_1403db2f0* ptr;   
};

void FUN_1403db2f0(Holder_1403db2f0* holder, RefCounted_1403db2f0** slot)
{
    RefCounted_1403db2f0* previous = *slot;
    RefCounted_1403db2f0* incoming = holder->ptr;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        *slot = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->release();
    }
}
}   // namespace f4m_1403db2f0

// @f4 0x1403db320
namespace f4m_1403db320 {
// Returns the first pointer-sized field of the object. Name unknown.
struct FUN_1403db320_Holder
{
    void* pFirst;  // 00
};

void* FUN_1403db320(const FUN_1403db320_Holder* apHolder)
{
    return apHolder->pFirst;
}
}   // namespace f4m_1403db320

// @f4 0x1403db330
namespace f4m_1403db330 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1403db330 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1403db330(Owner_1403db330* p) { return p->value; }
}   // namespace f4m_1403db330

// @f4 0x1403db340
namespace f4m_1403db340 {
struct Object;
struct Local8;

struct Member38_Object
{
	char data[0x20];
	unsigned __int64 u20;
};

struct Object
{
	char pad00[0x38];
	Member38_Object k38;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

void FUN_141b107a0(void*, unsigned int, unsigned int);
void FUN_1403d0540(void*, unsigned __int64, unsigned int, void*, unsigned __int64);

void FUN_1403db340(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	Member38_Object* t = &apThis->k38;
	Local8 kLocal8;
	FUN_141b107a0(&kLocal8, auiArg1, 0);
	FUN_1403d0540(t, t->u20, kLocal8.u0, &auiArg1, auiArg2);
}
}   // namespace f4m_1403db340

// @f4 0x1403db430
namespace f4m_1403db430 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_1403db430(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_1403db430

// @f4 0x1403db450
namespace f4m_1403db450 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_1403db450(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_1403db450

// @f4 0x1403db470
namespace f4m_1403db470 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_1403db470(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_1403db470

// @f4 0x1403db5d0
namespace f4m_1403db5d0 {
struct DispatchView1403db5d0 { const void* dispatch; void* receiver; };
extern const char DAT_142c4a948[];
void FUN_141b10d50(void* storage, const DispatchView1403db5d0* view, uint32_t index, uint32_t width);

void FUN_1403db5d0(void* self, uint32_t index)
{
    DispatchView1403db5d0 view = { DAT_142c4a948, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}
}   // namespace f4m_1403db5d0

// @f4 0x1403db720
namespace f4m_1403db720 {
namespace DirectX {
void XMScalarSinCos(float* pSin, float* pCos, float Value);
}

extern "C" const __m128 DAT_142c5aeb0;
extern "C" const __m128 DAT_142c86a60;

struct XMMATRIX3_ { __m128 r[3]; };
struct XMMATRIX_ { __m128 r[4]; };
extern "C" const __m128 DAT_142c5aee0;

inline XMMATRIX_ XMMatrixRotationX_(float Angle)
{
    float fSinAngle;
    float fCosAngle;
    DirectX::XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);

    __m128 vSin = _mm_set_ss(fSinAngle);
    __m128 vCos = _mm_set_ss(fCosAngle);
    vCos = _mm_shuffle_ps(vCos, vSin, _MM_SHUFFLE(3, 0, 0, 3));
    XMMATRIX_ M;
    M.r[0] = DAT_142c5aeb0;
    M.r[1] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 1, 2, 0));
    vCos = _mm_mul_ps(vCos, DAT_142c86a60);
    M.r[2] = vCos;
    M.r[3] = DAT_142c5aee0;
    return M;
}

class NiPoint4 {
public:
    __m128 m_kVector;
};

class NiMatrix3 {
public:
    void MakeXRotation(float fAngle);
    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 0x1403db720
void NiMatrix3::MakeXRotation(float fAngle)
{
    XMMATRIX_ kRot = XMMatrixRotationX_(-fAngle);
    *(XMMATRIX3_*)this = *(XMMATRIX3_*)&kRot;
}
}   // namespace f4m_1403db720

// @f4 0x1403db790
namespace f4m_1403db790 {
struct LOADED_CELL_DATA_AnimatedRefObject;  // LOADED_CELL_DATA::AnimatedRefObject

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void LOADED_CELL_DATA_AnimatedRefObjectArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(LOADED_CELL_DATA::AnimatedRefObject) */);
}
}   // namespace f4m_1403db790

// @f4 0x1403db7c0
namespace f4m_1403db7c0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_1403db7c0(char* apThis, uint32_t auiDest, uint32_t auiSource, uint32_t auiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, auiDest, auiSource, auiCount, 0x10);
}
}   // namespace f4m_1403db7c0

// @f4 0x1403db7f0
namespace f4m_1403db7f0 {
struct NiPointerTESObjectREFR;  // NiPointer<TESObjectREFR>

// BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>
struct NiPointerTESObjectREFRArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerTESObjectREFRArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<TESObjectREFR>) */);
}
}   // namespace f4m_1403db7f0

// @f4 0x1403db820
namespace f4m_1403db820 {
void FUN_1403db820(int64_t argument1,uint32_t argument2,int64_t argument3,uint64_t argument4,uint32_t argument5)



{

  if (argument5 != 0) {

    memcpy_s((void*)((uint64_t)argument2 * 0x10 + argument1), (size_t)((uint64_t)argument5 << 4), (const void*)((argument4 & 0xffffffff) * 0x10 + argument3), (size_t)((uint64_t)argument5 << 4));

    memcpy_s((void*)(argument1 + ((uint64_t)argument2 + 0x15) * 8), (size_t)((uint64_t)argument5 * 8), (const void*)((argument4 & 0xffffffff) * 8 + 0xa8 + argument3), (size_t)((uint64_t)argument5 * 8));

  }

  return;

}
}   // namespace f4m_1403db820

// @f4 0x1403db8c0
namespace f4m_1403db8c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1403db8c0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_1403db8c0

// @f4 0x1403db900
namespace f4m_1403db900 {
struct FreeNode;

void* FUN_141b138a0(void* allocator, uint32_t size);

struct FreeNode
{
    uint8_t unk00[0xA0];
    FreeNode* next;
    uint8_t unk00A8[0x50];
    uint32_t unk0F8;
};

struct NodePool
{
    uint8_t unk00[0x0C];
    uint32_t allocatedCount;
    uint8_t unk10[0x08];
    FreeNode* freeList;
};

FreeNode* FUN_1403db900(NodePool* pool)
{
    FreeNode* node = pool->freeList;

    if (node != 0)
    {
        pool->freeList = node->next;
    }
    else
    {
        node = (FreeNode*)FUN_141b138a0(pool, 0x100);
        pool->allocatedCount += 10;
    }

    node->next = 0;
    node->unk0F8 = 0;
    return node;
}
}   // namespace f4m_1403db900

// @f4 0x1403db950
namespace f4m_1403db950 {
// Does nothing (an empty override or callback).
void FUN_1403db950()
{
}
}   // namespace f4m_1403db950

// @f4 0x1403db960
namespace f4m_1403db960 {
// Does nothing (an empty override or callback).
void FUN_1403db960()
{
}
}   // namespace f4m_1403db960

// @f4 0x1403db970
namespace f4m_1403db970 {
// Does nothing (an empty override or callback).
void FUN_1403db970()
{
}
}   // namespace f4m_1403db970

// @f4 0x1403db980
namespace f4m_1403db980 {
// Does nothing (an empty override or callback).
void FUN_1403db980()
{
}
}   // namespace f4m_1403db980

// @f4 0x1403db990
namespace f4m_1403db990 {
// Does nothing (an empty override or callback).
void FUN_1403db990()
{
}
}   // namespace f4m_1403db990

// @f4 0x1403db9a0
namespace f4m_1403db9a0 {
// Does nothing (an empty override or callback).
void FUN_1403db9a0()
{
}
}   // namespace f4m_1403db9a0

// @f4 0x1403db9b0
namespace f4m_1403db9b0 {
void FUN_1403db9b0()
{
}
}   // namespace f4m_1403db9b0

// @f4 0x1403db9c0
namespace f4m_1403db9c0 {
void* FUN_1403db9c0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_1403db9c0

// @f4 0x1403db9d0
namespace f4m_1403db9d0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1403db9d0(Obj* self) { return (Obj*)((char*)self + 0x3000); }
}   // namespace f4m_1403db9d0

// @f4 0x1403db9e0
namespace f4m_1403db9e0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1403db9e0(Obj* self) { return (Obj*)((char*)self + 0xc00); }
}   // namespace f4m_1403db9e0

// @f4 0x1403db9f0
namespace f4m_1403db9f0 {
void* FUN_1403db9f0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_1403db9f0

// @f4 0x1403dba00
namespace f4m_1403dba00 {
void* FUN_1403dba00(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1403dba00

// @f4 0x1403dba10
namespace f4m_1403dba10 {
void* FUN_1403dba10(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1403dba10

// @f4 0x1403dba20
namespace f4m_1403dba20 {
void* FUN_1403dba20(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1403dba20

// @f4 0x1403dba30
namespace f4m_1403dba30 {
void* FUN_1403dba30(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_1403dba30

// @f4 0x1403dba40
namespace f4m_1403dba40 {
void* FUN_1403dba40(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_1403dba40

// @f4 0x1403dba50
namespace f4m_1403dba50 {
struct Obj { char m_pad[1]; };
Obj* FUN_1403dba50(Obj* self) { return (Obj*)((char*)self + 0xc00); }
}   // namespace f4m_1403dba50

// @f4 0x1403dba60
namespace f4m_1403dba60 {
void* FUN_1403dba60(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_1403dba60

// @f4 0x1403dba70
namespace f4m_1403dba70 {
void* FUN_1403dba70(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1403dba70

// @f4 0x1403dba80
namespace f4m_1403dba80 {
void* FUN_1403dba80(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1403dba80

// @f4 0x1403dba90
namespace f4m_1403dba90 {
void* FUN_1403dba90(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1403dba90

// @f4 0x1403dbaa0
namespace f4m_1403dbaa0 {
void* FUN_1403dbaa0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1403dbaa0

// @f4 0x1403dbab0
namespace f4m_1403dbab0 {
void* FUN_1403dbab0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_1403dbab0

// @f4 0x1403dbac0
namespace f4m_1403dbac0 {
extern "C" {
    void FUN_1403e2600(void* param);
}

int32_t FUN_1403dbac0(void* param_rcx, void** param_rdx)
{
    void* ptr = *param_rdx;

    if (ptr != nullptr)
    {
        FUN_1403e2600(ptr);
        return 0;
    }

    return 0;
}
}   // namespace f4m_1403dbac0

// @f4 0x1403dbb40
namespace f4m_1403dbb40 {
struct BTreeNode
{
    uint32_t keys[8];
    BTreeNode* children[9];
    uint32_t count;
};

struct BTree
{
    uint64_t unk00;
    uint64_t unk08;
    BTreeNode* root;
};

bool FUN_1403dbb40(BTree* tree, const uint32_t* key)
{
    if (tree->root)
    {
        BTreeNode* node = tree->root;
        bool found = false;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            if (count)
            {
                do
                {
                    uint32_t mid = (hi + lo) >> 1;
                    if (*key <= node->keys[mid])
                        hi = mid;
                    else
                        lo = mid + 1;
                } while (lo < hi);
                if (hi < count && node->keys[hi] == *key)
                {
                    found = true;
                    break;
                }
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace f4m_1403dbb40
