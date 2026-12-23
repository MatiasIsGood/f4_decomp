// src/f4staging/f4blk_140b00000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>

// @f4 0x140b010a0
namespace f4m_140b010a0 {
// addr: 0x140b01300
// src: public symbol name, PC_PDB_2019 0x140b01300

enum ForEachResult_140b01300 { kStop_140b01300 = 0, kContinue_140b01300 = 1 };

struct Stack_140b01300 {
	char pad00[0x10];
	Stack_140b01300* spNextStack; // +0x10
};

struct SmallArrayUInt16_140b01300 {
	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	union {
		uint16_t InternalA[4];
		uint16_t* pExternal;
	} Buffer;
	uint32_t size;
};

struct Entry_140b01300 {
	char pad00[8];
	SmallArrayUInt16_140b01300 usStackIndexA;
};

struct ItemFunctor_140b01300;
extern "C" ForEachResult_140b01300 FUN_140afec80(const ItemFunctor_140b01300* apThis, Stack_140b01300& arStack, uint32_t auiStackID);

struct ItemFunctor_140b01300 {
	char pad00[1];
};

// captures of the barter menu stack lambda, all by reference
struct Lambda_140b01300 {
	const Entry_140b01300& entry;
	uint32_t& uiourStackID;
	uint32_t& uiitemStackID;
	const ItemFunctor_140b01300& functor;
};

struct BGSInventoryItem_140b01300 {
	void* pObject;
	Stack_140b01300* spStackData;
};

// BGSInventoryItem::ForEachStack with the barter menu stack lambda
ForEachResult_140b01300 FUN_140b010a0(const BGSInventoryItem_140b01300* apItem, const Lambda_140b01300& arFunctor)
{
	ForEachResult_140b01300 result = kContinue_140b01300;
	Stack_140b01300* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult_140b01300 res = kContinue_140b01300;
		const SmallArrayUInt16_140b01300& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = FUN_140afec80(&arFunctor.functor, *s, arFunctor.uiitemStackID);
			++arFunctor.uiourStackID;
			if (res == kContinue_140b01300 && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
				res = kStop_140b01300;
		}
		++arFunctor.uiitemStackID;
		result = res;
		s = s->spNextStack;
	} while (result == kContinue_140b01300);
	return result;
}
}   // namespace f4m_140b010a0

// @f4 0x140b01150
namespace f4m_140b01150 {
// addr: 0x140b01300
// src: public symbol name, PC_PDB_2019 0x140b01300

enum ForEachResult_140b01300 { kStop_140b01300 = 0, kContinue_140b01300 = 1 };

struct Stack_140b01300 {
	char pad00[0x10];
	Stack_140b01300* spNextStack; // +0x10
};

struct SmallArrayUInt16_140b01300 {
	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	union {
		uint16_t InternalA[4];
		uint16_t* pExternal;
	} Buffer;
	uint32_t size;
};

struct Entry_140b01300 {
	char pad00[8];
	SmallArrayUInt16_140b01300 usStackIndexA;
};

struct ItemFunctor_140b01300;
extern "C" ForEachResult_140b01300 FUN_140afed40(const ItemFunctor_140b01300* apThis, Stack_140b01300& arStack, uint32_t auiStackID);

struct ItemFunctor_140b01300 {
	char pad00[1];
};

// captures of the barter menu stack lambda, all by reference
struct Lambda_140b01300 {
	const Entry_140b01300& entry;
	uint32_t& uiourStackID;
	uint32_t& uiitemStackID;
	const ItemFunctor_140b01300& functor;
};

struct BGSInventoryItem_140b01300 {
	void* pObject;
	Stack_140b01300* spStackData;
};

// BGSInventoryItem::ForEachStack with the barter menu stack lambda
ForEachResult_140b01300 FUN_140b01150(const BGSInventoryItem_140b01300* apItem, const Lambda_140b01300& arFunctor)
{
	ForEachResult_140b01300 result = kContinue_140b01300;
	Stack_140b01300* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult_140b01300 res = kContinue_140b01300;
		const SmallArrayUInt16_140b01300& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = FUN_140afed40(&arFunctor.functor, *s, arFunctor.uiitemStackID);
			++arFunctor.uiourStackID;
			if (res == kContinue_140b01300 && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
				res = kStop_140b01300;
		}
		++arFunctor.uiitemStackID;
		result = res;
		s = s->spNextStack;
	} while (result == kContinue_140b01300);
	return result;
}
}   // namespace f4m_140b01150

