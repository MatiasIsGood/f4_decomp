// src/f4staging/f4blk_1427a0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x1427ad130
namespace f4m_1427ad130 {
// src: PC_PDB_2019 0x1427ad130

namespace Umbra
{
    class Tome
    {
    public:
        unsigned int getSize() const;
    };
}

namespace NiFile
{
    enum OpenMode
    {
        READ_ONLY = 0,
        WRITE_ONLY = 1,
        APPEND_ONLY = 2
    };
}

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid() const;
    virtual void Seek(int aiOffset);
    virtual unsigned int GetPosition() const;
    virtual void GetBufferInfo(void* arInfo);
    virtual unsigned long long DoRead(void* apBuffer, unsigned long long auiBytes);
    virtual unsigned long long DoWrite(const void* apBuffer, unsigned long long auiBytes);

    unsigned long long Write(const void* apBuffer, unsigned long long auiBytes)
    {
        unsigned long long uiWritten = DoWrite(apBuffer, auiBytes);
        uiAbsoluteCurrentPos += uiWritten;
        return uiWritten;
    }

    unsigned long long uiAbsoluteCurrentPos;
};

class BSFile : public NiBinaryStream
{
public:
    BSFile(const char* apName, NiFile::OpenMode aeMode, unsigned long long auiBufferSize, bool abTextMode);
    virtual ~BSFile();
    virtual bool Open(bool abTestOnly, bool abNoThrow);
    void Close();

    // remaining file state (buffers, name, handles), only touched by BSFile itself
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
};

class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;
};

namespace BSPrecomputedVisibility
{
    class CellVisibilityData : public BSIntrusiveRefCounted
    {
    public:
        void Save(const char* apFilename);

        const Umbra::Tome* pUmbraTome;
    };
}

void BSPrecomputedVisibility::CellVisibilityData::Save(const char* apFilename)
{
    if (pUmbraTome && apFilename && *apFilename)
    {
        unsigned int uiSize = pUmbraTome->getSize();
        if (uiSize)
        {
            BSFile outfile(apFilename, NiFile::WRITE_ONLY, uiSize, false);
            if (outfile.Open(false, false))
            {
                outfile.Write(pUmbraTome, uiSize);
                outfile.Close();
            }
        }
    }
}
}   // namespace f4m_1427ad130

// @f4 0x1427ad260
namespace f4m_1427ad260 {
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern "C" void FUN_141b10d00(BSTArrayBase* array);
extern "C" __declspec(thread) unsigned DAT_146a8c9c0;
extern "C" char DAT_1438cc980[];
extern "C" unsigned DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned* fence);

public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned alignment, bool aligned);
};

class MemoryContext {
    unsigned previous;

public:
    explicit MemoryContext(unsigned context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

namespace Umbra {
class Allocator;
class __declspec(align(16)) TomeCollection {
    unsigned char state[0x80];

public:
    explicit TomeCollection(Allocator* allocator);
    void init(Allocator* allocator);
};
}

namespace BSPrecomputedVisibility {
class TomeArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

public:
    TomeArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

class TomeCollection {
    unsigned collectionFlags;
    Umbra::TomeCollection* collection;
    TomeArray tomes;
    unsigned growBy;

public:
    TomeCollection();
};

// src: PC_PDB_2019 0x1427ad260
TomeCollection::TomeCollection() : collectionFlags(0)
{
    growBy = 10;
    MemoryContext memoryContext(0x27);
    void* storage = MemoryManager::GetSingleton().Allocate(sizeof(Umbra::TomeCollection),
                                                          __alignof(Umbra::TomeCollection), true);
    collection = storage ? new (storage) Umbra::TomeCollection(nullptr) : nullptr;
    collection->init(nullptr);
}
}
}   // namespace f4m_1427ad260

// @f4 0x1427ad400
namespace f4m_1427ad400 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_1427ad400
{
    explicit ScopedMemoryContext_1427ad400(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1427ad400() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class ItemArray_1427ad400 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;          // 0x10
};

void FUN_1427b5400(ItemArray_1427ad400* array, uint32_t first, uint32_t count) throw();
void FUN_1427b1420(void* target, ItemArray_1427ad400* array) throw();

struct Owner_1427ad400
{
    char pad00[0x10];
    ItemArray_1427ad400 items;  // 0x10

    void FUN_1427ad400(void* target);
};

void Owner_1427ad400::FUN_1427ad400(void* target)
{
    ScopedMemoryContext_1427ad400 memoryContext(0x27);
    ItemArray_1427ad400* array = &items;
    if (array->data)
    {
        FUN_1427b5400(array, 0, array->base.size);
        array->Deallocate();
        array->base.size = 0;
    }
    FUN_1427b1420(target, array);
}
}   // namespace f4m_1427ad400

// @f4 0x1427ad500
namespace f4m_1427ad500 {
// src: PC_PDB_2019 0x1427ad500

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* initState);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10d00(BSTArrayBase* apBase);
void FUN_141b10fc0(BSTArrayBase* apBase);

extern const void* const DAT_142c496c8[];   // BSTArrayBase::IAllocatorFunctor vtable
extern const void* const DAT_142c49db8[];   // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable

static inline void HeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

class AutoMemContext {
public:
    AutoMemContext(uint32_t aeContext)
    {
        ePrevious = DAT_146a8c9c0;
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = ePrevious; }
    uint32_t ePrevious;
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    void* pScrapHeap;
    void* data;
    uint32_t capacity;
};

struct ScrapAllocatorFunctorBase {
    ScrapAllocatorFunctorBase(BSScrapArrayAllocator* apAllocator) : pVTable(DAT_142c49db8), allocator(apAllocator) {}

