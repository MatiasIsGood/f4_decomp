// src/f4staging/f4blk_1402d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <string.h>

// @f4 0x1402d3000
namespace f4m_1402d3000 {
struct Object;

struct Member8_Object
{
	char data[0x20];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned int u28;
	unsigned int u2c;
	unsigned char u30;
};

void FUN_1401b2cf0();
void FUN_140140f00(void*);
void FUN_1401b30b0(Object*, unsigned __int64);

Object* FUN_1402d3000(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1401b2cf0();
	FUN_140140f00(&apThis->k8);
	apThis->u2c = 0x271000ff;
	apThis->u30 = 0;
	apThis->u28 = 0;
	FUN_1401b30b0(apThis, auiArg1);
	return apThis;
}
}   // namespace f4m_1402d3000

// @f4 0x1402d3050
namespace f4m_1402d3050 {
uint64_t FUN_141b42770();
uint64_t FUN_140140f00(uint64_t);
typedef uint64_t (*MemberCallback1402d3050_52)(uint64_t, uint64_t);

uint64_t FUN_1402d3050(uint64_t arg1, uint64_t arg2)
{
    FUN_141b42770();
    FUN_140140f00(arg1 + 0x8);
    const uint32_t value351 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value351;
    const uint8_t value451 = *reinterpret_cast<const uint8_t*>(arg2 + 0x2c);
    *reinterpret_cast<uint8_t*>(arg1 + 0x2c) = static_cast<uint8_t>(static_cast<uint32_t>(value451));
    const uint8_t value561 = *reinterpret_cast<const uint8_t*>(arg2 + 0x2d);
    *reinterpret_cast<uint8_t*>(arg1 + 0x2d) = static_cast<uint8_t>(static_cast<uint32_t>(value561));
    const uint16_t value631 = *reinterpret_cast<const uint16_t*>(arg2 + 0x2e);
    *reinterpret_cast<uint16_t*>(arg1 + 0x2e) = static_cast<uint16_t>(static_cast<uint32_t>(value631));
    const uint8_t value711 = *reinterpret_cast<const uint8_t*>(arg2 + 0x30);
    *reinterpret_cast<uint8_t*>(arg1 + 0x30) = static_cast<uint8_t>(static_cast<uint32_t>(value711));
    const uint64_t value781 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    (*reinterpret_cast<const MemberCallback1402d3050_52*>(value781 + 0x30))(arg1 + 0x8, arg2 + 0x8);
    return arg1;
}
}   // namespace f4m_1402d3050

// @f4 0x1402d30c0
namespace f4m_1402d30c0 {
void FUN_141b42850(void* dest, const void* source); // assigns the name string

// src: reasoned (a polymorphic member with an assignment in slot 6)
class Part_1402d30c0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Assign(const Part_1402d30c0* other); // slot 6

    uint8_t unk08[0x18];
};

// src: reasoned
struct Record_1402d30c0
{
    Record_1402d30c0& operator=(const Record_1402d30c0& other);

    uint8_t        name[8]; // 0x00
    Part_1402d30c0 part;    // 0x08
    uint32_t       value;   // 0x28
    bool           flag2C;  // 0x2C
    bool           flag2D;  // 0x2D
    uint16_t       unk2E;   // 0x2E
    bool           flag30;  // 0x30
};

// Assignment.
Record_1402d30c0& Record_1402d30c0::operator=(const Record_1402d30c0& other)
{
    FUN_141b42850(name, other.name);
    part.Assign(&other.part);
    value = other.value;
    flag2C = other.flag2C;
    flag2D = other.flag2D;
    unk2E = other.unk2E;
    flag30 = other.flag30;
    return *this;
}
}   // namespace f4m_1402d30c0

// @f4 0x1402d3120
namespace f4m_1402d3120 {
struct Object;
struct BGSInstanceNamingRules;
struct TBO_InstanceData;

struct Object
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
};

struct TBO_InstanceData
{
    virtual void vf0();
    virtual void* vf1();
};

struct RuleSet : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct StackObj30
{
    bool* m0;
    void** m8;
    TBO_InstanceData** m10;
    const BGSInstanceNamingRules* m18;
    const Object* m20;
    void* m28;
    bool* m30;
};

struct BGSInstanceNamingRules
{
    uint8_t pad0[0x20];
    int m20;
    uint8_t pad24[0x4];
    RuleSet pRuleSetA[10];

    bool FUN_1402d3120(const Object& arObj, TBO_InstanceData* apInstanceData, void* arOut) const;
};

void* FUN_140154b40(const void*, int);
int FUN_1402d37f0(void*, void*);

