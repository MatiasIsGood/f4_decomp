// src/f4staging/f4blk_141b60000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include <windows.h>

// @f4 0x141b60000
namespace f4m_141b60000 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_141b60000(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_141b60000

// @f4 0x141b60060
namespace f4m_141b60060 {
struct BSHash;  // BSHash

// BSTArray<BSHash*, BSTArrayHeapAllocator>
struct BSHashPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSHashPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSHash*));
}
}   // namespace f4m_141b60060

// @f4 0x141b600a0
namespace f4m_141b600a0 {
struct NiPointerArchive;  // NiPointer<Archive>

// BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>
struct NiPointerArchiveArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerArchiveArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<Archive>) */);
}
}   // namespace f4m_141b600a0

// @f4 0x141b60160
namespace f4m_141b60160 {
struct BSHash;  // BSHash

// BSTArray<BSHash*, BSTArrayHeapAllocator>
struct BSHashPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSHashPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b60160

// @f4 0x141b60190
namespace f4m_141b60190 {
// The engine's reference-counted base: a vtable, then the count (layout inferred from how this function uses it).
class NiRefObject {
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void DecRefCount()
	{
		uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
		if (uiNewRefCount == 0) {
			DeleteThis();
		}
	}

	uint32_t m_uiRefCount;
};

// A smart pointer that drops its reference when it goes away (layout inferred from how this function uses it).
template <class T>
class NiPointer {
public:
	~NiPointer()
	{
		if (m_pObject) {
			m_pObject->DecRefCount();
		}
	}

	T* m_pObject;
};

// The unknown first base of Archive: polymorphic, 0x1B0 bytes in all including the vtable pointer. Only the size is
// inferred (this function shows that the reference-counted base of Archive starts 0x1B0 bytes in); the type's real
// name, purpose and fields are not known, so the name here is a placeholder.
class ArchiveFirstBase {
public:
	virtual ~ArchiveFirstBase();

	uint8_t unknownData[0x1A8];
};

class Archive : public ArchiveFirstBase, public NiRefObject {
};

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x141b60190
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	void Clear(bool abFreeMemory);

	// Runs the destructor of aiCount elements, starting at aiStartIndex.
	void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
	{
		T* item = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++item) {
			item->~T();
		}
	}
};

// Destroys every element, frees the block when asked, and empties the array.
// src: PC_PDB_2019 0x141b60190
template <>
void BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
	if (data) {
		DestructItems(0, size);
		if (abFreeMemory) {
			Deallocate();
		}
		size = 0;
	}
}
}   // namespace f4m_141b60190

// @f4 0x141b602b0
namespace f4m_141b602b0 {
class BSFile {
protected:
    virtual ~BSFile();
    unsigned char fileState[0x1a8];
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }
private:
    long refCount;
};

class Archive : public BSFile, public NiRefObject {};

template<class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }
private:
    T* ptr;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x141b602b0
void BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    typedef NiPointer<Archive> Item;
    Item* first = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace f4m_141b602b0

// @f4 0x141b60460
namespace f4m_141b60460 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_141b60460(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_141b60460(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_141b60460

// @f4 0x141b604d0
namespace f4m_141b604d0 {
struct NiPointerArchive;  // NiPointer<Archive>

// BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>
struct NiPointerArchiveArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerArchiveArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<Archive>) */);
}
}   // namespace f4m_141b604d0

// @f4 0x141b60600
namespace f4m_141b60600 {
// True when the object should be skipped: a global switch is on (DAT_143846d91, DAT_145c051d8), its flag bit 7
// (+0x1cc) is set, or one of three mode settings (DAT_143846dbc/dc0/dc4: 1 = follow the object's bit 3/4/5,
// otherwise on/off) says so. Real names unknown.

extern bool DAT_143846d91;
extern bool DAT_145c051d8;
extern int32_t DAT_143846dbc;
extern int32_t DAT_143846dc0;
extern int32_t DAT_143846dc4;

inline bool ModeApplies141b60600(int32_t mode, bool objectFlag)
{
    bool applies;
    if (mode == 1)
        applies = objectFlag;
    else
        applies = mode != 0;
    return applies;
}

struct Object141b60600
{
    bool IsSkipped() const;
    bool GetFlag(uint32_t bit) const { return (flags >> bit) & 1; }

