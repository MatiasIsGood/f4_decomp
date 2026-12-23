// src/f4staging/f4blk_140b50000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x140b5d000
namespace f4m_140b5d000 {
// BSPlatform::BSCreation (264 bytes)
struct BSPlatform_BSCreation {
    // BSPlatform::BSCreation::~BSCreation  // src: modding community (Buffout 4 PDB)
    void FUN_140b5b210();

    uint8_t bytes[264];
};

// BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>
struct BSPlatform_BSCreationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: destroys every item; frees the block too when freeMemory is set.
void BSPlatform_BSCreationArray::Clear(bool freeMemory)
{
    if (data) {
        BSPlatform_BSCreation* items = static_cast<BSPlatform_BSCreation*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].FUN_140b5b210();
        }
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b5d000

// @f4 0x140b5d070
namespace f4m_140b5d070 {
extern "C" void FUN_140b5b440(void*);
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
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_140b5d070(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_140b5b440(p);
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
}   // namespace f4m_140b5d070

// @f4 0x140b5d0f0
namespace f4m_140b5d0f0 {
struct Item_140b5d0f0;

void FUN_14256e890(Item_140b5d0f0* item); // constructor

struct Item_140b5d0f0
{
    uint64_t unk000[0x21]; // 0x108 bytes; layout not known yet
};

struct Array_140b5d0f0
{
    void FUN_140b5d0f0(uint32_t index, uint32_t count);

    Item_140b5d0f0* items; // 0x00
};

// Constructs count items in place, starting at index.
void Array_140b5d0f0::FUN_140b5d0f0(uint32_t index, uint32_t count)
{
    Item_140b5d0f0* item = &items[index];
    for (uint32_t i = 0; i < count; ++i, ++item)
    {
        if (item)
        {
            FUN_14256e890(item);
        }
    }
}
}   // namespace f4m_140b5d0f0

// @f4 0x140b5d140
namespace f4m_140b5d140 {
// BSPlatform::BSLegalDocument (64 bytes)
struct BSPlatform_BSLegalDocument {
    // BSPlatform::BSLegalDocument::BSLegalDocument  // src: modding community (Buffout 4 PDB)
    void FUN_14256c220();

    uint8_t bytes[64];
};

// BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>
struct BSPlatform_BSLegalDocumentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BSPlatform_BSLegalDocumentArray::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    BSPlatform_BSLegalDocument* item = &static_cast<BSPlatform_BSLegalDocument*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->FUN_14256c220();
        }
        ++item;
    }
}
}   // namespace f4m_140b5d140

// @f4 0x140b5d210
namespace f4m_140b5d210 {
// Does nothing (an empty override or callback).
void FUN_140b5d210()
{
}
}   // namespace f4m_140b5d210

// @f4 0x140b5d220
namespace f4m_140b5d220 {
// Does nothing (an empty override or callback).
void FUN_140b5d220()
{
}
}   // namespace f4m_140b5d220

// @f4 0x140b5d230
namespace f4m_140b5d230 {
// Does nothing (an empty override or callback).
void FUN_140b5d230()
{
}
}   // namespace f4m_140b5d230

// @f4 0x140b5d240
namespace f4m_140b5d240 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

struct Slot_140b5d240
{
    void Release() throw()
    {
        void* p = memory;
        if (p)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
            memory = 0;
        }
    }
    void* memory;
    void* extra;
};

struct SlotArray_140b5d240
{
    Slot_140b5d240* slots;

    void FUN_140b5d240(uint32_t first, uint32_t count);
};

void SlotArray_140b5d240::FUN_140b5d240(uint32_t first, uint32_t count)
{
    Slot_140b5d240* e = &slots[first];
    for (uint32_t i = 0; i < count; ++i)
        e[i].Release();
}
}   // namespace f4m_140b5d240

// @f4 0x140b5d2c0
namespace f4m_140b5d2c0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);