bool BGSInstanceNamingRules::FUN_1402d3120(const Object& arObj, TBO_InstanceData* apInstanceData, void* arOut) const
{
    bool bvalidName = false;
    if (apInstanceData == 0 || arObj.m1a != m20)
    {
        return false;
    }

    void* pkeywordForm = apInstanceData->vf1();
    if (pkeywordForm == 0)
    {
        pkeywordForm = FUN_140154b40(&arObj, 0x44574b43);
        if (pkeywordForm == 0)
        {
            return bvalidName;
        }
    }

    for (int i = 0; i < 10; ++i)
    {
        bool bok = false;
        StackObj30 tmp4;
        tmp4.m0 = &bok;
        tmp4.m8 = &pkeywordForm;
        tmp4.m10 = &apInstanceData;
        tmp4.m18 = this;
        tmp4.m20 = &arObj;
        tmp4.m28 = arOut;
        tmp4.m30 = &bvalidName;

        const RuleSet& rules = pRuleSetA[i];
        void* begin = rules.size == 0 ? 0 : rules.data;
        void* end = rules.size == 0 ? 0 : (uint8_t*)rules.data + (uint64_t)rules.size * 0x38;
        for (void* cur = begin; cur != end; cur = (uint8_t*)cur + 0x38)
        {
            if (FUN_1402d37f0(&tmp4, cur) != 1)
            {
                break;
            }
        }
    }

    return bvalidName;
}
}   // namespace f4m_1402d3120

// @f4 0x1402d32a0
namespace f4m_1402d32a0 {
// One record of the sorted table. Only the 16-bit sort key is read here; the
// record is 0x38 bytes and the key sits at offset 0x2e.
struct TableRecord {
    uint8_t bytes00[0x2e];
    uint16_t key;
    uint8_t bytes30[8];
};

// The table: a heap block and its capacity, then the live element count.
struct RecordTable {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_1402d5c00(RecordTable* table, uint32_t index);

// Finds where a key belongs in the sorted table, makes room for it and stores
// the key in the new record. Returns the record index.
uint32_t FUN_1402d32a0(RecordTable* table, uint16_t key)
{
    uint32_t index = 0;

    for (; index < table->base.size; ++index)
    {
        if (((TableRecord*)table->allocator.data)[index].key > key)
            break;
    }

    FUN_1402d5c00(table, index);
    ((TableRecord*)table->allocator.data)[index].key = key;
    return index;
}
}   // namespace f4m_1402d32a0

// @f4 0x1402d3310
namespace f4m_1402d3310 {
// addr: 0x1402d3310

// src: PC_PDB_2019 0x1402d3310
// src: public symbol name, PC_PDB_2019 0x1402d3310
// BGSInstanceNamingRules::MergeWith: merges every rule of the source form's ten rule sets into this
// form's own sets, remembers the form it merged from and marks this form as changed.

// The form base of every game object; only its change notification is used here.
class TESForm_1402d3310
{
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual void Unused40();
    virtual void Unused48();
    virtual void Unused50();
    virtual void Unused58();
    virtual void Unused60();
    virtual void MarkChanged(uint32_t auiFlags);   // 0x68
    virtual void Unused70();

    uint8_t aucUnk08[0x18];   // 0x08
};

// The engine's dynamic array: the allocator's block comes first, the element count after it.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() { return static_cast<T*>(Allocator::data); }
};

class BGSInstanceNamingRules_1402d3310;

// The capture of the rule merge visitor: the form to merge into and the rule set in progress.
struct RuleMergeContext_1402d3310
{
    BGSInstanceNamingRules_1402d3310* pForm;   // 0x00
    uint32_t* puiRuleSet;            // 0x08
};

class BGSInstanceNamingRules_1402d3310 : public TESForm_1402d3310
{
public:
    // One naming rule of a rule set.
    struct RuleData_1402d3310
    {
        void* pName;      // 0x00
        void* pUnk08;     // 0x08
        void* pUnk10;     // 0x10
        void* pUnk18;     // 0x18
        void* pUnk20;     // 0x20
        uint32_t uiUnk28; // 0x28
        uint8_t bUnk2C;   // 0x2c
        uint8_t bUnk2D;   // 0x2d
        uint16_t usUnk2E; // 0x2e
        uint8_t bUnk30;   // 0x30
        uint8_t bUnk31;   // 0x31
        uint32_t uiUnk34; // 0x34
    };

    typedef BSTArray<RuleData_1402d3310, BSTArrayHeapAllocator> RuleSet;

    uint32_t eType;            // 0x20
    RuleSet pRuleSetA[10];     // 0x28
    BSTArray<BGSInstanceNamingRules_1402d3310 const*, BSTArrayHeapAllocator> MergeSourceA;   // 0x118