    char unk000[0x1cc];
    uint32_t flags;   // 1cc
};

bool Object141b60600::IsSkipped() const
{
    return DAT_143846d91 || DAT_145c051d8 || GetFlag(7) || ModeApplies141b60600(DAT_143846dbc, GetFlag(3)) ||
           ModeApplies141b60600(DAT_143846dc0, GetFlag(4)) || ModeApplies141b60600(DAT_143846dc4, GetFlag(5));
}
}   // namespace f4m_141b60600

// @f4 0x141b60680
namespace f4m_141b60680 {
extern char DAT_145c051f0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141b60680() const;
};

const void* BGSProcedureRangeExecState::FUN_141b60680() const
{
    return &DAT_145c051f0;
}
}   // namespace f4m_141b60680

// @f4 0x141b60690
namespace f4m_141b60690 {
struct Object_141b60690
{
    uint32_t FUN_141b60690() const;

    uint8_t unk00[0xC];
    uint32_t unkBits : 3; // 0x0C
    uint32_t flag : 1;    // bit 3
};

// Returns flag bit 3.
uint32_t Object_141b60690::FUN_141b60690() const
{
    return flag;
}
}   // namespace f4m_141b60690

// @f4 0x141b606a0
namespace f4m_141b606a0 {
extern int32_t DAT_143846dbc;
bool FUN_141b606a0(const char* self) {
    if (DAT_143846dbc == 1)
        return (*(const uint32_t*)(self + 0x1CC) & 8) ? true : false;
    return DAT_143846dbc ? true : false;
}
}   // namespace f4m_141b606a0

// @f4 0x141b606c0
namespace f4m_141b606c0 {
// mov eax, dword ptr [rip -> DAT_143846dbc]. // src: reasoned name

extern "C" { extern int DAT_143846dbc; }

int FUN_141b606c0(void)
{
    return DAT_143846dbc;
}
}   // namespace f4m_141b606c0

// @f4 0x141b606d0
namespace f4m_141b606d0 {
struct Object_141b606d0
{
    uint32_t FUN_141b606d0() const;

    uint8_t unk00[0xC];
    uint32_t unkBits : 5; // 0x0C
    uint32_t flag : 1;    // bit 5
};

// Returns flag bit 5.
uint32_t Object_141b606d0::FUN_141b606d0() const
{
    return flag;
}
}   // namespace f4m_141b606d0

// @f4 0x141b606e0
namespace f4m_141b606e0 {
struct Object_141b606e0
{
    uint32_t FUN_141b606e0() const;

    uint8_t unk00[0xC];
    uint32_t unkBits : 4; // 0x0C
    uint32_t flag : 1;    // bit 4
};

// Returns flag bit 4.
uint32_t Object_141b606e0::FUN_141b606e0() const
{
    return flag;
}
}   // namespace f4m_141b606e0

// @f4 0x141b606f0
namespace f4m_141b606f0 {
extern int32_t DAT_143846dc4;

bool FUN_141b606f0(const char* self) {
    if (DAT_143846dc4 == 1)
        return (*(const uint32_t*)(self + 0x1CC) & 0x20) ? true : false;
    return DAT_143846dc4 ? true : false;
}
}   // namespace f4m_141b606f0

// @f4 0x141b60710
namespace f4m_141b60710 {
// mov eax, dword ptr [rip -> DAT_143846dc4]. // src: reasoned name

extern "C" { extern int DAT_143846dc4; }

int FUN_141b60710(void)
{
    return DAT_143846dc4;
}
}   // namespace f4m_141b60710

// @f4 0x141b60720
namespace f4m_141b60720 {
extern int DAT_143846dc0;
// src: PC_PDB_2019 0x141b60720
class Archive {
    char archiveHeader[0x1cc];
    unsigned flags;
public:
    bool QRetainFilenameStringTable();
};

bool Archive::QRetainFilenameStringTable()
{
    const int policy = DAT_143846dc0;
    bool result;
    if (policy == 1) result = (static_cast<unsigned char>(flags >> 4) & 1) != 0; else result = policy != 0;
    return result;
}
}   // namespace f4m_141b60720

