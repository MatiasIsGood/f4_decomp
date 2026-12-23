// src/f4staging/f4blk_141320000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include <utility>

// @f4 0x141329080
namespace f4m_141329080 {
struct FilterEntry_141329080
{
    uint32_t key;                          
    uint32_t unk04;                        
    FilterEntry_141329080* next;           
};

struct FormRecord_141329080
{
    uint8_t unk00[0x14];                   
    uint32_t formId;                       
};

struct InventoryFilter_141329080
{
    uint8_t unk00[0x14];                   
    uint32_t bucketCount;                  
    uint32_t count;                        
    uint8_t unk1c[4];                      
    FilterEntry_141329080* sentinel;       
    uint8_t unk28[8];                      
    FilterEntry_141329080* table;          
};

void FUN_141b107a0(uint32_t& crc, uint32_t value, uint32_t seed);

void FUN_141329080(InventoryFilter_141329080* filter, FormRecord_141329080* form)
{
    uint32_t crc;
    if (form != 0) {
        uint32_t formId = form->formId;
        FUN_141b107a0(crc, formId, 0);

        FilterEntry_141329080* table = filter->table;
        if (table == 0)
            return;

        uint32_t index = (filter->bucketCount - 1) & crc;
        FilterEntry_141329080* entry = &table[index];
        if ((&entry->next)[0] == 0)
            return;

        FilterEntry_141329080* empty = 0;
        FilterEntry_141329080* previous = empty;
        for (;;) {
            if (entry->key == formId)
                break;
            previous = entry;
            entry = (&entry->next)[0];
            if (entry != (&filter->sentinel)[0])
                continue;
            return;
        }

        if ((&entry->next)[0] == (&filter->sentinel)[0]) {
            if (previous != 0)
                (&previous->next)[0] = (&filter->sentinel)[0];
            (&entry->next)[0] = empty;
        } else {
            FilterEntry_141329080* nextEntry = (&entry->next)[0];
            (&entry->next)[0] = empty;
            memcpy_s(entry, sizeof(FilterEntry_141329080), nextEntry, sizeof(FilterEntry_141329080));
            (&nextEntry->next)[0] = empty;
        }
        (&filter->count)[0]++;
    } else {
        FUN_141b107a0(crc, 0, 0);

        FilterEntry_141329080* table = filter->table;
        if (table == 0)
            return;

        uint32_t index = (filter->bucketCount - 1) & crc;
        FilterEntry_141329080* entry = &table[index];
        if ((&entry->next)[0] == 0)
            return;

        FilterEntry_141329080* empty = 0;
        uint32_t key = (uint32_t)(uintptr_t)empty;
        FilterEntry_141329080* previous = empty;
        for (;;) {
            if (entry->key == key)
                break;
            previous = entry;
            entry = (&entry->next)[0];
            if (entry != (&filter->sentinel)[0])
                continue;
            return;
        }

        if ((&entry->next)[0] == (&filter->sentinel)[0]) {
            if (previous != 0)
                (&previous->next)[0] = (&filter->sentinel)[0];
            (&entry->next)[0] = empty;
        } else {
            FilterEntry_141329080* nextEntry = (&entry->next)[0];
            (&entry->next)[0] = empty;
            memcpy_s(entry, sizeof(FilterEntry_141329080), nextEntry, sizeof(FilterEntry_141329080));
            (&nextEntry->next)[0] = empty;
        }
        (&filter->count)[0]++;
    }
}
}   // namespace f4m_141329080

