// src/f4staging/f4blk_140080000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include "TESForm.h"

// @f4 0x140089110
namespace f4m_140089110 {
class Actor;

template <int Bits, int Shift>
class BSUntypedPointerHandle
{
public:
	uint32_t iBits;	// 00
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
};

// src: F4SE
class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();

	volatile int32_t threadID;	// 00
	volatile int32_t lockValue;	// 04
};

// Takes the read lock and keeps its address for the matching unlock.  src: reasoned
struct ReadLockScope
{
	explicit ReadLockScope(BSReadWriteLock* pLock_) : pLock(pLock_) { pLock->LockForRead(); }

	BSReadWriteLock* pLock;
};

class BSIntrusiveRefCounted
{
public:
	uint32_t refCount;	// 00
	uint32_t pad04;		// 04
};

// One entry of an extra data block's handle array: 8 bytes, the handle in the low half.
struct ExtraFollowerHandle
{
	uint32_t iBits;	// 00
	uint32_t pad04;	// 04
};

class BSExtraData
{
public:
	char pad00[0x18];
};

// The extra data block that holds the follower handles of an extra data list.
class ExtraFollower : public BSExtraData
{
public:
	ExtraFollowerHandle* pHandles;	// 18
	uint32_t uiCapacity;		// 20
	uint32_t pad24;			// 24
	uint32_t uiCount;		// 28
};

class ExtraDataList : public BSIntrusiveRefCounted
{
public:
	char pad08[0x18];			// the extra data chain
	mutable BSReadWriteLock ExtraRWLock;	// 20

	BSExtraData* GetExtraData(uint8_t ucType) const;
	bool HasFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > const& ahActor) const;
};

// src: PC_PDB_2019 0x140089110
bool ExtraDataList::HasFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > const& ahActor) const
{
	bool bHasFollower;

	ReadLockScope scope(&ExtraRWLock);

	ExtraFollower* pFollowers = static_cast<ExtraFollower*>(GetExtraData(0x1D));
	if (pFollowers != nullptr)
	{
		uint32_t uiCount = pFollowers->uiCount;
		uint32_t uiIndex = (uint32_t)-1;
		for (uint32_t i = 0; i < uiCount; ++i)
		{
			if (uiIndex != (uint32_t)-1)
				break;
			if (pFollowers->pHandles[i].iBits == ahActor.iBits)
				uiIndex = i;
		}
		if (uiIndex != (uint32_t)-1)
			bHasFollower = true;
		else
			bHasFollower = false;
	}
	else
	{
		bHasFollower = false;
	}

	if (scope.pLock != nullptr)
		scope.pLock->UnlockRead();

	return bHasFollower;
}
}   // namespace f4m_140089110

// @f4 0x1400891b0
namespace f4m_1400891b0 {
class ExtraDataList;
class BSExtraData;

BSExtraData* FUN_1400436a0(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kFollower and the locked ExtraDataList lookup.
BSExtraData* GetFollowerExtraData(const ExtraDataList* list)
{
    const unsigned char followerType = 0x1d;
    return FUN_1400436a0(list, followerType);
}
}   // namespace f4m_1400891b0

// @f4 0x1400891c0
namespace f4m_1400891c0 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kFollower type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveFollowerExtraData(ExtraDataList* list)
{
    const unsigned char followerType = 0x1d;
    return FUN_140043ea0(list, followerType);
}
}   // namespace f4m_1400891c0

