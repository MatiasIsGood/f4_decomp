// src/f4staging/f4blk_140e90000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140e92220
namespace f4m_140e92220 {
struct Buffer{void FUN_140d06e20(void*,unsigned,unsigned);void FUN_140e92530(void*,bool);};struct Part{void* p0;void*p8;void*p10;};struct Object{unsigned f0;unsigned f4;unsigned f8;unsigned fc;unsigned f10;unsigned f14;unsigned f18;unsigned f1c;unsigned f20;unsigned f24;unsigned f28;unsigned f2c;Part p30,p48;void FUN_140e92220(Buffer*);};
void Object::FUN_140e92220(Buffer*b){b->FUN_140d06e20(&f2c,4,4);b->FUN_140d06e20(&f28,4,4);b->FUN_140d06e20(&f0,4,4);b->FUN_140d06e20(&f4,4,4);b->FUN_140d06e20(&f8,4,4);b->FUN_140d06e20(&fc,4,4);b->FUN_140d06e20(&f10,4,4);b->FUN_140d06e20(&f14,4,4);b->FUN_140d06e20(&f18,4,4);b->FUN_140d06e20(&f1c,4,4);b->FUN_140d06e20(&f20,4,4);b->FUN_140d06e20(&f24,4,4);b->FUN_140e92530(&p30,true);b->FUN_140e92530(&p48,false);}
}   // namespace f4m_140e92220

// @f4 0x140e92380
namespace f4m_140e92380 {
struct FUN_140e92380_Slot
{
    uint32_t unk00;
    bool     dirty; // 0x04
};

struct FUN_140e92380_Item
{
    uint8_t unk000[0x17c];
    int32_t slot; // 0x17c
};

// Reasoned: marks the item's slot dirty (slots at 0x30) when it has one.
struct FUN_140e92380_Table
{
    void FUN_140e92380(const FUN_140e92380_Item* item);

    uint8_t        unk00[0x30];
    FUN_140e92380_Slot* slots; // 0x30
};

void FUN_140e92380_Table::FUN_140e92380(const FUN_140e92380_Item* item)
{
    int32_t slot = item->slot;
    if (slot >= 0)
        slots[(uint32_t)slot].dirty = true;
}
}   // namespace f4m_140e92380

// @f4 0x140e923a0
namespace f4m_140e923a0 {
struct FUN_140e923a0_Slot
{
    uint32_t unk00;
    bool     dirty; // 0x04
};

struct FUN_140e923a0_Item
{
    uint8_t unk000[0x180];
    int32_t slot; // 0x180
};

// Reasoned: whether the item's slot (slots at 0x48) is dirty (false without a slot).
struct FUN_140e923a0_Table
{
    bool FUN_140e923a0(const FUN_140e923a0_Item* item) const;

    uint8_t             unk00[0x48];
    FUN_140e923a0_Slot* slots; // 0x48
};

bool FUN_140e923a0_Table::FUN_140e923a0(const FUN_140e923a0_Item* item) const
{
    int32_t slot = item->slot;
    if (slot >= 0)
        return slots[(uint32_t)slot].dirty;
    return false;
}
}   // namespace f4m_140e923a0

// @f4 0x140e923c0
namespace f4m_140e923c0 {
struct FUN_140e923c0_Slot
{
    uint32_t unk00;
    bool     dirty; // 0x04
};

struct FUN_140e923c0_Item
{
    uint8_t unk000[0x180];
    int32_t slot; // 0x180
};

// Reasoned: marks the item's slot dirty (slots at 0x48) when it has one.
struct FUN_140e923c0_Table
{
    void FUN_140e923c0(const FUN_140e923c0_Item* item);

    uint8_t        unk00[0x48];
    FUN_140e923c0_Slot* slots; // 0x48
};

void FUN_140e923c0_Table::FUN_140e923c0(const FUN_140e923c0_Item* item)
{
    int32_t slot = item->slot;
    if (slot >= 0)
        slots[(uint32_t)slot].dirty = true;
}
}   // namespace f4m_140e923c0

