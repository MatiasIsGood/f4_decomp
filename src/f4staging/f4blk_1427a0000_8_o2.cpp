// src/f4staging/f4blk_1427a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1427a8060
namespace f4m_1427a8060 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_edce4f9930ddee0aee4120368aa010f0>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_edce4f99 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_edce4f99* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_edce4f99...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_edce4f99* CachedErrorMessageImpl_edce4f99::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_edce4f99::~CachedErrorMessageImpl_edce4f99();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a8060

// @f4 0x1427a80d0
namespace f4m_1427a80d0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_f5d7b5b7b64384a8f89a3ceaff2862d3>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_f5d7b5b7 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_f5d7b5b7* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_f5d7b5b7...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_f5d7b5b7* CachedErrorMessageImpl_f5d7b5b7::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_f5d7b5b7::~CachedErrorMessageImpl_f5d7b5b7();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a80d0

// @f4 0x1427a8140
namespace f4m_1427a8140 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143083228[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1427a8140(void** self, uint32_t flags) {
    *self = DAT_143083228;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427a8140

// @f4 0x1427a8190
namespace f4m_1427a8190 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143083228[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1427a8190(void** self, uint32_t flags) {
    *self = DAT_143083228;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427a8190

// @f4 0x1427a81e0
namespace f4m_1427a81e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143083228[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1427a81e0(void** self, uint32_t flags) {
    *self = DAT_143083228;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427a81e0

// @f4 0x1427a8230
namespace f4m_1427a8230 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14307b5b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1427a8230(void** self, uint32_t flags) {
    *self = DAT_14307b5b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427a8230

// @f4 0x1427a8280
namespace f4m_1427a8280 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14275c900(void*, int);

void* FUN_1427a8280(void* apArg1, int apArg2)
{
    FUN_14275c900(apArg1, apArg2);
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
}   // namespace f4m_1427a8280

// @f4 0x1427a82e0
namespace f4m_1427a82e0 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace BSScript {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class PropertyGroupInfo : public BSIntrusiveRefCounted {
};
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount> BSScript_PropertyGroupInfoPtr;
class ScrapHeap;

// BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
struct BSScript_PropertyGroupInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSScript_PropertyGroupInfoPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSScript_PropertyGroupInfoPtrArrayScrap::Add(const BSScript_PropertyGroupInfoPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScript_PropertyGroupInfoPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSScript_PropertyGroupInfoPtr*>(data)[index]) BSScript_PropertyGroupInfoPtr(item);
    }
    return index;
}
}   // namespace f4m_1427a82e0

// @f4 0x1427a8350
namespace f4m_1427a8350 {
struct BSTSmartPointerBSScript_PropertyGroupInfoBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>
class ScrapHeap;

// BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
struct BSTSmartPointerBSScript_PropertyGroupInfoBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSScript_PropertyGroupInfoBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1427a8350

// @f4 0x1427a8390
namespace f4m_1427a8390 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1427a8390(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1427a8390

// @f4 0x1427a85a0
namespace f4m_1427a85a0 {
// The heap allocator every game object returns its memory to.  src: modding community
class MemoryManager {
public:
    void Deallocate(void* memory, bool aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct SharedBlock;
void FUN_14054afd0(SharedBlock* block);

struct SharedBlock {
    volatile long refCount;
};

struct BlockPtr {
    __forceinline ~BlockPtr() {
        SharedBlock* block = object;
        if (block && _InterlockedDecrement(&block->refCount) == 0) {
            FUN_14054afd0(block);
            GetMemoryManager()->Deallocate(block, false);
        }
    }

    SharedBlock* object;
};

struct ScrapAllocator;
void FUN_141b114b0(ScrapAllocator* allocator);

struct BlockArray {
    void FUN_1427a85a0(bool release);

    void* heap;
    BlockPtr* data;
    uint32_t capacity;
    uint32_t unk14;
    uint32_t size;
};

// Releases every block, optionally frees the storage, and empties the array.
void BlockArray::FUN_1427a85a0(bool release) {
    BlockPtr* items = data;
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~BlockPtr();
        }
        if (release) {
            FUN_141b114b0(reinterpret_cast<ScrapAllocator*>(this));
        }
        size = 0;
    }
}
}   // namespace f4m_1427a85a0

// @f4 0x1427a8660
namespace f4m_1427a8660 {
extern "C" void FUN_142793690(void* self, void* ptr);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b14580(void* a, void* b);

struct Cls_14271b3a0 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x8];
    void* unk18;
    void* unk20;
};

struct Elem_14271b3a0 {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" uint32_t FUN_1427a8660(Cls_14271b3a0* self, uint8_t flag)
{
    Elem_14271b3a0* elem = static_cast<Elem_14271b3a0*>(self->unk20);
    uint32_t result = 0;
    if (elem != nullptr) {
        uint32_t n = self->count;
        if (n != 0) {
            do {
                --n;
                if (elem->unk10 != nullptr) {
                    FUN_142793690(elem, &elem->unk08);
                    elem->unk10 = nullptr;
                    FUN_141b41e60(elem);
                }
                elem = reinterpret_cast<Elem_14271b3a0*>(reinterpret_cast<uint8_t*>(elem) + 0x18);
            } while (n != 0);
        }
        if (flag != 0) {
            FUN_141b14580(self->unk18, self->unk20);
            self->count = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->count = 0;
    }
    result = self->count;
    self->unk08 = result;
    self->unk0c = result;
    return result;
}
}   // namespace f4m_1427a8660

// @f4 0x1427a8700
namespace f4m_1427a8700 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_1427a8700(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_1427a8700

// @f4 0x1427a8750
namespace f4m_1427a8750 {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void FUN_141b41d70(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void FUN_1427a8750(TargetObject* object, void* value, void* context, RefCounted** source)
{
    if (object == NULL)
        return;
    FUN_141b41d70(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement(&(*source)->refCount);
    object->unknown010 = value;
}
}   // namespace f4m_1427a8750

// @f4 0x1427a87a0
namespace f4m_1427a87a0 {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void FUN_141b41d70(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void FUN_1427a87a0(TargetObject* object, void* value, void* context, RefCounted** source)
{
    if (object == NULL)
        return;
    FUN_141b41d70(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement(&(*source)->refCount);
    object->unknown010 = value;
}
}   // namespace f4m_1427a87a0

// @f4 0x1427a87f0
namespace f4m_1427a87f0 {
uint64_t FUN_141b41d70(uint64_t, uint64_t);
uint64_t FUN_1426f9fc0(uint64_t, uint64_t);

void FUN_1427a87f0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        FUN_141b41d70(arg1, arg3);
        FUN_1426f9fc0(arg1 + 0x8, arg4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x48) = arg2;
    }
}
}   // namespace f4m_1427a87f0

// @f4 0x1427a8840
namespace f4m_1427a8840 {
struct Pair1427a8840_1427a8840
{
    uint64_t first;   
    uint64_t second;  
};

void FUN_141b41d70(uint64_t, uint64_t);

void FUN_1427a8840(int64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t* arg4)
{
    if (arg1 != 0) {
        FUN_141b41d70((uint64_t)(arg1), (uint64_t)(arg3));
        Pair1427a8840_1427a8840 tmp;
        tmp.first = *arg4;
        tmp.second = arg2;
        *(Pair1427a8840_1427a8840*)(arg1 + 8) = tmp;
    }
    return;
}
}   // namespace f4m_1427a8840

// @f4 0x1427a88e0
namespace f4m_1427a88e0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void FUN_1427a88e0(void** apThis)
{
	apThis[2] = 0;
	RefCounted* pObject = static_cast<RefCounted*>(apThis[1]);
	if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apThis)->~BSFixedString();
}
}   // namespace f4m_1427a88e0

// @f4 0x1427a8940
namespace f4m_1427a8940 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int*);
void FUN_141b0f2e0(MemoryManager*, void*, bool);

namespace BSScript {
class PropertyGroupInfo {
public:
    long refCount;
    void FUN_14054afd0() throw();
    ~PropertyGroupInfo() { FUN_14054afd0(); }
    static void operator delete(void* storage) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, storage, false);
    }
};

}

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    unsigned capacity;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* entry = pPtr;
        if (entry && _InterlockedDecrement(&entry->refCount) == 0)
            delete entry;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount> GroupPtr;

template<>
// src: PC_PDB_2019 0x1427a8940
void BSTArray<GroupPtr, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    GroupPtr* next = static_cast<GroupPtr*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~GroupPtr();
}
}   // namespace f4m_1427a8940

// @f4 0x1427a8ab0
namespace f4m_1427a8ab0 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_1427a1b70(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_1427a1b70(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_1427a8ab0(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1427a8ab0

// @f4 0x1427a8b10
namespace f4m_1427a8b10 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_1427a1c00(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_1427a1c00(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_1427a8b10(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1427a8b10

// @f4 0x1427a8be0
namespace f4m_1427a8be0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1427a8be0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1427a8be0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1427a8be0

// @f4 0x1427a8c90
namespace f4m_1427a8c90 {
// One slot of a scatter table with an 8-byte key and a 64-byte value.
struct Entry_1427a8c90
{
    uint64_t         key;         // 0x00
    uint8_t          value[0x40]; // 0x08
    Entry_1427a8c90* next;        // 0x48, NULL when the slot is free, the sentinel at the end of a chain
};

// Layout src: modding community (BSTScatterTable).
struct Table_1427a8c90
{
    Entry_1427a8c90* FUN_1427a8c90(Entry_1427a8c90* entries, uint32_t hash, const uint64_t& key) const;

    uint32_t               pad00;
    uint32_t               capacity; // a power of two
    uint32_t               free;
    uint32_t               lastFree;
    const Entry_1427a8c90* sentinel; // 0x10
};

// Finds the entry with the given key; null when there is none.
Entry_1427a8c90* Table_1427a8c90::FUN_1427a8c90(Entry_1427a8c90* entries, uint32_t hash, const uint64_t& key) const
{
    Entry_1427a8c90* found = NULL;
    if (entries)
    {
        Entry_1427a8c90* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1427a8c90

// @f4 0x1427a8cf0
namespace f4m_1427a8cf0 {
struct FUN_1427a8cf0_Entry {
    uint64_t key;
    uint64_t value;
    FUN_1427a8cf0_Entry* next;
};

struct FUN_1427a8cf0_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint64_t pad;
    FUN_1427a8cf0_Entry* sentinel;
};

// Finds the entry holding the key in the hash chain selected by the hash, or null.
FUN_1427a8cf0_Entry* FUN_1427a8cf0(FUN_1427a8cf0_Table* table, FUN_1427a8cf0_Entry* entries, uint32_t hash, const uint64_t* key)
{
    FUN_1427a8cf0_Entry* result = 0;
    if (entries) {
        FUN_1427a8cf0_Entry* entry = &entries[(table->capacity - 1) & hash];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1427a8cf0

// @f4 0x1427a8d50
namespace f4m_1427a8d50 {
// FUN_1427a8d50: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1427a8d50
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1427a1b70(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void FUN_1427a8d50(void* const& a_key, void* a_value);
};

void Table_1427a8d50::FUN_1427a8d50(void* const& a_key, void* a_value)
{
	Table_1427a8d50* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	t->FUN_1427a1b70(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1427a8d50

// @f4 0x1427a8db0
namespace f4m_1427a8db0 {
struct ResourceKey;
struct ResourceEntry;
struct ResourcePointer;
struct ResourceAllocator;

struct ResourceTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextProbe;
    const ResourceEntry* chainEnd;
    ResourceAllocator* allocator;
    ResourceEntry* entries;

    bool FUN_1427a1c00(ResourceEntry* buckets, uint32_t hash,
                       const ResourceKey* const& key, ResourcePointer& result);
    bool FUN_1427a8db0(const ResourceKey* const& key, ResourcePointer& result);
};

void FUN_141b10830(uint32_t* hash, const ResourceKey* key, uint32_t seed);

bool ResourceTable::FUN_1427a8db0(const ResourceKey* const& key, ResourcePointer& result)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return FUN_1427a1c00(entries, hash, key, result);
}
}   // namespace f4m_1427a8db0

// @f4 0x1427a8e10
namespace f4m_1427a8e10 {
extern "C" void FUN_141b10830(void* out, void* data, uint32_t len);
extern "C" void FUN_142788cb0(void* self, void* value);

struct Cls_1426ea5a0 {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08[0x8];
    void* unk10;
    uint8_t unk18[0x8];
    void* unk20;
};

struct Node_1426ea5a0 {
    void* key;
    uint8_t unk08[0x10];
    Node_1426ea5a0* next;
};

extern "C" bool FUN_1427a8e10(Cls_1426ea5a0* self, void** keyPtr, void* out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);
    Node_1426ea5a0* found = nullptr;
    void* table = self->unk20;
    if (table != nullptr) {
        uint32_t mask = self->unk04 - 1;
        Node_1426ea5a0* node = reinterpret_cast<Node_1426ea5a0*>(
            reinterpret_cast<uint8_t*>(table) + (static_cast<uint64_t>(mask & hash) << 5));
        if (node != nullptr && node->next != nullptr) {
            void* key = *keyPtr;
            do {
                if (node->key == key) {
                    found = node;
                    break;
                }
                node = node->next;
                if (node == nullptr) {
                    break;
                }
            } while (node != self->unk10);
        }
    }
    bool result = found != nullptr;
    if (result) {
        FUN_142788cb0(out, reinterpret_cast<uint8_t*>(found) + 8);
    }
    return result;
}
}   // namespace f4m_1427a8e10

// @f4 0x1427a8eb0
namespace f4m_1427a8eb0 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_1427a8eb0(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_1427a8eb0

// @f4 0x1427a8f50
namespace f4m_1427a8f50 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14279fe30(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427a8f50(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14279fe30(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427a8f50

// @f4 0x1427a8fd0
namespace f4m_1427a8fd0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14279d7d0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427a8fd0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14279d7d0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427a8fd0
