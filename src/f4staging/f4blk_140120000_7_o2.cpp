// src/f4staging/f4blk_140120000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include <ctype.h>
#include <string.h>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140127030
namespace f4m_140127030 {
struct BSFixedStringCS;  // BSFixedStringCS
class ScrapHeap;

// BSTArray<BSFixedStringCS, BSScrapArrayAllocator>
struct BSFixedStringCSArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFixedStringCSArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSFixedStringCS) */);
}
}   // namespace f4m_140127030

// @f4 0x140127070
namespace f4m_140127070 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_140127070(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_140127070

// @f4 0x1401270c0
namespace f4m_1401270c0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSFixedString, TESForm*>: one slot of the hash table.
struct BSFixedStringTESFormEntry {
    void* key;
    void* value;
    BSFixedStringTESFormEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm*>>
struct BSFixedStringTESFormEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1401270c0(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringTESFormEntryAllocator::FUN_1401270c0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BSFixedStringTESFormEntry), 0, false);
}
}   // namespace f4m_1401270c0

// @f4 0x140127110
namespace f4m_140127110 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>>>
struct BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_140127110(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntryAllocator::FUN_140127110(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntry), 0, false);
}
}   // namespace f4m_140127110

// @f4 0x140127180
namespace f4m_140127180 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140127180()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_140127180

// @f4 0x140127220
namespace f4m_140127220 {
char* BSstristr(char* apString1, const char* apString2);

// src: PC_PDB_2019 0x140127220
char* BSstristr(char* apString1, const char* apString2) {
    int iLength1 = static_cast<int>(strlen(apString1));
    int iLength2 = static_cast<int>(strlen(apString2));
    for (int i = 0; i < iLength1 - iLength2 + 1; ++i) {
        int j;
        for (j = 0; j < iLength2; ++j) {
            if (tolower(apString1[i + j]) != tolower(apString2[j]))
                break;
        }
        if (j == iLength2)
            return apString1 + i;
    }
    return 0;
}
}   // namespace f4m_140127220

