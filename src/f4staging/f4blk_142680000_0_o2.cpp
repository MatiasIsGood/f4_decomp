// src/f4staging/f4blk_142680000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <algorithm>

// @f4 0x142680020
namespace f4m_142680020 {
// Byte array with 1000 bytes of inline storage used until it grows past them.
class DynArray_14267fbd0
{
public:
    char* first;
    char* last;
    char* capacityEnd;
    size_t size;
    char inlineData[1000];

    void MigrateToDynamic(size_t newSize);
    void FUN_14261eea0(size_t newSize);
    void FUN_142680020(size_t newSize);
};

void DynArray_14267fbd0::FUN_142680020(size_t newSize)
{
    if (first == last)
    {
        if (newSize > size)
        {
            if (newSize > 1000)
            {
                MigrateToDynamic(newSize);
                FUN_14261eea0(newSize);
                size = last - first;
                return;
            }
            else
            {
                for (size_t i = size; i < newSize; ++i)
                    ::new (&inlineData[i]) char(0);
                size = newSize;
                return;
            }
        }
        else
        {
            size = newSize;
            return;
        }
    }
    else
    {
        FUN_14261eea0(newSize);
        size = last - first;
    }
}
}   // namespace f4m_142680020

// @f4 0x142680240
namespace f4m_142680240 {
// src: PDB 1.10.155

int FUN_14259b790(const void* apFirst, const void* apSecond, size_t auiCount);

namespace bnet {
	template <class T>
	class BasicSubString {
	public:
		const T* m_pData;
		size_t m_uiLength;

		BasicSubString& operator=(const BasicSubString& arOther)
		{
			m_pData = arOther.m_pData;
			m_uiLength = arOther.m_uiLength;
			return *this;
		}

		size_t GetLength() const { return m_uiLength; }

		int LengthOrder(const BasicSubString& arOther) const
		{
			int iOrder = 0;
			if (m_uiLength != arOther.m_uiLength)
				iOrder = m_uiLength > arOther.m_uiLength ? 1 : -1;
			return iOrder;
		}

		int Compare(const BasicSubString& arOther) const
		{
			int iResult = FUN_14259b790(m_pData, arOther.m_pData, std::min(GetLength(), arOther.GetLength()));
			if (iResult == 0)
				iResult = LengthOrder(arOther);
			return iResult;
		}
	};

	template <class Name, class Value>
	class HttpHeader {
	public:
		Name m_kName;
		Value m_kValue;

		HttpHeader(const HttpHeader& arOther)
		{
			m_kName.m_uiLength = arOther.m_kName.m_uiLength;
			m_kName.m_pData = arOther.m_kName.m_pData;
			m_kValue.m_pData = arOther.m_kValue.m_pData;
			m_kValue.m_uiLength = arOther.m_kValue.m_uiLength;
		}

		bool operator<(const HttpHeader& arOther) const { return m_kName.Compare(arOther.m_kName) < 0; }
	};
}

typedef bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> > HttpHeaderT;

void FUN_142680b50(HttpHeaderT* apFirst, __int64 aiHole, __int64 aiTop, HttpHeaderT&& arValue);

void FUN_142680240(HttpHeaderT* apFirst, __int64 aiHole, __int64 aiBottom, HttpHeaderT&& arValue)
{
	__int64 iTop = aiHole;
	__int64 iIdx = 2 * aiHole + 2;
	for (; iIdx < aiBottom; iIdx = 2 * iIdx + 2) {
		if (*(apFirst + iIdx) < *(apFirst + (iIdx - 1)))
			--iIdx;
		*(apFirst + aiHole) = std::move(*(apFirst + iIdx));
		aiHole = iIdx;
	}
	if (iIdx == aiBottom) {
		*(apFirst + aiHole) = std::move(*(apFirst + (aiBottom - 1)));
		aiHole = aiBottom - 1;
	}
	FUN_142680b50(apFirst, aiHole, iTop, std::move(arValue));
}
}   // namespace f4m_142680240

// @f4 0x142680450
namespace f4m_142680450 {
// src: PDB 1.10.155

int FUN_14259b790(const void* apFirst, const void* apSecond, size_t auiCount);

namespace bnet {
	template <class T>
	class BasicSubString {
	public:
		const T* m_pData;
		size_t m_uiLength;

		BasicSubString& operator=(const BasicSubString& arOther)
		{
			m_pData = arOther.m_pData;
			m_uiLength = arOther.m_uiLength;
			return *this;
		}

		size_t GetLength() const { return m_uiLength; }