// @f4 0x141b60740
namespace f4m_141b60740 {
// mov eax, dword ptr [rip -> DAT_143846dc0]. // src: reasoned name

extern "C" { extern int DAT_143846dc0; }

int FUN_141b60740(void)
{
    return DAT_143846dc0;
}
}   // namespace f4m_141b60740

// @f4 0x141b60750
namespace f4m_141b60750 {
struct Object_141b60750
{
    uint32_t FUN_141b60750() const;

    uint8_t unk00[0xC];
    uint32_t unkBits : 7; // 0x0C
    uint32_t flag : 1;    // bit 7
};

// Returns flag bit 7.
uint32_t Object_141b60750::FUN_141b60750() const
{
    return flag;
}
}   // namespace f4m_141b60750

// @f4 0x141b60760
namespace f4m_141b60760 {
// src: reasoned; an embedded reference-counted part (vtable, then the count)
class Part_141b60760 {
public:
    virtual void Slot00();
    virtual void Release();
    volatile long refCount;  // 08
};

struct Object_141b60760 {
    char unk000[0x1b0];
    Part_141b60760 part;  // 1b0
};

// src: reasoned; drops a reference from the object part and releases it at zero. Name unknown.
void FUN_141b60760(void* unused, Object_141b60760* object)
{
    if (object) {
        Part_141b60760* part = &object->part;
        if (_InterlockedDecrement(&part->refCount) == 0) {
            part->Release();
        }
    }
}
}   // namespace f4m_141b60760

// @f4 0x141b60780
namespace f4m_141b60780 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;   // 0x08
};

// A scene object whose reference-counted base lives at +0x1B0.
class RefSceneObject;

// Counted pointer element (no destructor; released by hand).
struct ObjectPointer {
    RefSceneObject* object;

    void Release()
    {
        if (object) {
            NiRefObject* ref = reinterpret_cast<NiRefObject*>(reinterpret_cast<uint8_t*>(object) + 0x1B0);
            long count = _InterlockedDecrement(&ref->refCount);
            if (count == 0)
                ref->DeleteThis();
        }
    }
};

struct ObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141b60780(uint32_t index, uint32_t count);
};

// Releases count elements starting at index and closes the gap.
void ObjectArray::FUN_141b60780(uint32_t index, uint32_t count)
{
    if (count == size) {
        ObjectPointer* items = static_cast<ObjectPointer*>(data);
        if (items) {
            uint32_t total = size;
            for (uint32_t i = 0; i < total; ++i) {
                items->Release();
                ++items;
            }
            size = 0;
        }
    } else {
        ObjectPointer* item = static_cast<ObjectPointer*>(data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            item->Release();
            ++item;
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(ObjectPointer));
        size -= count;
    }
}
}   // namespace f4m_141b60780

// @f4 0x141b60a00
namespace f4m_141b60a00 {
struct SortKey_141b60a00
{
    uint8_t b0;
    uint8_t b1;
    uint8_t group;           // byte 2
    uint8_t b3;              // type in low 7 bits
    uint32_t order;          // +4

    uint8_t Priority() const
    {
        uint8_t key = ((b3 >> 5) & 4) + ((b0 >> 6) & 2) + (b1 >> 7);
        return key;
    }
    int FUN_141b60a00(const SortKey_141b60a00* other) const;
};

int SortKey_141b60a00::FUN_141b60a00(const SortKey_141b60a00* other) const
{
    if ((b3 & 0x7f) == 0x2a)
        return Priority() != other->Priority();
    if (order < other->order)
        return -1;
    if (order > other->order)
        return 1;
    if (group != other->group)
        return 1;
    return Priority() != other->Priority();
}
}   // namespace f4m_141b60a00