// @f4 0x1413291c0
namespace f4m_1413291c0 {
class TESForm;
class TESObjectREFR;

// BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>  // src: PDB 1.10.155
struct FilterEntry
{
    unsigned int uiFormID;
    FilterEntry* pNext;
};

// BSTScatterTable<unsigned int, unsigned int, ...> holding the filter's form IDs  // src: PDB 1.10.155
struct FilterSet
{
    char pad00[0x0C];
    unsigned int uiSize;     // +0x0C
    char pad10[0x18];
    FilterEntry* pTable;     // +0x28
};

// Arguments the visitor lambda works on.
struct FilterMatcher
{
    bool* pbfound;
    const TESForm** ppBaseObject;
    const TESObjectREFR** ppRefr;
};

extern int FUN_141329800(FilterMatcher* matcher, unsigned int uiFormID);

namespace GameScript
{
namespace Internal
{
class InventoryFilter
{
public:
    bool PassesFilter(TESForm const* apBaseObject, TESObjectREFR const* apRefr) const;

private:
    char pad00[0x08];        // BSIntrusiveRefCounted base  // src: PDB 1.10.155
    FilterSet Filters;       // +0x08  // src: PDB 1.10.155
};
}
}

// src: PC_PDB_2019 0x1413291c0
bool GameScript::Internal::InventoryFilter::PassesFilter(TESForm const* apBaseObject, TESObjectREFR const* apRefr) const
{
    bool bfound = false;
    if (apBaseObject == nullptr && apRefr == nullptr)
        return false;

    FilterMatcher matcher;
    matcher.pbfound = &bfound;
    matcher.ppBaseObject = &apBaseObject;
    matcher.ppRefr = &apRefr;

    FilterEntry* pTable = Filters.pTable;
    FilterEntry* pEnd = nullptr;
    FilterEntry* pCurr = nullptr;
    FilterEntry* pLast = nullptr;

    if (pTable != nullptr)
    {
        pCurr = Filters.pTable;
        pLast = &pTable[Filters.uiSize];
        while (pCurr < pLast ? pCurr->pNext == nullptr : false)
            ++pCurr;
    }

    if (Filters.pTable != nullptr)
        pEnd = &pTable[Filters.uiSize];

    int iResult = 1;
    if (pCurr != pEnd)
    {
        do
        {
            if (iResult != 1)
                break;
            iResult = FUN_141329800(&matcher, pCurr->uiFormID);
            do
                ++pCurr;
            while (pCurr < pLast && pCurr->pNext == nullptr);
        } while (pCurr != pEnd);
        return bfound;
    }

    return false;
}
}   // namespace f4m_1413291c0

// @f4 0x1413292c0
namespace f4m_1413292c0 {
struct BSIntrusiveRefCounted
{
    uint32_t uiRefCount;
};

namespace BSStorageDefs
{
    struct StreamBuffer
    {
        uint64_t Capacity;
        void* Buffer;
        uint8_t* pHead;
    };
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage() {}
    virtual uint64_t GetSize() = 0;
    virtual uint64_t GetPosition() = 0;
    virtual uint32_t Seek(int64_t offset, uint32_t mode) = 0;
    virtual uint32_t Read(uint64_t size, uint8_t* data) = 0;
    virtual uint32_t Write(uint64_t size, const uint8_t* data) = 0;

    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

uint32_t FUN_140466520(BSStorage* storage, uint64_t size);

struct ScatterEntry;

struct FilterSet
{
    uint8_t pad00[4];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
    ScatterEntry* pTable;
};

namespace GameScript
{
namespace Internal
{

class InventoryFilter : public BSIntrusiveRefCounted
{
public:
    uint8_t pad08[8];
    FilterSet Filters;

    bool Save(BSStorage& arStorage) const;
};

}
}

struct WriteFunctor
{
    bool* bretVal;
    BSStorage* arStorage;
};

union WriteSlot
{
    uint32_t count;
    WriteFunctor* functor;
};

void FUN_14132c210(const FilterSet* filters, WriteSlot* slot);

// src: PC_PDB_2019 0x1413292c0
bool GameScript::Internal::InventoryFilter::Save(BSStorage& arStorage) const
{
    const FilterSet* filters = &Filters;
    WriteSlot slot;
    slot.count = filters->uiSize - filters->uiFree;

    uint32_t errorCode;
    if (arStorage.UseStreamBuffer && arStorage.upStreamBuffer)
    {
        errorCode = FUN_140466520(&arStorage, 4);
        if (errorCode == 0)
        {
            BSStorageDefs::StreamBuffer* buffer = arStorage.upStreamBuffer;
            *reinterpret_cast<uint32_t*>(buffer->pHead) = slot.count;
            buffer->pHead += 4;
        }
    }
    else
    {
        errorCode = arStorage.Write(4, reinterpret_cast<const uint8_t*>(&slot.count));
    }

    bool bretVal = (errorCode == 0);
    if (bretVal)
    {
        WriteFunctor writeFunctor;
        writeFunctor.bretVal = &bretVal;
        writeFunctor.arStorage = &arStorage;
        slot.functor = &writeFunctor;
        FUN_14132c210(filters, &slot);
    }
    return bretVal;
}
}   // namespace f4m_1413292c0

// @f4 0x141329370
namespace f4m_141329370 {
struct WriteBuffer
{
    uint8_t unknown000[0x10];
    int* writePointer;
};

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(int count, int* value);

