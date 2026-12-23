// src/f4staging/f4blk_1402a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include "BSTArray.h"

// @f4 0x1402a7070
namespace f4m_1402a7070 {
// A tint entry of a character; slot 4 asks whether the entry no longer fits a tint template.
// src: reasoned (the code reads the template index at +0x10 and calls slot 4 with the found template)
struct TintEntry
{
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual bool VFunc4(void* apTemplate);

    uint64_t unk08;
    uint16_t usIndex;
};

// The lambda that looks for a template by index: it captures the index and the result by reference.
// src: reasoned (layout from the code)
struct FindTemplateFunctor
{
    uint16_t* pIndex;
    void** ppFound;
};

// The lambda handed to ForEach: it captures the search lambda by reference.
// src: PC_PDB_2019 (BSTArray<BGSCharacterTint::Template::Group*>::ForEach<lambda> is the callee)
struct GroupVisitor
{
    FindTemplateFunctor* pFind;
    GroupVisitor(FindTemplateFunctor* apFind) : pFind(apFind) {}
};

// BSTArray<BGSCharacterTint::Template::Group*>  src: PC_PDB_2019 (callee name)
class GroupArray
{
public:
    void FUN_1402a8e00(const GroupVisitor& arVisitor);   // ForEach<lambda>
};

struct GroupHolder
{
    GroupArray* pGroups;
};

// Stands in for the lambda in BGSCharacterTint.cpp: it captures the template groups by reference.
// src: PC_PDB_2019 0x1402a7070 (<lambda_405795701d86322eee8b1269d7edbd09>::operator())
struct TintCleanupFunctor
{
    GroupHolder* pHolder;

    int FUN_1402a7070(TintEntry* apEntry, bool& arbRemove) const;
};

// Finds the tint template with the given index in the groups, or 0.
static inline void* FindTemplate(GroupArray* apGroups, uint16_t ausIndex)
{
    void* pFound = 0;
    FindTemplateFunctor kFind = { &ausIndex, &pFound };
    apGroups->FUN_1402a8e00(GroupVisitor(&kFind));
    return pFound;
}

// Marks a tint entry for removal when its template is gone or rejects it; always continues.
// src: PC_PDB_2019 0x1402a7070
int TintCleanupFunctor::FUN_1402a7070(TintEntry* apEntry, bool& arbRemove) const
{
    void* pFound = FindTemplate(pHolder->pGroups, apEntry->usIndex);
    arbRemove = !pFound || apEntry->VFunc4(pFound);
    return 1;
}
}   // namespace f4m_1402a7070

// @f4 0x1402a7120
namespace f4m_1402a7120 {
class BGSSaveLoadBuffer {
public:
  char *pBuffer;
};

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveDataEndian(const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned auiFlags);
  template <class T> __forceinline void Write(T aValue) {
    unsigned end = iBufferPosition + sizeof(T);
    if (end > iBufferSize)
      ExpandBuffer(end);
    *reinterpret_cast<T *>(Buffer.pBuffer + iBufferPosition) = aValue;
    iBufferPosition = end;
  }
  template <class T> __forceinline void SaveData(const T *apData, unsigned auiSize = sizeof(T), unsigned auiFlags = 0) {
    if (auiSize == sizeof(T))
      Write(*apData);
    else
      SaveDataEndian(apData, auiSize, sizeof(T), auiFlags);
  }

protected:
  void ExpandBuffer(unsigned int auiMinSize);

public:
  BGSSaveLoadBuffer Buffer;
  unsigned int iBufferSize;
  unsigned int iBufferPosition;
};

namespace BGSCharacterTint {
class Entry {
public:
  virtual ~Entry();
  virtual bool GetIsIdentical(const Entry &arCompare) const;
  virtual void CopyData(const Entry &arCopy);
  virtual void SetFromTemplateDefault(const void *apTemplate);
  virtual bool GetMatchesTemplateDefault(const void *apTemplate) const;
  virtual int GetType() const;
  void *pTemplate;
  const unsigned short usIDLink;
  unsigned char cTintingValue;
};
class PaletteEntry : public Entry {
public:
  unsigned int uiTintingColor;
};
class Entries;
}

