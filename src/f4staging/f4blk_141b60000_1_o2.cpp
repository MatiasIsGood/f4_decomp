// src/f4staging/f4blk_141b60000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include <memory>

// @f4 0x141b61050
namespace f4m_141b61050 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
    unsigned int uiCount;
    SpinWait() : uiCount(0) {}
    void Wait() {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    volatile long lLock;
    void Lock();
    void Acquire() {
        SpinWait kSpin;
        while (_InterlockedCompareExchange(&lLock, 1, 0) != 0)
            kSpin.Wait();
        _mm_mfence();
    }
    bool TryLock() {
        bool bLocked = _InterlockedCompareExchange(&lLock, 1, 0) == 0;
        if (bLocked)
            _mm_mfence();
        return bLocked;
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

struct BSNonReentrantAutoLock {
    BSNonReentrantSpinLock *pLock;
    BSNonReentrantAutoLock(BSNonReentrantSpinLock &arLock) : pLock(&arLock) { pLock->Acquire(); }
    ~BSNonReentrantAutoLock() {
        if (pLock)
            pLock->Unlock();
    }
};

namespace BSJobs {
class JobList {
public:
    void Submit(JobList *apWaitForJobList, bool abSingleThreaded);
};
}

class BSTaskJobber {
public:
    class Task {
    public:
        virtual ~Task();
        Task *pNext;
    };

    void *pVTable;
    BSJobs::JobList *pJobListA[2];
    Task **pJobListAddingHeads;
    Task ***ppJobListAddingTails;
    Task *pYieldingTaskHead;
    Task **ppYieldingTaskTail;
    unsigned int uiMaxJobs;
    unsigned int uiWhichJoblistAdding;
    unsigned int uiAddedCount[2];
    BSNonReentrantSpinLock kListProtect;
    BSNonReentrantSpinLock kAddProtect;
    bool bSharedSlots;

    void Flush();

private:
    bool GetJobListAvailable();
    bool AddTaskJob(Task *apTask);
    void SubmitJobList() {
        if (uiAddedCount[uiWhichJoblistAdding]) {
            pJobListA[uiWhichJoblistAdding]->Submit(0, false);
            uiWhichJoblistAdding ^= 1;
            uiAddedCount[uiWhichJoblistAdding] = 0;
        }
    }
};

// src: PC_PDB_2019 0x141b61050
void BSTaskJobber::Flush()
{
    if (!kAddProtect.TryLock())
        return;
    if (GetJobListAvailable()) {
        kListProtect.Lock();
        Task *pTask = pYieldingTaskHead;
        Task **ppOldTail = ppYieldingTaskTail;
        ppYieldingTaskTail = &pYieldingTaskHead;
        pYieldingTaskHead = 0;
        kListProtect.Unlock();
        if (pTask) {
            Task *pNext = pTask->pNext;
            bool bAdded;
            for (;;) {
                bAdded = AddTaskJob(pTask);
                if (!bAdded) {
                    SubmitJobList();
                    if (!GetJobListAvailable())
                        break;
                    bAdded = AddTaskJob(pTask);
                }
                if (bAdded != true)
                    break;
                if (!pNext)
                    break;
                pTask = pNext;
                pNext = pNext->pNext;
            }
            if (!bAdded) {
                BSNonReentrantAutoLock kLock(kListProtect);
                *ppYieldingTaskTail = pTask;
                ppYieldingTaskTail = ppOldTail;
            }
            SubmitJobList();
        }
    }
    kAddProtect.Unlock();
}
}   // namespace f4m_141b61050

// @f4 0x141b611e0
namespace f4m_141b611e0 {
bool FUN_141b50580(void* object);
void FUN_141b50520(void* object);

struct State_141b611e0
{
    uint64_t unk00;                  
    void* unk08;                     
    void* unk10;                     
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t* unk30;                 
    uint32_t unk38;                  
    uint32_t unk3c;                  
    uint32_t unk40;                  
    uint32_t unk44;                  
    uint32_t lock2;                  
    uint32_t lock1;                  
};

static inline void Lock_141b611e0(uint32_t* lock, uint32_t one, uint32_t zero)
{
    uint32_t spin = zero;
    while (_InterlockedCompareExchange((long*)lock, (long)one, (long)zero) != (long)zero) {
        if (spin < 10000) {
            ++spin;
            Sleep(0);
        } else {
            Sleep(one);
        }
    }
    _mm_mfence();
}

static inline void Unlock_141b611e0(uint32_t* lock, uint32_t zero)
{
    if (lock != 0) {
        _mm_mfence();
        _InterlockedExchange((long*)lock, (long)zero);
    }
}

void FUN_141b611e0(State_141b611e0* self)
{
    uint32_t* firstLock = &self->lock1;
    Lock_141b611e0(firstLock, 1, 0);

    if (FUN_141b50580(self->unk08))
        FUN_141b50520(self->unk08);

    if (FUN_141b50580(self->unk10))
        FUN_141b50520(self->unk10);

    self->unk3c = 0;
    self->unk40 = 0;
    self->unk44 = 0;

    uint32_t* secondLock = &self->lock2;
    Lock_141b611e0(secondLock, 1, 0);

    self->unk30 = &self->unk28;
    self->unk28 = 0;

    Unlock_141b611e0(secondLock, 0);
    Unlock_141b611e0(firstLock, 0);
}
}   // namespace f4m_141b611e0

// @f4 0x141b612f0
namespace f4m_141b612f0 {
struct Node_141b612f0 {
    void* vtable;
    Node_141b612f0* next;
};

extern "C" void FUN_141b612f0(Node_141b612f0* self)
{
    Node_141b612f0* node = self;
    do {
        Node_141b612f0* next = node->next;
        void** vtable = reinterpret_cast<void**>(node->vtable);
        node->next = nullptr;
        reinterpret_cast<void(*)(Node_141b612f0*)>(vtable[1])(node);
        node = next;
    } while (node != nullptr);
}
}   // namespace f4m_141b612f0

// @f4 0x141b61340
namespace f4m_141b61340 {
namespace BSJobs {
class JobList {
public:
    void Submit(JobList* apDependentList, bool abWait);
};
}

class BSTaskJobber {
public:
    class Task;

    uint8_t pad00[0x08];
    BSJobs::JobList* jobLists[2];
    uint8_t pad18[0x24];
    uint32_t activeListIndex;
    uint32_t listCounts[2];

private:
    bool AddTaskJob(Task* apTask);
    bool GetJobListAvailable();

    friend bool FUN_141b61340(const struct TaskJobberLambda* self, Task* apTask);
};

struct TaskJobberLambda {
    BSTaskJobber* jobber;
};

// src: PC_PDB_2019 0x141b61340
bool FUN_141b61340(const TaskJobberLambda* self, BSTaskJobber::Task* apTask) {
    bool added = self->jobber->AddTaskJob(apTask);
    if (!added) {
        BSTaskJobber* jobber = self->jobber;
        uint32_t idx = jobber->activeListIndex;
        if (jobber->listCounts[idx] != 0) {
            jobber->jobLists[idx]->Submit(0, false);
            jobber->activeListIndex ^= 1;
            jobber->listCounts[jobber->activeListIndex] = 0;
        }
        if (self->jobber->GetJobListAvailable()) {
            return self->jobber->AddTaskJob(apTask);
        }
    }
    return added;
}
}   // namespace f4m_141b61340

// @f4 0x141b613e0
namespace f4m_141b613e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e10478[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

Object* FUN_141b613e0(Object* apArg1, int apArg2)
{
    void* value = apArg1->m18;
    apArg1->m0 = DAT_142e10478;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, value, 0);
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
}   // namespace f4m_141b613e0

// @f4 0x141b61480
namespace f4m_141b61480 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVTask@BSTaskJobber@@)
class BSTaskJobber {
public:
    class Task {
    public:
        virtual ~Task() {}
    };
};