    uint8_t unknown008Bytes[0x8];
    WriteBuffer* buffer;
    uint8_t flag;
};

int FUN_140466520(Object* object, int count);

bool FUN_141329370(Object* object)
{
    int value = 0;
    if (object->flag == 0 || object->buffer == 0)
        return object->unknown028(4, &value) == 0;

    int result = FUN_140466520(object, 4);
    if (result == 0)
    {
        WriteBuffer* buffer = object->buffer;
        *buffer->writePointer = value;
        ++buffer->writePointer;
    }
    return result == 0;
}
}   // namespace f4m_141329370

// @f4 0x1413293f0
namespace f4m_1413293f0 {
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void _01();
    virtual void _02();
    virtual void _03();
    virtual int Read(uint64_t aSize, void* apBuffer) const;
};

namespace GameScript {
    bool ReadFormIDFromSave(const BSStorage& arStorage, uint32_t& arFormID);
}

namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint32_t aValue, uint32_t aSeed);
}

struct BSTSetKeyValuePolicy {};
template <typename K> struct BSTScatterTableDefaultHashPolicy {};
template <typename K, typename V, typename Policy>
struct BSTScatterTableEntry {
    K key;
    BSTScatterTableEntry* next;
};
template <typename Entry> struct BSTScatterTableHeapAllocator {};
template <typename K, typename V, typename Policy, typename Hash, typename Alloc, uint32_t N>
struct BSTScatterTableTraits {};

typedef BSTScatterTableEntry<uint32_t, uint32_t, BSTSetKeyValuePolicy> SetEntry;

template <typename Traits>
class BSTScatterTableBase {
public:
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    SetEntry* sentinel;
    uint64_t pad18;
    SetEntry* entries;

    static __forceinline uint32_t Hash(const uint32_t& key) {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        return crc;
    }

    static __forceinline void Construct(SetEntry* e, const uint32_t& k, SetEntry* n) {
        e->key = k;
        e->next = n;
    }

    __forceinline SetEntry* GetFreeEntry(SetEntry* table) {
        SetEntry* result = 0;
        if (freeCount) {
            do {
                lastFree = (lastFree - 1) & (capacity - 1);
                SetEntry* cand = &table[lastFree];
                if (!cand->next) {
                    result = cand;
                }
            } while (!result);
            --freeCount;
        }
        return result;
    }

    __forceinline bool SetAt(SetEntry* table, uint32_t hash, const uint32_t& key) {
        if (!table) {
            return false;
        }
        uint32_t mask = capacity - 1;
        SetEntry* entry = &table[hash & mask];
        if (!entry->next) {
            Construct(entry, key, sentinel);
            --freeCount;
            return true;
        }
        SetEntry* cur = entry;
        do {
            if (cur->key == key) {
                return true;
            }
            cur = cur->next;
        } while (cur != sentinel);

        SetEntry* freeEntry = GetFreeEntry(table);
        if (!freeEntry) {
            return false;
        }

        SetEntry* home = &table[Hash(entry->key) & (capacity - 1)];
        if (entry == home) {
            Construct(freeEntry, key, entry->next);
            entry->next = freeEntry;
        } else {
            SetEntry* prev = home;
            while (prev->next != entry) {
                prev = prev->next;
            }
            memcpy_s(freeEntry, sizeof(SetEntry), entry, sizeof(SetEntry));
            prev->next = freeEntry;
            Construct(entry, key, sentinel);
        }
        return true;
    }

    __forceinline void Insert(const uint32_t& key) {
        uint32_t hash = Hash(key);
        while (!SetAt(entries, hash, key)) {
            Rehash();
        }
    }

private:
    void Rehash();
};

typedef BSTScatterTableTraits<
    uint32_t,
    uint32_t,
    BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<uint32_t>,
    BSTScatterTableHeapAllocator<SetEntry>,
    8> FormSetTraits;

struct FormIDSetOwner {
    uint8_t pad00[0x10];
    BSTScatterTableBase<FormSetTraits> set;
};

static __forceinline bool ReadCount(const BSStorage& storage, uint32_t& count) {
    __declspec(align(8)) uint32_t raw;
    int err = storage.Read(4, &raw);
    if (err == 0) {
        count = raw;
    }
    return err == 0;
}

bool FUN_1413293f0(FormIDSetOwner* self, const BSStorage& storage, uint16_t version) {
    uint32_t count2 = 0;
    uint32_t count1 = 0;
    bool ok = ReadCount(storage, count1);
    if (ok && version < 2) {
        ok = ReadCount(storage, count2);
    }
    uint32_t formID = 0;
    for (uint32_t i = 0; ok && i < count1; ++i) {
        ok = GameScript::ReadFormIDFromSave(storage, formID);
        if (ok) {
            self->set.Insert(formID);
        }
    }
    if (ok && version < 2) {
        for (uint32_t i = 0; ok && i < count2; ++i) {
            ok = GameScript::ReadFormIDFromSave(storage, formID);
            if (ok) {
                self->set.Insert(formID);
            }
        }
    }
    return ok;
}
}   // namespace f4m_1413293f0