    void FUN_1402d3310(BGSInstanceNamingRules_1402d3310 const& arSourceForm);   // MergeWith
};

// The save game manager, the singleton that decides whether a merge is recorded.
class BGSSaveLoadGame_1402d3310
{
public:
    uint8_t aucUnk00[0x360];   // 0x00
    uint32_t uiFlags360;       // 0x360
};

extern BGSSaveLoadGame_1402d3310* DAT_145a73360;

// The rule merge visitor, one rule at a time; it returns 1 when the rule was taken.
int FUN_1402d3ad0(RuleMergeContext_1402d3310& arContext, BGSInstanceNamingRules_1402d3310::RuleData_1402d3310 const& arRule);

inline bool TestFlagBit(uint32_t auiFlags, uint32_t auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

void BGSInstanceNamingRules_1402d3310::FUN_1402d3310(BGSInstanceNamingRules_1402d3310 const& arSourceForm)
{
    uint32_t uiruleset = 0;
    if (uiruleset < 10)
    {
        RuleMergeContext_1402d3310 kContext = { this, &uiruleset };
        do
        {
            RuleSet const& kRuleSet = arSourceForm.pRuleSetA[uiruleset];
            RuleData_1402d3310 const* pRule = kRuleSet.size == 0 ? nullptr : static_cast<RuleData_1402d3310 const*>(kRuleSet.data);
            RuleData_1402d3310 const* pRuleEnd = kRuleSet.size == 0 ? nullptr : static_cast<RuleData_1402d3310 const*>(kRuleSet.data) + kRuleSet.size;
            while (pRule != pRuleEnd)
            {
                if (FUN_1402d3ad0(kContext, *pRule) != 1)
                    break;
                ++pRule;
            }
        } while (++uiruleset < 10);
    }

    // Bit 1 of the save manager's flag word: merges are not recorded while it is set.
    if (!TestFlagBit(DAT_145a73360->uiFlags360, 1))
    {
        BSTArray<BGSInstanceNamingRules_1402d3310 const*, BSTArrayHeapAllocator>& kSources = MergeSourceA;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&kSources);
        uint32_t uiIndex = kSources.BSTArrayBase::AddUninitialized(kFunctor, kSources.capacity,
            sizeof(BGSInstanceNamingRules_1402d3310 const*));
        BGSInstanceNamingRules_1402d3310 const** ppItem =
            &static_cast<BGSInstanceNamingRules_1402d3310 const**>(kSources.data)[uiIndex];
        if (ppItem)
            *ppItem = &arSourceForm;

        MarkChanged(0x80000000);
    }
}
}   // namespace f4m_1402d3310

// @f4 0x1402d3420
namespace f4m_1402d3420 {
void FUN_140d09aa0(void* stream, void* elem, int flag);
void FUN_140d09c70(void* stream, uint32_t count);

class BGSInstanceNamingRules {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void FUN_1402d3420(void* stream);

    char pad08[0x110];
    BSTArrayHeapAllocator storage;
    BSTArrayBase countInfo;
};
void BGSInstanceNamingRules::FUN_1402d3420(void* stream)
{
    BSTArrayHeapAllocator* arr = &storage;
    uint32_t count = arr ? countInfo.size : 0;
    FUN_140d09c70(stream, count);
    size_t offset = 0;
    for (uint32_t i = 0; i < count; ++i, offset += sizeof(void*))
        FUN_140d09aa0(stream, *reinterpret_cast<void**>(static_cast<char*>(storage.data) + offset), 0);
}
}   // namespace f4m_1402d3420

// @f4 0x1402d34a0
#pragma push_macro("BGSInstanceNamingRules_1402d34a0")
#pragma push_macro("BGSLoadFormBuffer_1402d34a0")
#pragma push_macro("BGSLoadFormData_1402d34a0")
#pragma push_macro("BGSLoadGameBuffer_1402d34a0")
#pragma push_macro("BSTArray_1402d34a0")
#pragma push_macro("TESForm_1402d34a0")
namespace f4m_1402d34a0 {
// addr: 0x1402d34a0
// src: PC_PDB_2019 0x1402d34a0
// src: public symbol BGSInstanceNamingRules::LoadGame

#define TESForm_1402d34a0 TESForm
#define BGSInstanceNamingRules_1402d34a0 BGSInstanceNamingRules
#define BGSLoadGameBuffer_1402d34a0 BGSLoadGameBuffer
#define BGSLoadFormData_1402d34a0 BGSLoadFormData
#define BGSLoadFormBuffer_1402d34a0 BGSLoadFormBuffer
#define BSTArray_1402d34a0 BSTArray

class TESForm_1402d34a0
{
public:
	virtual ~TESForm_1402d34a0();
	static TESForm_1402d34a0* GetFormByNumericID(unsigned int auiFormID);
};

class BGSLoadGameBuffer_1402d34a0
{
public:
	unsigned int LoadVariableSizedValue();
	bool LoadFormID(unsigned int& aruiFormID);