// @f4 0x140b01200
namespace f4m_140b01200 {
// BGSInventoryItem::ForEachStack<lambda> from Game/Interface/Menus/BarterMenu.cpp, written as a plain member taking a
// named functor (the lambda type cannot be named). src: PC_PDB_2019 0x140b01200
// Walks the item's stacks, numbering them; for each stack whose number is the next one in the selected-index list it
// appends the number to a Scaleform array, and stops once every selected index was found.

namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 (Scaleform::GFx::Value, reduced)
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_UInt = 4,
        VTC_ManagedBit = 0x40
    };

    // src: PC_PDB_2019 (Scaleform::GFx::Value::ObjectInterface)
    class ObjectInterface
    {
    public:
        bool SetElement(void* pdata, unsigned idx, const Value& value) throw();
        void ObjectRelease(Value* val, void* pobj) throw();
    };

    Value(unsigned v) : pObjectInterface(0), Type(VT_UInt) { mValue.UInt = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    bool SetElement(unsigned idx, const Value& value) { return pObjectInterface->SetElement(mValue.pData, idx, value); }

    ObjectInterface* pObjectInterface;   // 00
    unsigned Type;                       // 08
    union
    {
        unsigned UInt;
        void* pData;
    } mValue;                            // 10
};

}   // namespace GFx
}   // namespace Scaleform

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class TESBoundObject;
struct SelectedStackFunctor;

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        void* vtable;          // 00
        uint32_t uiRefCount;   // 08
        Stack* spNextStack;    // 10
    };

    BSContainer::ForEachResult FUN_140b01200(const SelectedStackFunctor& arFunctor) const;

    TESBoundObject* pObject;   // 00
    Stack* spStackData;        // 08
};

// A small array of stack numbers (inline storage when the local bit is set).
struct StackIndexList
{
    const uint16_t* GetData() const { return bLocal ? aLocal : pHeap; }

    void* pAllocator;          // 00
    uint32_t uiCapacity : 31;  // 08
    uint32_t bLocal : 1;
    union
    {
        uint16_t* pHeap;       // 10
        uint16_t aLocal[4];
    };
    uint32_t uiSize;           // 18
};

// The inner lambda: appends a value to the captured array at the captured running index.
struct AppendStackIndex
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack* apStack, unsigned value) const
    {
        Scaleform::GFx::Value element(value);
        array->SetElement((*index)++, element);
        return BSContainer::kContinue;
    }

    Scaleform::GFx::Value* array;   // 00
    unsigned* index;                // 08
};

// The outer lambda's captures (all by reference).
struct SelectedStackFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack* apStack) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (rIndices.GetData()[rNext] == rStackIndex)
        {
            rAppend(apStack, rStackIndex);
            ++rNext;
            result = BSContainer::kContinue;
            if (rNext == rIndices.uiSize)
                result = BSContainer::kStop;
        }
        ++rStackIndex;
        return result;
    }

    const StackIndexList& rIndices;   // 00
    uint32_t& rNext;                  // 08
    uint32_t& rStackIndex;            // 10
    const AppendStackIndex& rAppend;  // 18
};

BSContainer::ForEachResult BGSInventoryItem::FUN_140b01200(const SelectedStackFunctor& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (Stack* pStack = spStackData; result == BSContainer::kContinue && pStack; pStack = pStack->spNextStack)
        result = arFunctor(pStack);
    return result;
}
}   // namespace f4m_140b01200