		int LengthOrder(const BasicSubString& arOther) const
		{
			int iOrder = 0;
			if (m_uiLength != arOther.m_uiLength)
				iOrder = m_uiLength > arOther.m_uiLength ? 1 : -1;
			return iOrder;
		}

		int Compare(const BasicSubString& arOther) const
		{
			int iResult = FUN_14259b790(m_pData, arOther.m_pData, std::min(GetLength(), arOther.GetLength()));
			if (iResult == 0)
				iResult = LengthOrder(arOther);
			return iResult;
		}
	};

	template <class Name, class Value>
	class HttpHeader {
	public:
		Name m_kName;
		Value m_kValue;

		HttpHeader(const HttpHeader& arOther)
		{
			m_kName.m_uiLength = arOther.m_kName.m_uiLength;
			m_kName.m_pData = arOther.m_kName.m_pData;
			m_kValue.m_pData = arOther.m_kValue.m_pData;
			m_kValue.m_uiLength = arOther.m_kValue.m_uiLength;
		}

		bool operator<(const HttpHeader& arOther) const { return m_kName.Compare(arOther.m_kName) < 0; }
	};
}

template void std::_Insertion_sort1<bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*, bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> > >(bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*, bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*, bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*);
}   // namespace f4m_142680450

// @f4 0x142680660
namespace f4m_142680660 {
struct Elem_142680660 { char data[32]; };

typedef bool (*Pred_142680660)(const Elem_142680660&, void*);

Elem_142680660* FUN_142680660(Elem_142680660* first, Elem_142680660* last, void** value, Pred_142680660 pred)
{
    int64_t count = last - first;
    while (count > 0) {
        int64_t half = count / 2;
        Elem_142680660* mid = first + half;
        if (pred(*mid, *value)) {
            first = mid + 1;
            count -= half + 1;
        } else {
            count = half;
        }
    }
    return first;
}
}   // namespace f4m_142680660

// @f4 0x1426806f0
namespace f4m_1426806f0 {
// src: PDB 1.10.155

int FUN_14259b790(const void* apFirst, const void* apSecond, size_t auiCount);

namespace bnet {
	template <class T>
	class BasicSubString {
	public:
		const T* m_pData;
		size_t m_uiLength;

		BasicSubString& operator=(const BasicSubString& arOther)
		{
			m_pData = arOther.m_pData;
			m_uiLength = arOther.m_uiLength;
			return *this;
		}

		size_t GetLength() const { return m_uiLength; }

		int LengthOrder(const BasicSubString& arOther) const
		{
			int iOrder = 0;
			if (m_uiLength != arOther.m_uiLength)
				iOrder = m_uiLength > arOther.m_uiLength ? 1 : -1;
			return iOrder;
		}

		int Compare(const BasicSubString& arOther) const
		{
			int iResult = FUN_14259b790(m_pData, arOther.m_pData, std::min(GetLength(), arOther.GetLength()));
			if (iResult == 0)
				iResult = LengthOrder(arOther);
			return iResult;
		}
	};

	template <class Name, class Value>
	class HttpHeader {
	public:
		Name m_kName;
		Value m_kValue;

		HttpHeader(const HttpHeader& arOther)
		{
			m_kName = arOther.m_kName;
			m_kValue = arOther.m_kValue;
		}

		bool operator<(const HttpHeader& arOther) const { return m_kName.Compare(arOther.m_kName) < 0; }
	};
}

typedef bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> > HttpHeaderT;

void FUN_142680240(HttpHeaderT* apFirst, __int64 aiHole, __int64 aiBottom, HttpHeaderT&& arValue);

void FUN_1426806f0(HttpHeaderT* apFirst, HttpHeaderT* apLast, __int64* apDiff, HttpHeaderT* apValue)
{
	__int64 iBottom = apLast - apFirst;
	for (__int64 iHole = iBottom / 2; 0 < iHole;) {
		--iHole;
		HttpHeaderT kValue = std::move(*(apFirst + iHole));
		FUN_142680240(apFirst, iHole, iBottom, std::move(kValue));
	}
}
}   // namespace f4m_1426806f0

// @f4 0x142680790
namespace f4m_142680790 {
// src: PDB 1.10.155

namespace bnet {
	template <class T>
	class BasicSubString {
	public:
		const T* m_pData;
		size_t m_uiLength;

		BasicSubString& operator=(const BasicSubString& arOther)
		{
			m_pData = arOther.m_pData;
			m_uiLength = arOther.m_uiLength;
			return *this;
		}
	};

	int FUN_142682470(const BasicSubString<char>* apFirst, const BasicSubString<char>* apSecond);

	template <class Name, class Value>
	class HttpHeader {
	public:
		Name m_kName;
		Value m_kValue;

