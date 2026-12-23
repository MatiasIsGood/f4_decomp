// src/f4staging/f4blk_140220000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1402250a0
namespace f4m_1402250a0 {
// src: PC_PDB_2019 0x1402250a0

namespace BSContainer
{
	enum ForEachResult
	{
		kAbort = 0,
		kContinue = 1
	};
}

class ActorValueInfo;

struct ActorValue
{
	char pad00[0x3F8];
	ActorValueInfo* pWORKSHOP_SNAP_TRANSMITS_POWER;
};

class ActorValueOwner
{
public:
	virtual ~ActorValueOwner();
	virtual float GetValue(const ActorValueInfo& aInfo) const;
};

class TESForm;
extern "C" TESForm* FUN_140152c90(uint32_t aID);
extern "C" ActorValue* FUN_14006b1f0();

class TESForm
{
public:
	char pad00[0x58];
	ActorValueOwner avOwner;
};

namespace PowerUtils
{
	struct GridConnection
	{
		uint32_t uiConnection;
		uint32_t uiConnector;
	};
}

class BSTSetKeyValuePolicy;

template <class T>
class BSTScatterTableDefaultHashPolicy;

template <class T>
class BSTScatterTableHeapAllocator;

template <class Key, class Value, class KeyValuePolicy>
struct BSTScatterTableEntry
{
	Value Item;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class KeyValuePolicy, class HashPolicy, class Allocator, int N>
class BSTScatterTableTraits
{
};

template <class T, template <class> class HashPolicy, template <class> class Allocator>
class BSTSetTraits
{
};


typedef BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, BSTSetKeyValuePolicy> GridEntry;
static inline bool isEmpty(const GridEntry* cur, const GridEntry* end)
{
	return cur < end && cur->pNext == nullptr;
}

template <class Traits>
class BSTSetBase
{
public:
	template <class Functor>
	class SetForEachConstShimFunctor
	{
	public:
		const Functor* rFunctor;
	};
};

namespace PowerUtils
{
	struct PowerGrid
	{
		struct GatherPoweredLambda
		{
			bool* foundConnector;

			BSContainer::ForEachResult operator()(const GridConnection& aConn) const
			{
				*foundConnector = aConn.uiConnector != 0;
				if (!*foundConnector) {
					TESForm* form = FUN_140152c90(aConn.uiConnection);
					if (form != nullptr) {
						ActorValue* av = FUN_14006b1f0();
						if (form->avOwner.GetValue(*av->pWORKSHOP_SNAP_TRANSMITS_POWER) != 0.0f) {
							*foundConnector = true;
						}
					}
				}
				return *foundConnector ? BSContainer::kAbort : BSContainer::kContinue;
			}
		};
	};
}

template <class Traits>
class BSTScatterTableBase
{
public:
	struct ConstIterator
	{
		BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, BSTSetKeyValuePolicy>* pCurr;
		const BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, BSTSetKeyValuePolicy>* pEnd;

		ConstIterator& operator++()
		{
			do {
				++pCurr;
			} while (pCurr < pEnd && pCurr->pNext == nullptr);
			return *this;
		}

		bool operator!=(const ConstIterator& aRhs) const
		{
			return pCurr != aRhs.pCurr;
		}

		const PowerUtils::GridConnection& operator*() const
		{
			return pCurr->Item;
		}
	};

	ConstIterator begin() const
	{
		ConstIterator it;
		it.pCurr = nullptr;
		it.pEnd = nullptr;
		if (pTable != nullptr) {
			it.pCurr = pTable;
			it.pEnd = pTable + uiSize;
			while (isEmpty(it.pCurr, it.pEnd)) {
				++it.pCurr;
			}
		}
		return it;
	}

	ConstIterator end() const
	{
		ConstIterator it;
		it.pCurr = pTable != nullptr ? pTable + uiSize : nullptr;
		it.pEnd = nullptr;
		return it;
	}

	template <class Functor>
	void ForEachImpl(const Functor& aFunctor) const;

	uint32_t uiCapacity;
	uint32_t uiSize;
	char pad08[0x18];
	BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, BSTSetKeyValuePolicy>* pTable;
};

template <>
template <>
void BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, BSTSetKeyValuePolicy> >, 8> >::ForEachImpl<BSTSetBase<BSTSetTraits<PowerUtils::GridConnection, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<PowerUtils::PowerGrid::GatherPoweredLambda> >(
	const BSTSetBase<BSTSetTraits<PowerUtils::GridConnection, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<PowerUtils::PowerGrid::GatherPoweredLambda>& aFunctor) const
{
	ConstIterator it = begin();
	ConstIterator last = end();
	BSContainer::ForEachResult result = BSContainer::kContinue;
	for (; it != last && result == BSContainer::kContinue; ++it) {
		result = (*aFunctor.rFunctor)(*it);
	}
}
}   // namespace f4m_1402250a0