// @f4 0x141b60ac0
namespace f4m_141b60ac0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_141b60ac0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_141b60ac0(Source_141b60ac0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_141b60ac0

// @f4 0x141b60ae0
namespace f4m_141b60ae0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_141b60ae0(SourceStruct* self, uint64_t* dest) {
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
}   // namespace f4m_141b60ae0

// @f4 0x141b60b10
namespace f4m_141b60b10 {
// Reference: saved FNV four-word reset constructor; target named vtable and16-byte zeroed payload independently verified.
// src: original RTTI ??_7Task@BSTaskJobber@@6B@. Explicit ABI storage view.
extern const unsigned char DAT_142e10460[];
struct Fields {void* first;void* second;};
namespace BSTaskJobber {
struct Task {const void* vtable;Fields fields;Task* FUN_141b60b10();};
Task* Task::FUN_141b60b10(){vtable=DAT_142e10460;memset(&fields,0,sizeof(fields));return this;}
}
}   // namespace f4m_141b60b10

// @f4 0x141b60b30
namespace f4m_141b60b30 {
// The destructor of BSTaskJobber::Task: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSTaskJobber {
// src: RTTI
class Task {
public:
    virtual ~Task();
};
}

BSTaskJobber::Task::~Task()
{
}
}   // namespace f4m_141b60b30

// @f4 0x141b60b50
namespace f4m_141b60b50 {
void* FUN_141b60fb0(void* owner, void* task);

struct Task_141b60b50 {
    void* unk00;   // 00
    void* unk08;   // 08
    void* owner;   // 10
};

// src: reasoned; FUN_141b60fb0 on the task owner with the task. Name unknown.
void* FUN_141b60b50(Task_141b60b50* task)
{
    return FUN_141b60fb0(task->owner, task);
}
}   // namespace f4m_141b60b50

// @f4 0x141b60b70
namespace f4m_141b60b70 {
// src: PC_PDB_2019 0x141b60b70

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t auiSize, unsigned auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned* apInitFence);
};

namespace BSJobs {
    class JobList;
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : uiLock(0) {}
    uint64_t uiLock;
};

class BSTaskJobber {
public:
    struct Task;

    BSTaskJobber(bool abSharedSlots, unsigned int auiMaxJobs);
    virtual ~BSTaskJobber();

    BSJobs::JobList* pJobListA[2];
    Task** pJobListAddingHeads;
    Task*** ppJobListAddingTails;
    Task* pYieldingTaskHead;
    Task** ppYieldingTaskTail;
    unsigned int uiMaxJobs;
    unsigned int uiWhichJoblistAdding;
    unsigned int uiAddedCount[2];
    BSNonReentrantSpinLock kListProtect;
    bool bSharedSlots;
};

BSTaskJobber::BSTaskJobber(bool abSharedSlots, unsigned int auiMaxJobs)
    : pJobListAddingHeads(0)
    , ppJobListAddingTails(0)
    , pYieldingTaskHead(0)
    , ppYieldingTaskTail(&pYieldingTaskHead)
    , uiMaxJobs(auiMaxJobs)
    , uiWhichJoblistAdding(0)
    , kListProtect()
    , bSharedSlots(abSharedSlots)
{
    pJobListA[1] = 0;
    pJobListA[0] = 0;
    uiAddedCount[0] = 0;
    uiAddedCount[1] = 0;

    if (abSharedSlots) {
        size_t uiSize = static_cast<size_t>(auiMaxJobs) * 16;
        void* pMem = MemoryManager::GetSingleton()->Allocate(uiSize, 0, false);
        pJobListAddingHeads = static_cast<Task**>(pMem);
        ppJobListAddingTails = reinterpret_cast<Task***>(static_cast<Task**>(pMem) + uiMaxJobs);
        memset(pMem, 0, uiSize);
    }
}
}   // namespace f4m_141b60b70

// @f4 0x141b60c30
namespace f4m_141b60c30 {
extern "C" void* DAT_142e10478;
extern "C" int DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" void FUN_141b60c30(void* self)
{
    void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x18);
    *reinterpret_cast<void**>(self) = &DAT_142e10478;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_141b60c30

// @f4 0x141b60de0
namespace f4m_141b60de0 {
extern "C" void FUN_141b611e0(void* self);
extern "C" void FUN_141b50370(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_141b60de0 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void FUN_141b60de0(Cls_141b60de0* self)
{
    FUN_141b611e0(self);

    void* p1 = self->unk08;
    if (p1 != nullptr) {
        FUN_141b50370(p1);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p1, false);
    }

    void* p2 = self->unk10;
    if (p2 != nullptr) {
        FUN_141b50370(p2);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p2, false);
    }
}
}   // namespace f4m_141b60de0

