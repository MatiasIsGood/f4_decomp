// src/f4staging/f4blk_140040000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BaseFormComponent.h"
#include <new>
#include <string.h>

// @f4 0x140047310
namespace f4m_140047310 {
class BGSKeyword;

namespace BSCRC32
{
    void GenerateCRC(uint32_t& aruiCRC, uint64_t auiKey, uint32_t auiSeed);
}

template <uint32_t N>
class BGSTypedKeywordValueArray
{
public:
    BGSKeyword** pEntries;
    uint32_t uiCapacity;
    uint32_t uiCount;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const { return !this->size ? 0 : static_cast<T*>(this->data); }
    T* end() const { return !this->size ? 0 : static_cast<T*>(this->data) + this->size; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

struct KeywordGroupItem
{
    BGSKeyword* pKeyword;
    uint32_t uiGroupId;
    uint32_t uiPad0C;
};

class BGSAttachParentArray;

struct AttachParentEntry
{
    const BGSAttachParentArray* pKey;
    BSTArray<KeywordGroupItem>* pValue;
    AttachParentEntry* pNext;
};

struct AttachParentMap
{
    uint32_t uiField00;
    uint32_t uiField04;
    uint32_t uiField08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    AttachParentEntry* pSentinel;
    uint64_t uiField20;
    AttachParentEntry* pEntries;

    static uint32_t CalcHash(const BGSAttachParentArray* const& arKey)
    {
        uint32_t uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<uint64_t>(arKey), 0);
        return uiCRC;
    }

    AttachParentEntry* FindEntryInChain(AttachParentEntry* apEntry, const BGSAttachParentArray* const& arKey) const
    {
        AttachParentEntry* pResult = 0;
        if (apEntry && apEntry->pNext)
        {
            do
            {
                if (apEntry->pKey == arKey)
                {
                    pResult = apEntry;
                    break;
                }
                apEntry = apEntry->pNext;
            } while (apEntry && apEntry != pSentinel);
        }
        return pResult;
    }

    AttachParentEntry* FindEntry(const BGSAttachParentArray* const& arKey) const
    {
        uint32_t uiHash = CalcHash(arKey);
        AttachParentEntry* pTable = pEntries;
        if (!pTable)
            return 0;
        return FindEntryInChain(&pTable[uiHash & (uiCapacity - 1)], arKey);
    }

    bool GetAt(const BGSAttachParentArray* const& arKey, BSTArray<KeywordGroupItem>*& arOut) const
    {
        AttachParentEntry* pFound = FindEntry(arKey);
        bool bResult = (pFound != 0);
        if (bResult)
            arOut = pFound->pValue;
        return bResult;
    }
};

extern AttachParentMap DAT_1436cdf10;

uint32_t FUN_140047980(BGSKeyword* apParent, BSTArray<KeywordGroupItem>* apList);

template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem);

class BGSAttachParentArray : public BaseFormComponent, public BGSTypedKeywordValueArray<2>
{
public:
    bool GetParentGroup(BGSKeyword* apParent, BSScrapArray<BGSKeyword*>& arOutArray) const;
};

// src: PC_PDB_2019 0x140047310
bool BGSAttachParentArray::GetParentGroup(BGSKeyword* apParent, BSScrapArray<BGSKeyword*>& arOutArray) const
{
    bool bFound = false;
    BSTArray<KeywordGroupItem>* pList;
    if (DAT_1436cdf10.GetAt(this, pList))
    {
        uint32_t uiGroup = FUN_140047980(apParent, pList);
        for (KeywordGroupItem* pIt = pList->begin(), *pEnd = pList->end(); pIt != pEnd; ++pIt)
        {
            if (pIt->uiGroupId == uiGroup)
            {
                AddUnique(arOutArray, pIt->pKeyword);
                bFound = true;
            }
        }
    }
    return bFound;
}
}   // namespace f4m_140047310

// @f4 0x140047740
namespace f4m_140047740 {
// src: PC_PDB_2019 0x140047740
// Shared/FormComponents/BGSAttachParentArray.cpp

class BGSKeyword;
class TESFile;

namespace BSStreamer
{
class ScrapStreamer
{
public:
    unsigned long long unk00;   // 0x00
    unsigned int uiSize;        // 0x08
    unsigned int uiUnk0C;       // 0x0c
    unsigned char* pCursor;     // 0x10
    unsigned short usVersion;   // 0x18
    unsigned short usUnk1A;     // 0x1a
    unsigned int uiUnk1C;       // 0x1c

