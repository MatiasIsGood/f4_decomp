// src/f4staging/f4blk_140570000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x140576020
namespace f4m_140576020 {
struct BGSQuestInstanceText_StringData;  // BGSQuestInstanceText::StringData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>
struct BGSQuestInstanceText_StringDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140576020();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSQuestInstanceText_StringDataArray::FUN_140576020()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140576020

// @f4 0x1405760d0
namespace f4m_1405760d0 {
struct FUN_1405760d0_Object {
    uint8_t base[0x10];
    void* buffer;
};

void FUN_141b0f450(void* pool, void* flag);
void FUN_141b0f2e0(void* pool, void* block, int alignment);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Frees the object's buffer through the pool allocator and clears the pointer.
void FUN_1405760d0(FUN_1405760d0_Object* object)
{
    void* buffer = object->buffer;
    if (buffer) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, buffer, 0);
        object->buffer = 0;
    }
}
}   // namespace f4m_1405760d0

// @f4 0x140576270
namespace f4m_140576270 {
struct Identifier_140576270 {
    void* data;
};

extern "C" void* DAT_1459da720;
extern "C" void* DAT_1459da728;
extern "C" void* DAT_1459da730;
extern "C" void* DAT_143715a90;

void FUN_141b41d40(Identifier_140576270* self, const char* text);
void FUN_141b41e60(Identifier_140576270* self);
void* FUN_140576790(void* context, void* arg3, void* arg4);
void* FUN_1405769a0(void* context, void* arg3, void* arg4);
void* FUN_140576af0(void* context, void* arg3, void* arg4);

void* FUN_140576270(void* context, const char* name, void* arg3, void* arg4)
{
    void* result = 0;
    if (name != 0 && arg4 != 0) {
        Identifier_140576270 identifier;
        FUN_141b41d40(&identifier, name);
        void* key = identifier.data;
        void* handler;
        bool found = true;
        if (key == DAT_1459da720)
            handler = FUN_140576790(context, arg3, arg4);
        else if (key == DAT_1459da728)
            handler = FUN_1405769a0(context, arg3, arg4);
        else if (key == DAT_1459da730 && arg3 != 0)
            handler = FUN_140576af0(context, arg3, arg4);
        else
            found = false;
        if (found)
            result = handler == 0 ? DAT_143715a90 : handler;
        FUN_141b41e60(&identifier);
    }
    return result;
}
}   // namespace f4m_140576270

// @f4 0x1405764c0
namespace f4m_1405764c0 {
uint64_t FUN_140152c90(uint32_t);

uint32_t FUN_1405764c0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    if (!(value2 != value1)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
        const uint64_t callResult1 = FUN_140152c90(value3);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
        return 0;
    }
    return 1;
}
}   // namespace f4m_1405764c0

// @f4 0x140576560
namespace f4m_140576560 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_140576560(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_140576560

// @f4 0x1405765d0
namespace f4m_1405765d0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1405765d0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1405765d0

// @f4 0x140576630
namespace f4m_140576630 {
struct BGSQuestInstanceText_GlobalValueData;  // BGSQuestInstanceText::GlobalValueData

// BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>
struct BGSQuestInstanceText_GlobalValueDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSQuestInstanceText_GlobalValueDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSQuestInstanceText::GlobalValueData) */);
}
}   // namespace f4m_140576630

// @f4 0x140576670
namespace f4m_140576670 {
struct BGSQuestInstanceText_StringData;  // BGSQuestInstanceText::StringData

// BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>
struct BGSQuestInstanceText_StringDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSQuestInstanceText_StringDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BGSQuestInstanceText::StringData) */);
}
}   // namespace f4m_140576670

// @f4 0x1405766b0
namespace f4m_1405766b0 {
struct BGSQuestInstanceText_GlobalValueData;  // BGSQuestInstanceText::GlobalValueData

// BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>
struct BGSQuestInstanceText_GlobalValueDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSQuestInstanceText_GlobalValueDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405766b0

// @f4 0x1405766e0
namespace f4m_1405766e0 {
struct BGSQuestInstanceText_StringData;  // BGSQuestInstanceText::StringData

// BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>
struct BGSQuestInstanceText_StringDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSQuestInstanceText_StringDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405766e0

// @f4 0x140576c80
namespace f4m_140576c80 {
struct NiRTTI
{
    const char* name;
    const NiRTTI* baseRTTI;
};

class NiObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual const NiRTTI* GetRTTI() const;
};

extern NiRTTI DAT_1459da838;
extern NiRTTI DAT_1458e29a8;



// Returns the object when its exact runtime type is one of two classes, else null.
NiObject* FUN_140576c80(NiObject* object)
{
    NiObject* result = 0;
    if (object)
    {
        if (object->GetRTTI()->name == DAT_1459da838.name || object->GetRTTI()->name == DAT_1458e29a8.name)
            result = object;
    }
    return result;
}
}   // namespace f4m_140576c80

// @f4 0x140576cd0
namespace f4m_140576cd0 {
// src: PC_PDB_2019 0x140576cd0

// An interned string: the pointer alone identifies the text, so two fixed strings
// are equal when they name the same pooled text.
class BSFixedString
{
public:
    const char* data;

