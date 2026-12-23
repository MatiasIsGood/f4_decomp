// src/f4staging/f4blk_1427a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1427af3c0
namespace f4m_1427af3c0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1427af3c0 { uint64_t key; Entry_1427af3c0* next; };

struct Table_1427af3c0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1427af3c0* sentinel;
    uint8_t pad18[0x8];
    Entry_1427af3c0* entries;

    __forceinline Entry_1427af3c0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_1427af3c0* result = 0;
        if (entries) {
            Entry_1427af3c0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1427af3c0 {
    uint8_t pad0[0x90];
    Table_1427af3c0 table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains_1427af3c0(Owner_1427af3c0* table, uint64_t key)
{
    return table->table.find(key) ? true : false;
}
}   // namespace f4m_1427af3c0

// @f4 0x1427afb90
namespace f4m_1427afb90 {
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

class CriticalSectionGuard
{
public:
    explicit CriticalSectionGuard(CRITICAL_SECTION* section) : section(section)
    {
        EnterCriticalSection(section);
    }
    ~CriticalSectionGuard()
    {
        if (section)
            LeaveCriticalSection(section);
    }

private:
    CRITICAL_SECTION* section;
};

// src: reasoned name; sets a state flag while holding the object's critical section.
void SetSynchronizedStateFlag(void* state)
{
    CriticalSectionGuard guard(reinterpret_cast<CRITICAL_SECTION*>(
        static_cast<char*>(state) + 8));
    *reinterpret_cast<bool*>(static_cast<char*>(state) + 0x104) = true;
}
}   // namespace f4m_1427afb90

// @f4 0x1427afbd0
namespace f4m_1427afbd0 {
struct Obj {
    char m_pad_0x0[0x104];
    unsigned char m_value;
};

void FUN_1427afbd0(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1427afbd0

// @f4 0x1427afbe0
namespace f4m_1427afbe0 {
struct Object;
struct Type1_70;

struct Object
{
	char pad00[0x70];
	Type1_70* p70;
	char pad78[0x8];
	unsigned int u80;
	char pad84[0x5c];
	unsigned __int64 ue0;
};

struct Type1_70
{
	char pad00[0x8];
	unsigned int u8;
};

unsigned char FUN_1427ad490(unsigned __int64);

unsigned char FUN_1427afbe0(Object* apThis, unsigned int auiArg1)
{
	unsigned __int64 v0 = apThis->ue0;
	if (v0)
	{
	return FUN_1427ad490(v0);

	}
	if (apThis->u80 == 1)
	{
	return apThis->p70->u8 == (unsigned int)auiArg1;
	}
	return 0;
}
}   // namespace f4m_1427afbe0

// @f4 0x1427afc20
namespace f4m_1427afc20 {
void FUN_1427b17e0(void* object, void* context, void* source, uint8_t firstFlag, uint8_t secondFlag, uint64_t value, uint64_t count);

void FUN_1427afc20(void* userData, void* object, void* context, void* source, uint8_t firstFlag, uint8_t secondFlag, uint64_t value, uint64_t count)
{
    FUN_1427b17e0(object, context, source, firstFlag, secondFlag, value, count);
}
}   // namespace f4m_1427afc20

// @f4 0x1427afc70
namespace f4m_1427afc70 {
void FUN_1427b1730(void* object, void* context, void* source, uint8_t firstFlag, uint8_t secondFlag, uint64_t value, uint64_t count);

void FUN_1427afc70(void* userData, void* object, void* context, void* source, uint8_t firstFlag, uint8_t secondFlag, uint64_t value, uint64_t count)
{
    FUN_1427b1730(object, context, source, firstFlag, secondFlag, value, count);
}
}   // namespace f4m_1427afc70

// @f4 0x1427afcc0
namespace f4m_1427afcc0 {
void FUN_1427b1940(void* object, void* context, void* source, uint8_t firstFlag, uint8_t secondFlag, uint64_t value, uint64_t count);

void FUN_1427afcc0(void* userData, void* object, void* context, void* source, uint8_t firstFlag, uint8_t secondFlag, uint64_t value, uint64_t count)
{
    FUN_1427b1940(object, context, source, firstFlag, secondFlag, value, count);
}
}   // namespace f4m_1427afcc0

// @f4 0x1427afd10
namespace f4m_1427afd10 {
struct NiAVObject;
struct VisibilityQuery;
struct VisibilityContext;
struct VisibilityBounds;
struct VisibilityResult;

bool FUN_1427b1890(NiAVObject* object, VisibilityQuery* query, VisibilityContext* context,
                   bool updateFlags, bool updateChildren, const VisibilityBounds* bounds, VisibilityResult* result);

bool FUN_1427afd10(void*, NiAVObject* object, VisibilityQuery* query, VisibilityContext* context,
                   bool updateFlags, bool updateChildren, const VisibilityBounds* bounds, VisibilityResult* result)
{
    return FUN_1427b1890(object, query, context, updateFlags, updateChildren, bounds, result);
}
}   // namespace f4m_1427afd10

// @f4 0x1427afd60
namespace f4m_1427afd60 {
struct Object;

struct Member88_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x88];
	Member88_Object k88;
};

unsigned char FUN_14286e560();
void FUN_14286e8c0(void*, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64);
void FUN_1427b15b0(Object*, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64);

void FUN_1427afd60(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	unsigned char r0 = FUN_14286e560();
	if ((unsigned char)r0)
	{
	FUN_14286e8c0(&apThis->k88, auiArg1, auiArg2, (unsigned char)((unsigned char)auiArg3), auiArg4, auiArg5);
	}
	else
	{
	FUN_1427b15b0(apThis, auiArg1, auiArg2, (unsigned char)((unsigned char)auiArg3), auiArg4, auiArg5);
	}
}
}   // namespace f4m_1427afd60

// @f4 0x1427afde0
namespace f4m_1427afde0 {
struct Object;

struct Member88_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x88];
	Member88_Object k88;
};