    template <typename T>
    ScrapStreamer& operator>>(T& arValue)
    {
        unsigned char* pValue = reinterpret_cast<unsigned char*>(&arValue);
        for (unsigned int i = 0; i < sizeof(T); ++i)
            *pValue++ = *pCursor++;
        return *this;
    }
};
} // namespace BSStreamer

class TESForm
{
public:
    void* pVftable;                  // 0x00
    void* SourceFiles;               // 0x08
    unsigned int iFormFlags;         // 0x10
    unsigned int iFormID;            // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;         // 0x1a

    TESFile* GetFile(int auiIndex);
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class BGSTypedKeywordValue
{
public:
    unsigned short uiIndex; // 0x00
};

template <unsigned int N>
class BGSTypedKeywordValueArray
{
public:
    void LoadData(BSStreamer::ScrapStreamer& arStream, TESForm* apOwner);

    BGSTypedKeywordValue* pArray; // 0x00
    unsigned int uiSize;          // 0x08
};

class BGSAttachParentArray
{
public:
    void* pVftable;                        // 0x00
    BGSTypedKeywordValueArray<2> Keywords; // 0x08

    void Load(BSStreamer::ScrapStreamer& arStream, TESForm* apOwner);
    void SetParentGroupNumber(BGSKeyword* apKeyword, unsigned int auiGroup);
};

void BGSAttachParentArray::Load(BSStreamer::ScrapStreamer& arStream, TESForm* apOwner)
{
    Keywords.LoadData(arStream, apOwner);

    if (arStream.usVersion >= 0x39)
    {
        unsigned int uisize = 0;
        arStream >> uisize;

        for (unsigned int i = 1; i <= uisize; ++i)
        {
            unsigned int uiid;
            unsigned int uinum;

            arStream >> uiid;
            arStream >> uinum;

            if (uinum == 0)
                continue;

            TESFile* pFile = apOwner->GetFile(-1);
            TESForm::AddCompileIndex(uiid, pFile);

            TESForm* pForm = TESForm::GetFormByNumericID(uiid);
            if (!pForm || pForm->cFormType != 4)
                continue;

            SetParentGroupNumber((BGSKeyword*)pForm, uinum);
        }
    }
}
}   // namespace f4m_140047740

// @f4 0x1400478b0
namespace f4m_1400478b0 {
// src: PC_PDB_2019 0x1400478b0
// Shared/FormComponents/BGSAttachParentArray.cpp

class TESForm;

class BGSKeyword
{
public:
    enum KeywordType
    {
        kType0 = 0,
        kType1 = 1,
        kType2 = 2,
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, uint16_t ausFormID);
};

class BaseFormComponent
{
public:
    virtual void v00();
    virtual int GetComponentType();
    virtual void v02();
    virtual void v03();
    virtual void v04();
};

template <uint32_t N>
class BGSTypedKeywordValueArray
{
public:
    void Copy(BGSTypedKeywordValueArray const& arSource, TESForm* apOwner);

    uint16_t* data;         // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0c
};

class BGSAttachParentArray : public BaseFormComponent, public BGSTypedKeywordValueArray<2>
{
public:
    uint32_t GetParentGroupNumber(BGSKeyword* apKeyword) const;
    void SetParentGroupNumber(BGSKeyword* apKeyword, uint32_t aiGroup);
    void ClearAllParentGroups();

    virtual void CopyComponent(BaseFormComponent* apCopyFC, TESForm* apOwner);
};


void BGSAttachParentArray::CopyComponent(BaseFormComponent* apCopyFC, TESForm* apOwner)
{
    if (!apCopyFC)
        return;

    if (apCopyFC->GetComponentType() != GetComponentType())
        return;

    BGSAttachParentArray* pCopy = static_cast<BGSAttachParentArray*>(apCopyFC);
    BGSTypedKeywordValueArray<2>* pKeywords = pCopy;

    Copy(*pKeywords, apOwner);
    ClearAllParentGroups();

    for (uint32_t i = 0; i < pKeywords->size; ++i)
    {
        BGSKeyword* pKeyword = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kType2, pKeywords->data[i]);
        uint32_t uiGroup = pCopy->GetParentGroupNumber(pKeyword);
        if (uiGroup)
            SetParentGroupNumber(pKeyword, uiGroup);
    }
}
}   // namespace f4m_1400478b0