// @f4 0x141b60e90
namespace f4m_141b60e90 {
// The intrusive list node.  src: reasoned name
struct ListNode {
    void* m_pField0;    // +0x00
    void* m_pField8;    // +0x08
    void* m_pField10;   // +0x10
};

// The lock owner.  src: reasoned name
struct LockOwner {
    uint8_t m_pad000[0x30];
    ListNode* m_pField30;    // +0x30
    uint8_t m_pad038[0x10];
    volatile long m_lLock48; // +0x48
};

// Pushes the node under the spin lock.  src: reasoned name
bool FUN_141b60e90(LockOwner* self, ListNode* node)
{
    bool acquired = _InterlockedCompareExchange(&self->m_lLock48, 1, 0) == 0;
    if (acquired) {
        _mm_mfence();

        node->m_pField10 = self;
        node->m_pField8 = 0;

        ListNode* pOld = self->m_pField30;
        pOld->m_pField0 = node;
        self->m_pField30 = (ListNode*)((char*)node + 8);

        _mm_mfence();
        _InterlockedExchange(&self->m_lLock48, 0);
    }

    return acquired;
}
}   // namespace f4m_141b60e90

// @f4 0x141b60ee0
namespace f4m_141b60ee0 {
struct BSNonReentrantSpinLock
{
    volatile long lLock;
    bool TryLock() { bool ok = _InterlockedCompareExchange(&lLock, 1, 0) == 0; if (ok) _mm_mfence(); return ok; }
    void Unlock() { _mm_mfence(); _InterlockedExchange(&lLock, 0); }
};

struct BSPrecisionTimer { static long long GetTimer(); };
extern const float DAT_143845850;

class BSTaskJobber
{
public:
    struct Task { virtual ~Task(); virtual void Run(); Task* pNext; };
    void Flush();
    void ForceProcess(float afUpdateBudgetMS);

    virtual ~BSTaskJobber();
    char pad08[0x20];
    Task* pYieldingTaskHead;                // 0x28
    Task** ppYieldingTaskTail;              // 0x30
    char pad38[0x10];
    BSNonReentrantSpinLock kListProtect;    // 0x48
};

// src: PC_PDB_2019 0x141b60ee0
void BSTaskJobber::ForceProcess(float afUpdateBudgetMS)
{
    long long start = BSPrecisionTimer::GetTimer();
    long long budget = (long long)(DAT_143845850 * afUpdateBudgetMS);
    do {
        Flush();
        if (kListProtect.TryLock()) {
            Task* t = pYieldingTaskHead;
            if (t) {
                pYieldingTaskHead = t->pNext;
                if (!pYieldingTaskHead)
                    ppYieldingTaskTail = &pYieldingTaskHead;
                t->pNext = 0;
                kListProtect.Unlock();
                t->Run();
            } else {
                kListProtect.Unlock();
                return;
            }
        }
    } while (BSPrecisionTimer::GetTimer() - start <= budget);
}
}   // namespace f4m_141b60ee0

// @f4 0x141b60fb0
namespace f4m_141b60fb0 {
struct ListNode_141b60fb0 {
    void* data;
    ListNode_141b60fb0* next;
};

struct ListOwner_141b60fb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ListNode_141b60fb0** tail;
    uint64_t unk38;
    uint64_t unk40;
    BSSpinLock lock;
};

void FUN_141b60fb0(ListOwner_141b60fb0* owner, ListNode_141b60fb0* node, void* data)
{
    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange((long*)&owner->lock.owningThread, 1, 0) != 0) {
        if (spinCount < 10000) {
            ++spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();

    node->next = 0;
    ListNode_141b60fb0** tailSlot = owner->tail;
    *tailSlot = node;
    owner->tail = &node->next;

    if (&owner->lock != 0) {
        _mm_mfence();
        _InterlockedExchange((long*)&owner->lock.owningThread, 0);
    }
}
}   // namespace f4m_141b60fb0