// @f4 0x140e923e0
namespace f4m_140e923e0 {
// The indexed argument; only the signed index is read.  src: reasoned name
struct LookupArg {
    uint8_t m_pad00[0x17c];
    int32_t m_index17c;  // +0x17c
};

// One eight-byte slot of the value table.  src: reasoned name
struct ValueSlot {
    float m_value0;      // +0x00
    uint32_t m_unused4;  // +0x04
};

// The object holding the value table.  src: reasoned name
struct ValueOwner {
    uint8_t m_pad00[0x30];
    ValueSlot* m_slots30;  // +0x30
};

// src: reasoned name — returns the slot selected by the argument's index, or 0.
float FUN_140e923e0(ValueOwner* self, LookupArg* arg)
{
    int32_t index = arg->m_index17c;
    if (index >= 0)
    {
        uint32_t slot = (uint32_t)index;
        return self->m_slots30[slot].m_value0;
    }

    return 0.0f;
}
}   // namespace f4m_140e923e0

// @f4 0x140e92400
namespace f4m_140e92400 {
// An actor value.  src: modding community (Buffout 4 PDB)
class ActorValueInfo {
public:
    uint8_t pad000[0x17C];
    uint32_t cacheIndex;  // src: reasoned
};

// One cached value and whether it must be worked out again.  src: reasoned
struct CachedValue {
    float value;
    bool dirty;
};

// Actor values kept between frames.  src: modding community (Buffout 4 PDB)
class CachedValues {
public:
    bool GetCachedActorValue(ActorValueInfo& info, float& value);

    uint8_t pad00[0x30];
    CachedValue* values;  // src: reasoned
};

// Gives the cached value; true when it is still good.  src: modding community (Buffout 4 PDB)
bool CachedValues::GetCachedActorValue(ActorValueInfo& info, float& value)
{
    CachedValue& cached = values[info.cacheIndex];
    value = cached.value;
    return !cached.dirty;
}
}   // namespace f4m_140e92400

// @f4 0x140e92430
namespace f4m_140e92430 {
void FUN_140e92430(char* self, const char* info, float val) {
    int32_t idx = *(const int32_t*)(info + 0x17C);
    if (idx >= 0) {
        *(float*)(*(char**)(self + 0x30) + (uint32_t)idx * 8ULL) = val;
        (*(char**)(self + 0x30))[(uint32_t)idx * 8ULL + 4] = 0;
    }
}
}   // namespace f4m_140e92430

// @f4 0x140e92460
namespace f4m_140e92460 {
struct FUN_140e92460_Slot
{
    float    value;
    uint32_t unk04;
};

struct FUN_140e92460_Item
{
    uint8_t unk000[0x180];
    int32_t slot; // 0x180
};

// Reasoned: the value of the item's slot (slots at 0x48), or 0.
struct FUN_140e92460_Table
{
    float FUN_140e92460(const FUN_140e92460_Item* item) const;

    uint8_t             unk00[0x48];
    FUN_140e92460_Slot* slots; // 0x48
};

float FUN_140e92460_Table::FUN_140e92460(const FUN_140e92460_Item* item) const
{
    int32_t slot = item->slot;
    if (slot >= 0)
        return slots[(uint32_t)slot].value;
    return 0.0f;
}
}   // namespace f4m_140e92460

// @f4 0x140e92480
namespace f4m_140e92480 {
// An actor value.  src: modding community (Buffout 4 PDB)
class ActorValueInfo {
public:
    uint8_t pad000[0x180];
    uint32_t cacheIndex;  // src: reasoned
};

// One cached value and whether it must be worked out again.  src: reasoned
struct CachedValue {
    float value;
    bool dirty;
};

// Actor values kept between frames.  src: modding community (Buffout 4 PDB)
class CachedValues {
public:
    bool GetCachedPermanentActorValue(ActorValueInfo& info, float& value);

    uint8_t pad00[0x48];
    CachedValue* values;  // src: reasoned
};

// Gives the cached value; true when it is still good.  src: modding community (Buffout 4 PDB)
bool CachedValues::GetCachedPermanentActorValue(ActorValueInfo& info, float& value)
{
    CachedValue& cached = values[info.cacheIndex];
    value = cached.value;
    return !cached.dirty;
}
}   // namespace f4m_140e92480