// @f4 0x140047980
namespace f4m_140047980 {
struct Form;

struct FormValue
{
    const Form* form;
    uint32_t value;
};

struct FormValues
{
    const FormValue* data;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    uint32_t FindIndex(const Form* form) const
    {
        const uint32_t missing = UINT32_MAX;
        uint32_t found = missing;
        uint32_t index = 0;
        const uint32_t length = count;
        if (index < length)
        {
            size_t byteOffset = 0;
                do
            {
                if (found != missing)
                    break;
                const FormValue* entry = reinterpret_cast<const FormValue*>(
                    reinterpret_cast<const char*>(data) + byteOffset);
                if (form == entry->form)
                    found = index;
                byteOffset += sizeof(FormValue);
            } while (++index < length);
        }
        return found;
    }
};

uint32_t FUN_140047980(const Form* form, const FormValues* values)
{
    uint32_t value = 0;
    if (form && values)
    {
        const uint32_t index = values->FindIndex(form);
        if (index != UINT32_MAX)
            value = values->data[index].value;
    }
    return value;
}
}   // namespace f4m_140047980

// @f4 0x140047a20
namespace f4m_140047a20 {
struct H_47a20 { void* f0; void* f8; };
extern "C" uint32_t FUN_140046ed0(void*, void*);
extern "C" void FUN_140046f80(void*, void*, uint32_t);
int FUN_140047a20(H_47a20* self, void* a2)
{
    void** p = (void**)self->f0;
    uint32_t r = FUN_140046ed0(*p, a2);
    if (r)
        FUN_140046f80(self->f8, a2, r);
    return 1;
}
}   // namespace f4m_140047a20

// @f4 0x140047a90
namespace f4m_140047a90 {
extern "C" void FUN_140047b80(void* p);

struct S { void* p0; void* p8; void* p10; };
struct T { char pad[8]; uint32_t f8; };

int FUN_140047a90(S* self, T* other)
{
    uint32_t v = *(uint32_t*)self->p0;
    if (other->f8 == v) {
        FUN_140047b80(self->p8);
        *(uint8_t*)self->p10 = 1;
    }
    return 1;
}
}   // namespace f4m_140047a90

// @f4 0x140047b10
namespace f4m_140047b10 {
struct Entry {
    void* field_00;
    uint32_t field_08;
};

struct ArrayWrapper {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_140047b10(ArrayWrapper* array, void* a, uint32_t b)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Entry));
    if (index != -1) {
        Entry* entry = &static_cast<Entry*>(array->allocator.data)[index];
        if (entry != 0) {
            entry->field_00 = a;
            entry->field_08 = b;
        }
    }
    return index;
}
}   // namespace f4m_140047b10

// @f4 0x140047b80
namespace f4m_140047b80 {
// FUN_140047b80: returns the index of a value in a scrap array, appending the value first when it is not there yet;
// -1 when the array cannot grow. The array is a private stand-in of BSScrapArray (field names after CommonLibF4
// BSTArray.h); BSTArrayBase and the allocator functor come from include/.

// src: RTTI (class name); fields after CommonLibF4 BSTArray.h
class BSScrapArrayAllocator
{
public:
    uint8_t unknown000[0x8];
    void* _data;
    uint32_t _capacity;
};

const uint32_t kInvalidIndex = 0xFFFFFFFF;

template <class T>
struct ScrapArray
{
    T* data() { return static_cast<T*>(allocator._data); }

    uint32_t Find(const T& value)
    {
        uint32_t index = kInvalidIndex;
        for (uint32_t i = 0; i < base.size && index == kInvalidIndex; ++i)
        {
            if (data()[i] == value)
                index = i;
        }
        return index;
    }

    uint32_t PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator._capacity, sizeof(T));
        if (index != kInvalidIndex)
            new (&data()[index]) T(value);
        return index;
    }

    uint32_t FUN_140047b80(const T& value);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

template <class T>
uint32_t ScrapArray<T>::FUN_140047b80(const T& value)
{
    uint32_t index = Find(value);
    if (index == kInvalidIndex)
        index = PushBack(value);
    return index;
}

class Item;

template uint32_t ScrapArray<Item*>::FUN_140047b80(Item* const& value);
}   // namespace f4m_140047b80