// src: RTTI (slot 0 of BSTaskJobber::Task's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTaskJobber::Task* object, unsigned int flags)
{
    object->BSTaskJobber::Task::~Task();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b61480

// @f4 0x141b614d0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_141b614d0 {
#define _VARIADIC_MAX 10

// src: PC_PDB_2019 0x141b614d0
//
// BSTaskJobber::AddTaskJob queues a task on the current job list and threads it into the
// shared add-list; once the list has reached its job limit the task joins the hash bucket
// chain of the shared list instead, and the jobber refuses the task when it does not share
// its slots.

namespace BSJobs
{
class JobList;
}

void FUN_141b503d0(BSJobs::JobList* apList, void (*apCallback)(void*), void* apData, const char* apName);

struct BSNonReentrantSpinLock
{
	volatile long iLock;
};

class BSTaskJobber
{
public:
	class Task
	{
	public:
		virtual void Unk00();

		Task* pNext;          // 0x08
		BSTaskJobber* pOwner; // 0x10
	};

	virtual void Unk01();

private:
	BSJobs::JobList* pJobListA[2];       // 0x08
	Task** pJobListAddingHeads;          // 0x18
	Task*** ppJobListAddingTails;        // 0x20
	Task* pYieldingTaskHead;             // 0x28
	Task** ppYieldingTaskTail;           // 0x30
	unsigned int uiMaxJobs;              // 0x38
	unsigned int uiWhichJoblistAdding;   // 0x3c
	unsigned int uiAddedCount[2];        // 0x40
	BSNonReentrantSpinLock kListProtect; // 0x48
	BSNonReentrantSpinLock kAddProtect;  // 0x4c
	bool bSharedSlots;                   // 0x50

	static void JobFn(void* apData);

	bool AddTaskJob(Task* apTask);
};

bool BSTaskJobber::AddTaskJob(Task* apTask)
{
	unsigned int uiJobList = uiWhichJoblistAdding;
	unsigned int uiAdded = uiAddedCount[uiJobList];
	if (uiAdded < uiMaxJobs)
	{
		FUN_141b503d0(pJobListA[uiJobList], JobFn, apTask, 0);
		uiAddedCount[uiWhichJoblistAdding] = uiAdded + 1;
		apTask->pOwner = this;
		apTask->pNext = 0;
		if (bSharedSlots)
		{
			pJobListAddingHeads[uiAdded] = apTask;
			ppJobListAddingTails[uiAdded] = &apTask->pNext;
		}
		return true;
	}

	if (bSharedSlots)
	{
		unsigned int uiBucket = (uiMaxJobs - 1) & uiAdded;
		Task** ppTail = ppJobListAddingTails[uiBucket];
		*ppTail = apTask;
		ppJobListAddingTails[uiBucket] = &apTask->pNext;
		uiAddedCount[uiWhichJoblistAdding] = uiAdded + 1;
		apTask->pNext = 0;
		apTask->pOwner = this;
		return true;
	}
	return false;
}
}   // namespace f4m_141b614d0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x141b615c0
namespace f4m_141b615c0 {
extern "C" bool FUN_141b50580(void* ptr);
extern "C" bool FUN_141b50540(void* ptr);

struct Cls_141b615c0 {
    void* pad0;
    void* slots[2];
    uint8_t unk18[0x24];
    uint32_t unk3c;
    uint32_t unk40[2];
};

extern "C" bool FUN_141b615c0(Cls_141b615c0* self)
{
    uint32_t edi = self->unk3c;
    Cls_141b615c0* rbx = self;
    void** rsi = &self->pad0 + edi;
    if (FUN_141b50580(self->slots[edi])) {
        if (!FUN_141b50540(rsi[1])) {
            edi ^= 1;
            if (FUN_141b50580(rbx->slots[edi])) {
                if (!FUN_141b50540(rbx->slots[edi])) {
                    return false;
                }
            }
            rbx->unk40[edi] = 0;
            rbx->unk3c = edi;
        }
    }
    return true;
}
}   // namespace f4m_141b615c0