// @f4 0x140b01300
namespace f4m_140b01300 {
// addr: 0x140b01300
// src: public symbol name, PC_PDB_2019 0x140b01300

enum ForEachResult_140b01300 { kStop_140b01300 = 0, kContinue_140b01300 = 1 };

struct Stack_140b01300 {
	char pad00[0x10];
	Stack_140b01300* spNextStack; // +0x10
};

struct SmallArrayUInt16_140b01300 {
	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	union {
		uint16_t InternalA[4];
		uint16_t* pExternal;
	} Buffer;
	uint32_t size;
};

struct Entry_140b01300 {
	char pad00[8];
	SmallArrayUInt16_140b01300 usStackIndexA;
};

struct ItemFunctor_140b01300;
extern "C" ForEachResult_140b01300 FUN_140afd690(const ItemFunctor_140b01300* apThis, Stack_140b01300& arStack, uint32_t auiStackID);

struct ItemFunctor_140b01300 {
	char pad00[1];
};

// captures of the barter menu stack lambda, all by reference
struct Lambda_140b01300 {
	const Entry_140b01300& entry;
	uint32_t& uiourStackID;
	uint32_t& uiitemStackID;
	const ItemFunctor_140b01300& functor;
};

struct BGSInventoryItem_140b01300 {
	void* pObject;
	Stack_140b01300* spStackData;
};

// BGSInventoryItem::ForEachStack with the barter menu stack lambda
ForEachResult_140b01300 FUN_140b01300(const BGSInventoryItem_140b01300* apItem, const Lambda_140b01300& arFunctor)
{
	ForEachResult_140b01300 result = kContinue_140b01300;
	Stack_140b01300* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult_140b01300 res = kContinue_140b01300;
		const SmallArrayUInt16_140b01300& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = FUN_140afd690(&arFunctor.functor, *s, arFunctor.uiitemStackID);
			++arFunctor.uiourStackID;
			if (res == kContinue_140b01300 && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
				res = kStop_140b01300;
		}
		++arFunctor.uiitemStackID;
		result = res;
		s = s->spNextStack;
	} while (result == kContinue_140b01300);
	return result;
}
}   // namespace f4m_140b01300

// @f4 0x140b01480
namespace f4m_140b01480 {
// addr: 0x140b01480
// src: PC_PDB_2019 0x140b01480
// src: reasoned from disassembly
class TESForm;
struct ExtraDataListBase_140b01480 { char pad[8]; };
class ExtraDataList : public ExtraDataListBase_140b01480 { public: TESForm* GetOwner() const; };
struct Stack_140b01480 { char pad[0x10]; Stack_140b01480* next; ExtraDataList* extra; };
struct InvBase_140b01480 { void* pObject; Stack_140b01480* stack; };
class BGSInventoryItem : public InvBase_140b01480 { public: int GetInventoryValue(unsigned int a, bool b) const; };
struct PlayerBase_140b01480 { char pad[8]; };
class PlayerCharacter : public PlayerBase_140b01480 { public: bool IsFriendAnOwner(TESForm* f, int v) const; };
extern PlayerCharacter* DAT_145aa4388;
struct Functor_140b01480 { bool* result; BGSInventoryItem* item; unsigned int* count; };
int FUN_140b01480(BGSInventoryItem* self, Functor_140b01480* f)
{
    Stack_140b01480* s = self->stack;
    int r = 1;
    do {
        if (!s) break;
        TESForm* owner = s->extra->GetOwner();
        unsigned int n;
        PlayerCharacter* p;
        int v;
        *f->result = owner && (n = (*f->count)++, p = DAT_145aa4388, v = f->item->GetInventoryValue(n, false), !p->IsFriendAnOwner(owner, v));
        s = s->next;
        r = (*f->result == false);
    } while (r == 1);
    return r;
}
}   // namespace f4m_140b01480

// @f4 0x140b01520
namespace f4m_140b01520 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union {
        void* pHeap;
        unsigned char local[N]; // Inline element storage when the capacity flag is set.
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        const void* data = (this->uiCapacity & 0x80000000u) ? this->local : this->pHeap;
        return static_cast<const T*>(data)[index];
    }
};

class TESBoundObject;
class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack> spNextStack;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;

    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const;
};

class InventoryUserUIInterfaceEntry {
public:
    unsigned int itemHandle;
    BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> > stackIDs;
};

// Reasoned names: the game's functor is an unnamed BarterMenu lambda; its type name and all capture names below
// are inferred from their use.
struct FindStackID {
    const unsigned int& wanted;
    bool& found;

    BSContainer::ForEachResult operator()(unsigned int stackID) const {
        if (stackID == wanted)
            found = true;
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }
};

struct lambda_dc0d178153be91d72a097a0ea73ba709 {
    const InventoryUserUIInterfaceEntry& entry;
    unsigned int& index;
    unsigned int& stackID;
    const FindStackID& visitor;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack&) const {
        using namespace BSContainer;
        ForEachResult result = kContinue;
        if (entry.stackIDs[index] == stackID) {
            result = visitor(stackID);
            ++index;
            if (result == kContinue && index == entry.stackIDs.size)
                result = kStop;
        }
        ++stackID;
        return result;
    }
};

