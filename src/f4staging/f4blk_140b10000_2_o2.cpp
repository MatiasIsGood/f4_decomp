// src/f4staging/f4blk_140b10000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x140b12070
namespace f4m_140b12070 {
class TESForm;

// src: PC_PDB_2019 (TESFullName::GetFullName)
class TESFullName
{
public:
    static const char* GetFullName(const TESForm* apForm);
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// An entry with its value at 0x08 (16 bytes).
struct ValueEntry
{
    void* pData;
    unsigned int uiValue;   // 0x08
};

// The sorted item: its form, and its entries at 0x18.
struct SortedItem
{
    TESForm* pForm;                    // 0x00
    char cData08[0x18 - 0x08];
    BSTArray<ValueEntry> kEntries;     // 0x18
};

class lambda_139aa64f2301610636e3611088f8e106
{
public:
    int operator()(const SortedItem& arObj1, const SortedItem& arObj2) const;
};

// The lambda in CookingMenu.cpp that orders the entries by their highest value, then by name.
// src: PC_PDB_2019 0x140b12070
int lambda_139aa64f2301610636e3611088f8e106::operator()(const SortedItem& arObj1, const SortedItem& arObj2) const
{
    int iResult = 0;
    unsigned int uiLeft = 0;
    unsigned int uiRight = 0;
    for (BSTArray<ValueEntry>::const_iterator it = arObj1.kEntries.begin(), itEnd = arObj1.kEntries.end(); it != itEnd; ++it)
    {
        const unsigned int uiValue = it->uiValue;
        uiLeft = uiLeft > uiValue ? uiLeft : uiValue;
    }
    for (BSTArray<ValueEntry>::const_iterator it = arObj2.kEntries.begin(), itEnd = arObj2.kEntries.end(); it != itEnd; ++it)
    {
        const unsigned int uiValue = it->uiValue;
        uiRight = uiRight > uiValue ? uiRight : uiValue;
    }
    if (uiLeft < uiRight)
        return -1;
    iResult = uiLeft > uiRight;
    if (iResult == 0)
        return _stricmp(TESFullName::GetFullName(arObj1.pForm), TESFullName::GetFullName(arObj2.pForm));
    return iResult;
}
}   // namespace f4m_140b12070

// @f4 0x140b12780
namespace f4m_140b12780 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b12780(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b12780

// @f4 0x140b12800
namespace f4m_140b12800 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b12800(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b12800

// @f4 0x140b12880
namespace f4m_140b12880 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d0800;
void FUN_14010d0b0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b12880(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14010d0b0(&DAT_1458d0800->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b12880

// @f4 0x140b12900
namespace f4m_140b12900 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cf070;
void FUN_14010ced0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b12900(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14010ced0(&DAT_1458cf070->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b12900

// @f4 0x140b12980
namespace f4m_140b12980 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b12980(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b12980

// @f4 0x140b12a10
namespace f4m_140b12a10 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b12a10 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b12a10 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b12a10* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140b12a10* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140b12a10(void* context, Entry140b12a10** item)
{
    EntryManager140b12a10* manager = DAT_1438ccfd0;
    Entry140b12a10* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b12a10

// @f4 0x140b12a60
namespace f4m_140b12a60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b12a60(ManagedObject* const& object)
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
}   // namespace f4m_140b12a60

// @f4 0x140b12ac0
namespace f4m_140b12ac0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b12ac0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b12ac0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b12ac0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140b12ac0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140b12ac0(void* context, Entry140b12ac0** item)
{
    EntryManager140b12ac0* manager = DAT_1458cd0a0;
    Entry140b12ac0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b12ac0

// @f4 0x140b12b10
namespace f4m_140b12b10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b12b10(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b12b10

// @f4 0x140b12b70
namespace f4m_140b12b70 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140b12b70(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140b12b70

// @f4 0x140b12b90
namespace f4m_140b12b90 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void FUN_1400ee6d0(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b12b90(EventSink* sink)
{
    FUN_1400ee6d0(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140b12b90

// @f4 0x140b12bc0
namespace f4m_140b12bc0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140b12bc0(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140b12bc0

// @f4 0x140b12be0
namespace f4m_140b12be0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void FUN_140109b50(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b12be0(EventSink* sink)
{
    FUN_140109b50(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140b12be0

// @f4 0x140b12c30
namespace f4m_140b12c30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140b12c30(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b12c30

// @f4 0x140b12c50
namespace f4m_140b12c50 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b12c50(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b12c50

// @f4 0x140b12ca0
namespace f4m_140b12ca0 {
// src: PC_PDB_2019 0x140b12ca0

class NiAVObject;
class BGSKeyword;

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T, class U>
bool operator==(BSTTuple<T, U> const& lhs, BSTTuple<T, U> const& rhs)
{
    return lhs.first == rhs.first && lhs.second == rhs.second;
}

template <class T, class Allocator>
class BSTArray
{
public:
    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x10
};

typedef BSTTuple<NiAVObject*, BGSKeyword const*> KeywordPair;
typedef BSTArray<KeywordPair, BSTArrayHeapAllocator> KeywordPairArray;

template <class T, class Allocator>
uint32_t FindIndex(BSTArray<T, Allocator> const& arArray, T const& arValue)
{
    uint32_t index = uint32_t(-1);
    for (uint32_t i = 0; i < arArray.base.size && index == uint32_t(-1); ++i)
    {
        if (static_cast<T*>(arArray.allocator.data)[i] == arValue)
            index = i;
    }
    return index;
}

template <class T, class Allocator>
uint32_t AppendValue(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    BSTArrayAllocatorFunctor<Allocator> allocator(&arArray.allocator);
    uint32_t index = arArray.base.AddUninitialized(allocator, arArray.allocator.capacity, sizeof(T));
    if (index != uint32_t(-1))
    {
        T* pEntry = static_cast<T*>(arArray.allocator.data) + index;
        if (pEntry)
        {
            pEntry->first = arValue.first;
            pEntry->second = arValue.second;
        }
    }
    return index;
}

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    uint32_t index = FindIndex(arArray, arValue);
    if (index == uint32_t(-1))
        index = AppendValue(arArray, arValue);
    return index;
}

template unsigned int AddUnique<KeywordPair, BSTArrayHeapAllocator>(
    KeywordPairArray& arArray, KeywordPair const& arValue);
}   // namespace f4m_140b12ca0

// @f4 0x140b12d60
namespace f4m_140b12d60 {
// src: PC_PDB_2019 0x140b12d60

class TESForm;

class TESFullName {
public:
	static const char* GetFullName(const TESForm* apForm);
};

class BGSConstructibleObject {
public:
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	TESForm* pCreatedItem;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

struct ConstructibleNameFunctor {
	static const char* GetName(const BGSConstructibleObject* apObject)
	{
		if (apObject) {
			const TESForm* pForm = apObject->pCreatedItem;
			return TESFullName::GetFullName(pForm);
		}
		return 0;
	}

	int operator()(BGSConstructibleObject* apLeft, BGSConstructibleObject* apRight) const
	{
		const char* pcLeft = GetName(apLeft);
		const char* pcRight = GetName(apRight);
		if (pcLeft && pcRight)
			return _stricmp(pcLeft, pcRight);
		return 0;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh) {
			T& kLeft = arArray[uiLow];
			T& kRight = arArray[uiHigh];
			T kTemp = kLeft;
			kLeft = kRight;
			kRight = kTemp;
		}
	}
	T& kFirst = arArray[aiLowIndex];
	T& kLast = arArray[uiHigh];
	T kTemp = kFirst;
	kFirst = kLast;
	kLast = kTemp;
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BGSConstructibleObject*, ConstructibleNameFunctor, BSTArrayHeapAllocator>(BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>&, const ConstructibleNameFunctor&, unsigned int, unsigned int);
}   // namespace f4m_140b12d60

// @f4 0x140b12eb0
namespace f4m_140b12eb0 {
// src: PC_PDB_2019 0x140b12eb0

class NiAVObject;

class BGSKeyword {
public:
	const char* GetDisplayName() const;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

template <class T1, class T2>
struct BSTTuple {
	T1 first;
	T2 second;
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct KeywordNameFunctor {
	int operator()(const BSTTuple<NiAVObject*, const BGSKeyword*>& arLeft, const BSTTuple<NiAVObject*, const BGSKeyword*>& arRight) const
	{
		return _stricmp(arLeft.second->GetDisplayName(), arRight.second->GetDisplayName());
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BSTTuple<NiAVObject*, const BGSKeyword*>, KeywordNameFunctor, BSTArrayHeapAllocator>(BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*>, BSTArrayHeapAllocator>&, const KeywordNameFunctor&, unsigned int, unsigned int);
}   // namespace f4m_140b12eb0

// @f4 0x140b12fd0
namespace f4m_140b12fd0 {
// addr: 0x140b12fd0
// src: public PC_PDB_2019 0x140b12fd0 symbol name
// ArrayPartitionRecursive<WorkbenchMenuBase::ModChoiceData,<lambda>,BSTArrayHeapAllocator>

namespace BSTArrayInternal
{
    void SwapElements(void* apA, void* apB, void* apTemp, unsigned int auiSize);
}

struct ModChoiceData_140b12fd0
{
    char data[0x38];
};

struct ModChoiceArray_140b12fd0
{
    ModChoiceData_140b12fd0* pData;
    unsigned int uiCapacity;
    unsigned int uiSize;
};

struct ModChoiceCompare_140b12fd0
{
};

int FUN_140b12070(const ModChoiceCompare_140b12fd0* apFunctor, const ModChoiceData_140b12fd0& arLeft, const ModChoiceData_140b12fd0& arRight);

unsigned int FUN_140b12fd0(ModChoiceArray_140b12fd0& arArray, ModChoiceCompare_140b12fd0& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    char temp[0x38];
    unsigned int low = aiLowIndex;
    const ModChoiceData_140b12fd0& pivot = arArray.pData[aiLowIndex];
    unsigned int high = aiHighIndex;
    while (low < high) {
        while (low < high && FUN_140b12070(&arFunctor, arArray.pData[high], pivot) > 0) {
            --high;
        }
        while (low < high && FUN_140b12070(&arFunctor, arArray.pData[low], pivot) <= 0) {
            ++low;
        }
        if (low < high) {
            BSTArrayInternal::SwapElements(&arArray.pData[low], &arArray.pData[high], temp, sizeof(ModChoiceData_140b12fd0));
        }
    }
    BSTArrayInternal::SwapElements(&arArray.pData[aiLowIndex], &arArray.pData[high], temp, sizeof(ModChoiceData_140b12fd0));
    return high;
}
}   // namespace f4m_140b12fd0