template<class Char, int MaxLength> class DynamicMemoryManagementPol {};
template<class Char, int MaxLength, template<class, int> class Policy>
class BSStringT : public Policy<Char, MaxLength> {
    Char* pString;
    unsigned short sLen, sMaxLen;
public:
    ~BSStringT() {
        Char* buffer = pString;
        if (buffer) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(buffer, false);
            pString = 0;
        }
    }
};

namespace BSPlatform {
class BNetImage {
    BSStringT<char, -1, DynamicMemoryManagementPol> sImageURL;
    unsigned __int64 uiImageSize;
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140b5d2c0
void BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    BSPlatform::BNetImage* next = static_cast<BSPlatform::BNetImage*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~BNetImage();
}
}   // namespace f4m_140b5d2c0

// @f4 0x140b5d350
namespace f4m_140b5d350 {
namespace BSPlatform { class BSCreation; }
extern void FUN_140b5b210(BSPlatform::BSCreation* creation);

namespace BSPlatform {
class BSCreation {
    unsigned char creationData[264];
public:
    ~BSCreation() { FUN_140b5b210(this); }
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x140b5d350
void BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSPlatform::BSCreation Element;
    Element* first = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~Element();
}
}   // namespace f4m_140b5d350

// @f4 0x140b5d390
namespace f4m_140b5d390 {
// BSPlatform::BSLegalDocument (64 bytes)
struct BSPlatform_BSLegalDocument {
    // BSPlatform::BSLegalDocument::~BSLegalDocument  // src: modding community (Buffout 4 PDB)
    void FUN_140b5b440();

    uint8_t bytes[64];
};

// BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>
struct BSPlatform_BSLegalDocumentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPlatform_BSLegalDocumentArray::DestructItems(uint32_t start, uint32_t count)
{
    BSPlatform_BSLegalDocument* item = &static_cast<BSPlatform_BSLegalDocument*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->FUN_140b5b440();
        ++item;
    }
}
}   // namespace f4m_140b5d390

// @f4 0x140b5d510
namespace f4m_140b5d510 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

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

        static DownloadedTextureData* GetBestDataToUse_140b5d510(DownloadedTextureData* apData1, DownloadedTextureData* apData2);

        void* _SFTexture[3];   // +0x00
        USAGE _Usage;          // +0x18
        uint32_t _UserCount;   // +0x1C
        uint32_t _CurrAge;     // +0x20
    };
};

// Picks which of two downloaded textures to keep using: by usage first, then the one with fewer users, then the
// younger one.
ModManager::DownloadedTextureData* ModManager::DownloadedTextureData::GetBestDataToUse_140b5d510(DownloadedTextureData* apData1,
                                                                                         DownloadedTextureData* apData2)
// src: PC_PDB_2019 0x140b5d510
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
}   // namespace f4m_140b5d510

// @f4 0x140b5d5c0
namespace f4m_140b5d5c0 {
// Returns the fixed count three.
int FUN_140b5d5c0()
{
    return 3;
}
}   // namespace f4m_140b5d5c0

// @f4 0x140b5d5d0
namespace f4m_140b5d5d0 {
int64_t FUN_140b5d5d0(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_140b5d5d0

// @f4 0x140b5d5e0
namespace f4m_140b5d5e0 {
// Reads the word at offset 0x18 of the object.
// src: reasoned name from the field offset it reads
int FUN_140b5d5e0(int* object)
{
    return object[6];
}
}   // namespace f4m_140b5d5e0

// @f4 0x140b5d5f0
namespace f4m_140b5d5f0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_140b5d5f0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140b5d5f0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 16);
}
}   // namespace f4m_140b5d5f0

// @f4 0x140b5d630
namespace f4m_140b5d630 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_140b5d630(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140b5d630(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 24);
}
}   // namespace f4m_140b5d630

// @f4 0x140b5d6c0
namespace f4m_140b5d6c0 {
extern "C" char* FUN_142114620(void* self);
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

extern "C" bool FUN_140b5d6c0(void* self, const char* other)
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
}   // namespace f4m_140b5d6c0