// @f4 0x141b61690
namespace f4m_141b61690 {
uint64_t FUN_141b50500(uint64_t, uint32_t, uint32_t);

void FUN_141b61690(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x3c);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + (static_cast<uint64_t>(value1) * 4) + 0x40);
    if (value2 == 0) {
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + (static_cast<uint64_t>(value1) * 8) + 0x8);
    FUN_141b50500(value3, 0, 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x3c) ^ 1);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0x3c);
    *reinterpret_cast<uint32_t*>(arg1 + (static_cast<uint64_t>(value6) * 4) + 0x40) = 0;
    return;
}
}   // namespace f4m_141b61690

// @f4 0x141b616d0
namespace f4m_141b616d0 {
void FUN_141b41d70(void* object, void* source);

struct Pair_141b616d0 {
    char first[8];   // 00
    char second[8];  // 08
};

// src: reasoned; copies the source into both halves (FUN_141b41d70) and returns the pair. Name unknown.
Pair_141b616d0* FUN_141b616d0(Pair_141b616d0* pair, void* source)
{
    FUN_141b41d70(pair, source);
    FUN_141b41d70(pair->second, source);
    return pair;
}
}   // namespace f4m_141b616d0

// @f4 0x141b61710
namespace f4m_141b61710 {
class NiObject {
public:
    void* vtable;
    uint64_t refCount;
};

void FUN_141b41d70(NiObject* object1, NiObject* object2);

NiObject* FUN_141b61710(NiObject* object1, NiObject* object2, NiObject* object3)
{
    FUN_141b41d70(object1, object2);
    FUN_141b41d70(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8), object3);
    return object1;
}
}   // namespace f4m_141b61710