// @f4 0x140e924b0
namespace f4m_140e924b0 {
struct CachedValue
{
  float value;
  uint8_t flag;
};

void FUN_140e924b0(int64_t argument1,int64_t argument2,float argument3)
{
  uint32_t value1;
  CachedValue* slot;
  uint8_t* flag;

  value1 = *(uint32_t *)(argument2 + 0x180);
  if ((int)value1 < 0) return;
  slot = *(CachedValue **)(argument1 + 0x48) + value1;
  flag = &slot->flag;
  slot->value = argument3;
  *flag = 0;
  return;
}
}   // namespace f4m_140e924b0

// @f4 0x140e924e0
namespace f4m_140e924e0 {
struct FUN_140e924e0_Struct {
    uint64_t unk00[6];
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint32_t unk58;
};

extern "C" void FUN_140e924e0(FUN_140e924e0_Struct* self)
{
    uint32_t i = 0;
    if (self->unk40 > 0) {
        do {
            uint8_t* p = reinterpret_cast<uint8_t*>(self->unk30);
            p[static_cast<uint64_t>(i) * 8 + 4] = 1;
            ++i;
        } while (i < self->unk40);
    }
    uint32_t j = 0;
    if (self->unk58 > 0) {
        do {
            uint8_t* p = reinterpret_cast<uint8_t*>(self->unk48);
            p[static_cast<uint64_t>(j) * 8 + 4] = 1;
            ++j;
        } while (j < self->unk58);
    }
}
}   // namespace f4m_140e924e0

// @f4 0x140e92530
namespace f4m_140e92530 {
class TESForm {
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t formId);
};

class ActorValueInfo : public TESForm {
};

class BGSLoadGameBuffer {
public:
    bool LoadFormID(uint32_t& formId);
    void LoadDataEndian(void* data, uint32_t size, uint32_t count);
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

struct CachedValueData {
    float value;
    bool flag;
};

namespace {

// src: PC_PDB_2019 0x140e92530
void LoadCachedActorValues(BGSLoadFormBuffer* apLoadGameBuffer, BSTArray<CachedValueData, BSTArrayHeapAllocator>& arArray, bool abFull) {
    uint32_t uisavedCacheSize = 0;
    apLoadGameBuffer->LoadDataEndian(&uisavedCacheSize, 4, 4);
    for (uint32_t i = 0; i < uisavedCacheSize; ++i) {
        uint32_t formId = 0;
        apLoadGameBuffer->LoadFormID(formId);
        ActorValueInfo* actorValue = dynamic_cast<ActorValueInfo*>(TESForm::GetFormByNumericID(formId));
        CachedValueData data;
        data.value = 0.0f;
        data.flag = true;
        apLoadGameBuffer->LoadDataEndian(&data.value, 4, 4);
        apLoadGameBuffer->LoadDataEndian(&data.flag, 1, 1);
        if (actorValue) {
            uint32_t index = abFull ? *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(actorValue) + 0x17c)
                                    : *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(actorValue) + 0x180);
            if (static_cast<int>(index) >= 0) {
                CachedValueData* slot = &static_cast<CachedValueData*>(arArray.data)[index];
                slot->flag = data.flag;
                slot->value = data.value;
            }
        }
    }
}

}  // namespace
}   // namespace f4m_140e92530