// @f4 0x140047c30
namespace f4m_140047c30 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140047c30: hash a 64-bit value with the supplied seed.
uint32_t FUN_140047c30(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140047c30

// @f4 0x140047c50
namespace f4m_140047c50 {
extern "C" void FUN_141b10830(uint32_t*, void*, uint32_t);
uint32_t FUN_140047c50(void** a1, uint32_t a2, uint32_t a3)
{
    uint32_t out;
    FUN_141b10830(&out, *a1, a2);
    return out;
}
}   // namespace f4m_140047c50

// @f4 0x140047c70
namespace f4m_140047c70 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_140047c70(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140047c70

// @f4 0x140047da0
namespace f4m_140047da0 {
struct Resource;
struct ArrayAllocator;
struct ResourceArray
{
    ArrayAllocator* allocator;
    Resource** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int32_t FUN_140047da0(Resource* const& resource, uint32_t start) const;
};

int32_t ResourceArray::FUN_140047da0(Resource* const& resource, uint32_t start) const
{
    int32_t found = -1;
    for (uint32_t index = start; index < count && found == -1; ++index)
    {
        if (entries[index] == resource)
            found = index;
    }
    return found;
}
}   // namespace f4m_140047da0

// @f4 0x140047df0
namespace f4m_140047df0 {
// FUN_140047df0: linear search over a qword array; stand-in fields at the disassembly offsets (L11).
struct Arr140047df0 {
    void* vptr;
    void* data;
    uint32_t capacity;
    uint32_t reserved14;
    uint32_t size;
};

int FUN_140047df0(const Arr140047df0* self, const uint64_t* key) {
    int index = -1;
    for (uint32_t i = 0; i < self->size && index == -1; ++i)
        if (((const uint64_t*)self->data)[i] == *key) index = i;
    return index;
}
}   // namespace f4m_140047df0

// @f4 0x140047e80
namespace f4m_140047e80 {
class BGSKeyword;

class BSScrapArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

template <class T, class Allocator>
class BSTArray {
public:
    Allocator allocator;
    uint32_t size;

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor const& functor);
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& array, T const& item);

// src: PC_PDB_2019 0x140047e80
// The lambda from BGSAttachParentArray.cpp that collects the keywords whose
// parent group equals the captured group number.
struct lambda_a08bec8d9d8283b63a5fcbeb641e115a {
    uint32_t const* groupNumber;
    BSTArray<BGSKeyword*, BSScrapArrayAllocator>* collected;
    bool* found;

    void operator()(BSTTuple<BGSKeyword*, uint32_t> const& entry) const {
        if (entry.second == *groupNumber) {
            AddUnique(*collected, entry.first);
            *found = true;
        }
    }
};

template <class T, class Allocator>
template <class Functor>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(Functor const& functor)
{
    T* iter = 0;
    if (size)
        iter = static_cast<T*>(allocator.data);
    T* end = 0;
    if (size)
        end = static_cast<T*>(allocator.data) + size;
    while (iter != end) {
        functor(*iter);
        ++iter;
    }
    return BSContainer::kContinue;
}

template BSContainer::ForEachResult BSTArray<BSTTuple<BGSKeyword*, uint32_t>, BSTArrayHeapAllocator>::ForEach<lambda_a08bec8d9d8283b63a5fcbeb641e115a>(lambda_a08bec8d9d8283b63a5fcbeb641e115a const&);
}   // namespace f4m_140047e80

// @f4 0x140047ef0
namespace f4m_140047ef0 {
struct Source_140047ef0
{
    void* first;
};

struct Context_140047ef0
{
    void** source;
    void* sink;
};

void* FUN_140569070(uint32_t kind, uint32_t value);
uint32_t FUN_140046ed0(void* source, void* item);
void FUN_140046f80(void* sink, void* item, uint32_t count);

struct Array_140047ef0
{
    uint16_t* data;
    uint32_t size;

    void FUN_140047ef0(Context_140047ef0* ctx);
};

void Array_140047ef0::FUN_140047ef0(Context_140047ef0* ctx)
{
    for (uint32_t i = 0; i < size; ++i) {
        void* item = FUN_140569070(2, data[i]);
        uint32_t count = FUN_140046ed0(*ctx->source, item);
        if (count)
            FUN_140046f80(ctx->sink, item, count);
    }
}
}   // namespace f4m_140047ef0

// @f4 0x140047f70
namespace f4m_140047f70 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool FUN_140047f70(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_140047f70