// @f4 0x141b61750
namespace f4m_141b61750 {
// src: PC_PDB_2019 0x141b61750
namespace BTar {
struct SourceFile {
    uint64_t first;
    uint64_t second;
};
struct FileArray : BSTArrayHeapAllocator, BSTArrayBase {
};
}  // namespace BTar

uint64_t FUN_141b61dd0(const BTar::SourceFile* file);

namespace BTar {

unsigned __int64 CalculateSize(const FileArray& aFiles) {
    unsigned __int64 total = 8;
    const SourceFile* end = nullptr;
    const SourceFile* begin = nullptr;
    if (aFiles.size != 0) {
        begin = static_cast<const SourceFile*>(aFiles.data);
        end = begin + aFiles.size;
    }
    for (const SourceFile* p = begin; p != end; ++p) {
        total += FUN_141b61dd0(p);
    }
    return total;
}

}  // namespace BTar
}   // namespace f4m_141b61750

// @f4 0x141b617b0
namespace f4m_141b617b0 {
namespace BSStorageDefs {
    enum ErrorCode { NONE, FAILED, NOTSUPPORTED };
    enum SeekMode { BEGIN, CUR, END };

    class StreamBuffer {
    public:
        uint64_t Capacity;
        MemoryManager::AutoScrapBuffer Buffer;
        unsigned char* pHead;
    };
}

struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;
};

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const = 0;
    virtual uint64_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode mode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(uint64_t size, unsigned char* data) const = 0;
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const unsigned char* data) = 0;

    template <class T>
    BSStorageDefs::ErrorCode Write(T value)
    {
        if (UseStreamBuffer && upStreamBuffer) {
            BSStorageDefs::ErrorCode error = PrepareStreamBuffer(sizeof(T));
            if (error != BSStorageDefs::NONE)
                return error;
            BSStorageDefs::StreamBuffer* buffer = upStreamBuffer.get();
            memcpy(buffer->pHead, &value, sizeof(T));
            buffer->pHead += sizeof(T);
            return BSStorageDefs::NONE;
        }
        return Write(sizeof(T), reinterpret_cast<const unsigned char*>(&value));
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const { return !size ? nullptr : static_cast<const T*>(this->data); }
    const T* end() const { return !size ? nullptr : static_cast<const T*>(this->data) + size; }
};

namespace BTar {
    enum Result { SUCCESS, BAD_HEADER, NO_FILES, CANT_READ, CANT_CREATE_DEST_DIR, CANT_CREATE_FILE, FILE_WRITE_FAIL };
    class SourceFile {
    public:
        BSFixedString FileOnDisk;
        BSFixedString TarName;
    };
}

BTar::Result FUN_141b61e90(BSStorage& destination, const BTar::SourceFile& file);

namespace BTar {
    // src: PC_PDB_2019 0x141b617b0
    Result Create(BSStorage& arDestination, const BSTArray<SourceFile, BSTArrayHeapAllocator>& aFiles)
    {
        Result result = aFiles.size > UINT16_MAX ? BAD_HEADER : SUCCESS;
        if (result == SUCCESS && arDestination.Write<uint32_t>(0x52415442))
            result = FILE_WRITE_FAIL;
        if (result == SUCCESS && arDestination.Write<uint16_t>(1))
            result = FILE_WRITE_FAIL;
        if (result == SUCCESS && arDestination.Write<uint16_t>(static_cast<uint16_t>(aFiles.size)))
            result = FILE_WRITE_FAIL;
        if (result == SUCCESS) {
            for (const SourceFile& file : aFiles) {
                result = FUN_141b61e90(arDestination, file);
                if (result != SUCCESS)
                    break;
            }
        }
        return result;
    }
}
}   // namespace f4m_141b617b0