// @f4 0x140b5d730
namespace f4m_140b5d730 {
struct CreationClub_AsyncModRequest;  // CreationClub::AsyncModRequest

// BSTArray<CreationClub::AsyncModRequest*, BSTArrayHeapAllocator>
struct CreationClub_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CreationClub_AsyncModRequestPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(CreationClub_AsyncModRequest*));
}
}   // namespace f4m_140b5d730

// @f4 0x140b5d760
namespace f4m_140b5d760 {
struct CreationClub_DownloadCreationData;  // CreationClub::DownloadCreationData

// BSTArray<CreationClub::DownloadCreationData*, BSTArrayHeapAllocator>
struct CreationClub_DownloadCreationDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CreationClub_DownloadCreationDataPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(CreationClub_DownloadCreationData*));
}
}   // namespace f4m_140b5d760

// @f4 0x140b5d9f0
namespace f4m_140b5d9f0 {
void FUN_140b5d9f0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140b5d9f0

// @f4 0x140b5da50
namespace f4m_140b5da50 {
void FUN_140b5da50(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140b5da50

// @f4 0x140b5dab0
namespace f4m_140b5dab0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_140b5dab0(Iterator pos);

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

Iterator PointerArray::FUN_140b5dab0(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140b5dab0

// @f4 0x140b5db70
namespace f4m_140b5db70 {
void FUN_141b10d10(char*, char*, uint32_t, uint32_t, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b5db70(char* arg0)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    if (value1 == 1) {
        char* value5 = *reinterpret_cast<char**>(arg0);
        if (value5 != 0) {
            *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = 0;
            return;
        }
        return;
    }
    char* value2 = *reinterpret_cast<char**>(arg0);
    uint32_t value3 = value1 - 1;
    FUN_141b10d10((arg0 + 0x10), value2, 0, 1, value3, 0x8);
    *reinterpret_cast<uint32_t*>((arg0 + 0x10)) -= 1;
}
}   // namespace f4m_140b5db70

// @f4 0x140b5dbc0
namespace f4m_140b5dbc0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140b5dbc0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140b5dbc0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 264);
}
}   // namespace f4m_140b5dbc0

// @f4 0x140b5dc00
namespace f4m_140b5dc00 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140b5dc00(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140b5dc00(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 64);
}
}   // namespace f4m_140b5dc00

// @f4 0x140b5dc90
namespace f4m_140b5dc90 {
uint64_t FUN_1420b9c80(uint64_t, uint64_t, uint64_t);

void FUN_140b5dc90(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    if (!((static_cast<uint8_t>((value1 >> 6)) & 1) == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
        FUN_1420b9c80(value3, arg1, value2);
        *reinterpret_cast<uint64_t*>(arg1) = 0;
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 1;
        return;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 1;
    return;
}
}   // namespace f4m_140b5dc90

// @f4 0x140b5dcf0
namespace f4m_140b5dcf0 {
// src: PC_PDB_2019 0x140b5dcf0
// BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>::SetSize

namespace BSPlatform
{
    class BSCreation
    {
    public:
        ~BSCreation();

        uint8_t data[0x108];
    };
}

bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, unsigned int auiCount, unsigned int auiItemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, unsigned int auiNewCount, unsigned int auiCopyCount,
                  unsigned int auiGapIndex, unsigned int auiGapSize, unsigned int auiItemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructDefaultItems(unsigned int auiStart, unsigned int auiCount);
    void DestructItems(unsigned int auiStart, unsigned int auiCount);

};

template <>
bool BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        BSPlatform::BSCreation* items = static_cast<BSPlatform::BSCreation*>(data);
        if (items)
        {
            if (size)
            {
                size_t count = size;
                do
                {
                    items->~BSCreation();
                    ++items;
                } while (--count);
            }
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else if (aiNewSize > capacity)
    {
        if (capacity == 0)
            bResult = FUN_141b10ff0(this, aiNewSize, sizeof(BSPlatform::BSCreation));
        else
            bResult = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(BSPlatform::BSCreation));
        if (bResult)
            ConstructDefaultItems(size, aiNewSize - size);
    }
    else if (aiNewSize < size)
    {
        DestructItems(aiNewSize, size - aiNewSize);
    }
    else
    {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (bResult)
        size = aiNewSize;
    return bResult;
}
}   // namespace f4m_140b5dcf0

// @f4 0x140b5dde0
namespace f4m_140b5dde0 {
namespace BSPlatform
{
	// The element type named by the PDB declaration of SetSize. Its 64-byte size is inferred from the
	// element size this function uses; its fields are not known, so it is left opaque.
	class BSLegalDocument {
	public:
		~BSLegalDocument();