// src: PC_PDB_2019 0x140b01520
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<lambda_dc0d178153be91d72a097a0ea73ba709>(const lambda_dc0d178153be91d72a097a0ea73ba709& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    const Stack* stack = spStackData.ptr;
    while (result == BSContainer::kContinue && stack) {
        result = arFunctor(*stack);
        stack = stack->spNextStack.ptr;
    }
    return result;
}
}   // namespace f4m_140b01520

// @f4 0x140b015c0
namespace f4m_140b015c0 {
struct Object_140b015c0
{
    uint64_t unk00;                    
    uint64_t unk08;                    
    Object_140b015c0* next;             
    void* data;                        
    uint32_t unk20;                    
    uint16_t flags;                    
    uint16_t unk26;                    
};

struct CounterHolder_140b015c0
{
    uint32_t flags;                    
    uint32_t unk04;                    
    union
    {
        uint32_t inlineCount;          
        uint32_t* indirectCount;       
    };
};

struct State_140b015c0
{
    Object_140b015c0** entry;           
    uint8_t* matchFlag;                
    CounterHolder_140b015c0* counter;  
};

struct Context_140b015c0
{
    uint64_t unk00;                    
    Object_140b015c0* head;             
};

extern "C" uint8_t DAT_140afd7b0;

extern "C" bool FUN_140082770(void* first, void* second, const void* options);

int FUN_140b015c0(Context_140b015c0* context, State_140b015c0* state)
{
    Object_140b015c0* node = context->head;
    int result = 1;
    uint16_t mask = 0xffe8;

    while (result == 1)
    {
        if (node == 0)
            break;

        Object_140b015c0* item = *state->entry;
        uint16_t flagsDiff = item->flags;
        flagsDiff ^= node->flags;

        if ((flagsDiff & mask) == 0 &&
            !FUN_140082770(item->data, node->data, &DAT_140afd7b0))
        {
            *state->matchFlag = 1;
        }
        else
        {
            CounterHolder_140b015c0* holder = state->counter;
            uint32_t* count;
            if ((holder->flags & 0x80000000u) != 0)
                count = &holder->inlineCount;
            else
                count = holder->indirectCount;
            ++*count;
        }

        uint8_t* matchFlag = state->matchFlag;
        node = node->next;
        result = (*matchFlag == 0);
    }

    return result;
}
}   // namespace f4m_140b015c0

// @f4 0x140b016c0
namespace f4m_140b016c0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_140b016c0(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140b016c0

// @f4 0x140b01730
namespace f4m_140b01730 {
// FUN_140b01730: 20 bytes.
// Nullary predicate: reports whether the callee returns a value other than -1.

int FUN_140b01e70();

bool FUN_140b01730()
{
    return FUN_140b01e70() != -1;
}
}   // namespace f4m_140b01730

// @f4 0x140b01750
namespace f4m_140b01750 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

// src: PC_PDB_2019 (ArrayQuickSortFunctor<T>: orders by operator< and operator>)
template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& arLeft, const T& arRight) const
    {
        if (arLeft > arRight)
            return 1;
        if (arRight <= arLeft)
            return 0;
        return -1;
    }
};

// Binary search of a sorted array: the index of an element equal to the key (and found set), else where the key
// would go.
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arKey, const Functor& arCompare, bool& arbFound)
{
    uint32_t uiIndex = (uint32_t)-1;
    arbFound = false;
    if (arArray.GetSize() == 0)
        return 0;
    int iLow = 0;
    int iHigh = arArray.GetSize() - 1;
    while (iLow <= iHigh && uiIndex == (uint32_t)-1)
    {
        const int iMiddle = iLow + ((iHigh - iLow) >> 1);
        const int iOrder = arCompare(arKey, arArray[iMiddle]);
        if (iOrder > 0)
            iLow = iMiddle + 1;
        else if (iOrder < 0)
            iHigh = iMiddle - 1;
        else
        {
            uiIndex = iMiddle;
            arbFound = true;
        }
    }
    if (uiIndex != (uint32_t)-1)
        return uiIndex;
    return iLow;
}

