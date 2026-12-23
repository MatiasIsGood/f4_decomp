// src/f4staging/f4blk_140b70000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x140b79040
namespace f4m_140b79040 {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern const void* const DAT_142d20508[];
extern const void* const DAT_142d204a8[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

namespace ModManager
{
struct AsyncModRequest
{
    const void* const* requestVtable;
    unsigned char requestState[24];
};

struct SavedGFxValueRequest : AsyncModRequest
{
    Scaleform::GFx::Value _Value;

    void* Destroy(unsigned int flags);
};
}

// src: PC_PDB_2019 0x140b79040 (SavedGFxValueRequest scalar deleting destructor)
void* ModManager::SavedGFxValueRequest::Destroy(unsigned int flags)
{
    requestVtable = DAT_142d20508;
    _Value.Reset();
    requestVtable = DAT_142d204a8;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace f4m_140b79040

// @f4 0x140b790e0
namespace f4m_140b790e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ModManager {
    struct StringStringRequest;
}

void FUN_140b78070(ModManager::StringStringRequest* object);  // ModManager::StringStringRequest's destructor

// src: RTTI (slot 0 of ModManager::StringStringRequest's vtable, .?AUStringStringRequest@ModManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::StringStringRequest* object, unsigned int flags)
{
    FUN_140b78070(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b790e0

// @f4 0x140b79140
namespace f4m_140b79140 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140b79140(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140b79140

// @f4 0x140b791a0
namespace f4m_140b791a0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140b791a0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140b791a0

// @f4 0x140b79200
namespace f4m_140b79200 {
extern void FUN_140b750f0(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize158(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x158);
    if (index != UINT32_MAX) {
        FUN_140b750f0(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_140b79200

// @f4 0x140b79270
namespace f4m_140b79270 {
extern void FUN_140b753a0(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize58(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x58);
    if (index != UINT32_MAX) {
        FUN_140b753a0(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_140b79270

// @f4 0x140b792e0
namespace f4m_140b792e0 {
// A growable array of 32-bit values: the heap block plus the element count.
struct UInt32ArrayFirst
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    inline uint32_t PushBack(const uint32_t& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
        if (index != 0xFFFFFFFF)
            new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
        return index;
    }
};

// Appends one value to the array, growing it through the heap allocator when it is full.
uint32_t FUN_140b792e0(UInt32ArrayFirst* array, const uint32_t* value)
{
    return array->PushBack(*value);
}
}   // namespace f4m_140b792e0

// @f4 0x140b79340
namespace f4m_140b79340 {
// A growable array of 32-bit values: the heap block plus the element count.
struct UInt32ArraySecond
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    inline uint32_t PushBack(const uint32_t& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
        if (index != 0xFFFFFFFF)
            new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
        return index;
    }
};

// Appends one value to the array, growing it through the heap allocator when it is full.
uint32_t FUN_140b79340(UInt32ArraySecond* array, const uint32_t* value)
{
    return array->PushBack(*value);
}
}   // namespace f4m_140b79340

// @f4 0x140b793a0
namespace f4m_140b793a0 {
struct ModManager_AsyncModRequest;  // ModManager::AsyncModRequest

// BSTArray<ModManager::AsyncModRequest*, BSTArrayHeapAllocator>
struct ModManager_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ModManager_AsyncModRequestPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ModManager_AsyncModRequest*));
}
}   // namespace f4m_140b793a0

// @f4 0x140b793e0
namespace f4m_140b793e0 {
struct ModManager_DownloadImageRequest;  // ModManager::DownloadImageRequest

// BSTArray<ModManager::DownloadImageRequest*, BSTArrayHeapAllocator>
struct ModManager_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ModManager_DownloadImageRequestPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ModManager_DownloadImageRequest*));
}
}   // namespace f4m_140b793e0

// @f4 0x140b79420
namespace f4m_140b79420 {
struct BSStringTChar1DynamicMemoryManagementPol;  // BSStringT<char,-1,DynamicMemoryManagementPol>
class ScrapHeap;

// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>, BSScrapArrayAllocator>
struct BSStringTChar1DynamicMemoryManagementPolArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSStringTChar1DynamicMemoryManagementPolArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSStringT<char,-1,DynamicMemoryManagementPol>) */);
}
}   // namespace f4m_140b79420

// @f4 0x140b79460
namespace f4m_140b79460 {
struct BSPlatform_BSUserContent;  // BSPlatform::BSUserContent

// BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContentArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPlatform_BSUserContentArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 344  /* sizeof(BSPlatform::BSUserContent) */);
}
}   // namespace f4m_140b79460

// @f4 0x140b794a0
namespace f4m_140b794a0 {
struct BSPlatform_BSUserContent_ReleaseNote;  // BSPlatform::BSUserContent::ReleaseNote

// BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContent_ReleaseNoteArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPlatform_BSUserContent_ReleaseNoteArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 88  /* sizeof(BSPlatform::BSUserContent::ReleaseNote) */);
}
}   // namespace f4m_140b794a0

// @f4 0x140b794e0
namespace f4m_140b794e0 {
struct BSPlatform_BNetPlatform;  // BSPlatform::BNetPlatform

// BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>
struct BSPlatform_BNetPlatformArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPlatform_BNetPlatformArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPlatform::BNetPlatform) */);
}
}   // namespace f4m_140b794e0