    operator BSTArrayBase::IAllocatorFunctor&() { return *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(this); }

    const void* pVTable;
    BSScrapArrayAllocator* allocator;
};

struct ScrapAllocatorFunctor : ScrapAllocatorFunctorBase {
    ScrapAllocatorFunctor(BSScrapArrayAllocator* apAllocator) : ScrapAllocatorFunctorBase(apAllocator) {}
    ~ScrapAllocatorFunctor() { pVTable = DAT_142c496c8; }
};

struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { FUN_141b10d00(this); }
    ~BSTArrayBasePart() { FUN_141b10fc0(this); }
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBasePart {
public:
    ~BSScrapArray()
    {
        if (this->data) {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
    }

    uint32_t Find(const T& aItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        uint32_t i = 0;
        if (i < size) {
            const T* pData = static_cast<const T*>(this->data);
            for (; i < size && uiIndex == (uint32_t)-1; ++i, ++pData) {
                if (*pData == aItem)
                    uiIndex = i;
            }
        }
        return uiIndex;
    }

    void push_back(T aItem)
    {
        uint32_t index = AddUninitialized(ScrapAllocatorFunctor(this), this->capacity, sizeof(T));
        if (index != (uint32_t)-1)
            new (&static_cast<T*>(this->data)[index]) T(aItem);
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apItem) { pItem[0] = apItem; }
        T& operator*() const { return *pItem[0]; }
        iterator& operator++()
        {
            ++pItem[0];
            return *this;
        }
        bool operator!=(const iterator& aRhs) const { return pItem[0] != aRhs.pItem[0]; }

        T* pItem[1];
    };

    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
};

namespace Umbra {
class Tome;
class TomeCollection {
public:
    int FUN_1428a35e0(const Tome** appTomes, int aiCount, void* apAllocator, const TomeCollection* apPrevious);
};
}

class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0) {
            apObject->~T();
            HeapFree(apObject);
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;
};

namespace BSPrecomputedVisibility {

class CellVisibilityData {
public:
    char pad00[8];
    const Umbra::Tome* pTome;
};

struct CellVisibilityDataRecord {
    CellVisibilityData* pData;
    uint64_t uiExtra;
};

class TomeCollection : public BSIntrusiveRefCounted {
public:
    ~TomeCollection();
    bool Build(BSTSmartPointer<TomeCollection, BSTSmartPointerIntrusiveRefCount> aspPreviousTomeCollection);

    Umbra::TomeCollection* pUmbraTomeCollection;
    BSTArray<CellVisibilityDataRecord, BSTArrayHeapAllocator> CellVisibilityDataA;
    uint32_t eBuildResult;
};

bool TomeCollection::Build(BSTSmartPointer<TomeCollection, BSTSmartPointerIntrusiveRefCount> aspPreviousTomeCollection)
{
    AutoMemContext context(0x27);
    BSScrapArray<const Umbra::Tome*> tomesA;
    for (CellVisibilityDataRecord& record : CellVisibilityDataA) {
        const Umbra::Tome* pTome = record.pData->pTome;
        if (tomesA.Find(pTome) == (uint32_t)-1)
            tomesA.push_back(pTome);
    }
    eBuildResult = pUmbraTomeCollection->FUN_1428a35e0((const Umbra::Tome**)tomesA.data, tomesA.size, 0,
                                                       aspPreviousTomeCollection.get() ? aspPreviousTomeCollection->pUmbraTomeCollection : 0);
    return eBuildResult == 0;
}

}
}   // namespace f4m_1427ad500

// @f4 0x1427ad730
namespace f4m_1427ad730 {
typedef void* HANDLE;
struct CRITICAL_SECTION { void* debugInfo; long lockCount; long recursionCount; void* owningThread; void* lockSemaphore; uint64_t spinCount; };
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) HANDLE __stdcall CreateEventA(void* attributes, int manualReset, int initialState, const char* name);

// Sets up the visibility system: registers itself, makes its lock and the two
// wake-up events, starts the visibility query and shadow query threads, and
// creates its work buffers and the two arrays of numbered job slots.

extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);

inline void* HeapAllocate(uint64_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)DAT_1438cc980)->Allocate(size, 0, false);
}

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    const char* data;
};

class QueryJob_FUN_1427b3990
{
public:
    QueryJob_FUN_1427b3990();
    ~QueryJob_FUN_1427b3990();
    static void* operator new[](size_t size) { return HeapAllocate(size); }

    uint64_t data[0x19210 / 8];
    uint32_t unk19210;
    uint32_t id;                 // +0x19214
    uint8_t  pad[8];
};