struct FindEntryFunctor {
  const unsigned short &arusID;
  BGSCharacterTint::Entry *&arpEntry;
  FindEntryFunctor(const unsigned short &ausID, BGSCharacterTint::Entry *&apEntry)
      : arusID(ausID), arpEntry(apEntry) {}
};

extern void FUN_1402a8e00(const BGSCharacterTint::Entries *apEntries, const FindEntryFunctor *const *apFunctor);

static __forceinline BGSCharacterTint::Entry *FindEntry(const BGSCharacterTint::Entries *apEntries,
                                                        unsigned short ausID) {
  BGSCharacterTint::Entry *pfound = 0;
  FindEntryFunctor functor(ausID, pfound);
  const FindEntryFunctor *pfunctor = &functor;
  FUN_1402a8e00(apEntries, &pfunctor);
  return pfound;
}

struct Closure {
  const BGSCharacterTint::Entries *pEntries;
  BGSSaveGameBuffer *&apBuffer;
};

// src: PC_PDB_2019 0x1402a7120
int FUN_1402a7120(Closure *self, BGSCharacterTint::Entry *apEntry) {
  if (FindEntry(self->pEntries, apEntry->usIDLink)) {
    unsigned short uiid = apEntry->usIDLink;
    self->apBuffer->SaveData(&uiid);
    unsigned int uicolor;
    if (apEntry->GetType() == 1) {
      uicolor = static_cast<BGSCharacterTint::PaletteEntry *>(apEntry)->uiTintingColor;
      self->apBuffer->SaveData(&uicolor);
    } else {
      uicolor = 0xffffffff;
      self->apBuffer->SaveData(&uicolor);
    }
    float fvalue = apEntry->cTintingValue * 0.01f;
    self->apBuffer->SaveData(&fvalue);
  } else {
    unsigned short uiignore16 = 0xffff;
    unsigned int uiignore32 = 0xffffffff;
    float fignore = FLT_MAX;
    self->apBuffer->SaveData(&uiignore16);
    self->apBuffer->SaveData(&uiignore32);
    self->apBuffer->SaveData(&fignore);
  }
  return 1;
}
}   // namespace f4m_1402a7120

// @f4 0x1402a7320
namespace f4m_1402a7320 {
// src: PDB 1.10.155
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}

// src: PDB 1.10.155
enum BGSCharacterTint_EntryType {
    Type_Palette = 1,
    Type_Texture = 2,
    Type_Unknown = 3,
};

struct TemplateEntry;
struct TemplateGroup;
struct TemplateGroups;
struct GetEntryByIDFunctor;
struct ForEachEntryFunctor;
struct ScrapStreamer;
struct TintEntry;
struct PaletteEntry;

void FUN_1402a8e00(const TemplateGroups* groups, const ForEachEntryFunctor* functor);

// BSStreamer::ScrapStreamer  // src: PDB 1.10.155
// ScrapAllocator { BufferA, uiSize } then BaseT { pLoc, usVersion }.
struct ScrapStreamer {
    void* BufferA;          // +0x00
    uint32_t uiSize;        // +0x08
    uint32_t pad0C;         // +0x0C
    uint8_t* pLoc;          // +0x10
    uint16_t usVersion;     // +0x18

    template <typename T>
    void Write(T value)
    {
        const uint8_t* pBytes = (const uint8_t*)&value;
        for (uint32_t i = 0; i < sizeof(T); ++i)
            *pLoc++ = pBytes[i];
    }
};

// BGSCharacterTint::Template::Groups::GetEntryByID::<lambda>  // src: PDB 1.10.155
struct GetEntryByIDFunctor {
    unsigned short* ausID;          // +0x00
    TemplateEntry** pret;           // +0x08
};

// BGSCharacterTint::Template::Groups::ForEachEntry::<lambda>  // src: PDB 1.10.155
struct ForEachEntryFunctor {
    const GetEntryByIDFunctor* t;   // +0x00
};

