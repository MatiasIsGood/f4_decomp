// src/f4staging/f4blk_142530000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <cstdint>

// @f4 0x142531670
namespace f4m_142531670 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride50FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 20 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_142531670

// @f4 0x1425316c0
namespace f4m_1425316c0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1425316c0(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1425316c0

// @f4 0x142531710
namespace f4m_142531710 {
class BSPathingLocation
{
public:
    BSPathingLocation(BSPathingLocation const& rOther);

    unsigned __int64 m_pad_0000[6];                        // +0x00, 48 bytes
};

class MovementAvoidBoxQuery
{
public:
    BSPathingLocation Location;                             // +0x00
    float fRadius;                                          // +0x30
    float fHeightOffset;                                    // +0x34
    float fZAngle;                                          // +0x38
};

class MovementAvoidBoxResultSignal
{
public:
    unsigned char m_pad_0000[24];
};

class MovementAvoidBoxOperation
{
public:
    MovementAvoidBoxOperation(MovementAvoidBoxOperation const& arOperation);
    MovementAvoidBoxOperation(unsigned int aiSenderID, MovementAvoidBoxQuery const& arQuery,
                              MovementAvoidBoxResultSignal& arResult);

    unsigned int iSenderID;                                 // +0x00
    MovementAvoidBoxQuery Query;                            // +0x08
    MovementAvoidBoxResultSignal* pResult;                  // +0x48
};

// src: PC_PDB_2019 0x142531710
MovementAvoidBoxOperation::MovementAvoidBoxOperation(MovementAvoidBoxOperation const& arOperation)
    : iSenderID(arOperation.iSenderID)
    , Query(arOperation.Query)
    , pResult(arOperation.pResult)
{
}
}   // namespace f4m_142531710

// @f4 0x142531780
namespace f4m_142531780 {
class BSPathingLocation
{
public:
    BSPathingLocation(BSPathingLocation const& rOther);

    unsigned __int64 m_pad_0000[6];                        // +0x00, 48 bytes
};

class MovementAvoidBoxQuery
{
public:
    BSPathingLocation Location;                             // +0x00
    float fRadius;                                          // +0x30
    float fHeightOffset;                                    // +0x34
    float fZAngle;                                          // +0x38
};

class MovementAvoidBoxResultSignal
{
public:
    unsigned char m_pad_0000[24];
};

class MovementAvoidBoxOperation
{
public:
    MovementAvoidBoxOperation(MovementAvoidBoxOperation const& arOperation);
    MovementAvoidBoxOperation(unsigned int aiSenderID, MovementAvoidBoxQuery const& arQuery,
                              MovementAvoidBoxResultSignal& arResult);

    unsigned int iSenderID;                                 // +0x00
    MovementAvoidBoxQuery Query;                            // +0x08
    MovementAvoidBoxResultSignal* pResult;                  // +0x48
};

// src: PC_PDB_2019 0x142531780
MovementAvoidBoxOperation::MovementAvoidBoxOperation(unsigned int aiSenderID, MovementAvoidBoxQuery const& arQuery,
                                                   MovementAvoidBoxResultSignal& arResult)
    : iSenderID(aiSenderID)
    , Query(arQuery)
    , pResult(&arResult)
{
}
}   // namespace f4m_142531780

// @f4 0x1425317e0
namespace f4m_1425317e0 {
void FUN_142488de0(void* object, const void* source);

// Copies the common part from the source (FUN_142488de0) and the three 32-bit values at +0x30; returns the object.
char* FUN_1425317e0(char* object, const char* source)
{
    FUN_142488de0(object, source);
    uint32_t* target = reinterpret_cast<uint32_t*>(object + 0x30);
    const uint32_t* values = reinterpret_cast<const uint32_t*>(source + 0x30);
    target[0] = values[0];
    target[1] = values[1];
    target[2] = values[2];
    return object;
}
}   // namespace f4m_1425317e0

// @f4 0x142531840
namespace f4m_142531840 {
// src: PC_PDB_2019 0x142531840

extern "C" {
    void FUN_141b10fc0(BSTArrayBase*);
    void FUN_141b11250(BSTArrayHeapAllocator*);
}

class BSPathingLocation {
public:
    ~BSPathingLocation();
    char pad[0x30];
};

class MovementAvoidBoxOperation {
public:
    uint32_t pad00;
    uint32_t pad04;
    BSPathingLocation location;
    uint32_t pad38;
    uint32_t pad3c;
    uint32_t pad40;
    uint32_t pad44;
    void* pad48;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray();

    void DestructItems(uint32_t a_start, uint32_t a_count) {
        if (!a_count) return;
        T* p = (T*)this->data + a_start;
        for (uint32_t i = 0; i < a_count; ++i) {
            p[i].~T();
        }
    }
};

BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::~BSTArray() {
    if (this->data) {
        DestructItems(0, this->size);
        this->Deallocate();
        this->size = 0;
    }
    FUN_141b10fc0(static_cast<BSTArrayBase*>(this));
    FUN_141b11250(static_cast<BSTArrayHeapAllocator*>(this));
}
}   // namespace f4m_142531840

// @f4 0x142531920
namespace f4m_142531920 {
struct RefCounted_141341290 {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct Obj_141341290 {
    uint32_t unk00;
    uint32_t pad04;
    RefCounted_141341290* ptr;
};

typedef void (*FUN_VTABLE_DTOR_141341290)(RefCounted_141341290*, int);

extern "C" Obj_141341290* FUN_142531920(Obj_141341290* self, Obj_141341290* src)
{
    self->unk00 = src->unk00;
    RefCounted_141341290* newPtr = src->ptr;
    RefCounted_141341290* oldPtr = self->ptr;
    if (newPtr != oldPtr) {
        if (newPtr != nullptr) {
            _InterlockedIncrement(&newPtr->refCount);
        }
        self->ptr = newPtr;
        if (oldPtr != nullptr) {
            if (_InterlockedDecrement(&oldPtr->refCount) == 0) {
                FUN_VTABLE_DTOR_141341290 dtor =
                    reinterpret_cast<FUN_VTABLE_DTOR_141341290>(oldPtr->vtable[0]);
                dtor(oldPtr, 1);
            }
        }
    }
    return self;
}
}   // namespace f4m_142531920

// @f4 0x1425319a0
namespace f4m_1425319a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424891c0(void*, int);

void* FUN_1425319a0(void* apArg1, int apArg2)
{
    FUN_1424891c0((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1425319a0

// @f4 0x142531ae0
namespace f4m_142531ae0 {
struct MovementAvoidBoxOperation;  // MovementAvoidBoxOperation

// BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>
struct MovementAvoidBoxOperationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t MovementAvoidBoxOperationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 80  /* sizeof(MovementAvoidBoxOperation) */);
}
}   // namespace f4m_142531ae0

// @f4 0x142531b20
namespace f4m_142531b20 {
extern "C" void FUN_1424891c0(void* member);

struct _142531b20_Elem {
    uint8_t pad00[0x8];
    uint8_t member[0x48];
    ~_142531b20_Elem() { FUN_1424891c0(member); }
};

struct _ElementArray_142531b20 : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(_142531b20_Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_142531b20_Elem();
            ++p;
        }
    }

    void ClearElements_142531b20(bool dealloc);
};

// Destroys all array elements via FUN_1424891c0 and optionally frees the buffer.
// src: reasoned name
void _ElementArray_142531b20::ClearElements_142531b20(bool dealloc) {
    if (data) {
        if (size) {
            DestroyItems((_142531b20_Elem*)data, size);
        }
        if (dealloc) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142531b20

// @f4 0x142531b90
namespace f4m_142531b90 {
struct PathLocation;
extern void FUN_1424891c0(PathLocation* location);

struct PathLocation {
    float position[3];
    unsigned char locationData[36];
    ~PathLocation() { FUN_1424891c0(this); }
};

class MovementAvoidBoxOperation {
    unsigned char operationData[8];
    PathLocation location;
    unsigned char boxData[24];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x142531b90
void BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    MovementAvoidBoxOperation* first = static_cast<MovementAvoidBoxOperation*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~MovementAvoidBoxOperation();
}
}   // namespace f4m_142531b90

// @f4 0x142531bd0
namespace f4m_142531bd0 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize50(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x50);
}
}   // namespace f4m_142531bd0

// @f4 0x142531c30
namespace f4m_142531c30 {
class MovementAvoidBoxResultSignal;

struct BSNavmeshInfo;
struct BSPathingCell;
struct BSPathingLocation {
    float Location[3];
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
    ~BSPathingLocation();
};
struct MovementAvoidBoxQuery {
    BSPathingLocation data;
    float x, y, z;
};
class MovementAvoidBoxOperation {
    unsigned int iSenderID;
    MovementAvoidBoxQuery Query;
    MovementAvoidBoxResultSignal* pResult;
};
template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

template <>
// src: PC_PDB_2019 0x142531c30
void BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        MovementAvoidBoxOperation* item = static_cast<MovementAvoidBoxOperation*>(data);
        if (item) {
            const unsigned total = size;
            for (unsigned i = 0; i < total; ++i)
                item[i].~MovementAvoidBoxOperation();
            size = 0;
        }
    } else {
        MovementAvoidBoxOperation* item = static_cast<MovementAvoidBoxOperation*>(data) + aiIndex;
        if (aiHowMany) {
            size_t count = aiHowMany;
            do {
                item->~MovementAvoidBoxOperation();
                ++item;
            } while (--count);
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(MovementAvoidBoxOperation));
        size -= aiHowMany;
    }
}
}   // namespace f4m_142531c30