// @f4 0x1413297a0
namespace f4m_1413297a0 {
struct Context
{
    uint8_t m_auGap00[0x10];
};

struct Capture
{
    void*  m_pA3;
    void** m_ppA2;
};

extern "C" void FUN_14132c060(void* ctx, Capture** ppCapture);

void FUN_1413297a0(Context* self, void* a2, void* a3)
{
    Capture cap;
    cap.m_pA3 = a3;
    cap.m_ppA2 = &a2;

    Capture* pCap = &cap;
    FUN_14132c060((char*)self + 0x10, &pCap);
}
}   // namespace f4m_1413297a0

// @f4 0x141329800
namespace f4m_141329800 {
struct EvalNode_141329800
{
    uint8_t unk00[0x1a];      
    uint8_t unk1a;            
};

struct EvalContext_141329800
{
    bool* status;             
    void** left;              
    void** right;             
};

EvalNode_141329800* FUN_140152c90(int type);
void FUN_14132be60(EvalNode_141329800* node, void** args);
bool FUN_141328c00(void* left, void* right);

bool FUN_141329800(EvalContext_141329800* context, int type)
{
    EvalNode_141329800* node = FUN_140152c90(type);
    void* rightValue = *context->right;
    void* leftValue = *context->left;
    bool failed = node == 0;

    if (!failed && leftValue != 0)
    {
        if (node->unk1a == 0x5e)
        {
            void* args[3];
            args[0] = &failed;
            args[1] = &leftValue;
            args[2] = &rightValue;
            FUN_14132be60(node, args);
        }
        else
        {
            failed = FUN_141328c00(leftValue, rightValue);
        }
    }

    *context->status = failed;
    return *context->status == 0;
}
}   // namespace f4m_141329800

// @f4 0x1413298c0
namespace f4m_1413298c0 {
bool FUN_141359470(void* arg);

struct PendingState {
    char* active;
    void* owner;
};

int FUN_1413298c0(PendingState* self)
{
    int value = (*self->active != 0) && FUN_141359470(self->owner);
    *self->active = (char)value;
    return *self->active != 0;
}
}   // namespace f4m_1413298c0

// @f4 0x1413299e0
namespace f4m_1413299e0 {
int FUN_140550b00(uint8_t *, char *, uint64_t, char *, uint32_t, ...);
uint8_t * FUN_141b41e70(uint8_t *, char *);

void FUN_1413299e0(uint64_t *a1,uint8_t *a2)
{
    int64_t *v1;
    char *v2;
    uint32_t v3;
    struct { uint8_t f0[1024]; char *f1; uint32_t f2; } m_s418;

    v1 = (int64_t *)a1[1];
    m_s418.f1 = (char *)0x0;
    v3 = 0;
    m_s418.f2 = 0;
    if (v1 != (int64_t *)0x0) {
        v3 = *(uint32_t *)((int64_t)v1 + 0x14);
        v2 = (char *)(*(uint64_t (**)(int64_t *))(*v1 + 0x1d0))(v1);
    }
    else {
        v2 = "<null form>";
    }
    FUN_140550b00(m_s418.f0,"%s%s (%08X)",*a1,v2,v3);
    v2 = "";
    if (m_s418.f1 != (char *)0x0) {
        v2 = m_s418.f1;
    }
    FUN_141b41e70(a2,v2);
    return;
}
}   // namespace f4m_1413299e0

// @f4 0x141329aa0
namespace f4m_141329aa0 {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSStorageDefs {
    enum ErrorCode {
        kNone = 0
    };
    struct StreamBuffer {
        uint64_t unk00;
        uint64_t unk08;
        uint8_t* pCurrent;

        template <typename T>
        void Write(const T& arVal)
        {
            *reinterpret_cast<T*>(pCurrent) = arVal;
            pCurrent += sizeof(T);
        }
    };
}

class BSStorage {
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual BSStorageDefs::ErrorCode Write(uint32_t auiSize, const void* apData) = 0;