	template <class T>
	bool LoadFormID(T*& arpForm)
	{
		unsigned int uiFormID = 0;
		bool bResult = LoadFormID(uiFormID);
		arpForm = dynamic_cast<T*>(TESForm_1402d34a0::GetFormByNumericID(uiFormID));
		return bResult;
	}
};

class BGSLoadFormData_1402d34a0
{
public:
	char pad[40];
};

class BGSLoadFormBuffer_1402d34a0 : public BGSLoadGameBuffer_1402d34a0, public BGSLoadFormData_1402d34a0
{
};

template <class T, class Allocator>
class BSTArray_1402d34a0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	bool SetSize(unsigned int auiSize);

	T* GetBuffer()
	{
		return static_cast<T*>(data);
	}

	T& operator[](unsigned int auiIndex)
	{
		return GetBuffer()[auiIndex];
	}
};

class BGSInstanceNamingRules_1402d34a0 : public TESForm_1402d34a0
{
public:
	virtual void FUN_1402d34a0(BGSLoadFormBuffer_1402d34a0* apLoadGameBuffer);

	char pad_0008[0x118 - 0x08];
	BSTArray_1402d34a0<const BGSInstanceNamingRules_1402d34a0*, BSTArrayHeapAllocator> MergeSourceA;
};

void BGSInstanceNamingRules_1402d34a0::FUN_1402d34a0(BGSLoadFormBuffer_1402d34a0* apLoadGameBuffer)
{
	unsigned int uiCount = apLoadGameBuffer->LoadVariableSizedValue();
	MergeSourceA.SetSize(uiCount);

	for (unsigned int i = 0; i < uiCount; ++i)
	{
		apLoadGameBuffer->LoadFormID(MergeSourceA[i]);
	}
}
}   // namespace f4m_1402d34a0
#pragma pop_macro("BGSInstanceNamingRules_1402d34a0")
#pragma pop_macro("BGSLoadFormBuffer_1402d34a0")
#pragma pop_macro("BGSLoadFormData_1402d34a0")
#pragma pop_macro("BGSLoadGameBuffer_1402d34a0")
#pragma pop_macro("BSTArray_1402d34a0")
#pragma pop_macro("TESForm_1402d34a0")

// @f4 0x1402d3550
namespace f4m_1402d3550 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// The buffer a saved form is read from.  src: modding community (Buffout 4 PDB)
class BGSLoadFormBuffer;

// The rules that name an object from its mods.  src: RTTI
class BGSInstanceNamingRules {
public:
    // BGSInstanceNamingRules::MergeWith  // src: modding community (Buffout 4 PDB)
    void FUN_1402d3310(BGSInstanceNamingRules& other);
    // BGSInstanceNamingRules::InitLoadGame  // src: modding community (Buffout 4 PDB)
    void InitLoadGame(BGSLoadFormBuffer* buffer);

    uint8_t pad000[0x118];  // src: reasoned (the merged rules start at +0x118)
    PointerArray<BGSInstanceNamingRules> mergeRules;
};

// Merges in every rules object of the list.
void BGSInstanceNamingRules::InitLoadGame(BGSLoadFormBuffer*)
{
    for (BGSInstanceNamingRules* rules : mergeRules) {
        if (rules) {
            FUN_1402d3310(*rules);
        }
    }
}
}   // namespace f4m_1402d3550

// @f4 0x1402d35c0
namespace f4m_1402d35c0 {
// Releases the array's entries.  src: traced callee
extern "C" void FUN_1402d4f00(void* self, void* pOut);

// The instance naming rules.  src: RTTI (BGSInstanceNamingRules)
struct BGSInstanceNamingRules {
    uint8_t m_pad000[0x118];
    BSTArrayHeapAllocator m_allocator;   // +0x118
    BSTArrayBase m_base;                 // +0x128
};

// Releases the rule array.  src: RTTI (BGSInstanceNamingRules, virtual slot 21)
void FUN_1402d35c0(BGSInstanceNamingRules* self)
{
    uint64_t uOut;
    FUN_1402d4f00(self, &uOut);

    BSTArrayHeapAllocator* pAllocator = &self->m_allocator;
    if (pAllocator->data) {
        pAllocator->Deallocate();
        ((BSTArrayBase*)((char*)pAllocator + 0x10))->size = 0;
    }
}
}   // namespace f4m_1402d35c0

// @f4 0x1402d3610
namespace f4m_1402d3610 {
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(void* source);
};

struct Entry
{
    uint8_t unknown000[8];
    Element element;
    uint8_t unknown010[0x28];
};

struct ItemArray
{
    Entry* entries;
    uint8_t unknown008[8];
    uint32_t count;
};

class Processor
{
public:
    uint32_t FUN_1402d3610(ItemArray* array);
    void* source;
};

uint32_t Processor::FUN_1402d3610(ItemArray* array)
{
    Entry* begin = array->count == 0 ? 0 : array->entries;
    Entry* end = array->count == 0 ? 0 : array->entries + array->count;
    for (Entry* entry = begin; entry != end; ++entry)
    {
        entry->element.unknown020(source);
    }
    return 1;
}
}   // namespace f4m_1402d3610