	private:
		unsigned char pData[64];
	};
}

// The heap allocator's grow functions (BSTArrayHeapAllocator::Allocate and ::Reallocate); the shared
// header does not declare them yet, so they are called as free functions taking the allocator.
bool FUN_141b10ff0(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
	uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x140b5dde0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	bool SetSize(uint32_t aiNewSize);

private:
	void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount);
	void DestructItems(uint32_t aiStartIndex, uint32_t aiCount);
};

typedef BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator> BSLegalDocumentArray;

// Resizes the array to aiNewSize elements: growing allocates or reallocates the block and
// default-constructs the new elements, shrinking destroys the extra ones. Returns false
// only when the block could not grow.
// src: PC_PDB_2019 0x140b5dde0
template <>
bool BSLegalDocumentArray::SetSize(uint32_t aiNewSize)
{
	bool bResult = true;
	if (aiNewSize == 0) {
		BSPlatform::BSLegalDocument* pItems = static_cast<BSPlatform::BSLegalDocument*>(data);
		if (pItems) {
			const uint32_t uiCount = size;
			for (uint32_t i = 0; i < uiCount; ++i) {
				pItems[i].~BSLegalDocument();
			}
			size = 0;
		}
	} else if (aiNewSize == size) {
		bResult = true;
	} else if (aiNewSize > capacity) {
		if (capacity == 0) {
			bResult = FUN_141b10ff0(this, aiNewSize, sizeof(BSPlatform::BSLegalDocument));
		} else {
			bResult = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(BSPlatform::BSLegalDocument));
		}
		if (bResult) {
			ConstructDefaultItems(size, aiNewSize - size);
		}
	} else if (aiNewSize < size) {
		DestructItems(aiNewSize, size - aiNewSize);
	} else {
		ConstructDefaultItems(size, aiNewSize - size);
	}
	if (bResult) {
		size = aiNewSize;
	}
	return bResult;
}
}   // namespace f4m_140b5dde0

// @f4 0x140b5ded0
namespace f4m_140b5ded0 {
void FUN_142114450(void*);
void FUN_142114570(void*);

void FUN_140b5ded0(void* apArg1)
{
    FUN_142114450(apArg1);
    FUN_142114570(apArg1);
}
}   // namespace f4m_140b5ded0

// @f4 0x140b5df20
namespace f4m_140b5df20 {
// The one-time setup guard and the engine's scrap-heap manager.  src: modding community
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];

// Game allocator: manager pointer, byte count, alignment, aligned flag.
extern "C" void* FUN_141b0efd0(void* mgr, uint32_t bytes, uint32_t align, uint32_t aligned);
// Local-static initializer: manager pointer and guard word.
extern "C" void FUN_141b0f450(void* mgr, uint32_t* guard);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

// vtable of this std::_Func_impl specialization (callable void(BNetResult, uint64_t)).  src: RTTI/vtable
extern void* DAT_142d200d8;

// Clone the stored callable into dest, or into a fresh block when dest is null.
// Virtual slot 0 of std::_Func_impl for the BNetResult/uint64_t callable.  src: RTTI
void* FUN_140b5df20(void* self, void* dest)
{
    if (!dest) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        dest = FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, 0);
        if (!dest)
            std::_Xbad_alloc();
    }
    void** out = (void**)dest;
    out[0] = &DAT_142d200d8;
    out[1] = ((void**)self)[1];
    return dest;
}
}   // namespace f4m_140b5df20

// @f4 0x140b5df90
namespace f4m_140b5df90 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20058;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_140b5df90(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20058;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b5df90