// @f4 0x1400891d0
namespace f4m_1400891d0 {
// src: PC_PDB_2019 0x1400891d0

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class BSIntrusiveRefCounted {
public:
    uint32_t refCount;
};

struct BSReadWriteLock {
    void LockForWrite() throw();
    void UnlockWrite() throw();
    uint32_t threadID;
    uint32_t lockCount;
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

struct BSExtraData {
    virtual ~BSExtraData() throw();
    BSExtraData* next;    // +0x08
    uint16_t flags;       // +0x10
    uint8_t type;         // +0x12
    uint8_t pad13[5];     // +0x13
};

class BaseExtraList {
public:
    BSExtraData* UnlinkExtra(uint8_t aeType) throw();
    BSExtraData* pData;   // +0x08
    char pad[0x10];       // +0x10
};

template <unsigned BITS, unsigned SHIFT>
class BSUntypedPointerHandle {
public:
    uint32_t value;
    BSUntypedPointerHandle() throw() : value(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) throw() : value(o.value) {}
};

template <class T, class H>
class BSPointerHandle {
public:
    H handle;
    BSPointerHandle() throw() {}
    BSPointerHandle(const BSPointerHandle& o) throw() : handle(o.handle) {}
};

class Actor;

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BSExtraData* GetByType(uint8_t aeType) throw();
    void RemoveFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) throw();

    BaseExtraList ExtraData;      // +0x08
    BSReadWriteLock ExtraRWLock;  // +0x20
};

struct AutoAllocContext {
    uint32_t prev;
    explicit AutoAllocContext(uint32_t ctx) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~AutoAllocContext() { DAT_146a8c9c0 = prev; }
};

void ExtraDataList::RemoveFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) throw()
{
    AutoAllocContext ctx(0x5e);
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> guard(ExtraRWLock);

    BSExtraData* extra = GetByType(0x1d);
    if (extra) {
        uint32_t found = 0xffffffff;
        uint32_t i = 0;
        uint32_t count = *(uint32_t*)((char*)extra + 0x28);
        if (count != 0) do {
            if (found != 0xffffffff) break;
            if (*(uint32_t*)(*(char**)((char*)extra + 0x18) + (size_t)i * 8) == ahActor.handle.value) found = i;
            ++i;
        } while (i < count);
        if (found != 0xffffffff) {
            uint32_t remaining = count - found - 1;
            uint32_t toMove = remaining < 1 ? remaining : 1;
            BSTArrayBase* array = (BSTArrayBase*)((char*)extra + 0x28);
            array->MoveItems(*(void**)((char*)extra + 0x18), found, count - toMove, toMove, 8);
            --*(uint32_t*)((char*)extra + 0x28);
        }
    }
}
}   // namespace f4m_1400891d0