// @f4 0x140127460
namespace f4m_140127460 {
struct BSTEventSinkBGSHotloadCompletedEvent;  // BSTEventSink<BGSHotloadCompletedEvent>

// BSTArray<BSTEventSink<BGSHotloadCompletedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSHotloadCompletedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBGSHotloadCompletedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140127460

// @f4 0x140127490
namespace f4m_140127490 {
struct BSTEventSinkTESDataHandlerPostBuildFileListEvent;  // BSTEventSink<TESDataHandlerPostBuildFileListEvent>

// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140127490

// @f4 0x1401274c0
namespace f4m_1401274c0 {
struct BGSStoryManagerNodeBase;  // BGSStoryManagerNodeBase

// BSTArray<BGSStoryManagerNodeBase*, BSTArrayHeapAllocator>
struct BGSStoryManagerNodeBasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSStoryManagerNodeBasePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401274c0

// @f4 0x1401274f0
namespace f4m_1401274f0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1401274f0(bool enable);
};

void NiCamera::FUN_1401274f0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1401274f0

// @f4 0x140127520
namespace f4m_140127520 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140127520(bool enable);
};

void NiCamera::FUN_140127520(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140127520

// @f4 0x140127550
namespace f4m_140127550 {
struct TESFile;  // TESFile

// BSTArray<TESFile*, BSTArrayHeapAllocator>
struct TESFilePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESFilePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140127550

// @f4 0x140127580
namespace f4m_140127580 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140127580(bool enable);
};

void NiCamera::FUN_140127580(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140127580

// @f4 0x1401275b0
namespace f4m_1401275b0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1401275b0(bool enable);
};

void NiCamera::FUN_1401275b0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1401275b0

// @f4 0x1401275e0
namespace f4m_1401275e0 {
struct RefObj_1401275e0 {
    virtual void Destroy(int freeMem);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    volatile long refCount;
};

struct ScrapArr_1401275e0 {
    RefObj_1401275e0** data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_1401275e0(bool freeMem);
};

// src: reasoned name (clear refcounted scrap array, optionally freeing buffer)
void ScrapArr_1401275e0::FUN_1401275e0(bool freeMem) {
    RefObj_1401275e0** p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                RefObj_1401275e0* obj = *p;
                if (obj && _InterlockedDecrement(&obj->refCount) == 0) {
                    obj->Destroy(1);
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_1401275e0

// @f4 0x140127660
namespace f4m_140127660 {
extern "C" void FUN_141b427e0(void*);
extern "C" void FUN_141b114b0(void*);
struct Elem {
    uint64_t v;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_140127660(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_141b427e0(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b114b0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140127660

// @f4 0x140127750
namespace f4m_140127750 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void FUN_140127750(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace f4m_140127750

// @f4 0x140127810
namespace f4m_140127810 {
struct HeapArray_140127810 : BSTArrayHeapAllocator, BSTArrayBase { void Clear() { if (data) { Deallocate(); size = 0; } } };
struct ArrayPair_140127810 { HeapArray_140127810 first; HeapArray_140127810 second; void Clear(); };
void ArrayPair_140127810::Clear() { first.Clear(); second.Clear(); }
}   // namespace f4m_140127810

// @f4 0x140127920
namespace f4m_140127920 {
// addr: 0x140127920
// src: public PDB name BGSRelationship::ClearRelationshipMap, PC_PDB_2019 0x140127920

struct RelationshipEntry_140127920 {
    void* key;
    void* value;
    RelationshipEntry_140127920* next;
};

struct RelationshipMap_140127920 {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    void* sentinel;
    void* pad20;
    RelationshipEntry_140127920* entries;
};

extern RelationshipMap_140127920 DAT_1437144f0;
extern void FUN_140129c20(RelationshipEntry_140127920* entry, void** value);

void FUN_140127920()
{
    RelationshipEntry_140127920* entry = DAT_1437144f0.entries;
    if (entry) {
        uint32_t count = DAT_1437144f0.capacity;
        while (count) {
            --count;
            if (entry->next) {
                FUN_140129c20(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
    } else {
        DAT_1437144f0.capacity = 0;
    }
    DAT_1437144f0.free = DAT_1437144f0.capacity;
    DAT_1437144f0.good = DAT_1437144f0.capacity;
}
}   // namespace f4m_140127920

// @f4 0x1401279c0
namespace f4m_1401279c0 {
extern "C" void FUN_140125320(void* self, uint32_t value);

struct RefCounted_1401279c0 {
    virtual void unused0();
    virtual void Release();
    long refCount;
};

struct Object_1401279c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    RefCounted_1401279c0* unk48;
};

extern "C" void FUN_1401279c0(Object_1401279c0* self)
{
    RefCounted_1401279c0* ptr = self->unk48;
    if (ptr != nullptr) {
        self->unk48 = nullptr;
        if (_InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Release();
        }
    }
    FUN_140125320(&self->unk40, 0);
}
}   // namespace f4m_1401279c0

// @f4 0x140127b50
namespace f4m_140127b50 {
extern "C" void* FUN_141b3d6c0(uint64_t size);
extern "C" void FUN_141b3d920(void* ptr);

struct Cls_140127b50 {
    uint8_t unk00[8];
    void** data;
    uint16_t unk10;
    uint16_t unk12;
    uint16_t unk14;
};

extern "C" void FUN_140127b50(Cls_140127b50* self)
{
    uint16_t ax = self->unk14;
    uint16_t dx = self->unk12;
    if (ax == dx) {
        return;
    }
    uint16_t di = 0;
    if (ax != 0) {
        uint16_t cx = di;
        uint16_t r8w = di;
        if (di < dx) {
            do {
                void** r9 = self->data;
                void* rdx = r9[cx];
                if (rdx != nullptr) {
                    if (r9[r8w] != rdx) {
                        r9[r8w] = rdx;
                    }
                    ++r8w;
                }
                ++cx;
            } while (cx < self->unk12);
        }
    }
    uint16_t ax2 = self->unk14;
    void** rsi = self->data;
    self->unk12 = ax2;
    self->unk10 = ax2;
    if (ax2 != 0) {
        void** rax = static_cast<void**>(FUN_141b3d6c0(static_cast<uint64_t>(ax2) << 3));
        self->data = rax;
        if (di < self->unk12) {
            do {
                uint16_t idx = di;
                ++di;
                self->data[idx] = rsi[idx];
            } while (di < self->unk12);
        }
    } else {
        self->data = nullptr;
    }
    FUN_141b3d920(rsi);
}
}   // namespace f4m_140127b50

// @f4 0x140127c70
namespace f4m_140127c70 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct LinkTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(LinkTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_140127c70(LinkTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_140127c70

// @f4 0x140127cc0
namespace f4m_140127cc0 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct RefCounted_140127cc0 {
    uint8_t unk00[0xc];
    volatile long refCount;
};

struct Cls_140127cc0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_140127cc0(Cls_140127cc0* self, void* a2, void* a3, RefCounted_140127cc0** a4)
{
    if (self == nullptr) {
        return;
    }
    FUN_141b41d70(self, a3);
    self->unk08 = *a4;
    RefCounted_140127cc0* r8 = *a4;
    if (r8 != nullptr) {
        long eax = r8->refCount;
        long edx;
        do {
            edx = eax;
            long ecx = eax + 0x1000;
            eax = _InterlockedCompareExchange(&r8->refCount, ecx, eax);
        } while (eax != edx);
    }
    self->unk10 = a2;
}
}   // namespace f4m_140127cc0

// @f4 0x140127d70
namespace f4m_140127d70 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_140127d70(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140127d70

// @f4 0x140127db0
namespace f4m_140127db0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_140127db0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140127db0

// @f4 0x140127df0
namespace f4m_140127df0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_140127df0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140127df0

// @f4 0x140127e30
namespace f4m_140127e30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_140127e30(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140127e30

// @f4 0x140127e70
namespace f4m_140127e70 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_140127e70(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140127e70

// @f4 0x140127ec0
namespace f4m_140127ec0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_140127ec0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140127ec0

// @f4 0x140127f20
namespace f4m_140127f20 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
};

void FUN_141b14580(unsigned __int64, unsigned __int64);

void FUN_140127f20(Object* apThis)
{
	FUN_141b14580(apThis->u10, apThis->u8);
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
}
}   // namespace f4m_140127f20

// @f4 0x140127f50
namespace f4m_140127f50 {
// A scrap-heap-backed array: the data block, the heap that owns it and the
// element count.  src: reasoned name (BSScrapArray layout)
struct ScrapArray
{
    void* data;        // 0x00
    void* heap;        // 0x08
    uint32_t count;    // 0x10
};

// Returns a block to a scrap heap.  src: reasoned name
extern "C" void FUN_141b14580(void* heap, void* block);

// Releases the array's block and leaves the array empty.
extern "C" void FUN_140127f50(ScrapArray* self)
{
    FUN_141b14580(self->heap, self->data);
    self->data = 0;
    self->heap = 0;
    self->count = 0;
}
}   // namespace f4m_140127f50

// @f4 0x140127f80
namespace f4m_140127f80 {
struct Obj { uint8_t unknown0[0x10]; void* f10; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
// Clears the slot and returns the object to the cache.
void FUN_140127f80(void* a, Obj* b)
{
    b->f10 = 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, b, 0);
}
}   // namespace f4m_140127f80

// @f4 0x140127fd0
namespace f4m_140127fd0 {
// Handle table entry: 16 bytes. The first word chains the free entries in bits 0-20, holds
// the generation of the handle that owns the entry in bits 21-25 and an in-use bit.
struct HandleEntry_140127fd0
{
    union
    {
        struct
        {
            uint32_t index : 21;
            uint32_t generation : 5;
            uint32_t allocated : 1;
            uint32_t reserved : 5;
        };
        uint32_t packed;
    };
    uint32_t unk04;     // 04
    void* object;       // 08
};

// Object a handle refers to: a virtual interface and a reference count word.
class HandleObject_140127fd0
{
public:
    virtual void unk00();
    virtual void unk08();

    long refcount;  // 08
};

// The table the handles index into.
struct HandleTable_140127fd0
{
    volatile uint32_t lastFreed;        // 00
    volatile uint32_t freeListHead;     // 04
    BSSpinLock lock;            // 08
    HandleEntry_140127fd0 entries[1];     // 10
};

extern HandleTable_140127fd0 DAT_1438cd020;

void FUN_141b109b0(BSSpinLock* lock);
void FUN_141b10c00(BSSpinLock* lock);

void FUN_140127fd0(uint32_t* handle)
{
    if (*handle == 0)
        return;

    FUN_141b109b0(&DAT_1438cd020.lock);

    uint32_t id = *handle;
    uint32_t index = id & 0x1FFFFF;
    HandleEntry_140127fd0* entry = &DAT_1438cd020.entries[index];

    uint32_t packed = entry->packed;
    if ((packed & 0x04000000) != 0 && ((packed ^ id) & 0x03E00000) == 0)
    {
        HandleObject_140127fd0* first = (HandleObject_140127fd0*)entry->object;
        entry->packed = packed & ~0x04000000u;
        first->refcount &= 0x3FF;

        HandleObject_140127fd0* object = (HandleObject_140127fd0*)entry->object;
        if (object != 0)
        {
            entry->object = 0;
            if ((_InterlockedDecrement(&object->refcount) & 0x3FF) == 0)
                object->unk08();
        }

        uint32_t head = DAT_1438cd020.freeListHead;
        if (head == 0xFFFFFFFF)
        {
            DAT_1438cd020.lastFreed = index;
        }
        else
        {
            DAT_1438cd020.entries[DAT_1438cd020.freeListHead].index = index;
        }

        entry->index = index;
        DAT_1438cd020.freeListHead = index;
    }

    FUN_141b10c00(&DAT_1438cd020.lock);
}
}   // namespace f4m_140127fd0
