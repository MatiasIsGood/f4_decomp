// src/f4staging/f4blk_140040000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include <typeinfo>

// @f4 0x140049000
namespace f4m_140049000 {
class TESFile;
class MemoryManager;
class TESForm {
public:
  virtual ~TESForm();
  TESFile *GetFile(int aiIndex) const;
  static void AddCompileIndex(unsigned int &aiID, TESFile *apFile);
  static TESForm *GetFormByNumericID(unsigned int aiSearchID);
};
class BGSKeyword : public TESForm {
public:
  enum KeywordType {};
  static unsigned short GetIndexForTypedKeyword(const BGSKeyword *apKeyword, KeywordType aeType);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);

namespace BSStreamer {
class ScrapStreamer {
public:
  char pad00[0x10];
  unsigned char *pCursor;
  template <class T> void Read(T &arValue) {
    for (unsigned int i = 0; i < sizeof(T); ++i)
      reinterpret_cast<unsigned char *>(&arValue)[i] = *pCursor++;
  }
};
}

template <int N> class BGSTypedKeywordValue {
public:
  unsigned short usIndex;
  BGSTypedKeywordValue() : usIndex(0xFFFF) {}
  static void *operator new[](size_t aSize) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), aSize, 0, false);
  }
};

template <int N> class BGSTypedKeywordValueArray {
public:
  BGSTypedKeywordValue<N> *pArray;
  unsigned int uiSize;
  void LoadData(BSStreamer::ScrapStreamer &arStream, TESForm *apOwner);
};

template <class T> __forceinline void ResolveFormID(T *&rpForm, TESForm *apOwner) {
  unsigned int uiID = static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(rpForm));
  if (uiID && apOwner) {
    TESForm::AddCompileIndex(uiID, apOwner->GetFile(-1));
    rpForm = dynamic_cast<T *>(TESForm::GetFormByNumericID(uiID));
  }
}
// src: PC_PDB_2019 0x140049000
template <> void BGSTypedKeywordValueArray<2>::LoadData(BSStreamer::ScrapStreamer &arStream, TESForm *apOwner) {
  arStream.Read(uiSize);
  if (uiSize) {
    pArray = new BGSTypedKeywordValue<2>[uiSize];
    for (unsigned int i = 0; i < uiSize; ++i) {
      unsigned int uiid;
      arStream.Read(uiid);
      BGSTypedKeywordValue<2> &rValue = pArray[i];
      BGSKeyword *pKeyword = reinterpret_cast<BGSKeyword *>(static_cast<unsigned __int64>(uiid)); ResolveFormID(pKeyword, apOwner);
      if (pKeyword)
        rValue.usIndex = BGSKeyword::GetIndexForTypedKeyword(pKeyword, static_cast<BGSKeyword::KeywordType>(2));
    }
  }
}
}   // namespace f4m_140049000

// @f4 0x140049370
namespace f4m_140049370 {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleBGSKeywordUintArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSTTuple<BGSKeyword*,uint>) */);
}
}   // namespace f4m_140049370

// @f4 0x1400493a0
namespace f4m_1400493a0 {
void FUN_1400493a0()
{
}
}   // namespace f4m_1400493a0

// @f4 0x1400493b0
namespace f4m_1400493b0 {
// src: reasoned; hands back the object it is given.
void* FUN_1400493b0(void* self)
{
    return self;
}
}   // namespace f4m_1400493b0

// @f4 0x1400493c0
namespace f4m_1400493c0 {
// Returns the given object unchanged.
void* FUN_1400493c0(void* object)
{
    return object;
}
}   // namespace f4m_1400493c0

// @f4 0x1400493d0
namespace f4m_1400493d0 {
// Returns the pointer stored at the start of the object.
void* FUN_1400493d0(void** object)
{
    return *object;
}
}   // namespace f4m_1400493d0