// @f4 0x140e92670
namespace f4m_140e92670 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e92670(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e92670

// @f4 0x140e92700
namespace f4m_140e92700 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140e92700(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140e92700

// @f4 0x140e92720
namespace f4m_140e92720 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140e92720(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e92720

// @f4 0x140e92750
namespace f4m_140e92750 {
// src: PDB 1.10.155 (the function's name and template argument, in the comment above it, and its parameter and
// local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, the save helpers' layering)

class TESForm;

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveData overloads
// used here and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any
// other size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned int 0x140043fe0, float 0x1400088c0, bool 0x140006c00; SaveSimpleData<unsigned int>
// 0x140041a70, SaveSimpleData<float> 0x1400086d0, SaveSimpleData<bool> 0x140002410)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }
    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }
    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (the virtual destructor)
class TESForm
{
public:
    virtual ~TESForm();
};

// src: PDB 1.10.155 (base)
class ActorValueInfo : public TESForm
{
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: element access and the count)
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
    uint32_t GetSize() const { return size; }
};

// src: PDB 1.10.155 (members; the size, 0x8)
class CachedValueData
{
public:
    float fValue;
    bool bDirty;
};

void FUN_140e92750(BGSSaveFormBuffer* apSaveGameBuffer, BSTArray<CachedValueData, BSTArrayHeapAllocator>& arArray,
                   const ActorValueInfo* (&arConvertFn)(unsigned int));

// `anonymous namespace'::SaveCachedActorValues<ActorValueInfo const * __cdecl(unsigned int)> of CachedValues.cpp
// (src: PDB 1.10.155): a function template's instance in that file's anonymous namespace, whose name neither a template
// nor a plain function here can reproduce, so it is written as this one instance under its placeholder name.
// Saves the number of cached values, then for each the actor value its index converts to, the value and whether it is
// out of date. The metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void FUN_140e92750(BGSSaveFormBuffer* apSaveGameBuffer, BSTArray<CachedValueData, BSTArrayHeapAllocator>& arArray,
                   const ActorValueInfo* (&arConvertFn)(unsigned int))
{
    unsigned int uiavCacheSize = arArray.GetSize();
    apSaveGameBuffer->SaveData(&uiavCacheSize, sizeof(uiavCacheSize), 0);
    for (unsigned int i = 0; i < uiavCacheSize; ++i)
    {
        apSaveGameBuffer->SaveFormID(arConvertFn(i), 0);
        const CachedValueData& value = arArray[i];
        apSaveGameBuffer->SaveData(&value.fValue, sizeof(value.fValue), 0);
        apSaveGameBuffer->SaveData(&value.bDirty, sizeof(value.bDirty), 0);
    }
}
}   // namespace f4m_140e92750

// @f4 0x140e92830
namespace f4m_140e92830 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140e92830(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140e92830

// @f4 0x140e92860
namespace f4m_140e92860 {
struct CachedValueData;  // CachedValueData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<CachedValueData, BSTArrayHeapAllocator>
struct CachedValueDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140e92860();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CachedValueDataArray::FUN_140e92860()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140e92860

// @f4 0x140e928c0
namespace f4m_140e928c0 {
struct CachedValueData;  // CachedValueData

// BSTArray<CachedValueData, BSTArrayHeapAllocator>
struct CachedValueDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CachedValueDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140e928c0

// @f4 0x140e92980
namespace f4m_140e92980 {
// src: PC_PDB_2019 0x140e92980
// BSTArray<CachedValueData, BSTArrayHeapAllocator>::SetSize

struct CachedValueData {
    float value;
    bool dirty;
    CachedValueData() : value(0), dirty(true) {}
};

bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, unsigned int auiCount, unsigned int auiItemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, unsigned int auiNewCount, unsigned int auiCopyCount,
                   unsigned int auiGapIndex, unsigned int auiGapSize, unsigned int auiItemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void DestructItems(const unsigned int& auiStart, unsigned int auiCount) {}
    void ConstructDefaultItems(unsigned int start, unsigned int count) {
        T* current = static_cast<T*>(data) + start;
        for (unsigned index = 0; index < count; ++index, ++current)
            new (current) T;
    }
};

template <>
bool BSTArray<CachedValueData, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize) {
    bool bResult = true;
    if (aiNewSize == 0) {
        if (data) {
            DestructItems(0, size);
            size = 0;
        }
    } else if (aiNewSize == size) {
        bResult = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0)
            bResult = FUN_141b10ff0(this, aiNewSize, sizeof(CachedValueData));
        else
            bResult = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(CachedValueData));
        if (bResult)
            ConstructDefaultItems(size, aiNewSize - size);
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (bResult)
        size = aiNewSize;
    return bResult;
}
}   // namespace f4m_140e92980

// @f4 0x140e92af0
namespace f4m_140e92af0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e92af0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e92af0