unsigned char FUN_14286e560();
void FUN_14286e910(void*, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64);
void FUN_1427b1670(Object*, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64);

void FUN_1427afde0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	unsigned char r0 = FUN_14286e560();
	if ((unsigned char)r0)
	{
	FUN_14286e910(&apThis->k88, auiArg1, auiArg2, (unsigned char)((unsigned char)auiArg3), auiArg4, auiArg5);
	}
	else
	{
	FUN_1427b1670(apThis, auiArg1, auiArg2, (unsigned char)((unsigned char)auiArg3), auiArg4, auiArg5);
	}
}
}   // namespace f4m_1427afde0

// @f4 0x1427afe60
namespace f4m_1427afe60 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1427b5a90();

void FUN_1427afe60(void)
{
    FUN_1427b5a90();
    return;
}
}   // namespace f4m_1427afe60

// @f4 0x1427afe70
namespace f4m_1427afe70 {
extern "C" void FUN_1428b5920(void* self, void* a2, void* a3, uint32_t a4, uint32_t a5, uint32_t a6, uint64_t a7);

extern "C" void FUN_1427afe70(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint32_t v = *reinterpret_cast<uint32_t*>(p + 0x19034);
    void* q = *reinterpret_cast<void**>(p + 0x19000);
    FUN_1428b5920(self, q, p + 0x19008, 0, v, 5, 0);
}
}   // namespace f4m_1427afe70

// @f4 0x1427afeb0
namespace f4m_1427afeb0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();

static __forceinline MemoryManager* GetMemoryManager() throw() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

