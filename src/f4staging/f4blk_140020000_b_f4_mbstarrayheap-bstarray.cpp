// src/f4staging/f4blk_140020000_b_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>

// @f4 0x14002b6c0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14002b6c0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class NiBinaryStream
{
public:
	virtual ~NiBinaryStream();
};

class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
	uint32_t GetLine(char* apBuffer, uint32_t auiMaxBytes, int aiDelimiter);
};

namespace BSStringPool
{
	class Entry;
}

class BSFixedString
{
public:
	BSFixedString();
	BSFixedString(const char* apString);
	~BSFixedString();
	BSFixedString& operator=(const char* apString);
	const char* QString() const;
	uint32_t QLength() const;

	BSStringPool::Entry* pData;   // 00
};

namespace BSStringUtilities
{
	char* Rstrip(char* apString);
}

namespace BSSubBehaviorUtils
{
	bool DoesBehaviorWrap(const char* apBehaviorName);
}

// A heap allocator with room for N bytes of items inside the array itself.
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
	void* QBuffer() { return bLocal ? static_cast<void*>(Buffer.cLocal) : Buffer.pHeap; }
	uint32_t QAllocSize() const { return uiAllocSize; }

	uint32_t uiAllocSize : 31;   // 00
	uint32_t bLocal : 1;
	union
	{
		void* pHeap;
		char cLocal[N];
	} Buffer;                    // 08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T* QData() { return static_cast<T*>(Allocator::QBuffer()); }
	T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }

	bool SetAllocSize(uint32_t auiCount)
	{
		return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), auiCount,
		                                  sizeof(T));
	}

	template <class U>
	uint32_t Add(U aItem)
	{
		uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T));
		if (uiIndex != 0xFFFFFFFF)
			new (&QData()[uiIndex]) T(aItem);
		return uiIndex;
	}
};

struct ImportantEventData
{
	BSFixedString EventName;                                                // 00
	BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> > PayloadA;      // 08
	bool bEnabled;                                                          // 20
};

template <>
template <>
uint32_t BSTArray<ImportantEventData, BSTArrayHeapAllocator>::Add<const BSFixedString&>(const BSFixedString& aItem);

namespace A0xd245bb3f
{
	struct BehaviorGraphSpecificData
	{
		BSTArray<ImportantEventData, BSTArrayHeapAllocator> ImportantEventA;   // 00
		BSFixedString WrappedBehaviorName;                                    // 18
	};
}

// src: PC_PDB_2019 0x14002b6c0
// Reads one behavior's block of the event lookup file: a version line, the behavior name, the wrapped behavior's
// name (version 2 on), then the important events, each with its enabled flag and its payload names.
namespace
{
bool ReadInformationForBehaviorHelper(BSResourceNiBinaryStream& arFileToReadFrom, BSFixedString& arBehaviorName,
                                      A0xd245bb3f::BehaviorGraphSpecificData& arDataRead)
{
	char indata[512];
	arFileToReadFrom.GetLine(indata, 512, '\n');
	uint32_t uiVersion = atoi(indata + 1);

	arFileToReadFrom.GetLine(indata, 512, '\n');
	arBehaviorName = BSStringUtilities::Rstrip(indata);

	BSFixedString wrappedBehavior;
	if (uiVersion >= 2)
	{
		arFileToReadFrom.GetLine(indata, 512, '\n');
		arDataRead.WrappedBehaviorName = BSStringUtilities::Rstrip(indata);
	}

	arFileToReadFrom.GetLine(indata, 512, '\n');
	uint32_t uiEventCount = indata[0] == 0 ? 0 : atoi(indata);
	arDataRead.ImportantEventA.SetAllocSize(uiEventCount);

	for (uint32_t i = 0; i < uiEventCount; ++i)
	{
		arFileToReadFrom.GetLine(indata, 512, '\n');
		uint32_t uiIndex =
			arDataRead.ImportantEventA.Add<const BSFixedString&>(BSFixedString(BSStringUtilities::Rstrip(indata)));
		ImportantEventData& rEvent = arDataRead.ImportantEventA[uiIndex];

		arFileToReadFrom.GetLine(indata, 512, '\n');
		rEvent.bEnabled = atoi(indata) > 0;

		arFileToReadFrom.GetLine(indata, 512, '\n');
		int iPayloadCount = indata[0] == 0 ? 0 : atoi(indata);
		for (int j = 0; iPayloadCount > 0 && j < iPayloadCount; ++j)
		{
			arFileToReadFrom.GetLine(indata, 512, '\n');
			arDataRead.ImportantEventA[uiIndex].PayloadA.Add(static_cast<const char*>(BSStringUtilities::Rstrip(indata)));
		}
	}

	if (BSSubBehaviorUtils::DoesBehaviorWrap(arBehaviorName.QString()))
		arDataRead.WrappedBehaviorName.QLength();
	else
		arDataRead.WrappedBehaviorName.QLength();
	return true;
}
}
}   // namespace f4m_14002b6c0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