// @f4 0x1402d3690
namespace f4m_1402d3690 {
// The handler interface whose fourth slot is invoked.
struct Handler
{
    virtual void slot0();     // 0x00
    virtual void slot1();     // 0x08
    virtual void slot2();     // 0x10
    virtual void slot3();     // 0x18
    virtual void slot4(void* value);   // 0x20
};

// The second input embeds the handler at +0x08.
struct Holder
{
    unsigned char pad08[8];
    Handler handler;          // 0x08
};

// The first input's first member points at a node with a value.
struct Node
{
    void* value;              // 0x00
};

struct Source
{
    Node* node;               // 0x00
};

// Forwards the source value to the holder's handler.
extern "C" int32_t FUN_1402d3690(Source* source, Holder* holder)
{
    holder->handler.slot4(source->node->value);
    return 1;
}
}   // namespace f4m_1402d3690

// @f4 0x1402d36c0
namespace f4m_1402d36c0 {
void FUN_140140f30(uint64_t);
void FUN_141b427e0(uint64_t);
void FUN_141b111f0(uint64_t);

uint64_t FUN_1402d36c0(uint64_t argument1,int64_t *argument2)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument2;
  if (value1 != 0) {
    if (*(uint32_t *)(argument2 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument2 + 2);
      do {
        FUN_140140f30((uint64_t)(value1 + 8));
        FUN_141b427e0((uint64_t)(value1));
        value1 = value1 + 0x38;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b111f0((uint64_t)(argument2));
    *(uint32_t *)(argument2 + 2) = 0;
  }
  return 1;
}
}   // namespace f4m_1402d36c0

// @f4 0x1402d3730
namespace f4m_1402d3730 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

// Payload of an entry; torn down by FUN_140140f30.
struct EntryData
{
    uint8_t bytes[0x30];
};

void FUN_140140f30(EntryData* data);
void FUN_141b427e0(FixedString* name);

// A named 0x38-byte array element.
struct NamedEntry
{
    FixedString name;  // 0x00
    EntryData data;    // 0x08

    ~NamedEntry()
    {
        FUN_140140f30(&data);
        FUN_141b427e0(&name);
    }
};

// BSTArray<NamedEntry>: the shared heap block followed by the element count.
struct NamedEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    NamedEntry* items() const { return static_cast<NamedEntry*>(data); }

    int FUN_1402d3730();
};

// Destroys count elements starting at elements.
inline void DestroyElements(NamedEntry* elements, uint32_t count)
{
    for (uint32_t index = 0; index < count; ++index)
        elements[index].~NamedEntry();
}

// Destroys every element and frees the block; always reports success.
int NamedEntryArray::FUN_1402d3730()
{
    if (data)
    {
        DestroyElements(items(), size);
        Deallocate();
        size = 0;
    }
    return 1;
}
}   // namespace f4m_1402d3730

// @f4 0x1402d3a70
namespace f4m_1402d3a70 {
struct VirtualObject
{
    virtual void unknown000();
    virtual bool unknown008(void* context, void* value);
};

struct VirtualTarget
{
    uint8_t unknown000[0x8];
    VirtualObject object;
};

struct Holder
{
    VirtualTarget* target;
};

struct Object
{
    uint8_t* result;
    Holder* holder;
    void** argument;
};

bool FUN_1402d3a70(Object* object, void* context)
{
    Holder* holder = object->holder;
    VirtualTarget* target = holder->target;
    bool succeeded = target->object.unknown008(context, *object->argument);
    *object->result = succeeded;
    return *object->result != 0;
}
}   // namespace f4m_1402d3a70

// @f4 0x1402d3ad0
namespace f4m_1402d3ad0 {
struct Payload_1402d3ad0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void Assign(const Payload_1402d3ad0* other);
    uint8_t unk08Fields[0x18];
};

struct Entry_1402d3ad0 {
    void* ref;
    Payload_1402d3ad0 payload;
    uint32_t unk28;
    uint8_t unk2c;
    uint8_t unk2d;
    uint16_t key;
    uint8_t flag;
};

class Table_1402d3ad0 : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;
};

struct Container_1402d3ad0 {
    uint8_t unk00[0x28];
    Table_1402d3ad0 tables[1];
};

struct Owner_1402d3ad0 {
    Container_1402d3ad0* container;
    uint32_t* tableIndex;
};

extern "C" void FUN_1402d5c00(Table_1402d3ad0* table, uint32_t index);
extern "C" void FUN_141b42850(void** dest, void** source);