// @f4 0x1400892e0
namespace f4m_1400892e0 {
class ExtraDataList;
class BSExtraData;

BSExtraData* FUN_1400436a0(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kTextDisplayData and the locked ExtraDataList lookup.
BSExtraData* GetTextDisplayDataExtraData(const ExtraDataList* list)
{
    const unsigned char textDisplayDataType = 0x99;
    return FUN_1400436a0(list, textDisplayDataType);
}
}   // namespace f4m_1400892e0

// @f4 0x1400892f0
namespace f4m_1400892f0 {
class ExtraDataList;
class BSExtraData;

BSExtraData* FUN_1400b6a30(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kTextDisplayData and the list unlink operation.
BSExtraData* DetachTextDisplayData(ExtraDataList* list)
{
    const unsigned char textDisplayDataType = 0x99;
    return FUN_1400b6a30(list, textDisplayDataType);
}
}   // namespace f4m_1400892f0

// @f4 0x140089300
namespace f4m_140089300 {
// src: PC_PDB_2019 0x140089300
// ExtraDataList::SetTextData

extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;
extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern unsigned int DAT_1458d0688;
    extern char DAT_142c4bb83[];
    void DAT_142b543f0();
    int atexit(void (*fn)());
    void FUN_141b0f450(char* buffer, unsigned int* fence);
    void* FUN_141b0efd0(void* self, size_t size, unsigned int align, bool debug);
    void* FUN_1400436a0(void* self, unsigned char type);
    void* FUN_140042fa0(void* self, void* extra);
    void* FUN_1400aa190(void* mem, void* msg, void* quest, unsigned int inst);
}

class BSFixedStringCS {
public:
    BSFixedStringCS(const char* text) throw();
    BSFixedStringCS& operator=(const BSFixedStringCS& other) throw();
    char data[8];
};
extern "C" BSFixedStringCS DAT_1458d0680;

class TESQuest;
class BGSMessage;

struct BSIntrusiveRefCounted { unsigned int refCount; };
struct BaseExtraList { void* pData; char pad[0x10]; };
struct BSReadWriteLock { char data[0x18]; };

struct ExtraTextDisplayData {
    void* vtable;
    char pad[0x10];
    BSFixedStringCS name;   // +0x18
    void* message;          // +0x20
    void* quest;            // +0x28
    unsigned int instance;  // +0x30
};

struct ExtraDataList {
    BSIntrusiveRefCounted refCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
    void SetTextData(BGSMessage* apDisplayNameText, TESQuest* apOwnerQuest, unsigned int auiOwnerInstance) throw();
};

struct AutoAllocContext {
    unsigned int prev;
    AutoAllocContext() { prev = DAT_146a8c9c0; DAT_146a8c9c0 = 0x5e; }
    ~AutoAllocContext() { DAT_146a8c9c0 = prev; }
};

void ExtraDataList::SetTextData(BGSMessage* apDisplayNameText, TESQuest* apOwnerQuest, unsigned int auiOwnerInstance) throw()
{
    AutoAllocContext ctx;

    void* existing = FUN_1400436a0(this, 0x99);
    if (!existing) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        void* mem = FUN_141b0efd0(DAT_1438cc980, 0x48, 0, false);
        void* data = mem ? FUN_1400aa190(mem, apDisplayNameText, apOwnerQuest, auiOwnerInstance) : mem;
        FUN_140042fa0(this, data);
    } else {
        if (!(DAT_1458d0688 & 1)) {
            DAT_1458d0688 |= 1;
            DAT_1458d0680.BSFixedStringCS::BSFixedStringCS(DAT_142c4bb83);
            atexit(DAT_142b543f0);
        }
        ExtraTextDisplayData* p = (ExtraTextDisplayData*)existing;
        p->name = DAT_1458d0680;
        p->message = apDisplayNameText;
        p->quest = apOwnerQuest;
        p->instance = auiOwnerInstance;
    }
}
}   // namespace f4m_140089300

// @f4 0x140089440
namespace f4m_140089440 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

struct BSExtraData
{
    char pad00[0x10];
    uint16_t flags;         // 0x10
    char pad12[0x06];
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

class ExtraTextDisplayData : public BSExtraData
{
public:
    ExtraTextDisplayData() throw();
};

void InitializeTextIfEmpty(void* extra, const char* text) throw();
void FUN_140042fa0(ExtraDataList* list, BSExtraData* extra) throw();

void FUN_140089440(ExtraDataList* list, const char* text)
{
    if (text && *text)
    {
        BSExtraData* extra = list->GetByType(0x99);
        if (!extra)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x48, 0, false);
            extra = memory ? new (memory) ExtraTextDisplayData() : 0;
            FUN_140042fa0(list, extra);
        }
        InitializeTextIfEmpty(extra, text);
        extra->flags |= 1;
    }
}
}   // namespace f4m_140089440

// @f4 0x140089600
namespace f4m_140089600 {
extern void* FUN_1400436a0(void*, uint8_t);

uint32_t FUN_140089600(void* self)
{
    void* p = FUN_1400436a0(self, 0xc9);
    uint32_t result = 0xffffffff;
    if (p)
        result = *(uint32_t*)((char*)p + 0x18);
    return result;
}
}   // namespace f4m_140089600

// @f4 0x140089630
namespace f4m_140089630 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

struct BSExtraData
{
    BSExtraData() throw() : next(0), pad10(0) {}
    virtual void v0();
    BSExtraData* next;
    uint16_t pad10;
    uint8_t type;
};

class ExtraModRank : public BSExtraData
{
public:
    ExtraModRank() throw() : rank(0) { type = 0xc9; }
    virtual void v0();
    uint32_t rank;              // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    void FUN_140042fa0(BSExtraData* node) throw();
    void FUN_140043ea0(uint8_t type) throw();

