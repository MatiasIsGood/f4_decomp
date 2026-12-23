// src/f4staging/f4blk_1409d0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1409d8120
namespace f4m_1409d8120 {
namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};

	template <class Container, class Functor>
	ForEachResult ForEach(Container& arContainer, Functor& arFunctor)
	{
		ForEachResult eResult = kContinue;
		for (typename Container::iterator it = arContainer.begin(), itEnd = arContainer.end(); it != itEnd; ++it)
		{
			eResult = arFunctor(*it);
			if (eResult != kContinue)
				break;
		}
		return eResult;
	}
}

template <class T>
class BSTArrayIterator
{
public:
	BSTArrayIterator(T* apItem) : pItem(apItem) {}
	BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
	~BSTArrayIterator() {}
	bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
	T& operator*() const { return *pItem; }
	BSTArrayIterator& operator++() { ++pItem; return *this; }

	T* pItem;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	typedef BSTArrayIterator<T> iterator;
	iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
	iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* pObject = 0) : m_pObject(pObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	T* m_pObject;
};

class NiAVObject : public NiRefObject
{
public:
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0a();
	virtual void Unk0b();
	virtual void Unk0c();
	virtual void Unk0d();
	virtual void Unk0e();
	virtual void Unk0f();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1a();
	virtual void Unk1b();
	virtual void Unk1c();
	virtual void Unk1d();
	virtual void Unk1e();
	virtual void Unk1f();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2a();
	virtual void Unk2b();
	virtual void Unk2c();
	virtual void Unk45(bool abValue);   // +0x168
};
class NiNode : public NiAVObject {};

namespace BGSMod { void DetachParentsAddedByNode(NiPointer<NiAVObject>& rspObject, NiNode& arNode); }
class TaskQueueInterface
{
public:
	void QueueNodeDetach(NiAVObject* __restrict apObject);
};
extern TaskQueueInterface* DAT_145ac64f0;

struct DetachFunctor_1409d8120
{
	NiNode*& rpNode;
	BSContainer::ForEachResult operator()(NiAVObject* apObject) const
	{
		apObject->Unk45(true);
		NiPointer<NiAVObject> spObject(apObject);
		BGSMod::DetachParentsAddedByNode(spObject, *rpNode);
		DAT_145ac64f0->QueueNodeDetach(apObject);
		return BSContainer::kContinue;
	}
};

BSContainer::ForEachResult FUN_1409d8120(BSTArray<NiAVObject*, BSScrapArrayAllocator>& arArray, DetachFunctor_1409d8120& arFunctor)
{
	BSContainer::ForEachResult eResult = BSContainer::kContinue;
	BSTArray<NiAVObject*, BSScrapArrayAllocator>::iterator itBegin = arArray.begin();
	BSTArray<NiAVObject*, BSScrapArrayAllocator>::iterator& it = itBegin;
	for (BSTArray<NiAVObject*, BSScrapArrayAllocator>::iterator itEnd = arArray.end(); it != itEnd; ++it)
	{
		eResult = arFunctor(*it);
		if (eResult != BSContainer::kContinue)
			break;
	}
	return eResult;
}
}   // namespace f4m_1409d8120

// @f4 0x1409d8a20
namespace f4m_1409d8a20 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1409d8a20Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm {
};

// An object and its stacks.  src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem {
public:
    BGSInventoryItem(BGSInventoryItem& other);

    TESBoundObject* pObject;
    void* pStackData;
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown1409d8a20Result {
    kStop = 0,
    kContinue = 1,
};

// A BSTArray<BGSInventoryItem> on the heap allocator.
class Unknown1409d8a20Items : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(BGSInventoryItem& item)
    {
        Unknown1409d8a20Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSInventoryItem));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BGSInventoryItem*>(data) + index) BGSInventoryItem(item);
        }
    }
};

// Copies every item of form type 0x1d into another array.
struct Unknown1409d8a20Lambda {
    Unknown1409d8a20Result operator()(BGSInventoryItem& item) const
    {
        if (item.pObject->cFormType == 0x1d) {
            rItems.Add(item);
        }
        return kContinue;
    }

    Unknown1409d8a20Items& rItems;
};

// A position in the array.
class Unknown1409d8a20Iterator {
public:
    explicit Unknown1409d8a20Iterator(BGSInventoryItem* item) : item(item) {}
    BGSInventoryItem*& Get() { return item; }
    BGSInventoryItem& operator*() const { return *item; }
    Unknown1409d8a20Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown1409d8a20Iterator& other) const { return item != other.item; }

    BGSInventoryItem* item;
};

// A BSTArray<BGSInventoryItem> on the heap allocator.
class Unknown1409d8a20Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1409d8a20Iterator begin()
    {
        BGSInventoryItem* first = nullptr;
        if (size) {
            first = static_cast<BGSInventoryItem*>(data);
        }
        return Unknown1409d8a20Iterator(first);
    }
    Unknown1409d8a20Iterator end()
    {
        BGSInventoryItem* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BGSInventoryItem*>(data) + size;
        }
        return Unknown1409d8a20Iterator(last);
    }

    // Visits every item until the functor stops.  src: PC_PDB_2019 0x1409d8a20 (BSTArray::ForEach)
    Unknown1409d8a20Result FUN_1409d8a20(Unknown1409d8a20Lambda& functor);
};

Unknown1409d8a20Result Unknown1409d8a20Array::FUN_1409d8a20(Unknown1409d8a20Lambda& functor)
{
    Unknown1409d8a20Result result = kContinue;
    for (auto& item : *this) {
        result = functor(item);
        if (result != kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1409d8a20