class ShadowPart_FUN_1428a8350
{
public:
    ShadowPart_FUN_1428a8350();
    uint8_t data[0x19000];
};

class ShadowList_FUN_1428a7b60
{
public:
    ShadowList_FUN_1428a7b60();
    uint8_t data[0x20];
};

class ShadowJob
{
public:
    ShadowJob() : unk19000(0), unk19028(0), unk19030(0), id(-1) {}
    ~ShadowJob();
    static void* operator new[](size_t size) { return HeapAllocate(size); }

    ShadowPart_FUN_1428a8350 part;
    uint64_t                 unk19000;
    ShadowList_FUN_1428a7b60 list;
    uint64_t                 unk19028;
    uint32_t                 unk19030;
    int32_t                  id;     // +0x19034
};

void  FUN_141b10fd0(void* alloc);
void  FUN_141b10d00(void* base);
class BSThread_FUN_141b50290
{
public:
    BSThread_FUN_141b50290(const BSFixedString& name, bool flag, uint32_t a, uint32_t b, uint32_t c, bool d, HANDLE* wake, bool e);
    static void* operator new(size_t size) { return HeapAllocate(size); }

    void* unk00;
};
void* FUN_1428a85f0(void* memory);
void* FUN_1428a7fc0(void* memory);
extern void* DAT_1458d0aa8;
extern "C" const char DAT_143083780[];
extern "C" const char DAT_143083790[];
extern char DAT_1438c4228[];

// Registers the one instance as soon as it is built.
class VisibilitySingleton
{
public:
    VisibilitySingleton() { DAT_1458d0aa8 = this; }
};

class CriticalSectionLock
{
public:
    CriticalSectionLock() { InitializeCriticalSection(&section); }

    CRITICAL_SECTION section;
};

struct UpdateLocks {
    BSSpinLock tome;
    uint32_t dynamicLock;
    UpdateLocks() { tome.owningThread = 0; tome.lockCount = 0; tome; dynamicLock = 0; }  // the lock is read back once after it is cleared
};

// A wake-up event and the thread that waits on it.
class ThreadSlot
{
public:
    ThreadSlot() : wake(CreateEventA(0, 0, 0, 0)) {}

    HANDLE                  wake;
    BSThread_FUN_141b50290* thread;
};

class HeapArray
{
public:
    HeapArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

namespace BSPrecomputedVisibility {

class MultiCellVisibilityData : public VisibilitySingleton
{
public:
    MultiCellVisibilityData();

    uint64_t            unk00;
    CriticalSectionLock lock;           // 08
    UpdateLocks         updateLocks;       // 30
    ThreadSlot          query;          // 40
    ThreadSlot          shadow;         // 50
    uint64_t            unk60;
    uint32_t            unk68;
    HeapArray           array70;        // 70
    uint64_t            unk88;
    uint32_t            unk90;
    uint32_t            unk94;
    uint32_t            unk98;
    uint32_t            unk9c;
    void*               unka0;
    uint64_t            unka8;
    uint64_t            unkb0;
    HeapArray           arrayb8;        // b8
    uint64_t            unkd0;
    uint64_t            unkd8;
    uint64_t            unke0;
    uint64_t            unke8;
    void*               bufferA;        // f0
    void*               bufferB;        // f8
    uint32_t            unk100;
    bool                unk104;
    bool                unk105;
    QueryJob_FUN_1427b3990* queryJobs;  // 108
    ShadowJob*          shadowJobs;     // 110
    void*               bufferC;        // 118
};

}  // namespace BSPrecomputedVisibility

// src: PC_PDB_2019 0x1427ad730
BSPrecomputedVisibility::MultiCellVisibilityData::MultiCellVisibilityData()
    : unk60(0), unk68(0), unk94(0), unk98(0), unk9c(0), unka0(DAT_1438c4228), unkb0(0),
      unkd0(0), unkd8(0), unke0(0), unke8(0), unk100(0), unk104(false), unk105(false)
{
    query.thread = new BSThread_FUN_141b50290(BSFixedString(DAT_143083780), true, 4, 1, 0, false, &query.wake, false);
    {
        shadow.thread = new BSThread_FUN_141b50290(BSFixedString(DAT_143083790), false, 5, 5, 0, false, &shadow.wake, false);
    }

    void* memory = HeapAllocate(0xd000);
    bufferA = memory ? FUN_1428a85f0(memory) : 0;
    memory = HeapAllocate(0xd000);
    bufferB = memory ? FUN_1428a85f0(memory) : 0;

    queryJobs = new QueryJob_FUN_1427b3990[4];
    queryJobs[0].id = 0;
    queryJobs[1].id = 1;
    queryJobs[2].id = 2;
    queryJobs[3].id = 3;

    memory = HeapAllocate(0x10800);
    bufferC = memory ? FUN_1428a7fc0(memory) : 0;

    shadowJobs = new ShadowJob[5];
    shadowJobs[0].id = 0;
    shadowJobs[1].id = 1;
    shadowJobs[2].id = 2;
    shadowJobs[3].id = 3;
    shadowJobs[4].id = 4;
}
}   // namespace f4m_1427ad730