// @f4 0x140b79520
namespace f4m_140b79520 {
struct BSPlatform_BSUserContent_DLC;  // BSPlatform::BSUserContent::DLC

// BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContent_DLCArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPlatform_BSUserContent_DLCArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPlatform::BSUserContent::DLC) */);
}
}   // namespace f4m_140b79520

// @f4 0x140b79560
namespace f4m_140b79560 {
struct ModManager_AsyncModRequest;  // ModManager::AsyncModRequest

// BSTArray<ModManager::AsyncModRequest*, BSTArrayHeapAllocator>
struct ModManager_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ModManager_AsyncModRequestPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b79560

// @f4 0x140b79590
namespace f4m_140b79590 {
struct ModManager_DownloadImageRequest;  // ModManager::DownloadImageRequest

// BSTArray<ModManager::DownloadImageRequest*, BSTArrayHeapAllocator>
struct ModManager_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ModManager_DownloadImageRequestPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b79590

// @f4 0x140b795c0
namespace f4m_140b795c0 {
// BSPlatform::BSUserContent (344 bytes)
struct BSPlatform_BSUserContent {
    // BSPlatform::BSUserContent::~BSUserContent  // src: modding community (Buffout 4 PDB)
    void FUN_140b778d0();

    uint8_t bytes[344];
};

// BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: destroys every item; frees the block too when freeMemory is set.
void BSPlatform_BSUserContentArray::Clear(bool freeMemory)
{
    if (data) {
        BSPlatform_BSUserContent* items = static_cast<BSPlatform_BSUserContent*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].FUN_140b778d0();
        }
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b795c0

// @f4 0x140b79630
namespace f4m_140b79630 {
extern "C" void FUN_140b77e20(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
    uint64_t v9;
    uint64_t v10;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_140b79630(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_140b77e20(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140b79630

// @f4 0x140b796a0
namespace f4m_140b796a0 {
struct BSPlatform_BNetPlatform;  // BSPlatform::BNetPlatform

// BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>
struct BSPlatform_BNetPlatformArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPlatform_BNetPlatformArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b796a0

// @f4 0x140b796d0
namespace f4m_140b796d0 {
struct BSPlatform_BSUserContent_DLC;  // BSPlatform::BSUserContent::DLC

// BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContent_DLCArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPlatform_BSUserContent_DLCArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b796d0

// @f4 0x140b79710
namespace f4m_140b79710 {
// BSPlatform::BSUserContent (344 bytes)
struct BSPlatform_BSUserContent {
    // BSPlatform::BSUserContent::BSUserContent  // src: modding community (Buffout 4 PDB)
    void FUN_14256cda0();

    uint8_t bytes[344];
};

// BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BSPlatform_BSUserContentArray::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    BSPlatform_BSUserContent* item = &static_cast<BSPlatform_BSUserContent*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->FUN_14256cda0();
        }
        ++item;
    }
}
}   // namespace f4m_140b79710

// @f4 0x140b79760
namespace f4m_140b79760 {
// Does nothing (an empty override or callback).
void FUN_140b79760()
{
}
}   // namespace f4m_140b79760

// @f4 0x140b79770
namespace f4m_140b79770 {
// Does nothing (an empty override or callback).
void FUN_140b79770()
{
}
}   // namespace f4m_140b79770

// @f4 0x140b79780
namespace f4m_140b79780 {
void FUN_140b778d0(void* element);

struct Element_140b79780
{
    uint8_t unk00[0x158];
};

struct ElementOwner_140b79780
{
    Element_140b79780* elements;
};

void FUN_140b79780(ElementOwner_140b79780* owner, uint32_t index, uint32_t count)
{
    Element_140b79780* element = &owner->elements[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_140b778d0(element);
        ++element;
    }
}
}   // namespace f4m_140b79780

// @f4 0x140b797c0
namespace f4m_140b797c0 {
// BSPlatform::BSUserContent::ReleaseNote (88 bytes)
struct BSPlatform_BSUserContent_ReleaseNote {
    // BSPlatform::BSUserContent::ReleaseNote::~ReleaseNote  // src: modding community (Buffout 4 PDB)
    void FUN_140b77e20();

    uint8_t bytes[88];
};

// BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContent_ReleaseNoteArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPlatform_BSUserContent_ReleaseNoteArray::DestructItems(uint32_t start, uint32_t count)
{
    BSPlatform_BSUserContent_ReleaseNote* item = &static_cast<BSPlatform_BSUserContent_ReleaseNote*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->FUN_140b77e20();
        ++item;
    }
}
}   // namespace f4m_140b797c0

// @f4 0x140b79950
namespace f4m_140b79950 {
class ModManager {
public:
    class DownloadedTextureData {
    public:
        enum USAGE : uint32_t {
            USAGE_0,
            USAGE_1,
            USAGE_2,
            USAGE_3,
        };

        static DownloadedTextureData* GetBestDataToUse(DownloadedTextureData* apData1, DownloadedTextureData* apData2);

        void* _SFTexture[3];   // +0x00
        USAGE _Usage;          // +0x18
        uint32_t _UserCount;   // +0x1C
        uint32_t _CurrAge;     // +0x20
    };
};

// Picks which of two downloaded textures to keep using: by usage first, then the one with fewer users, then the
// younger one.
ModManager::DownloadedTextureData* ModManager::DownloadedTextureData::GetBestDataToUse(DownloadedTextureData* apData1,
                                                                                         DownloadedTextureData* apData2)
// src: PC_PDB_2019 0x140b79950
{
    DownloadedTextureData* result = 0;
    if (apData1) {
        if (apData2) {
            if (apData1->_Usage <= USAGE_1 && apData2->_Usage < USAGE_2) {
                return 0;
            }
            if (apData2->_Usage == USAGE_0 && apData1->_Usage != USAGE_0) {
                result = apData1;
            } else if (apData1->_Usage == USAGE_0 && apData2->_Usage != USAGE_0) {
                result = apData2;
            }
            if (apData2->_Usage == USAGE_1 && apData1->_Usage != USAGE_1) {
                return apData1;
            }
            if (apData1->_Usage == USAGE_1 && apData2->_Usage != USAGE_1) {
                return apData2;
            }
            if (apData1->_Usage == USAGE_3 && apData2->_Usage == USAGE_2) {
                return apData1;
            }
            if (apData1->_Usage == USAGE_2 && apData2->_Usage == USAGE_3) {
                return apData2;
            }
            if (!result) {
                if (apData1->_UserCount < apData2->_UserCount) {
                    return apData1;
                }
                if (apData2->_UserCount < apData1->_UserCount) {
                    return apData2;
                }
                if (apData1->_CurrAge < apData2->_CurrAge) {
                    return apData1;
                }
                result = apData2->_CurrAge < apData1->_CurrAge ? apData2 : apData1;
            }
        } else {
            result = apData1;
        }
    } else if (apData2) {
        return apData2;
    }
    return result;
}
}   // namespace f4m_140b79950

// @f4 0x140b79a00
namespace f4m_140b79a00 {
int64_t FUN_140b79a00(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_140b79a00

// @f4 0x140b79a10
namespace f4m_140b79a10 {
// The 32-bit value the object keeps at +0x18.
struct UnkObject_140b7a1a0 {
    int32_t unk00;  // +0x00
    int32_t unk04;  // +0x04
    int32_t unk08;  // +0x08
    int32_t unk0c;  // +0x0c
    int32_t unk10;  // +0x10
    int32_t unk14;  // +0x14
    int32_t unk18;  // +0x18
};

int32_t FUN_140b79a10(UnkObject_140b7a1a0 *object)
{
    return object->unk18;
}
}   // namespace f4m_140b79a10

// @f4 0x140b79a20
namespace f4m_140b79a20 {
struct ArrayBaseInit_FUN_141b10d50 : public BSTArrayBase
{
    void FUN_141b10d50(BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize) throw();
};

struct Array_140b79a20 : public BSTArrayHeapAllocator
{
    ArrayBaseInit_FUN_141b10d50 base;   // 0x10
};

// Reserves room for the given number of 0x58-byte items.
void FUN_140b79a20(Array_140b79a20* array, uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    array->base.FUN_141b10d50(functor, capacity, 0x58);
}
}   // namespace f4m_140b79a20

// @f4 0x140b79a60
namespace f4m_140b79a60 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_140b79a60(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140b79a60(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 4);
}
}   // namespace f4m_140b79a60

// @f4 0x140b79aa0
namespace f4m_140b79aa0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_140b79aa0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140b79aa0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 4);
}
}   // namespace f4m_140b79aa0

// @f4 0x140b79af0
namespace f4m_140b79af0 {
extern "C" char* FUN_142114620(void* self);
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

extern "C" bool FUN_140b79af0(void* self, const char* other)
{
    char* a = FUN_142114620(self);
    if (a != nullptr && *a != '\0') {
        char* b = FUN_142114620(self);
        if (_stricmp(b, other) == 0) {
            return true;
        }
    }
    char* c = FUN_142114620(self);
    if (c == nullptr || *c == '\0') {
        if (other == nullptr || *other == '\0') {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140b79af0

// @f4 0x140b79b70
namespace f4m_140b79b70 {
struct ModManager_AsyncModRequest;  // ModManager::AsyncModRequest

// BSTArray<ModManager::AsyncModRequest*, BSTArrayHeapAllocator>
struct ModManager_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void ModManager_AsyncModRequestPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(ModManager_AsyncModRequest*));
}
}   // namespace f4m_140b79b70

// @f4 0x140b79d30
namespace f4m_140b79d30 {
void FUN_140b79d30(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140b79d30

// @f4 0x140b79d90
namespace f4m_140b79d90 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_140b79d90(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_140b79d90(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140b79d90

// @f4 0x140b79e30
namespace f4m_140b79e30 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140b79e30(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140b79e30(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 344);
}
}   // namespace f4m_140b79e30

// @f4 0x140b79e90
namespace f4m_140b79e90 {
// src: PC_PDB_2019 0x140b79e90 (Game/Interface/Menus/MainMenu_ModManager.cpp)
// BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>::SetSize: size 0 destroys every element; growing past
// the capacity allocates or reallocates (returning false when that fails), then constructs the new elements;
// shrinking destroys the extra ones.

namespace BSPlatform
{
// src: PC_PDB_2019 (BSPlatform::BSUserContent, 0x158 bytes; only its destructor is used here)
class BSUserContent
{
public:
    ~BSUserContent();

    char cContent[0x158];
};
}

// BSTArrayHeapAllocator::Allocate / Reallocate (bound members; the shared header does not declare them yet).
bool FUN_141b10ff0(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
    uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

template <class T, class Allocator>
class BSTArray;

// BSTArray<BSUserContent, BSTArrayHeapAllocator>::ConstructDefaultItems (called by address).
void FUN_140b79710(BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>* apArray, uint32_t auiStart,
    uint32_t auiCount);

// src: PC_PDB_2019 (BSTArray<T, Allocator>, the members used here)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

    T* GetData() const { return (T*)this->data; }
    uint32_t GetCapacity() const { return this->capacity; }

private:
    void DestructItems(uint32_t auiStart, uint32_t auiCount);
};

// src: PC_PDB_2019 0x140b79e90
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        T* pData = GetData();
        if (pData)
        {
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pData[i].~T();
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else
    {
        uint32_t uiCapacity = GetCapacity();
        if (aiNewSize > uiCapacity)
        {
            if (uiCapacity == 0)
                bResult = FUN_141b10ff0(this, aiNewSize, sizeof(T));
            else
                bResult = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(T));
            if (bResult)
                FUN_140b79710(this, size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            DestructItems(aiNewSize, size - aiNewSize);
        }
        else
        {
            FUN_140b79710(this, size, aiNewSize - size);
        }
    }
    if (bResult)
        size = aiNewSize;
    return bResult;
}

template bool BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize);
}   // namespace f4m_140b79e90

// @f4 0x140b79f80
namespace f4m_140b79f80 {
void FUN_142114450(void*);
void FUN_142114570(void*);

void FUN_140b79f80(void* apArg1)
{
    FUN_142114450(apArg1);
    FUN_142114570(apArg1);
}
}   // namespace f4m_140b79f80

// @f4 0x140b79fc0
namespace f4m_140b79fc0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20da8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_140b79fc0(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20da8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b79fc0