		HttpHeader(const HttpHeader& arOther)
		{
			m_kName = arOther.m_kName;
			m_kValue = arOther.m_kValue;
		}

		bool operator<(const HttpHeader& arOther) const { return FUN_142682470(&m_kName, &arOther.m_kName) < 0; }
	};
}

template void std::_Med3<bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*>(bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*, bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*, bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*);
}   // namespace f4m_142680790

// @f4 0x1426808a0
namespace f4m_1426808a0 {
struct Entry_1426808a0 {
    unsigned __int64 unk00, unk08, unk10, unk18;
};
void FUN_142680790(Entry_1426808a0*, Entry_1426808a0*, Entry_1426808a0*);

void FUN_1426808a0(Entry_1426808a0* first, Entry_1426808a0* middle, Entry_1426808a0* last)
{
    if (last - first > 40) {
        __int64 step = (last - first + 1) / 8;
        FUN_142680790(first, first + step, first + 2 * step);
        FUN_142680790(middle - step, middle, middle + step);
        FUN_142680790(last - 2 * step, last - step, last);
        FUN_142680790(first + step, middle, last - step);
    } else {
        FUN_142680790(first, middle, last);
    }
}
}   // namespace f4m_1426808a0

// @f4 0x142680a30
namespace f4m_142680a30 {
extern "C" void FUN_142680240(void* self, void* a, void* b, void* c);

extern "C" void FUN_142680a30(void* self, uint8_t* ptr)
{
    uint64_t tmp[4];
    tmp[0] = *reinterpret_cast<uint64_t*>(ptr - 0x20);
    tmp[1] = *reinterpret_cast<uint64_t*>(ptr - 0x18);
    tmp[2] = *reinterpret_cast<uint64_t*>(ptr - 0x10);
    tmp[3] = *reinterpret_cast<uint64_t*>(ptr - 0x08);
    *reinterpret_cast<uint64_t*>(ptr - 0x20) = *reinterpret_cast<uint64_t*>(self);
    *reinterpret_cast<uint64_t*>(ptr - 0x18) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x08);
    *reinterpret_cast<uint64_t*>(ptr - 0x10) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
    *reinterpret_cast<uint64_t*>(ptr - 0x08) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x18);
    int64_t diff = reinterpret_cast<int64_t>(ptr) - reinterpret_cast<int64_t>(self);
    int64_t count = (diff - 0x20) >> 5;
    FUN_142680240(self, nullptr, reinterpret_cast<void*>(count), tmp);
}
}   // namespace f4m_142680a30

// @f4 0x142680ad0
namespace f4m_142680ad0 {
extern "C" void FUN_142680240(void* self, void* a, void* b, void* c);

extern "C" void FUN_142680ad0(void* self, uint8_t* ptr)
{
    uint64_t tmp[4];
    tmp[0] = *reinterpret_cast<uint64_t*>(ptr - 0x20);
    tmp[1] = *reinterpret_cast<uint64_t*>(ptr - 0x18);
    tmp[2] = *reinterpret_cast<uint64_t*>(ptr - 0x10);
    tmp[3] = *reinterpret_cast<uint64_t*>(ptr - 0x08);
    *reinterpret_cast<uint64_t*>(ptr - 0x20) = *reinterpret_cast<uint64_t*>(self);
    *reinterpret_cast<uint64_t*>(ptr - 0x18) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x08);
    *reinterpret_cast<uint64_t*>(ptr - 0x10) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
    *reinterpret_cast<uint64_t*>(ptr - 0x08) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x18);
    int64_t diff = reinterpret_cast<int64_t>(ptr) - reinterpret_cast<int64_t>(self);
    int64_t count = (diff - 0x20) >> 5;
    FUN_142680240(self, nullptr, reinterpret_cast<void*>(count), tmp);
}
}   // namespace f4m_142680ad0

// @f4 0x142680b50
namespace f4m_142680b50 {
// src: PDB 1.10.155

int FUN_14259b790(const void* apFirst, const void* apSecond, size_t auiCount);

namespace bnet {
	template <class T>
	class BasicSubString {
	public:
		const T* m_pData;
		size_t m_uiLength;

		BasicSubString& operator=(const BasicSubString& arOther)
		{
			m_pData = arOther.m_pData;
			m_uiLength = arOther.m_uiLength;
			return *this;
		}

		size_t GetLength() const { return m_uiLength; }

		int LengthOrder(const BasicSubString& arOther) const
		{
			int iOrder = 0;
			if (m_uiLength != arOther.m_uiLength)
				iOrder = m_uiLength > arOther.m_uiLength ? 1 : -1;
			return iOrder;
		}