    void FUN_140089630(uint32_t value) throw();
};

void ExtraDataList::FUN_140089630(uint32_t value) throw()
{
    if (value == 0xffffffff)
    {
        FUN_140043ea0(0xc9);
        return;
    }
    ExtraModRank* extra = (ExtraModRank*)GetByType(0xc9);
    if (!extra)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
        extra = memory ? new (memory) ExtraModRank() : 0;
        FUN_140042fa0(extra);
    }
    extra->rank = value;
}
}   // namespace f4m_140089630

// @f4 0x1400896f0
namespace f4m_1400896f0 {
class BGSMessage;

// src: reasoned names for the extra-data kind and its allocation context
enum : unsigned char
{
    kActivateText = 0xC4
};

enum : unsigned int
{
    kExtraDataAllocationContext = 0x5E,
    kMemoryManagerInitialized = 2
};

// src: PC_PDB_2019 0x141b0efd0, 0x141b0f450
class MemoryManager
{
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned) throw();

    static MemoryManager& GetSingleton() throw()
    {
        if (DAT_1438cce00 != kMemoryManagerInitialized)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence) throw();

private:
    static char DAT_1438cc980[];
    static unsigned int DAT_1438cce00;
};

// src: RTTI for BSExtraData and ExtraActivateText, reasoned field names
class BSExtraData
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    static void operator delete(void* storage);
    explicit BSExtraData(unsigned char type) throw() : next(nullptr), flags(0), type(type) {}
    virtual ~BSExtraData();

private:
    BSExtraData* next;
    unsigned short flags;
    unsigned char type;
};

class ExtraActivateText : public BSExtraData
{
public:
    ExtraActivateText() throw() : BSExtraData(kActivateText), text(nullptr) {}
    ~ExtraActivateText() override;

    BGSMessage* text;
};

// src: PC_PDB_2019 0x1400436a0, 0x140042fa0, 0x140043ea0
class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char type) const throw();
    BSExtraData* AddExtra(BSExtraData* extra) throw();
    bool RemoveExtra(unsigned char type) throw();
    void SetActivateText(BGSMessage* apText);
};

// src: reasoned name for the active thread-local allocation context
extern __declspec(thread) unsigned int DAT_146a8c9c0;

// src: PC_PDB_2019 0x1400078e0
class AutoMemContext
{
public:
    explicit AutoMemContext(unsigned int context) throw() : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext() throw() { DAT_146a8c9c0 = previous; }

private:
    unsigned int previous;
};

// src: PC_PDB_2019 0x1400896f0
void ExtraDataList::SetActivateText(BGSMessage* apText)
{
    AutoMemContext context(kExtraDataAllocationContext);

    if (apText)
    {
        ExtraActivateText* extra = static_cast<ExtraActivateText*>(GetExtraData(kActivateText));
        if (!extra)
        {
            extra = new ExtraActivateText;
            AddExtra(extra);
        }
        extra->text = apText;
    }
    else
    {
        RemoveExtra(kActivateText);
    }
}
}   // namespace f4m_1400896f0

// @f4 0x1400897f0
namespace f4m_1400897f0 {
class TESObjectCELL : public TESForm {};
class ExtraDataList;

struct BSExtraData
{
    BSExtraData(unsigned char aType);
    virtual ~BSExtraData();

    void* unk08;
    uint16_t unk10;
    unsigned char type;
    uint8_t unk13;
    uint32_t unk14;
};

template <class T, class Allocator>
class BSTArray
{
public:
    T* data;
    uint32_t size;
    uint32_t capacity;
};

struct ExtraLargeRefOwnerCells
{
    char pad[0x18];
    BSTArray<TESForm*, BSTArrayHeapAllocator> cells;
};

extern "C" ExtraLargeRefOwnerCells* FUN_1400a9710(ExtraLargeRefOwnerCells* pThis);

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);

