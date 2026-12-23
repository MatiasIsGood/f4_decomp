// src/f4staging/f4blk_140570000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <new>

// @f4 0x140574190
namespace f4m_140574190 {
void FUN_140574190(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140574190

// @f4 0x1405741f0
namespace f4m_1405741f0 {
void FUN_1405741f0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1405741f0

// @f4 0x140574250
namespace f4m_140574250 {
void FUN_140574250(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140574250

// @f4 0x1405742b0
namespace f4m_1405742b0 {
// Does nothing (an empty override or callback).
void FUN_1405742b0()
{
}
}   // namespace f4m_1405742b0

// @f4 0x1405742c0
namespace f4m_1405742c0 {
struct Obj {
    char m_pad_0x0[0x80];
    void* m_value;
};

void FUN_1405742c0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1405742c0

// @f4 0x1405742d0
namespace f4m_1405742d0 {
// An element of the array; 40 bytes, with a virtual destroy function at offset 0.
struct ExtraInstanceData // src: PDB 1.10.155
{
    virtual void Destroy(unsigned int flags) = 0; // src: reasoned
    unsigned char unused[32];
};

// The scratch allocator lives at offset 0 of the array.
struct BSScrapArrayAllocator // src: PDB 1.10.155
{
    void* unk00;
    void* data;
    unsigned int capacity;
    unsigned int unk14;
};

// Layout: allocator at 0, count at 0x18. // src: PDB 1.10.155
template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase
{
    bool SetSize(unsigned int aiNewSize);
};

bool FUN_141b112d0(BSScrapArrayAllocator* self, unsigned int count, unsigned int itemSize);
bool FUN_141b11360(BSScrapArrayAllocator* self, unsigned int minCount, unsigned int frontCount, unsigned int shiftCount, unsigned int backCount, unsigned int itemSize);
void FUN_1405735e0(BSTArray<ExtraInstanceData, BSScrapArrayAllocator>* self, unsigned int index, unsigned int count);
void FUN_1405736b0(BSTArray<ExtraInstanceData, BSScrapArrayAllocator>* self, unsigned int index, unsigned int count);

// Change the number of elements, growing or shrinking the backing block as needed.
bool BSTArray<ExtraInstanceData, BSScrapArrayAllocator>::SetSize(unsigned int aiNewSize) // src: PC_PDB_2019 0x1405742d0
{
    bool result = true;

    if (aiNewSize == 0)
    {
        char* pBuffer = static_cast<char*>(this->data);
        if (pBuffer != nullptr)
        {
            unsigned int iSize = this->size;
            if (iSize != 0)
            {
                for (uint64_t i = iSize; i != 0; --i)
                {
                    reinterpret_cast<ExtraInstanceData*>(pBuffer)->Destroy(0);
                    pBuffer += sizeof(ExtraInstanceData);
                }
            }
            this->size = 0;
        }
    }
    else
    {
        unsigned int iSize = this->size;
        if (aiNewSize == iSize)
        {
            result = true;
        }
        else
        {
            unsigned int uiAllocSize = this->capacity;
            if (aiNewSize > uiAllocSize)
            {
                bool allocated;
                if (uiAllocSize == 0)
                    allocated = FUN_141b112d0(this, aiNewSize, uiAllocSize + sizeof(ExtraInstanceData));
                else
                    allocated = FUN_141b11360(this, aiNewSize, iSize, 0, 0, sizeof(ExtraInstanceData));

                result = allocated;
                if (allocated)
                {
                    FUN_1405735e0(this, this->size, aiNewSize - this->size);
                }
            }
            else if (aiNewSize < iSize)
            {
                FUN_1405736b0(this, aiNewSize, iSize - aiNewSize);
            }
            else
            {
                FUN_1405735e0(this, this->size, aiNewSize - this->size);
            }
        }
    }

    if (result)
        this->size = aiNewSize;
    return result;
}
}   // namespace f4m_1405742d0

// @f4 0x1405743c0
namespace f4m_1405743c0 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_1405741f0(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_1405743c0(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_1405741f0(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_1405743c0

// @f4 0x1405746c0
namespace f4m_1405746c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1405746c0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405746c0

// @f4 0x140574710
namespace f4m_140574710 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140574710(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140574710

// @f4 0x140574760
namespace f4m_140574760 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The text of one quest instance.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSQuestInstanceText {
public:
    BGSQuestInstanceText();

    uint32_t instanceID;
    BSTArray stringData;
    BSTArray globalValues;
    uint16_t flags;
    uint8_t state;
};

// src: modding community (Buffout 4 PDB)
BGSQuestInstanceText::BGSQuestInstanceText() : instanceID(0), flags(0), state(0)
{
}
}   // namespace f4m_140574760

// @f4 0x1405747c0
namespace f4m_1405747c0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The text of one quest instance.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSQuestInstanceText {
public:
    BGSQuestInstanceText(uint32_t instanceID);

    uint32_t instanceID;
    BSTArray stringData;
    BSTArray globalValues;
    uint16_t flags;
    uint8_t state;
};

// src: modding community (Buffout 4 PDB)
BGSQuestInstanceText::BGSQuestInstanceText(uint32_t instanceID) : instanceID(instanceID), flags(0), state(0)
{
}
}   // namespace f4m_1405747c0

// @f4 0x140574880
namespace f4m_140574880 {
class BGSSaveFormBuffer;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);    // slot 17

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveFormID(uint32_t formID, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


#pragma pack(push, 1)
// src: PC_PDB_2019 (BGSSaveLoadFormHeader)
struct BGSSaveLoadFormHeader
{
    uint8_t cFormID[3];         // 00
    uint32_t uiChangeFlags;     // 03
    uint8_t pad07[0x10 - 0x07];
};
#pragma pack(pop)

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    // src: reasoned name (bit of the change flags saved with the form)
    bool GetChangeFlag(uint32_t bit) const { return (Header.uiChangeFlags >> bit) & 1; }

    BGSSaveLoadFormHeader Header;   // 18
    TESForm* pForm;                 // 28
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

class TESGlobal : public TESForm
{
};

// src: PC_PDB_2019 (BGSQuestInstanceText)
class BGSQuestInstanceText
{
public:
    // src: PC_PDB_2019 (BGSQuestInstanceText::StringData)
    struct StringData
    {
        uint32_t uiAliasID;             // 00
        uint32_t uiFullNameFormID;      // 04
    };

    // src: PC_PDB_2019 (BGSQuestInstanceText::GlobalValueData)
    struct GlobalValueData
    {
        const TESGlobal* pGlobal;       // 00
        float fValue;                   // 08
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    uint32_t uiID;                              // 00
    BSTArray<StringData> StringDataA;           // 08
    BSTArray<GlobalValueData> ValueDataA;       // 20
    uint16_t usJournalStage;                    // 38
    uint8_t ucJournalStageItem;                 // 3a
};

// src: PC_PDB_2019 0x140574880
void BGSQuestInstanceText::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->Write(uiID);
    {
        const BSTArray<StringData>* strings = &StringDataA;
        const uint32_t count = strings ? StringDataA.size : 0;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (uint32_t i = 0; i < count; ++i) {
            const StringData& data = (*strings)[i];
            apSaveGameBuffer->Write(data.uiAliasID);
            apSaveGameBuffer->SaveFormID(data.uiFullNameFormID, 0);
        }
    }
    {
        const BSTArray<GlobalValueData>* values = &ValueDataA;
        const uint32_t count = values ? ValueDataA.size : 0;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (uint32_t i = 0; i < count; ++i) {
            const GlobalValueData& data = (*values)[i];
            apSaveGameBuffer->SaveFormID(data.pGlobal, 0);
            apSaveGameBuffer->Write(data.fValue);
        }
    }
    apSaveGameBuffer->Write(usJournalStage);
    apSaveGameBuffer->Write(ucJournalStageItem);
}
}   // namespace f4m_140574880

// @f4 0x140574a50
namespace f4m_140574a50 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

// src: reasoned name (sets the thread's memory context form type, restored by hand)
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

// src: PC_PDB_2019 (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& formID);

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormData)
class BGSLoadFormData
{
public:
    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

class TESForm
{
public:
    virtual ~TESForm();

    // src: symbol map (TESForm::GetFormByNumericID)
    static TESForm* FUN_140152c90(uint32_t formID);

    uint8_t pad08[0x20 - 0x08];
};

class TESGlobal : public TESForm
{
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t count);

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 (BGSQuestInstanceText)
class BGSQuestInstanceText
{
public:
    // src: PC_PDB_2019 (BGSQuestInstanceText::StringData)
    struct StringData
    {
        uint32_t uiAliasID;             // 00
        uint32_t uiFullNameFormID;      // 04
    };

    // src: PC_PDB_2019 (BGSQuestInstanceText::GlobalValueData)
    struct GlobalValueData
    {
        const TESGlobal* pGlobal;       // 00
        float fValue;                   // 08
    };

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint32_t uiID;                              // 00
    BSTArray<StringData> StringDataA;           // 08
    BSTArray<GlobalValueData> ValueDataA;       // 20
    uint16_t usJournalStage;                    // 38
    uint8_t ucJournalStageItem;                 // 3a
};

// src: PC_PDB_2019 0x140574a50
void BGSQuestInstanceText::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    FormTypeScope scope(0x6c);
    apLoadGameBuffer->LoadDataEndian(&uiID, sizeof(uiID), sizeof(uiID));
    uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    StringDataA.SetSize(count);
    for (uint32_t i = 0; i < count; ++i) {
        StringData& data = StringDataA[i];
        apLoadGameBuffer->LoadDataEndian(&data.uiAliasID, sizeof(data.uiAliasID), sizeof(data.uiAliasID));
        apLoadGameBuffer->LoadFormID(data.uiFullNameFormID);
    }
    count = apLoadGameBuffer->LoadVariableSizedValue();
    ValueDataA.SetSize(count);
    for (uint32_t i = 0; i < count; ++i) {
        GlobalValueData& data = ValueDataA[i];
        uint32_t formID = 0;
        apLoadGameBuffer->LoadFormID(formID);
        data.pGlobal = dynamic_cast<TESGlobal*>(TESForm::FUN_140152c90(formID));
        apLoadGameBuffer->LoadDataEndian(&data.fValue, sizeof(data.fValue), sizeof(data.fValue));
    }
    apLoadGameBuffer->LoadDataEndian(&usJournalStage, sizeof(usJournalStage), sizeof(usJournalStage));
    apLoadGameBuffer->LoadDataEndian(&ucJournalStageItem, sizeof(ucJournalStageItem), sizeof(ucJournalStageItem));
    scope.Restore();
}
}   // namespace f4m_140574a50

// @f4 0x140574fc0
namespace f4m_140574fc0 {
// Adds an object and its value at +0x30 to the array at +0x20, with the thread's
// memory context (TLS +0x9c0) set to 0x6c while it runs.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ValueSource_FUN_140574fc0
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	float value;
};

struct ValueEntry_FUN_140574fc0
{
	ValueSource_FUN_140574fc0* source;
	float value;
};

struct ValueArray_FUN_140574fc0 : BSTArrayHeapAllocator, BSTArrayBase
{
	void push_back(const ValueEntry_FUN_140574fc0& a_entry)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
		uint32_t index = AddUninitialized(functor, capacity, sizeof(ValueEntry_FUN_140574fc0));
		if (index != 0xFFFFFFFF) {
			new (static_cast<ValueEntry_FUN_140574fc0*>(data) + index) ValueEntry_FUN_140574fc0(a_entry);
		}
	}
};

struct ContextSave_FUN_140574fc0
{
	explicit ContextSave_FUN_140574fc0(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct ValueList_FUN_140574fc0
{
	void FUN_140574fc0(ValueSource_FUN_140574fc0* a_source);

	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	ValueArray_FUN_140574fc0 entries;
};

void ValueList_FUN_140574fc0::FUN_140574fc0(ValueSource_FUN_140574fc0* a_source)
{
	ContextSave_FUN_140574fc0 save(0x6c);
	if (a_source) {
		ValueEntry_FUN_140574fc0 entry;
		entry.source = a_source;
		entry.value = a_source->value;
		entries.push_back(entry);
	}
	save.Restore();
}
}   // namespace f4m_140574fc0