    template <typename T>
    BSStorageDefs::ErrorCode WriteValue(const T& arVal)
    {
        if (bUseStreamBuffer && pStreamBuffer) {
            BSStorageDefs::ErrorCode eErr = PrepareStreamBuffer(sizeof(T));
            if (eErr != BSStorageDefs::kNone)
                return eErr;
            pStreamBuffer->Write(arVal);
            return BSStorageDefs::kNone;
        }
        return Write(sizeof(T), &arVal);
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t auiSize);

public:
    uint64_t unk08_data;
    BSStorageDefs::StreamBuffer* pStreamBuffer;
    bool bUseStreamBuffer;
};

namespace GameScript {
namespace Internal {
    class InventoryFilter {
    public:
        bool Save(BSStorage& arStorage) const;
        static bool SaveEmpty(BSStorage& arStorage);
    };
}
}

class IObjectHandlePolicy {
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual uint64_t GetHandle(const void* apObject) const = 0;
};

struct lambda_131d4fd078bb4d82eb8320ba562fe43d {
    bool& rbSuccess;
    BSStorage& rStorage;
    const IObjectHandlePolicy* pHandlePolicy;

    BSContainer::ForEachResult operator()(void* const& apObject, const GameScript::Internal::InventoryFilter* const& apFilter) const;
};

// src: PC_PDB_2019 0x141329aa0
BSContainer::ForEachResult lambda_131d4fd078bb4d82eb8320ba562fe43d::operator()(void* const& apObject, const GameScript::Internal::InventoryFilter* const& apFilter) const
{
    rbSuccess = rbSuccess && (rStorage.WriteValue(pHandlePolicy->GetHandle(apObject)) == BSStorageDefs::kNone);
    if (apFilter) {
        rbSuccess = rbSuccess && apFilter->Save(rStorage);
    } else {
        rbSuccess = rbSuccess && GameScript::Internal::InventoryFilter::SaveEmpty(rStorage);
    }
    return rbSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_141329aa0

// @f4 0x141329bb0
namespace f4m_141329bb0 {
extern "C" {
    extern const char DAT_142d900b0[];
    extern const char DAT_142c4bb83[];
    void FUN_140550b00(void* buf, const char* fmt, void* arg);
    void FUN_141b41e70(void* dst, const char* s);
}

struct _FmtBuf_141329bb0 {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    _FmtBuf_141329bb0() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : DAT_142c4bb83; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel_141329bb0(void*** a, void* dst) {
    _FmtBuf_141329bb0 b;
    FUN_140550b00(&b, DAT_142d900b0, **a);
    FUN_141b41e70(dst, b.CStr());
}
}   // namespace f4m_141329bb0

// @f4 0x141329c30
namespace f4m_141329c30 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_141329c30
{
    explicit ScopedMemoryContext_141329c30(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141329c30() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class TESObjectREFR;
class ScrapHeap;

namespace BSScript
{
    class TypeInfo
    {
    public:
        uint64_t uiRawType;
    };

    class Variable
    {
    public:
        ~Variable() throw() { Cleanup(); }
        Variable& operator=(Variable&& aRhs) throw()
        {
            std::swap(aRhs.VarType, VarType);
            std::swap(aRhs.uValue.p, uValue.p);
            return *this;
        }
        TypeInfo VarType;       // 0x00
        union
        {
            int64_t i;
            void* p;
        } uValue;               // 0x08

    private:
        void Cleanup() throw();
    };
}

class BSScrapArrayAllocator
{
public:
    ScrapHeap* pAllocator;      // 0x00
    void* pData;                // 0x08
    uint32_t uiCapacity;        // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t auiSize) throw();
    T& operator[](uint32_t aIndex) { return static_cast<T*>(this->pData)[aIndex]; }
};

BSScript::Variable FUN_14132a720(TESObjectREFR* apRef, void* apVM) throw();

struct Holder_141329c30 { char pad[0x38]; void* pVM; };

// Lambda in BGSGameScriptInventoryEventHandler.cpp; captures by reference.
struct Lambda_141329c30
{
    TESObjectREFR*& rpFirst;
    Holder_141329c30& rHolder;
    TESObjectREFR*& rpSecond;

    bool FUN_141329c30(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw();
};

// src: PC_PDB_2019 0x141329c30 (<lambda>::operator())
bool Lambda_141329c30::FUN_141329c30(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw()
{
    ScopedMemoryContext_141329c30 scope(0x12);
    arArgs.SetSize(2);
    {
        BSScript::Variable var = FUN_14132a720(rpFirst, rHolder.pVM);
        arArgs[0] = std::move(var);
    }
    {
        BSScript::Variable var = FUN_14132a720(rpSecond, rHolder.pVM);
        arArgs[1] = std::move(var);
    }
    return true;
}
}   // namespace f4m_141329c30