// @f4 0x140e92b40
namespace f4m_140e92b40 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140e92b40 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140e92b40 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140e92b40* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140e92b40* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140e92b40(void* context, Entry140e92b40** item)
{
    EntryManager140e92b40* manager = DAT_1458cd0a0;
    Entry140e92b40* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140e92b40

// @f4 0x140e92b90
namespace f4m_140e92b90 {
extern "C" void* DAT_142d43358;
extern "C" void* DAT_142cebd28;
extern "C" void FUN_141bc4a60(void* self, uint32_t value);

struct HighActorCuller_140e92b90 {
    void* vtable;
    uint32_t unk08;
    uint32_t pad0c;
    void* vtable10;
    uint8_t unk18[0x118];
    void* unk130;
    void* unk138;
    void* unk140;
};

extern "C" HighActorCuller_140e92b90* FUN_140e92b90(HighActorCuller_140e92b90* self)
{
    self->vtable = &DAT_142d43358;
    self->unk08 = 0;
    FUN_141bc4a60(&self->vtable10, 0);
    self->vtable10 = &DAT_142cebd28;
    self->unk130 = nullptr;
    self->unk138 = nullptr;
    self->unk140 = nullptr;
    return self;
}
}   // namespace f4m_140e92b90

// @f4 0x140e92f70
namespace f4m_140e92f70 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
struct NiBound {
  NiPoint3 center;
  union {
    float radius;
    int iRadius;
  };
};
class BSFadeNode;
class NiAVObject {
public:
  struct Methods {
    void *objectMethods[6];
    BSFadeNode *(*IsFadeNode)(NiAVObject *);
  } *methods;
  char sceneState[168];
  NiBound m_kWorldBound;
  char objectState[72];
  unsigned __int64 m_uFlags;
  bool HasFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
};
class BSFadeNode : public NiAVObject {
public:
  char nodeState[144];
  float fCurrentFade;
};
class BSMultiBoundSphere {
public:
  struct Methods {
    void *multiboundMethods[48];
    void (*SetCenter)(BSMultiBoundSphere *, const NiPoint3 &);
  } *methods;
  char shapeState[16];
  NiPoint3 Center;
  float Radius;
};
class NiCamera {
public:
  char cameraState[160];
  NiPoint3 worldTranslate;
};
class NiCullingProcess {
public:
  struct Methods {
    void *cullMethods[25];
    void (*Process)(NiCullingProcess *, NiAVObject *);
  } *methods;
  char processState[16];
  const NiCamera *m_pkCamera;
};
class BSFadeNodeCuller : public NiCullingProcess {
  char cullerState[256];
};
class BSMultiBound;
class TESObjectREFR {};
class Actor : public TESObjectREFR {
public:
  char actorState[0x484];
  unsigned nVisFlags : 4;
};
extern NiAVObject *FUN_140405e50(const TESObjectREFR *);
extern bool FUN_14281ab00(const NiPoint3 &, NiCullingProcess &, BSMultiBound *);
class HighActorCuller {
  char operatorState[8];
  BSFadeNodeCuller Culler;
  class BSMultiBoundNode *spMBNode;
  BSMultiBound *spMB;
  BSMultiBoundSphere *spMBSphere;

public:
  virtual void Operate(Actor *apMob);
};

// src: PC_PDB_2019 0x140e92f70
void HighActorCuller::Operate(Actor *apMob) {
  NiAVObject *obj = FUN_140405e50(apMob);
  unsigned flags = 0;
  if (obj) {
    BSFadeNode *fade;
    if (obj->HasFlag(14) && (fade = obj->methods->IsFadeNode(obj)) != 0) {
      flags = 2;
      Culler.methods->Process(&Culler, obj);
      if (!(fade->fCurrentFade < 0.00001f))
        flags |= 4;
      if (!fade->HasFlag(39) && (flags & 4)) {
        flags |= 1;
        NiBound kbound = fade->m_kWorldBound;
        spMBSphere->methods->SetCenter(spMBSphere, kbound.center);
        const NiCamera *camera = Culler.m_pkCamera;
        BSMultiBound *bound = spMB;
        spMBSphere->Radius = kbound.radius;
        if (!FUN_14281ab00(camera->worldTranslate, Culler, bound)) {
          if (!fade->HasFlag(11))
            fade->m_uFlags |= 1ULL << 39;
          flags &= ~2u;
        }
      }
    } else
      obj->m_uFlags |= 1ULL << 39;
  }
  apMob->nVisFlags = flags;
}
}   // namespace f4m_140e92f70