// @f4 0x142531d00
namespace f4m_142531d00 {
// src: PC_PDB_2019 0x142531d00

class BSPathingDoor
{
public:
    virtual void Destroy(int aDelete);  // vtable +0x00

    long m_refCount;                    // +0x08
};

// Keeps the door alive while the signal holds it.
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}

    T* pObject;     // +0x00

    void Assign(T* pNew)
    {
        if (pNew != pObject)
        {
            T* pOld = pObject;
            if (pNew)
                _InterlockedIncrement(&pNew->m_refCount);
            pObject = pNew;
            if (pOld && _InterlockedDecrement(&pOld->m_refCount) == 0)
                pOld->Destroy(1);
        }
    }
};

class MovementAvoidBoxResultSignal
{
public:
    // What the signal carries, copied as a whole into the signal.
    struct Result
    {
        enum RESULT_TYPE
        {
            RESULT_NONE = 0,
            RESULT_SUCCESS = 1
        };

        RESULT_TYPE eType;                              // +0x00
        BSTSmartPointer<BSPathingDoor> spDoor;          // +0x08
    };

    void Set(const Result& arValue);

private:
    Result Value;       // +0x00
    long   eState;      // +0x10
};

// Stores the result while the other readers are kept out.
void MovementAvoidBoxResultSignal::Set(const MovementAvoidBoxResultSignal::Result& arValue)
{
    while (_InterlockedCompareExchange(&eState, -1, 0) != 0)
    {
    }

    Value.eType = arValue.eType;
    Value.spDoor.Assign(arValue.spDoor.pObject);

    _InterlockedExchange(&eState, 1);
}
}   // namespace f4m_142531d00

