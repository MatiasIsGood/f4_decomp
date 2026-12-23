// src/f4staging/f4blk_142530000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x14253d020
namespace f4m_14253d020 {
// src: PC_PDB_2019 0x14253d020

struct BSTObjectArenaScrapAlloc
{
	void* pUnknown00;
};

namespace VelocityObstacle
{
	// Layout not recovered; only the size (0xA0) matters here.
	class Polygon
	{
	public:
		Polygon(const Polygon& arOther);

		void* pUnknown00;
		void* pUnknown08;
		void* pUnknown10;
		void* pUnknown18;
		void* pUnknown20;
		void* pUnknown28;
		void* pUnknown30;
		void* pUnknown38;
		void* pUnknown40;
		void* pUnknown48;
		void* pUnknown50;
		void* pUnknown58;
		void* pUnknown60;
		void* pUnknown68;
		void* pUnknown70;
		void* pUnknown78;
		void* pUnknown80;
		void* pUnknown88;
		void* pUnknown90;
		void* pUnknown98;
	};

	class ObstaclePolygon : public Polygon
	{
	public:
		~ObstaclePolygon();
		bool CheckVelocity(const NiPoint3& arLocation, const NiPoint3& arVelocity, float& arfTOI, float& arfTOE) const;

		unsigned int uiUnknownA0;
	};
}

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
	struct Page
	{
		T Items[N];
		Page* pNext;
	};

	class const_iterator
	{
	public:
		const_iterator(char* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}
		const T& operator*() const { return *reinterpret_cast<const T*>(pPos); }
		bool operator!=(const const_iterator& arOther) const { return pPos != arOther.pPos; }
		const_iterator& operator++()
		{
			pPos += sizeof(T);
			char* pEnd = reinterpret_cast<char*>(pPage) + sizeof(T) * N;
			if (pPos >= pEnd)
			{
				pPage = *reinterpret_cast<Page**>(pEnd);
				if (pPage)
					pPos = reinterpret_cast<char*>(pPage);
			}
			return *this;
		}

		char* pPos;
		Page* pPage;
	};

	char* Normalize(char* apPos) const
	{
		if (pCurr)
		{
			char* pEnd = reinterpret_cast<char*>(pCurr) + sizeof(T) * N;
			if (apPos >= pEnd)
			{
				Page* pNextPage = *reinterpret_cast<Page**>(pEnd);
				if (pNextPage)
					apPos = reinterpret_cast<char*>(pNextPage);
			}
		}
		return apPos;
	}

	const_iterator begin() const
	{
		return (pCurrHeadPos == pCurrAddPos) ? const_iterator(Normalize(pCurrAddPos), 0) : const_iterator(pHead ? pCurrHeadPos : 0, pHead);
	}

	const_iterator end() const
	{
		return const_iterator(Normalize(pCurrAddPos), 0);
	}

	Page* pHead;
	Page** ppTail;
	Page* pCurr;
	Page* pAvail;
	char* pCurrAddPos;
	char* pCurrHeadPos;
	unsigned int Size;
};

// Anonymous-namespace function in the original.
bool FUN_14253d020(const BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>& arPolygons, const NiPoint3& arLocation, const NiPoint3& arVelocity, float afTimeToStop, float& arfInOutMinTOI)
{
	typedef BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32> Arena;
	bool bResult = true;
	float fMinTOI = FLT_MAX;
	Arena::const_iterator robstaclePolygonIteratorC = arPolygons.begin();
	Arena::const_iterator end = arPolygons.end();
	for (; robstaclePolygonIteratorC != end; ++robstaclePolygonIteratorC)
	{
		VelocityObstacle::ObstaclePolygon polygon = *robstaclePolygonIteratorC;
		float ftoi = FLT_MAX;
		float ftoe = FLT_MAX;
		if (!polygon.CheckVelocity(arLocation, arVelocity, ftoi, ftoe))
		{
			float fLimit = !(fMinTOI >= afTimeToStop) ? fMinTOI : afTimeToStop;
			if (!(ftoi >= fLimit))
			{
				bResult = false;
				fMinTOI = ftoi;
			}
		}
	}
	if (!bResult)
		arfInOutMinTOI = fMinTOI;
	return bResult;
}
}   // namespace f4m_14253d020