// src: PC_PDB_2019 0x1402d3ad0
int FUN_1402d3ad0(Owner_1402d3ad0* owner, Entry_1402d3ad0* entry)
{
    uint16_t key = entry->key;
    uint32_t index = 0;
    Table_1402d3ad0* table = &owner->container->tables[*owner->tableIndex];
    uint32_t count = table->base.size;
    for (; index < count; ++index) {
        if (((Entry_1402d3ad0*)table->data)[index].key > key)
            break;
    }
    FUN_1402d5c00(table, index);
    ((Entry_1402d3ad0*)table->data)[index].key = key;

    uint32_t tableNumber = *owner->tableIndex;
    Table_1402d3ad0* current = &owner->container->tables[tableNumber];
    uint64_t scaled = (uint64_t)tableNumber * 3;
    if (index < *(uint32_t*)((uint8_t*)owner->container + scaled * 8 + 0x38)) {
        Entry_1402d3ad0* slot = (Entry_1402d3ad0*)(*(uintptr_t*)((uint8_t*)owner->container + scaled * 8 + 0x28) + (uintptr_t)index * 0x38);
        FUN_141b42850(&slot->ref, &entry->ref);
        slot->payload.Assign(&entry->payload);
        slot->unk28 = entry->unk28;
        slot->unk2c = entry->unk2c;
        slot->unk2d = entry->unk2d;
        slot->key = entry->key;
        slot->flag = entry->flag;
        Table_1402d3ad0* last = &owner->container->tables[*owner->tableIndex];
        ((Entry_1402d3ad0*)last->data)[index].flag = 1;
    }
    return 1;
}
}   // namespace f4m_1402d3ad0

// @f4 0x1402d3bf0
namespace f4m_1402d3bf0 {
class BGSInstanceNamingRules; // src: PDB 1.10.155

void FUN_1402d3310(BGSInstanceNamingRules* apTarget, const BGSInstanceNamingRules* apSource);

// Closure run for every rule set while merging; captures the rule set it merges into.
// src: PDB 1.10.155 (lambda_aa119120cd2552c89cbe341dd0beed52)
struct lambda_aa119120cd2552c89cbe341dd0beed52
{
	BGSInstanceNamingRules* pTarget;

	__int64 operator()(const BGSInstanceNamingRules* apSource) const;
};

// Merges another rule set into the captured one and reports the walk as continuing.
__int64 lambda_aa119120cd2552c89cbe341dd0beed52::operator()(const BGSInstanceNamingRules* apSource) const
{
	if (apSource != nullptr)
		FUN_1402d3310(pTarget, apSource);
	return 1;
}
}   // namespace f4m_1402d3bf0

// @f4 0x1402d3c20
namespace f4m_1402d3c20 {
// addr: 0x1402d3c20

// src: public symbol name, PC_PDB_2019 0x1402d3c20
// <lambda_915ea2a94c5821c3c3831bc98b3d0a1c>::operator() (Shared/TESForms/Gameplay/BGSInstanceNamingRules.cpp):
// removes every rule marked for removal from one rule set.

namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult_1402d3c20
{
    kStop_1402d3c20 = 0,
    kContinue_1402d3c20 = 1
};
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>, only what this function uses)
template <class T, class Allocator>
class BSTArray_1402d3c20 : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 (iterator over the array's items)
    class iterator_1402d3c20
    {
    public:
        iterator_1402d3c20(BSTArray_1402d3c20& arArray, unsigned int auiIndex) : pItem(arArray.size == 0 ? 0 : (T*)arArray.data + auiIndex) {}
        iterator_1402d3c20(BSTArray_1402d3c20& arArray) : pItem(arArray.size == 0 ? 0 : (T*)arArray.data + arArray.size) {}
        ~iterator_1402d3c20() {}

        bool operator!=(const iterator_1402d3c20& aOther) const { return pItem != aOther.pItem; }
        T* operator->() const { return pItem; }
        iterator_1402d3c20& operator++()
        {
            ++pItem;
            return *this;
        }

        T* pItem;
    };

    // BSTArray::Remove
    void FUN_1402d5d50(unsigned int auiIndex, unsigned int auiCount) throw();
};

// src: PC_PDB_2019
class BGSInstanceNamingRules_1402d3c20
{
public:
    // src: PC_PDB_2019 (one naming rule, only what this function uses)
    class RuleData_1402d3c20
    {
    public:
        char pad00[0x30];
        bool bRemove;    // 30
        char pad31[0x7];
    };
};

typedef BSTArray_1402d3c20<BGSInstanceNamingRules_1402d3c20::RuleData_1402d3c20, BSTArrayHeapAllocator> RuleDataArray_1402d3c20;

// src: PC_PDB_2019 (the lambda object, it captures nothing used here)
class Lambda_1402d3c20
{
public:
    BSContainer::ForEachResult_1402d3c20 FUN_1402d3c20(RuleDataArray_1402d3c20& arRuleSet) const;
};