// @f4 0x142531d60
namespace f4m_142531d60 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};


class MovementNavmeshBoundsManager;
// The one MovementNavmeshBoundsManager.  src: reasoned (.data)
extern MovementNavmeshBoundsManager* DAT_145a6bdb0;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Keeps the bounds of loaded navmeshes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MovementNavmeshBoundsManager : public BSTSingletonSDM<MovementNavmeshBoundsManager, &DAT_145a6bdb0> {
public:
    MovementNavmeshBoundsManager();

    uint32_t unknown00;
    BSReadWriteLock lock;
    BSTArray bounds;
};

// src: modding community (Buffout 4 PDB)
MovementNavmeshBoundsManager::MovementNavmeshBoundsManager()
{
}
}   // namespace f4m_142531d60

// @f4 0x142531db0
namespace f4m_142531db0 {
extern void* DAT_145a6bdb0;  // the current instance

void FUN_1425325e0(void* member, bool flag);
void FUN_141b10fc0(void* array);  // the array base's destructor
void FUN_141b11250(void* allocator);  // the heap allocator's destructor

// Tears the object down: clears the part at +0x10 (FUN_1425325e0), destroys its array, and clears the instance
// pointer DAT_145a6bdb0.
void FUN_142531db0(char* object)
{
    char* part = object + 0x10;
    FUN_1425325e0(part, true);
    FUN_141b10fc0(part + 0x10);
    FUN_141b11250(part);
    DAT_145a6bdb0 = 0;
}
}   // namespace f4m_142531db0

// @f4 0x142531eb0
namespace f4m_142531eb0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Node {
    volatile long refCount;
    uint32_t unk0;
    uint8_t m_08[0x2b0];
    uint32_t m_2b8;
    uint32_t unk1;
    uint8_t m_2c0[0x20];
};

extern "C" {
    void __fastcall FUN_1424891c0(void* p);
    void __fastcall FUN_142532270(void* p);
    void __fastcall FUN_141b0f450(void* a, int* b);
    void __fastcall FUN_141b0f2e0(void* a, Node* p, int c);
    extern int DAT_1438cce00;
    extern uint8_t DAT_1438cc980;
}

struct Obj {
    uint32_t unk0;
    BSSpinLock m_04;
    uint32_t unk1;
    Node** m_data;
    uint32_t m_cap;
    uint32_t unk2;
    uint32_t m_size;

    void target();
};

void Obj::target() {
    LockGuard guard(&m_04);
    for (uint32_t i = 0; i < m_size; ++i) {
        m_data[i]->m_2b8 = 1;
    }
    Node** cur = m_data;
    if (cur) {
        uint32_t n = m_size;
        if (n) {
            uint64_t count = n;
            do {
                Node* p = *cur;
                if (p && _InterlockedDecrement(&p->refCount) == 0) {
                    FUN_1424891c0(p->m_2c0);
                    FUN_142532270(p->m_08);
                    if (DAT_1438cce00 != 2) {
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    FUN_141b0f2e0(&DAT_1438cc980, p, 0);
                }
                ++cur;
            } while (--count);
        }
        m_size = 0;
    }
}
}   // namespace f4m_142531eb0