// BGSCharacterTint::Template::Groups  // src: PDB 1.10.155
// GroupsA (BSTArray<TemplateGroup*,BSTArrayHeapAllocator>) sits at offset 0.
struct TemplateGroups {
    char GroupsA[0x18];

    TemplateEntry* GetEntryByID(uint16_t ausID) const
    {
        TemplateEntry* pret = nullptr;
        GetEntryByIDFunctor findEntry = { &ausID, &pret };
        ForEachEntryFunctor forEachEntry = { &findEntry };
        FUN_1402a8e00(this, &forEachEntry);
        return pret;
    }
};

// BGSCharacterTint::Entry  // src: PDB 1.10.155
struct TintEntry {
    virtual void dtr_Entry();                                       // vtable slot 0
    virtual bool GetIsIdentical(const TintEntry* apEntry);          // slot 1
    virtual void CopyData(const TintEntry* apEntry);                // slot 2
    virtual void SetFromTemplateDefault(const TemplateEntry* apEntry);  // slot 3
    virtual bool GetMatchesTemplateDefault(const TemplateEntry* apEntry); // slot 4
    virtual BGSCharacterTint_EntryType GetType();                   // slot 5
    virtual void LoadFromImpl(const ScrapStreamer* apStreamer);     // slot 6

    void* pTemplate;            // +0x08
    uint16_t usIDLink;          // +0x10
    uint8_t cTintingValue;      // +0x12
};

// BGSCharacterTint::PaletteEntry  // src: PDB 1.10.155
struct PaletteEntry : TintEntry {
    uint32_t uiTintingColor;    // +0x18
    uint16_t usSwatchID;        // +0x1C
};

// BGSCharacterTint::Entries::SaveToBuffer::<lambda_859ff83ce246fbbabbc08848e3d24d88>  // src: PC_PDB_2019 0x1402a7320
struct SaveToBufferFunctor {
    const TemplateGroups* arTemplate;   // +0x00
    ScrapStreamer* arStreamer;          // +0x08

    BSContainer::ForEachResult operator()(TintEntry* apEntry);
};