// Whether the sorted array holds the item.
// src: PC_PDB_2019 0x140b01750
template <class T, class Allocator>
bool IsInSortedArray(const BSTArray<T, Allocator>& arArray, const T& arValue)
{
    bool bFound;
    const uint32_t uiInsertIndex = FindFirstGreaterEqualSorted(arArray, arValue, ArrayQuickSortFunctor<T>(), bFound);
    const uint32_t uiIndex = bFound ? uiInsertIndex : (uint32_t)-1;
    return uiIndex != (uint32_t)-1;
}

class TESBoundObject;

template bool IsInSortedArray<const TESBoundObject*, BSTArrayHeapAllocator>(const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arArray, const TESBoundObject* const& arValue);
}   // namespace f4m_140b01750

// @f4 0x140b017f0
namespace f4m_140b017f0 {
extern "C" void FUN_141b0f450(void *pool, int *state);
extern "C" void FUN_141b0f2e0(void *pool, void *block, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void FUN_140b017f0(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::FUN_140b017f0(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                callback(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (freeFlag) {
            void *block = this->list;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace f4m_140b017f0

// @f4 0x140b018b0
namespace f4m_140b018b0 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_1401a3530(Slot* slot);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void FUN_140b018b0(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    FUN_1401a3530(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_140b018b0

// @f4 0x140b01970
namespace f4m_140b01970 {
struct SlotEntry_140b01970;
struct SlotObject_140b01970;

void FUN_140b02850(void*);
void FUN_1401a3530(SlotEntry_140b01970*);
void FUN_141b0f2e0(void*, void*, bool);
void FUN_141b0f450(void*, int*);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

struct SlotTable_140b01970 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    SlotEntry_140b01970* entries;
};

struct SlotEntry_140b01970 {
    uint64_t unk00;
    SlotObject_140b01970* object;
    int64_t unk10;
};

struct SlotObject_140b01970 {
    uint64_t unk00;
    uint64_t unk08;
};

int FUN_140b01970(SlotTable_140b01970* self, void* unused, bool freeAll)
{
    SlotEntry_140b01970* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                SlotObject_140b01970* object = entry->object;
                if (object != nullptr)
                {
                    FUN_140b02850(&object->unk08);
                    if (DAT_1438cce00 != 2)
                    {
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    FUN_141b0f2e0(&DAT_1438cc980, object, 0);
                }
                entry->unk10 = 0;
                FUN_1401a3530(entry);
            }
            ++entry;
        }
        if (freeAll)
        {
            SlotEntry_140b01970* released = self->entries;
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace f4m_140b01970

// @f4 0x140b01a70
namespace f4m_140b01a70 {
struct KeyObj_140b01a70 { uint32_t pData; };
extern "C" void FUN_1401a3480(KeyObj_140b01a70* dst, const KeyObj_140b01a70* src);

struct ScatterEntry_140b01a70;
extern "C" void FUN_140b034f0(ScatterEntry_140b01a70* dst, ScatterEntry_140b01a70* next, const KeyObj_140b01a70* key, const uint64_t* value);

struct ScatterEntry_140b01a70 {
    KeyObj_140b01a70 key;
    uint64_t value;
    ScatterEntry_140b01a70* next;
    __forceinline ScatterEntry_140b01a70(ScatterEntry_140b01a70* nextEntry, const KeyObj_140b01a70& newKey, const uint64_t& newValue) {
        FUN_1401a3480(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_140b01a70;
extern ScatterEntry_140b01a70* FUN_140b039b0(ScatterTable_140b01a70* table, ScatterEntry_140b01a70* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140b01a70 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140b01a70* sentinel;
    bool SetAt(ScatterEntry_140b01a70* entries, uint32_t hash, const KeyObj_140b01a70* key, const uint64_t* value);
};

// src: PC_PDB_2019 0x140b01a70
bool ScatterTable_140b01a70::SetAt(ScatterEntry_140b01a70* entries, uint32_t hash, const KeyObj_140b01a70* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140b01a70* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140b01a70(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140b01a70* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140b01a70* freeEntry = FUN_140b039b0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key.pData, 0);
                    ScatterEntry_140b01a70* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_140b034f0(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140b01a70), entry, sizeof(ScatterEntry_140b01a70));
                        home->next = freeEntry;
                        FUN_140b034f0(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140b01a70

// @f4 0x140b01be0
namespace f4m_140b01be0 {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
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

extern HashEntry* FUN_140b03a10(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_140b01be0(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_140b03a10(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140b01be0

// @f4 0x140b01d50
namespace f4m_140b01d50 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140b01a70(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140b04140(Object* object);

// Retries an operation until it succeeds.
void FUN_140b01d50(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140b01a70(object, object->field_20, value, id, arg, extra))
        FUN_140b04140(object);
}
}   // namespace f4m_140b01d50

// @f4 0x140b01de0
namespace f4m_140b01de0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140b01be0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140b04250(Object* object);

// Retries an operation until it succeeds.
void FUN_140b01de0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140b01be0(object, object->field_20, value, id, arg, extra))
        FUN_140b04250(object);
}
}   // namespace f4m_140b01de0

// @f4 0x140b01e70
namespace f4m_140b01e70 {
// src: PC_PDB_2019 0x140b01e70
// SortedFind<TESBoundObject const*,ArrayQuickSortFunctor<TESBoundObject const*>,BSTArrayHeapAllocator,TESBoundObject const*>
// (Game/Interface/Menus/BarterMenu.cpp)

class TESBoundObject;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::data)[aiIndex]; }
    const T& operator[](uint32_t aiIndex) const { return static_cast<const T*>(Allocator::data)[aiIndex]; }
};

template <class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& arLeft, const T& arRight) const { return arLeft > arRight; }
};

template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iLow = 0;
    unsigned int uiFound = 0xFFFFFFFF;
    int iHigh = arArray.size;
    if (iHigh == 0) {
        uiFound = iLow;
    } else {
        --iHigh;
        if (iHigh >= 0) {
            while (iLow <= iHigh && uiFound == 0xFFFFFFFF) {
                int iMid = iLow + ((iHigh - iLow) >> 1);
                if (!arFunctor(arValue, arArray[iMid])) {
                    if (arFunctor(arArray[iMid], arValue)) {
                        iHigh = iMid - 1;
                    } else {
                        uiFound = iMid;
                        arbFoundExact = true;
                    }
                } else {
                    iLow = iMid + 1;
                }
            }
        }
        if (uiFound == 0xFFFFFFFF)
            uiFound = iLow;
    }
    return uiFound;
}

template <class T, class Functor, class Allocator, class V>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const V& arValue, const Functor& arFunctor)
{
    unsigned int uiResult = 0xFFFFFFFF;
    bool bFound;
    unsigned int uiIndex = FindFirstGreaterEqualSorted(arArray, arValue, arFunctor, bFound);
    return bFound ? uiIndex : uiResult;
}

template unsigned int SortedFind<const TESBoundObject*, ArrayQuickSortFunctor<const TESBoundObject*>, BSTArrayHeapAllocator, const TESBoundObject*>(const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>&, const TESBoundObject* const&, const ArrayQuickSortFunctor<const TESBoundObject*>&);
}   // namespace f4m_140b01e70

// @f4 0x140b01f10
namespace f4m_140b01f10 {
class SortedArray;

extern int32_t FUN_140afff80(const SortedArray* entries, const uint64_t& entry);
extern void FUN_140b03c00(SortedArray* entries, uint32_t index, const uint64_t& entry);

int32_t FUN_140b01f10(SortedArray* entries, const uint64_t& entry)
{
    const int32_t index = FUN_140afff80(entries, entry);
    if (index != -1)
        FUN_140b03c00(entries, index, entry);
    return index;
}
}   // namespace f4m_140b01f10

// @f4 0x140b01f50
namespace f4m_140b01f50 {
class TESBoundObject;
typedef const TESBoundObject* BoundObjectPointer;

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void FUN_140b03c00(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x140b01f50
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    int low = 0;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.FUN_140b03c00(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<BoundObjectPointer, BSTArrayHeapAllocator>&, const BoundObjectPointer&);
}   // namespace f4m_140b01f50

// @f4 0x140b01ff0
namespace f4m_140b01ff0 {
class SortedArray;
struct ArrayEntry;
class EntryOrder;

extern int32_t FUN_140b000a0(const SortedArray* entries, const ArrayEntry& entry, const EntryOrder& compare);
extern void FUN_140aa1fa0(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t FUN_140b01ff0(SortedArray* entries, const ArrayEntry& entry, const EntryOrder& compare)
{
    const int32_t index = FUN_140b000a0(entries, entry, compare);
    if (index != -1)
        FUN_140aa1fa0(entries, index, entry);
    return index;
}
}   // namespace f4m_140b01ff0