BSContainer::ForEachResult_1402d3c20 Lambda_1402d3c20::FUN_1402d3c20(RuleDataArray_1402d3c20& arRuleSet) const
{
    RuleDataArray_1402d3c20::iterator_1402d3c20 it(arRuleSet, 0);
    while (true && it != RuleDataArray_1402d3c20::iterator_1402d3c20(arRuleSet)) {
        if (it->bRemove) {
            unsigned int uiIndex = (unsigned int)(it.pItem - (BGSInstanceNamingRules_1402d3c20::RuleData_1402d3c20*)arRuleSet.data);
            arRuleSet.FUN_1402d5d50(uiIndex, 1);
            it = RuleDataArray_1402d3c20::iterator_1402d3c20(arRuleSet, uiIndex);
        } else {
            ++it;
        }
    }
    return BSContainer::kContinue_1402d3c20;
}
}   // namespace f4m_1402d3c20

// @f4 0x1402d3d60
namespace f4m_1402d3d60 {
// Current write position inside the shared instance-naming buffer.
extern char* DAT_1458e2e80;

// Appends a piece of text to the shared instance-naming buffer, taking the
// length from the source when the caller passes none. Provenance: reasoned
// name from the nearby BGSInstanceNamingRules symbols.
void FUN_1402d3d60(const char* apSource, rsize_t auiSourceLen,
                   bool abPrefixWithDelimiter)
{
    char* pcDestination;

    if (abPrefixWithDelimiter) {
        *DAT_1458e2e80 = 9;
        pcDestination = ++DAT_1458e2e80;
    } else {
        pcDestination = DAT_1458e2e80;
    }

    if (auiSourceLen == 0)
        auiSourceLen = strlen(apSource);

    memcpy_s(pcDestination, auiSourceLen, apSource, auiSourceLen);
    DAT_1458e2e80 += auiSourceLen;
}
}   // namespace f4m_1402d3d60

// @f4 0x1402d3de0
namespace f4m_1402d3de0 {
// <lambda_24a47a5a9de3211060debabf5c36fa47>::operator()  // src: PDB 1.10.155
// Walks every rule of the ten instance-naming rule sets and stops as soon as
// the per-rule visitor reports that it no longer wants entries.

// BGSInstanceNamingRules::RuleData (56 bytes)  // src: PDB 1.10.155
struct RuleData
{
    char data[0x38];
};

// BGSInstanceNamingRules::RuleSet (BSTArray<RuleData, BSTArrayHeapAllocator>)  // src: PDB 1.10.155
struct RuleSet : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct BGSInstanceNamingRules
{
    char pad00[0x1a];
    unsigned char cFormType;   // 0x1a  src: PDB 1.10.155 (TESForm::cFormType)
    char pad1B[0x0d];
    RuleSet pRuleSetA[10];     // 0x28  src: PDB 1.10.155
};

struct TESForm
{
    void* __vftable;  // 0x00
};

// The state handed to each per-rule visitor.  src: reasoned
struct RulePieceVisit
{
    BGSInstanceNamingRules** ppInr;      // 0x00
    unsigned int* puiCurrentPiece;       // 0x08
    void* __vftable;                     // 0x10
};

// <lambda_eec7ad35124284c478f03556ad053f99>::operator()  // src: PDB 1.10.155
int FUN_1402d3ef0(RulePieceVisit* apVisit, RuleData* apData);

int FUN_1402d3de0(TESForm* apForm, BGSInstanceNamingRules* apRules)
{
    unsigned int uiCurrentPiece = 0;
    if (apRules != nullptr && apRules->cFormType == 0x93)
    {
        BGSInstanceNamingRules* pInr = apRules;
        do
        {
            RulePieceVisit visit;
            visit.ppInr = &pInr;
            visit.puiCurrentPiece = &uiCurrentPiece;
            visit.__vftable = apForm->__vftable;

            RuleSet& rules = pInr->pRuleSetA[uiCurrentPiece];
            RuleData* pBuffer;
            if (rules.size == 0)
                pBuffer = nullptr;
            else
                pBuffer = static_cast<RuleData*>(rules.data);
            RuleData* pEnd;
            if (rules.size == 0)
                pEnd = nullptr;
            else
                pEnd = static_cast<RuleData*>(rules.data) + rules.size;
            for (; pBuffer != pEnd; ++pBuffer)
            {
                if (FUN_1402d3ef0(&visit, pBuffer) != 1)
                    break;
            }
        } while (++uiCurrentPiece != 10);
    }
    return 1;
}
}   // namespace f4m_1402d3de0

// @f4 0x1402d3ef0
namespace f4m_1402d3ef0 {
// Writes one tab-separated text line for a record (form name, editor text,
// id, number, localized text, list entry, kind name, value) into a scratch
// buffer and sends it to the output stream, then a line break.

class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* manager, int* initState);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

class BSString
{
public:
    BSString() : data(0), size(0), capacity(0) {}
    char*    data;
    uint16_t size;
    uint16_t capacity;
};