// @f4 0x1400493e0
namespace f4m_1400493e0 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_1400493e0(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1400493e0

// @f4 0x1400493f0
namespace f4m_1400493f0 {
struct F4Struct
{
    uint8_t unknown000[4];
    uint32_t unknown004;
    uint32_t unknown008;
};

uint32_t FUN_1400493f0(const F4Struct* object)
{
    return object->unknown004 - object->unknown008;
}
}   // namespace f4m_1400493f0

// @f4 0x140049400
namespace f4m_140049400 {
// src: reasoned name

extern unsigned char DAT_1436cdf40[];

void* FUN_140049400()
{
    return DAT_1436cdf40;
}
}   // namespace f4m_140049400

// @f4 0x140049410
namespace f4m_140049410 {
struct NodeLinks
{
    void* unk00;
    void* unk08;
};

void* FUN_140049410(NodeLinks* self)
{
    return &self->unk08;
}
}   // namespace f4m_140049410

// @f4 0x140049420
namespace f4m_140049420 {
struct NodeLinksB
{
    void* unk00;
    void* unk08;
};

void* FUN_140049420(NodeLinksB* self)
{
    return &self->unk08;
}
}   // namespace f4m_140049420

// @f4 0x140049430
namespace f4m_140049430 {
struct S {
    uint8_t unk00[0x10];
    uint8_t* src;
};

void FUN_140049430(S* self, uint8_t* dst, uint32_t count)
{
    if (!count)
        return;
    uint64_t n = count;
    do {
        *dst++ = *self->src++;
    } while (--n);
}
}   // namespace f4m_140049430

// @f4 0x140049460
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140049460 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_1400496d0(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_140049460(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b10830(&hash, slot->key, 0);
                FUN_1400496d0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140049460
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140049570
namespace f4m_140049570 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

void FUN_140049570(ArrayStorage* array, uint32_t first, uint32_t count)
{
    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140049570

// @f4 0x1400495d0
namespace f4m_1400495d0 {
// Removes a 64-bit key from the owner's scatter table; returns whether it was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// A BSTScatterTable keyed by 64-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Removes the key from the chain of its bucket. The last argument is a one-byte out flag that this callee
    // leaves unset.
    bool FUN_140047c70(Entry* table, uint32_t hash, const uint64_t& key, bool& flag);

    bool Remove(const uint64_t& key)
    {
        uint32_t hash = HashKey(key);
        bool flag;
        return FUN_140047c70(entries, hash, key, flag);
    }

    unsigned char unknown000[0x20];
    Entry* entries;
};

class TableOwner
{
public:
    bool FUN_1400495d0(const uint64_t& key);

    unsigned char unknown000[8];
    ScatterTable table;
};

bool TableOwner::FUN_1400495d0(const uint64_t& key)
{
    return table.Remove(key);
}
}   // namespace f4m_1400495d0

// @f4 0x140049620
namespace f4m_140049620 {
// FUN_140049620: 24 bytes.
// Read it with `python3 f4check.py --disasm 0x140049620` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

void FUN_140047c70(void* object, void* value, void* extra, void* extra2, void* buffer);

struct TempBuffer
{
    void* first;
    void* second;
};

void FUN_140049620(void* object, void* value, void* extra, void* extra2)
{
    TempBuffer buffer;
    FUN_140047c70(object, value, extra, extra2, &buffer);
}
}   // namespace f4m_140049620

// @f4 0x140049640
namespace f4m_140049640 {
// Removes a 64-bit key from a scatter table; returns whether it was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// A BSTScatterTable keyed by 64-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Removes the key from the chain of its bucket. The last argument is a one-byte out flag that this callee
    // leaves unset.
    bool FUN_140047c70(Entry* table, uint32_t hash, const uint64_t& key, bool& flag);
    bool FUN_140049640(const uint64_t& key);

    unsigned char unknown000[0x20];
    Entry* entries;
};

bool ScatterTable::FUN_140049640(const uint64_t& key)
{
    uint32_t hash = HashKey(key);
    bool flag;
    return FUN_140047c70(entries, hash, key, flag);
}
}   // namespace f4m_140049640

// @f4 0x1400496d0
namespace f4m_1400496d0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_140048e70(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1400496d0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140048e70(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1400496d0

// @f4 0x140049820
namespace f4m_140049820 {
// The key and value object types are opaque here: only their addresses are used.
struct BGSAttachParentArray;              // src: PDB 1.10.155
struct AttachParentValueArray;            // src: PDB 1.10.155 (BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>)

// src: PDB 1.10.155 (BSTScatterTableBase for BGSAttachParentArray keys)
struct AttachParentScatterTable
{
    char reserved[0x20];
    void* pTable;                         // +0x20
};

struct NoOpPreviousValueFunctor {};       // src: PDB 1.10.155

unsigned int* FUN_141b10830(unsigned int* out, unsigned __int64 data, unsigned int seed);  // src: PDB 1.10.155 (BSCRC32::GenerateCRC)
bool FUN_140048140(AttachParentScatterTable* self, void* table, unsigned int crc,
                   const BGSAttachParentArray** key, AttachParentValueArray** value,
                   NoOpPreviousValueFunctor* functor);  // src: PDB 1.10.155 (SetAt)
void FUN_140049460(AttachParentScatterTable* self);     // src: PDB 1.10.155 (Rehash)

// BSTScatterTableBase<...>::SetAtImpl  // src: PDB 1.10.155
bool FUN_140049820(AttachParentScatterTable* self, const BGSAttachParentArray** aKey,
                   AttachParentValueArray** aValue)
{
    unsigned int aiCRC;
    FUN_141b10830(&aiCRC, (unsigned __int64)*aKey, 0);
    unsigned int v6 = aiCRC;
    NoOpPreviousValueFunctor functor;
    bool result = FUN_140048140(self, self->pTable, v6, aKey, aValue, &functor);
    while ( !result )
    {
        FUN_140049460(self);
        result = FUN_140048140(self, self->pTable, v6, aKey, aValue, &functor);
    }
    return result;
}
}   // namespace f4m_140049820

// @f4 0x140049920
namespace f4m_140049920 {
class BGSCraftingUseSound {
public:
    virtual ~BGSCraftingUseSound() {}
    uint64_t unk08;
    BGSCraftingUseSound();
};

BGSCraftingUseSound::BGSCraftingUseSound() : unk08(0) {}

BGSCraftingUseSound* FUN_140049920(BGSCraftingUseSound* self)
{
    self->BGSCraftingUseSound::BGSCraftingUseSound();
    return self;
}
}   // namespace f4m_140049920

// @f4 0x140049940
namespace f4m_140049940 {
// Object whose vtable is installed here (src: RTTI BaseFormComponent).
struct BaseFormComponent {
    const void* const* vtable;
};

// vtable of BaseFormComponent (src: RTTI .?AVBaseFormComponent@@)
extern const void* const DAT_142c4bf38[];

// src: RTTI (constructor of BaseFormComponent with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBaseFormComponent_140049940(BaseFormComponent* object)
{
    object->vtable = DAT_142c4bf38;
}
}   // namespace f4m_140049940

// @f4 0x140049960
namespace f4m_140049960 {
void FUN_140049960(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_140049960

// @f4 0x140049970
namespace f4m_140049970 {
// Does nothing (an empty override or callback).
void FUN_140049970()
{
}
}   // namespace f4m_140049970

// @f4 0x140049980
namespace f4m_140049980 {
struct BSTArrayBase_140049980 {
    uint32_t size;
    uint64_t unk08;
};

void FUN_140049980(BSTArrayBase_140049980* dest, BSTArrayBase_140049980* src)
{
    if (src != 0)
        dest->unk08 = src->unk08;
}
}   // namespace f4m_140049980

// @f4 0x1400499a0
namespace f4m_1400499a0 {
class TESFile;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
};

class BGSSoundDescriptorForm;

TESForm* FUN_14082f6b0(uint32_t formId);

class BGSCraftingUseSound_Base
{
public:
    virtual ~BGSCraftingUseSound_Base();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};

class BGSCraftingUseSound : public BGSCraftingUseSound_Base
{
public:
    void FUN_1400499a0(TESForm* owner);

    union
    {
        uint32_t soundId;
        TESForm* sound;
    };
};

void BGSCraftingUseSound::FUN_1400499a0(TESForm* owner)
{
    uint32_t id = soundId;
    if (id && owner)
    {
        TESForm::AddCompileIndex(id, owner->GetFile(-1));
        sound = FUN_14082f6b0(id);
    }
}
}   // namespace f4m_1400499a0

// @f4 0x1400499f0
namespace f4m_1400499f0 {
extern "C" void* FUN_140154b60(void* a, uint32_t tag);
void* FUN_1400499f0(void* a)
{
    void* p = FUN_140154b60(a, 0x53554343);
    if (p) return *(void**)((char*)p + 8);
    return nullptr;
}
}   // namespace f4m_1400499f0

// @f4 0x140049a40
namespace f4m_140049a40 {
struct FileList;
struct PluginFile;
struct FormData;

union SavedFormReference
{
    uint32_t formId;
    FormData* data;
};

PluginFile* FUN_140153690(const FileList* files, int32_t index);
void FUN_1401549f0(uint32_t* formId, const PluginFile* file);
FormData* FUN_14082f6b0(uint32_t formId);

bool FUN_140049a40(SavedFormReference* reference, uint32_t& formId, const FileList* files)
{
    formId = reference->formId;
    if (formId && files)
    {
        const PluginFile* file = FUN_140153690(files, -1);
        FUN_1401549f0(&formId, file);
        reference->data = FUN_14082f6b0(formId);
        return reference->data != 0;
    }
    return true;
}
}   // namespace f4m_140049a40

// @f4 0x140049ab0
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_140049ab0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* FUN_140049ab0(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140049ab0
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x140049b10
namespace f4m_140049b10 {
class BGSFeaturedItemMessage {
public:
    virtual ~BGSFeaturedItemMessage() {}
    uint64_t unk08;
    BGSFeaturedItemMessage();
};

BGSFeaturedItemMessage::BGSFeaturedItemMessage() : unk08(0) {}

BGSFeaturedItemMessage* FUN_140049b10(BGSFeaturedItemMessage* self)
{
    self->BGSFeaturedItemMessage::BGSFeaturedItemMessage();
    return self;
}
}   // namespace f4m_140049b10

// @f4 0x140049b30
namespace f4m_140049b30 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
    uint64_t unk08;
    BaseFormComponent();
};

BaseFormComponent::BaseFormComponent() : unk08(0) {}

void FUN_140049b30(BaseFormComponent* self)
{
    self->BaseFormComponent::BaseFormComponent();
}
}   // namespace f4m_140049b30

// @f4 0x140049b50
namespace f4m_140049b50 {
void FUN_140049b50(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_140049b50

// @f4 0x140049b60
namespace f4m_140049b60 {
void FUN_140049b60(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_140049b60

// @f4 0x140049b70
namespace f4m_140049b70 {
struct BSTArrayBase_140049b70 {
    uint32_t size;
    uint64_t unk08;
};

void FUN_140049b70(BSTArrayBase_140049b70* dest, BSTArrayBase_140049b70* src)
{
    if (src != 0)
        dest->unk08 = src->unk08;
}
}   // namespace f4m_140049b70

// @f4 0x140049b90
namespace f4m_140049b90 {
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401549f0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436ce038[];
extern unsigned char DAT_1436cb140[];

void FUN_140049b90(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    outputValue1 = value61;
    if (!(value61 == 0)) {
        if (!(arg2 == 0)) {
            const uint64_t callResult341 = FUN_140153690(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            FUN_1401549f0(reinterpret_cast<uintptr_t>(&outputValue1), callResult341);
            const uint32_t value521 = outputValue1;
            const uint64_t callResult561 = FUN_140152c90(value521);
            const uint64_t callResult881 = FUN_142936c62(callResult561, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436ce038), 0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult881;
        }
    }
}
}   // namespace f4m_140049b90

// @f4 0x140049c00
namespace f4m_140049c00 {
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char DAT_1436ce008;
extern "C" char DAT_1436cb140;

void* FUN_140049c00(void* p)
{
    void* r = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436ce008, 0);
    if (r) return *(void**)((char*)r + 8);
    return nullptr;
}
}   // namespace f4m_140049c00

// @f4 0x140049c60
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSMessage_DEFINED")
namespace f4m_140049c60 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSMessage_DEFINED
#define F4_FORM_REFERENCE_BGSMessage_DEFINED
class BGSMessage : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_140049c60(FormReference<BGSMessage>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSMessage*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140049c60
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSMessage_DEFINED")

// @f4 0x140049ce0
namespace f4m_140049ce0 {
extern "C" void* FUN_140152c90(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char DAT_1436ce038;
extern "C" char DAT_1436cb140;

void* FUN_140049ce0(void* dummy, int* x)
{
    void* p = FUN_140152c90(*x);
    return __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436ce038, 0);
}
}   // namespace f4m_140049ce0

// @f4 0x140049d10
namespace f4m_140049d10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c4bf38[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140049d10(Object* apArg1, unsigned char apArg2)
{
    apArg1->m8 = 0;
    apArg1->m0 = DAT_142c4bf38;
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
}   // namespace f4m_140049d10

// @f4 0x140049d80
namespace f4m_140049d80 {
class BGSForcedLocRefType {
public:
    virtual ~BGSForcedLocRefType() {}
    uint64_t unk08;
    BGSForcedLocRefType();
};

BGSForcedLocRefType::BGSForcedLocRefType() : unk08(0) {}

BGSForcedLocRefType* FUN_140049d80(BGSForcedLocRefType* self)
{
    self->BGSForcedLocRefType::BGSForcedLocRefType();
    return self;
}
}   // namespace f4m_140049d80

// @f4 0x140049da0
namespace f4m_140049da0 {
void FUN_140049da0(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_140049da0

// @f4 0x140049db0
namespace f4m_140049db0 {
// Does nothing (an empty override or callback).
void FUN_140049db0()
{
}
}   // namespace f4m_140049db0

// @f4 0x140049dc0
namespace f4m_140049dc0 {
extern "C" uint64_t FUN_140153690(void*, int32_t);
extern "C" void FUN_1401549f0(uint32_t*, uint64_t);
class BGSLocationRefType : public TESForm { public: virtual ~BGSLocationRefType() {} };
extern "C" TESForm* FUN_140152c90(uint32_t);
struct S { char pad[8]; void* f8; };
void FUN_140049dc0(S* self, void* p)
{
    uint32_t v = *(uint32_t*)((uint8_t*)self + 8);
    if (!v || !p)
        return;
    uint64_t a = FUN_140153690(p, -1);
    FUN_1401549f0(&v, a);
    TESForm* f = FUN_140152c90(v);
    self->f8 = dynamic_cast<BGSLocationRefType*>(f);
}
}   // namespace f4m_140049dc0

// @f4 0x140049e30
namespace f4m_140049e30 {
void FUN_140049e30(void* self, void* arg)
{
    void** vt = *(void***)arg;
    uint32_t r = ((uint32_t (*)(void*))vt[1])(arg);
    if (r == 0x524c4643) {
        *(void**)((char*)self + 8) = *(void**)((char*)arg + 8);
    }
}
}   // namespace f4m_140049e30

// @f4 0x140049e90
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSLocationRefType_DEFINED")
namespace f4m_140049e90 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSLocationRefType_DEFINED
#define F4_FORM_REFERENCE_BGSLocationRefType_DEFINED
class BGSLocationRefType : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_140049e90(FormReference<BGSLocationRefType>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSLocationRefType*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140049e90
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSLocationRefType_DEFINED")

// @f4 0x140049f20
namespace f4m_140049f20 {
extern "C" void* FUN_140152c90(uint32_t id);
extern "C" char DAT_1436cb140[];
extern "C" char DAT_1436ce060[];
void* FUN_140049f20(void* a, uint32_t* b) {
    void* p = FUN_140152c90(*b);
    return __RTDynamicCast(p, 0, DAT_1436cb140, DAT_1436ce060, 0);
}
}   // namespace f4m_140049f20

// @f4 0x140049f50
namespace f4m_140049f50 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() {}
    virtual void InitializeData();
    virtual void ClearData();
    virtual void CopyFrom(const BaseFormComponent* source);
};

BaseFormComponent* FUN_140049f50(BaseFormComponent* component, uint32_t flags)
{
    component->BaseFormComponent::~BaseFormComponent();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, component, false);
    }
    return component;
}
}   // namespace f4m_140049f50

// @f4 0x140049fa0
namespace f4m_140049fa0 {
// Does nothing (an empty override or callback).
void FUN_140049fa0()
{
}
}   // namespace f4m_140049fa0

// @f4 0x140049fb0
namespace f4m_140049fb0 {
class BGSForcedLocRefType;

unsigned int FUN_140049fb0(const BGSForcedLocRefType*)
{
    return 0x524c4643u;
}
}   // namespace f4m_140049fb0

// @f4 0x140049fc0
namespace f4m_140049fc0 {
extern "C" char DAT_142c4c0a8[];
extern "C" void (*DAT_142c4c0c0)(void* self);
struct S { void* vtbl; };
S* FUN_140049fc0(S* self) {
    self->vtbl = DAT_142c4c0a8;
    DAT_142c4c0c0(self);
    return self;
}
}   // namespace f4m_140049fc0

// @f4 0x140049ff0
namespace f4m_140049ff0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
};


void FUN_140049ff0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s3();
    return;
}
}   // namespace f4m_140049ff0