    bool operator==(const BSFixedString& arRhs) const { return data == arRhs.data; }
};

class TESQuest;

// The alias type names, shared by every alias of that kind.
extern BSFixedString DAT_1459da838;
extern BSFixedString DAT_1458e29a8;

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual void InitItem(TESQuest* apOwningQuest);
    virtual void Unk02();
    virtual const BSFixedString& QType() const;

    BSFixedString AliasName;      // 0x08
    TESQuest* pOwningQuest;       // 0x10
    unsigned int uiAliasID;       // 0x18
    unsigned int uiFlags;         // 0x1c
    unsigned short eFillType;     // 0x20
};

class BGSRefAlias : public BGSBaseAlias
{
public:
    static BGSRefAlias const* IsRefAlias(BGSBaseAlias const* apBase);
};

BGSRefAlias const* BGSRefAlias::IsRefAlias(BGSBaseAlias const* apBase)
{
    BGSRefAlias const* pResult = NULL;
    if (apBase != NULL)
    {
        if (apBase->QType() == DAT_1459da838 || apBase->QType() == DAT_1458e29a8)
            pResult = (BGSRefAlias const*)apBase;
    }
    return pResult;
}
}   // namespace f4m_140576cd0

// @f4 0x140576d40
namespace f4m_140576d40 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class BGSKeyword;

class BGSLocation {
public:
	// One keyword attached to a location and its value: 16 bytes, a keyword pointer then a float
	// (layout inferred from the element size and the default constructor this function inlines;
	// field names and the float type are not PDB facts).
	struct KEYWORD_DATA {
		KEYWORD_DATA() : pKeyword(NULL), fData(0.0f) {}

		BGSKeyword* pKeyword;
		float fData;
	};
};

// The heap allocator's grow functions (BSTArrayHeapAllocator::Allocate and ::Reallocate); the shared
// header does not declare them yet, so they are called as free functions taking the allocator.
bool FUN_141b10ff0(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
	uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x140576d40
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	bool SetSize_140576d40(uint32_t aiNewSize);

private:
	// Default-constructs aiCount elements in place, starting at aiStartIndex.
	void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
	{
		T* pItem = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++pItem) {
			new (pItem) T();
		}
	}

	// Runs the destructor of aiCount elements, starting at aiStartIndex.
	void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
	{
		T* pItem = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++pItem) {
			pItem->~T();
		}
	}
};

typedef BSTArray<BGSLocation::KEYWORD_DATA, BSTArrayHeapAllocator> KeywordDataArray;

// Resizes the array to aiNewSize elements: growing allocates or reallocates the block and
// default-constructs the new elements, shrinking destroys the extra ones. Returns false
// only when the block could not grow.
// src: PC_PDB_2019 0x140576d40
template <>
bool KeywordDataArray::SetSize_140576d40(uint32_t aiNewSize)
{
	bool bResult = true;
	if (aiNewSize == 0) {
		if (data) {
			DestructItems(0, size);
			size = 0;
		}
	} else if (aiNewSize == size) {
		bResult = true;
	} else if (aiNewSize > capacity) {
		if (capacity == 0) {
			bResult = FUN_141b10ff0(this, aiNewSize, sizeof(BGSLocation::KEYWORD_DATA));
		} else {
			bResult = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(BGSLocation::KEYWORD_DATA));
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
}   // namespace f4m_140576d40

// @f4 0x140576e30
namespace f4m_140576e30 {
struct Array_140576e30 : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall FUN_141b10ff0(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall FUN_141b11070(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange_140576e30(uint64_t* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) uint64_t();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array_140576e30::Resize(uint32_t a_newSize) {
    bool ok = true;
    if (a_newSize == 0) {
        clear();
    } else if (a_newSize == size) {
        ok = true;
    } else if (a_newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b10ff0(this, a_newSize, sizeof(uint64_t));
        } else {
            ok = FUN_141b11070(this, a_newSize, size, 0, 0, sizeof(uint64_t));
        }
        if (ok) {
            ConstructRange_140576e30(reinterpret_cast<uint64_t*>(data) + size, a_newSize - size);
        }
    } else if (a_newSize >= size) {
        ConstructRange_140576e30(reinterpret_cast<uint64_t*>(data) + size, a_newSize - size);
    }
    if (ok) {
        size = a_newSize;
    }
    return ok;
}
}   // namespace f4m_140576e30