extern void FUN_141b10fd0(BSTArrayHeapAllocator* self) throw();  // BSTArrayHeapAllocator::BSTArrayHeapAllocator
extern void FUN_141b10d00(BSTArrayBase* self) throw();           // BSTArrayBase::BSTArrayBase
extern bool FUN_141b10f40(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiAllocSize,
                          uint32_t auiNewAllocSize, uint32_t auiElemSize) throw();  // BSTArrayBase::SetAllocSize

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() throw() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    void SetAllocSize(uint32_t auiNewAllocSize) throw() {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        FUN_141b10f40(&base, functor, allocator.capacity, auiNewAllocSize, sizeof(T));
    }
    uint32_t GetSize() const throw() { return base.size; }
    template <class U, class A>
    bool CopyTo(BSTArray<U, A>& arDestArray) const throw();

    Allocator allocator;
    BSTArrayBase base;
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_3 = 3 };
enum BS_TASK_STATE : long { TASK_QUEUED = 0, TASK_FINISHED = 5 };

class IOTask {
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable) throw();
    virtual ~IOTask();
    virtual void Unk08();
    virtual void DoTask();
    union {
        unsigned __int64 iKey;
        char cKeyBytes[8];
    };
    IOTask *pLeft, *pRight, **ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile long iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
    void IncRefCount() throw() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount() throw() {
        unsigned int uiCount = _InterlockedDecrement(&iRefCount);
        if (uiCount == 0)
            delete this;
    }
    void Run() throw() { DoTask(); }
};

class IOManager {
public:
    bool AddTask(IOTask* apTask) throw();
};
extern IOManager* DAT_145fff088;

template <class T> class NiPointer {
public:
    NiPointer& operator=(T* apObject) throw() {
        T* pOld = pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const throw() { return pObject; }
    operator T*() const throw() { return pObject; }
    T* pObject;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() throw() : pObject(0) {}
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs) throw();
    T* pObject;
};

namespace BSPrecomputedVisibility {
class TomeCollection;
struct CellVisibilityDataRecord {
    void* pCell;
    void* pData;
};

class MultiCellVisibilityData {
public:
    class TomeCollectionBuildTask : public IOTask {
    public:
        static void* operator new(size_t aSize) throw() { return GetMemoryManager()->Allocate(aSize, 0, false); }
        static void operator delete(void*) throw() {}
        TomeCollectionBuildTask() throw() : IOTask(IO_TASK_PRIORITY_3, false) {}
        virtual ~TomeCollectionBuildTask();
        virtual void DoTask();

        BSTSmartPointer<TomeCollection, BSTSmartPointerIntrusiveRefCount> spResultCollection;
        BSTSmartPointer<TomeCollection, BSTSmartPointerIntrusiveRefCount> spCollection;
        BSTArray<CellVisibilityDataRecord, BSTArrayHeapAllocator> CellVisibilityDataA;
    };

private:
    void SubmitTomeCollectionBuildJob(bool aBuildImmediately);

    char pad00[0x70];
    BSTArray<CellVisibilityDataRecord, BSTArrayHeapAllocator> ActiveCellVisibilityDataA;
    char pad88[0xd0 - 0x88];
    NiPointer<TomeCollectionBuildTask> spTomeCollectionBuildTask;
    const void* pSingleCellUmbraTome;
    BSTSmartPointer<TomeCollection, BSTSmartPointerIntrusiveRefCount> spUmbraTomeCollection;
};

// src: PC_PDB_2019 0x1427afeb0
void MultiCellVisibilityData::SubmitTomeCollectionBuildJob(bool aBuildImmediately)
{
    if (ActiveCellVisibilityDataA.GetSize() > 0) {
        spTomeCollectionBuildTask = new TomeCollectionBuildTask();
        spTomeCollectionBuildTask->cKeyBytes[7] = 0;
        spTomeCollectionBuildTask->spCollection = spUmbraTomeCollection;
        spTomeCollectionBuildTask->CellVisibilityDataA.SetAllocSize(ActiveCellVisibilityDataA.GetSize());
        ActiveCellVisibilityDataA.CopyTo(spTomeCollectionBuildTask->CellVisibilityDataA);
        if (!aBuildImmediately) {
            DAT_145fff088->AddTask(spTomeCollectionBuildTask);
        } else {
            spTomeCollectionBuildTask->Run();
            spTomeCollectionBuildTask->eState = TASK_FINISHED;
        }
    }
}
}
}   // namespace f4m_1427afeb0