// @f4 0x141b61e90
namespace f4m_141b61e90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

struct BSFixedString_141b61e90
{
    uint64_t data;
};

struct BTar_SourceFile_141b61e90
{
    BSFixedString_141b61e90 FileOnDisk;
    BSFixedString_141b61e90 TarName;
};

struct BSSystemFileStorage_141b61e90
{
    uint64_t pad00[8];
};

struct BSStorageDefs_StreamBuffer_141b61e90
{
    uint64_t pad00[2];
    uint64_t* writePos;
};

typedef uint32_t (*BSStorageWriteFn_141b61e90)(void*, uint64_t, const void*);

struct BSStorage_141b61e90
{
    BSStorageWriteFn_141b61e90* vtable;
    uint64_t pad08;
    BSStorageDefs_StreamBuffer_141b61e90* upStreamBuffer;
    bool UseStreamBuffer;
    uint8_t pad19[7];
};

const char* FUN_141b41fe0(const BSFixedString_141b61e90* str);
uint32_t FUN_140479de0(BSStorage_141b61e90* storage, const char* text, bool flush);
uint32_t FUN_140466520(BSStorage_141b61e90* storage, uint64_t size);
void FUN_141b62a60(BSSystemFileStorage_141b61e90* file, const char* path, uint32_t flags, uint32_t mode);
bool FUN_141b62b10(const BSSystemFileStorage_141b61e90* file);
uint64_t FUN_141b62b30(const BSSystemFileStorage_141b61e90* file);
uint32_t FUN_141b62c80(BSSystemFileStorage_141b61e90* file, uint64_t size, const void* buffer);
void FUN_141b62ae0(BSSystemFileStorage_141b61e90* file);
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* buffer, bool aligned);

namespace
{
// src: PC_PDB_2019 0x141b61e90
uint32_t WriteFile(BSStorage_141b61e90& aBTarFile, const BTar_SourceFile_141b61e90& aFile)
{
    BSSystemFileStorage_141b61e90 fileToTar;
    uint64_t fileSize;
    uint32_t error;
    struct { uint8_t* p; } buffer;
    uint64_t chunk;

    FUN_141b62a60(&fileToTar, FUN_141b41fe0(&aFile.FileOnDisk), 0, 0);
    fileSize = FUN_141b62b10(&fileToTar) ? FUN_141b62b30(&fileToTar) : 0;
    error = FUN_140479de0(&aBTarFile, FUN_141b41fe0(&aFile.TarName), true) != 0 ? 6 : 0;

    if (error == 0)
    {
        uint64_t value = fileSize;
        uint32_t status;
        if (aBTarFile.UseStreamBuffer != false && aBTarFile.upStreamBuffer != 0)
        {
            status = FUN_140466520(&aBTarFile, 8);
            if (status == 0)
            {
                BSStorageDefs_StreamBuffer_141b61e90* streamBuffer = aBTarFile.upStreamBuffer;
                *streamBuffer->writePos = value;
                streamBuffer->writePos += 1;
            }
        }
        else
        {
            status = aBTarFile.vtable[5](&aBTarFile, 8, &value);
        }
        if (status != 0)
            error = 6;
    }

    if (fileSize != 0 && error == 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        buffer.p = (uint8_t*)FUN_141b0efd0(DAT_1438cc980, 0xa00000, 0, false);
        while (fileSize != 0 && error == 0)
        {
            chunk = 0xa00000;
            if (fileSize < chunk)
                chunk = fileSize;
            error = FUN_141b62c80(&fileToTar, chunk, buffer.p) != 0 ? 3 : 0;
            if (error == 0)
            {
                if (aBTarFile.vtable[5](&aBTarFile, chunk, buffer.p) != 0)
                    error = 6;
            }
            fileSize -= chunk;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, buffer.p, false);
    }

    FUN_141b62ae0(&fileToTar);
    return error;
}
}
}   // namespace f4m_141b61e90