class MemoryManager
{
public:
    void* Allocate(unsigned __int64 aSize, unsigned int aAlignment, bool aAligned);
protected:
    friend class ExtraDataList;
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

extern "C" BSExtraData* FUN_140042fa0(ExtraDataList* pList, BSExtraData* apData);

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern BSSpinLock DAT_1458d06f8;

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aType);

    // src: PC_PDB_2019 0x1400897f0
    void AddLargeRefOwnerCell(TESObjectCELL* apCell);
};

void ExtraDataList::AddLargeRefOwnerCell(TESObjectCELL* apCell)
{
    struct Locals { uint32_t saved; } locals;
    locals.saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x5e;
    if (apCell) {
        BSExtraData* data = (BSExtraData*)GetByType(0xa5);
        if (!data) {
            if (DAT_1438cce00 != 2)
                MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* fresh = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x30, 0, false);
            ExtraLargeRefOwnerCells* made = fresh ? FUN_1400a9710((ExtraLargeRefOwnerCells*)fresh) : 0;
            FUN_140042fa0(this, (BSExtraData*)made);
            data = (BSExtraData*)made;
        }
        TESForm* const cell = apCell;
        DAT_1458d06f8.Lock();
        AddUnique<TESForm*, BSTArrayHeapAllocator>(((ExtraLargeRefOwnerCells*)data)->cells, cell);
        DAT_1458d06f8.Unlock();
    }
    DAT_146a8c9c0 = locals.saved;
}
}   // namespace f4m_1400897f0

// @f4 0x140089d30
namespace f4m_140089d30 {
class BGSKeyword;
template <class T> class BSScrapArray { public: T* pData; unsigned uCount; unsigned uCapacity; };
class BSReadWriteLock { public: void LockForRead() throw(); void UnlockRead() throw(); };
class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};
class BSIntrusiveRefCounted { public: unsigned uiRefCount; };
class BSExtraData
{
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char ucType;
};
class ExtraKeywords : public BSExtraData { public: void ApplyOverrides(BSScrapArray<const BGSKeyword*>& arOutKeywords) const throw(); };
struct PresenceBitfield
{
    unsigned char bits[0x18];
    bool HasType(unsigned t) const { return (bool)((bits[t >> 3] >> (t & 7)) & 1); }
};
class BaseExtraList
{
public:
    BSExtraData* pHead;
    BSExtraData** ppTail;
    PresenceBitfield* pPresence;
    bool HasType(unsigned t) const { if (pPresence) return pPresence->HasType(t); return false; }
    BSExtraData* GetByType(unsigned t) const
    {
        BSExtraData* pFound = 0;
        if (HasType(t))
        {
            for (BSExtraData* p = pHead; p && !pFound; p = p->pNext)
                if (p->ucType == t)
                    pFound = p;
        }
        return pFound;
    }
};
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    void FUN_140089d30(BSScrapArray<const BGSKeyword*>& arOutKeywords) const;
    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};
// src: PC_PDB_2019 0x140089d30
void ExtraDataList::FUN_140089d30(BSScrapArray<const BGSKeyword*>& arOutKeywords) const
{
    BSAutoReadLock lock(&ExtraRWLock);
    const ExtraKeywords* pKeywords = (const ExtraKeywords*)ExtraData.GetByType(0xC);
    if (pKeywords)
        pKeywords->ApplyOverrides(arOutKeywords);
}
}   // namespace f4m_140089d30

// @f4 0x140089f10
namespace f4m_140089f10 {
extern "C" {
void* FUN_1400436a0(void* object, uint8_t type);
void FUN_1400a5ef0(void* collection, void* visitor);
}

// src: reasoned name from the type lookup and visitor result.
void* FindEntryInType35Collection(void* object)
{
    void* result = 0;
    void* collection = FUN_1400436a0(object, 0x35);
    if (collection) {
        bool active = true;
        void** output = &result;
        void* state[] = { &active, &output };
        void** visitor = state;
        FUN_1400a5ef0(collection, &visitor);
    }
    return result;
}
}   // namespace f4m_140089f10