int FormatBSString(BSString* out, const char* fmt, ...);
extern "C" __declspec(dllimport) char* _itoa(int value, char* buffer, int radix);
int FormatTextBuffer(char* buffer, uint64_t size, const char* fmt, ...);

namespace detail
{
    template <class T, bool I>
    class BSFixedString
    {
    public:
        void* data;
    };
}

const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& text);

struct ScrapBuffer
{
    char* data;
};

void FUN_141b0ecc0(ScrapBuffer* buffer, uint64_t size, uint32_t alignment);
void FUN_141b0ed40(ScrapBuffer* buffer);

class ListEntry
{
public:
    virtual uint32_t GetCount();
    virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual const char* GetName(uint32_t index);   // +0x38
};

class ListOwner
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual ListEntry* GetList();                    // +0x38
};

class NamedObject
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56();
    virtual uint32_t GetNameLength();               // +0x1C8
    virtual const char* GetName();                  // +0x1D0

    void*    owner;
    void*    files;
    uint64_t flags;
    uint8_t  kind;                                  // +0x20
};

class OutStream
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void Write(const void* data, uint64_t size, uint64_t* written);   // +0x40

    uint32_t mode;
    uint32_t flags;                                 // +0x0C
};

struct OutFile
{
    OutStream* stream;
};

struct LineContext
{
    NamedObject** object;
    uint32_t*     id;
    OutFile*      file;
};

struct RecordSub
{
    void*     vtable;
    void*     owner;
    void**    entries;
    uint32_t  entryCount;
};

struct Record
{
    detail::BSFixedString<char, true> text;   // +0x00
    RecordSub sub;                            // +0x08
    float     value;                          // +0x28
    uint8_t   entryIndex;                     // +0x2C
    uint8_t   kindIndex;                      // +0x2D
    uint16_t  number;                         // +0x2E
};

extern void* DAT_1458cf080;
extern char* DAT_1458e2e80;
extern const char* DAT_1436e0d88[];
extern "C" const char DAT_142c4bde0[];
extern "C" const char DAT_142c4bb83[];
extern "C" const char DAT_142c6d088[];
extern "C" const char DAT_142c6d3b8[];

const char* FUN_14010e700(void* handler, uint8_t kind);
ListOwner* FUN_140151b70(uint8_t kind);
void FUN_1402d4d50(RecordSub* sub, bool* out);

static inline void AddText(const char* text, uint64_t length)
{
    if (!length)
        length = strlen(text);
    memcpy_s(DAT_1458e2e80, length, text, length);
    DAT_1458e2e80 += length;
}

static inline void AddField(const char* text, uint64_t length)
{
    *DAT_1458e2e80 = '\t';
    ++DAT_1458e2e80;
    AddText(text, length);
}

static inline char* FormatValue(float number)
{
    BSString text;
    FormatBSString(&text, "%.4f", (double)number);
    return text.data;
}

int FUN_1402d3ef0(LineContext* context, Record* record)
{
    uint64_t written;
    ScrapBuffer buffer;
    char numberText[8];
    FUN_141b0ecc0(&buffer, 0x200, 8);
    DAT_1458e2e80 = buffer.data;

    uint8_t kind = (*context->object)->kind;
    AddText(FUN_14010e700(DAT_1458cf080, kind), 0);
    uint64_t length = (*context->object)->GetNameLength();
    AddField((*context->object)->GetName(), length);

    char idText[4] = { 0 };
    FormatTextBuffer(idText, 4, DAT_142c4bde0, *context->id);
    AddField(idText, 0);

    _itoa(record->number, numberText, 10);
    AddField(numberText, 0);

    AddField(GetTextAfterLocalizationId_1401b2e10(record->text), 0);

    ListOwner* owner = FUN_140151b70((*context->object)->kind);
    ListEntry* list;
    uint32_t index;
    if (owner && (list = owner->GetList()) != 0 && (index = record->entryIndex) < list->GetCount())
    {
        AddField(list->GetName(index), 0);
        AddField(DAT_1436e0d88[record->kindIndex], 0);
        char* data = FormatValue(record->value);
        AddField(data ? data : DAT_142c4bb83, 0);
        if (data)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, data, false);
        }
    }
    else
    {
        AddField(DAT_142c6d088, 1);
        AddField(DAT_142c6d088, 1);
        AddField(DAT_142c6d088, 1);
    }

    bool extra;
    FUN_1402d4d50(&record->sub, &extra);

    written = 0;
    OutStream* stream = context->file->stream;
    if (stream->flags & 1)
        stream->Write(buffer.data, DAT_1458e2e80 - buffer.data, &written);
    stream = context->file->stream;
    if (stream->flags & 1)
        stream->Write(DAT_142c6d3b8, 2, &written);

    FUN_141b0ed40(&buffer);
    return 1;
}
}   // namespace f4m_1402d3ef0