BSContainer::ForEachResult SaveToBufferFunctor::operator()(TintEntry* apEntry)
{
    const TemplateEntry* pTemplateEntry = arTemplate->GetEntryByID(apEntry->usIDLink);
    if (pTemplateEntry != nullptr)
    {
        arStreamer->Write(apEntry->usIDLink);
        if (apEntry->GetType() == Type_Palette)
            arStreamer->Write(static_cast<PaletteEntry*>(apEntry)->uiTintingColor);
        else
            arStreamer->Write((uint32_t)0xFFFFFFFF);
        arStreamer->Write((float)apEntry->cTintingValue * 0.01f);
    }
    else
    {
        arStreamer->Write((uint16_t)0xFFFF);
        arStreamer->Write((uint32_t)0xFFFFFFFF);
        arStreamer->Write(3.402823466e38f);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1402a7320

// @f4 0x1402a74f0
namespace f4m_1402a74f0 {
// BGSCharacterTint::Entry, stand-in with the fields this code touches
struct TintEntry
{
    uint8_t pad00[0x10];
    uint16_t formId;      // +0x10, the wanted entry's key
    uint8_t pad12[0x0A];
    uint16_t tintIndex;   // +0x1c, this entry's key
};

// BSTArray<BGSCharacterTint::Entry*> as this code sees it
struct TintEntryArray
{
    TintEntry** begin() const { return count == 0 ? 0 : entries; }
    TintEntry** end() const { return count == 0 ? 0 : entries + count; }

    uint8_t pad00[0x10];
    TintEntry** entries;   // +0x10
    uint8_t pad18[0x08];
    uint32_t count;        // +0x20
};

// the lambda's captured state
struct TintMatchContext
{
    TintEntry** wanted;    // +0x00, address of the wanted entry slot
    uint8_t* table;        // +0x08, scatter table (SetAtImpl's this is table + 8)
    uint32_t* counter;     // +0x10, the index passed to SetAtImpl and raised per entry
};

extern "C" bool FUN_1402ab6a0(void* table, void* wantedSlot, uint32_t* index);

// src: PC_PDB_2019 0x1402a74f0
uint32_t FUN_1402a74f0(TintMatchContext* context, const TintEntryArray* apGroup)
{
    uint32_t result = 1;
    TintEntry** current = apGroup->begin();
    TintEntry** end = apGroup->end();
    for (; current != end; ++current)
    {
        TintEntry* entry = *current;
        TintEntry* wanted = *context->wanted;
        if (wanted->formId == entry->tintIndex)
        {
            FUN_1402ab6a0(context->table + 8, context->wanted, context->counter);
            result = 0;
        }
        ++*context->counter;
    }
    return result;
}
}   // namespace f4m_1402a74f0

// @f4 0x1402a7590
namespace f4m_1402a7590 {
namespace BSCRC32 {
    void __cdecl GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

// src: PC_PDB_2019 0x1402a7590
struct TintEntry {
    const void* key;        // 0x00
    unsigned int value;     // 0x08
    unsigned int pad;       // 0x0c
    TintEntry* next;        // 0x10
};

struct TintTable {
    char pad0[0xc];
    unsigned int count;         // 0x0c
    char pad1[0x8];
    TintEntry* terminator;      // 0x18
    char pad2[0x8];
    TintEntry* entries;         // 0x28
};

union TintPtrBits {
    TintEntry* ptr;
    unsigned __int64 bits;
};

struct TintCompare {
    TintTable* table;           // 0x00
    // src: PC_PDB_2019 0x1402a7590 - character-tint entry sort comparator
    int operator()(const void* key1, const void* key2) const;
};

static TintEntry* FindEntry(TintTable* t, const void* key, unsigned int crc)
{
    TintEntry* found = nullptr;
    if (t->entries != nullptr)
    {
        TintEntry* entry = &t->entries[crc & (t->count - 1)];
        if (entry != nullptr && entry->next != nullptr)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != nullptr && entry != t->terminator);
        }
    }
    return found;
}

int TintCompare::operator()(const void* key1, const void* key2) const
{
    TintTable* t = this->table;
    int result = 0;
    unsigned int value1 = 0;

    unsigned int crc;
    BSCRC32::GenerateCRC(crc, (unsigned __int64)key1, 0);
    TintPtrBits bits1;
    bits1.ptr = FindEntry(t, key1, crc);
    if (bits1.ptr != nullptr)
        value1 = bits1.ptr->value;

    unsigned int value2 = 0;
    t = this->table;
    BSCRC32::GenerateCRC(crc, (unsigned __int64)key2, 0);
    TintPtrBits bits2;
    bits2.ptr = FindEntry(t, key2, crc);
    if (bits2.ptr != nullptr)
    {
        value2 = bits2.ptr->value;
        if (value1 < value2)
            return -1;
    }
    if (value1 > value2)
        result = 1;
    return result;
}
}   // namespace f4m_1402a7590

// @f4 0x1402a7720
namespace f4m_1402a7720 {
// addr: 0x1402a7720
// src: reasoned, PC_PDB_2019 0x1402a7720

extern "C" void* __cdecl __RTDynamicCast(void* inptr, long VfDelta, void* SrcType, void* TargetType, int isReference);
extern uint8_t DAT_1436cb140[];
extern uint8_t DAT_1436dfe28[];

void* FUN_140153690(void* form, int index);
void FUN_1401549f0(uint32_t* formId, void* file);
void* FUN_140152c90(uint32_t formId);

struct TintOwner_1402a7720 {
    uint8_t unk00[0x28];
    uint32_t count;
};

union TintSlot_1402a7720 {
    uint32_t formId;
    void* object;
};

struct Lambda_1402a7720 {
    void** form;
    uint32_t* index;
    TintOwner_1402a7720* owner;
};

int FUN_1402a7720(Lambda_1402a7720* self, TintSlot_1402a7720* arValue, bool* arRemove)
{
    uint32_t uiid = arValue->formId;
    if (uiid != 0) {
        void* form = *self->form;
        uiid = arValue->formId;
        if (form == 0)
            goto done;
        FUN_1401549f0(&uiid, FUN_140153690(form, -1));
        arValue->object = __RTDynamicCast(FUN_140152c90(uiid), 0, DAT_1436cb140, DAT_1436dfe28, 0);
        if (arValue->object != 0)
            goto done;
    }
    {
        TintOwner_1402a7720* owner = self->owner;
        uint32_t count = owner->count;
        if (*self->index < count)
            owner->count = count - 1;
        *arRemove = true;
    }
done:
    ++*self->index;
    return 1;
}
}   // namespace f4m_1402a7720

// @f4 0x1402a7890
namespace f4m_1402a7890 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402a7890(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402a7890

// @f4 0x1402a7920
namespace f4m_1402a7920 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402a7920(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402a7920

// @f4 0x1402a7970
namespace f4m_1402a7970 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402a7970(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402a7970

// @f4 0x1402a7b80
namespace f4m_1402a7b80 {
class PipboyObject;

namespace {
struct ItemEntrySorter {};
}

extern int FUN_1402a7590(const void* self, PipboyObject* apP0, PipboyObject* apP1);

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef PipboyObject* ItemPtr;
typedef ItemEntrySorter ItemOrder;

template <>
// src: PC_PDB_2019 0x140c14d10
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && FUN_1402a7590(&arFunctor, arArray[last], pivot) > 0)
            --last;
        while (left < last && FUN_1402a7590(&arFunctor, arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace f4m_1402a7b80

// @f4 0x1402a7c70
namespace f4m_1402a7c70 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_1402a7b80(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_1402a7c70(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_1402a7b80(range, items, low, high);
        if (split != 0) {
            FUN_1402a7c70(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1402a7c70

// @f4 0x1402a7d00
namespace f4m_1402a7d00 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1402a7d00: hash a 64-bit value with the supplied seed.
uint32_t FUN_1402a7d00(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1402a7d00

// @f4 0x1402a7d20
namespace f4m_1402a7d20 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_1402a7d20(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_1402a7d20

// @f4 0x1402a7d40
namespace f4m_1402a7d40 {
struct OwnedEntry;

struct OwnedEntryDispatch
{
    void (*destroy)(OwnedEntry*, uint32_t flags);
};

struct OwnedEntry
{
    OwnedEntryDispatch* dispatch;
};

struct OwnedEntryArray
{
    OwnedEntry** entries;
    size_t capacity;
    uint32_t count;

    OwnedEntry** Begin()
    {
        return count == 0 ? 0 : entries;
    }

    OwnedEntry** End()
    {
        return count == 0 ? 0 : entries + count;
    }
};

void FUN_141b111f0(OwnedEntryArray* array);

void FUN_1402a7d40(OwnedEntryArray* array, bool freeStorage)
{
    OwnedEntry** first = array->Begin();
    OwnedEntry** last = array->End();
    for (; first != last; ++first)
    {
        OwnedEntry* entry = *first;
        if (entry)
            entry->dispatch->destroy(entry, 1);
    }

    if (array->entries)
    {
        if (freeStorage)
            FUN_141b111f0(array);
        array->count = 0;
    }
}
}   // namespace f4m_1402a7d40

// @f4 0x1402a7dd0
namespace f4m_1402a7dd0 {
// Clears an array of owned records: destroys every element, then frees the block when asked.

// The empty functor handed to the element-destroy pass.
struct DestroyFunctor {
};

// An array of record pointers: heap block, then the element count.
struct RecordArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void FUN_1402a8670(RecordArray* array, DestroyFunctor* functor);

void FUN_1402a7dd0(RecordArray* array, bool freeMemory)
{
    DestroyFunctor functor;
    FUN_1402a8670(array, &functor);
    if (array->heap.data) {
        if (freeMemory) {
            array->heap.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_1402a7dd0