		int Compare(const BasicSubString& arOther) const
		{
			int iResult = FUN_14259b790(m_pData, arOther.m_pData, std::min(GetLength(), arOther.GetLength()));
			if (iResult == 0)
				iResult = LengthOrder(arOther);
			return iResult;
		}
	};

	template <class Name, class Value>
	class HttpHeader {
	public:
		Name m_kName;
		Value m_kValue;

		HttpHeader(const HttpHeader& arOther)
		{
			m_kName.m_uiLength = arOther.m_kName.m_uiLength;
			m_kName.m_pData = arOther.m_kName.m_pData;
			m_kValue.m_pData = arOther.m_kValue.m_pData;
			m_kValue.m_uiLength = arOther.m_kValue.m_uiLength;
		}

		bool operator<(const HttpHeader& arOther) const { return m_kName.Compare(arOther.m_kName) < 0; }
	};
}

template void std::_Push_heap<bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*, __int64, bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >>(bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*, __int64, __int64, bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >&&);
}   // namespace f4m_142680b50

// @f4 0x142680c80
namespace f4m_142680c80 {
// src: PDB 1.10.155

int FUN_14259b790(const void* apFirst, const void* apSecond, size_t auiCount);

namespace bnet {
	template <class T>
	class BasicSubString {
	public:
		const T* m_pData;
		size_t m_uiLength;

		BasicSubString& operator=(const BasicSubString& arOther)
		{
			m_pData = arOther.m_pData;
			m_uiLength = arOther.m_uiLength;
			return *this;
		}

		size_t GetLength() const { return m_uiLength; }

		int LengthOrder(const BasicSubString& arOther) const
		{
			int iOrder = 0;
			if (m_uiLength != arOther.m_uiLength)
				iOrder = m_uiLength > arOther.m_uiLength ? 1 : -1;
			return iOrder;
		}

		int Compare(const BasicSubString& arOther) const
		{
			int iResult = FUN_14259b790(m_pData, arOther.m_pData, std::min(GetLength(), arOther.GetLength()));
			if (iResult == 0)
				iResult = LengthOrder(arOther);
			return iResult;
		}
	};

	template <class Name, class Value>
	class HttpHeader {
	public:
		Name m_kName;
		Value m_kValue;

		HttpHeader(const HttpHeader& arOther)
		{
			m_kName.m_uiLength = arOther.m_kName.m_uiLength;
			m_kName.m_pData = arOther.m_kName.m_pData;
			m_kValue.m_pData = arOther.m_kValue.m_pData;
			m_kValue.m_uiLength = arOther.m_kValue.m_uiLength;
		}

		bool operator<(const HttpHeader& arOther) const { return m_kName.Compare(arOther.m_kName) < 0; }
	};
}

typedef bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> > HttpHeaderT;

std::pair<HttpHeaderT*, HttpHeaderT*> FUN_142680ed0(HttpHeaderT* apFirst, HttpHeaderT* apLast);
void FUN_1426806f0(HttpHeaderT* apFirst, HttpHeaderT* apLast, __int64* apDiff, HttpHeaderT* apValue);
void FUN_142680da0(HttpHeaderT* apFirst, HttpHeaderT* apLast);
void FUN_142680450(HttpHeaderT* apFirst, HttpHeaderT* apLast, HttpHeaderT* apValue);

void FUN_142680c80(HttpHeaderT* apFirst, HttpHeaderT* apLast, __int64 aiIdeal)
{
	__int64 iCount;
	for (; 32 < (iCount = apLast - apFirst) && 0 < aiIdeal;) {
		std::pair<HttpHeaderT*, HttpHeaderT*> kMid = FUN_142680ed0(apFirst, apLast);
		aiIdeal /= 2;
		aiIdeal += aiIdeal / 2;
		if (kMid.first - apFirst < apLast - kMid.second) {
			FUN_142680c80(apFirst, kMid.first, aiIdeal);
			apFirst = kMid.second;
		} else {
			FUN_142680c80(kMid.second, apLast, aiIdeal);
			apLast = kMid.first;
		}
	}
	if (32 < iCount) {
		if (1 < apLast - apFirst)
			FUN_1426806f0(apFirst, apLast, 0, 0);
		FUN_142680da0(apFirst, apLast);
	} else if (1 < iCount) {
		FUN_142680450(apFirst, apLast, 0);
	}
}
}   // namespace f4m_142680c80

// @f4 0x142680e70
namespace f4m_142680e70 {
struct Tag
{
};
void FUN_142681450(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_142680e70(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_142681450(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_142680e70
