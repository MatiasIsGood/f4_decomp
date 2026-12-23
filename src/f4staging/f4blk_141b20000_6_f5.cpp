// src/f4staging/f4blk_141b20000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x141b264a0
namespace f4m_141b264a0 {
class BSTArrayIteratorBase
{
public:
	~BSTArrayIteratorBase() {}
};

template <class TElement, class TArrayAllocator = BSTArrayHeapAllocator>
class BSTArrayIterator : public BSTArrayIteratorBase
{
public:
	BSTArrayIterator(TElement* apItem) : pItem(apItem) {}
	BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}

	bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
	TElement& operator*() const { return *pItem; }
	TElement* operator->() const { return pItem; }
	BSTArrayIterator& operator++() { ++pItem; return *this; }

	TElement* pItem;    // 00
};

template <class TElement, class TArrayAllocator = BSTArrayHeapAllocator>
class BSTArray : public TArrayAllocator, public BSTArrayBase
{
public:
	typedef BSTArrayIterator<TElement, TArrayAllocator> iterator;

	iterator begin() { return iterator(!this->size ? 0 : (TElement*)this->data); }
	iterator end() { return iterator(!this->size ? 0 : (TElement*)this->data + this->size); }

	iterator RemoveFast(iterator aIter)
	{
		uint32_t uiIndex = (uint32_t)(aIter.pItem - (TElement*)this->data);
		uint32_t uiMove = this->size - uiIndex - 1;
		uiMove = uiMove < 1 ? uiMove : 1;
		MoveItems(this->data, uiIndex, this->size - uiMove, uiMove, sizeof(TElement));
		--this->size;
		if (!this->size)
			return iterator(0);
		return iterator((TElement*)this->data + uiIndex);
	}
};

namespace
{
	struct Continuous
	{
		float fIntensity;			// 00
		uint8_t unknown004[4];		// 04
	};

	struct Timed
	{
		float fIntensity;			// 00
		float fRemainingTime;		// 04
	};

	struct Pattern
	{
		float fIntensity;			// 00
		float fDuration;			// 04
		uint32_t uiType;			// 08
		uint32_t uiPeriod;			// 0C
		uint32_t uiElapsed;			// 10
	};

	class BSGamepadDevice
	{
	public:
		virtual void Initialize() = 0;
		virtual void Poll(float afElapsedTime) = 0;
		virtual void Shutdown() = 0;
		virtual bool IsConnected() const = 0;
		virtual void* unknownVirtual020(uint32_t auiFlags) = 0;
		virtual void ClearInputState() = 0;
		virtual void SetVibration(float afBigRumble, float afSmallRumble) = 0;
	};

	class BSInputDeviceManager
	{
	public:
		BSGamepadDevice* FUN_141b2bfd0();	// BSInputDeviceManager::QGamepad
	};

	struct PatternUpdater
	{
		float afElapsedTime;	// 00

		inline void FUN_141b26a10(float& arRumble, BSTArray<Pattern, BSTArrayHeapAllocator>& arPatterns) const
		{
			BSTArray<Pattern, BSTArrayHeapAllocator>::iterator it = arPatterns.begin();
			while (it != arPatterns.end())
			{
				uint32_t uiPhase = it->uiElapsed % it->uiPeriod;
				float fHalfPeriod = (float)it->uiPeriod * 0.5f;
				float fPhase = (float)uiPhase;
				float fValue;
				switch (it->uiType)
				{
				case 1:
					if (fPhase > fHalfPeriod)
						fValue = it->fIntensity;
					else
						fValue = 0.0f;
					break;
				case 2:
					if ((float)it->uiElapsed < fHalfPeriod)
						fValue = (fPhase / fHalfPeriod) * it->fIntensity;
					else
						fValue = (1.0f - ((fPhase - fHalfPeriod) / fHalfPeriod)) * it->fIntensity;
					break;
				case 3:
					if (fPhase < fHalfPeriod)
						fValue = (fPhase / fHalfPeriod) * it->fIntensity;
					else
						fValue = ((fPhase - fHalfPeriod) / fHalfPeriod) * it->fIntensity;
					break;
				default:
					fValue = it->fIntensity;
					break;
				}
				if (arRumble <= fValue)
					arRumble = fValue;
				it->uiElapsed += (uint32_t)(afElapsedTime * 1000.0f);
				if ((float)it->uiElapsed > it->fDuration)
					it = arPatterns.RemoveFast(it);
				else
					++it;
			}
		}
	};
}

extern BSSpinLock DAT_145b5be50;
extern uint32_t DAT_145b5bdbc;
extern BSTArray<Timed, BSTArrayHeapAllocator> DAT_145b5bdc0;
extern BSTArray<Timed, BSTArrayHeapAllocator> DAT_145b5bdd8;
extern BSTArray<Continuous, BSTArrayHeapAllocator> DAT_145b5bdf0;
extern BSTArray<Continuous, BSTArrayHeapAllocator> DAT_145b5be08;
extern BSTArray<Pattern, BSTArrayHeapAllocator> DAT_145b5be20;
extern BSTArray<Pattern, BSTArrayHeapAllocator> DAT_145b5be38;
extern float DAT_1438462f8;
extern float DAT_143846310;
extern bool DAT_1438462e8;
extern uint32_t DAT_1438462e0;
extern uint32_t DAT_1438462e4;
extern BSInputDeviceManager* DAT_145a5f668;

namespace Rumble
{

// src: PC_PDB_2019 0x141b264a0
void Update(float afElapsedTime)
{
	BSAutoLock<BSSpinLock> autoLock(DAT_145b5be50);

	if (DAT_145b5bdbc != 0)
		return;
	if (afElapsedTime <= 0.0f)
		return;

	float fbigRumble = 0.0f;
	float fsmallRumble = 0.0f;
	PatternUpdater patternUpdater = { afElapsedTime };

	for (Continuous& rContinuous : DAT_145b5bdf0)
	{
		if (fbigRumble <= rContinuous.fIntensity)
			fbigRumble = rContinuous.fIntensity;
	}

	BSTArray<Timed, BSTArrayHeapAllocator>::iterator itTimed = DAT_145b5bdc0.begin();
	while (itTimed != DAT_145b5bdc0.end())
	{
		if (fbigRumble <= itTimed->fIntensity)
			fbigRumble = itTimed->fIntensity;
		if (itTimed->fRemainingTime > afElapsedTime)
		{
			itTimed->fRemainingTime -= afElapsedTime;
			++itTimed;
		}
		else
			itTimed = DAT_145b5bdc0.RemoveFast(itTimed);
	}

	patternUpdater.FUN_141b26a10(fbigRumble, DAT_145b5be20);

	for (Continuous& rContinuous : DAT_145b5be08)
	{
		if (fsmallRumble <= rContinuous.fIntensity)
			fsmallRumble = rContinuous.fIntensity;
	}

	BSTArray<Timed, BSTArrayHeapAllocator>::iterator itTimedSmall = DAT_145b5bdd8.begin();
	while (itTimedSmall != DAT_145b5bdd8.end())
	{
		if (fsmallRumble <= itTimedSmall->fIntensity)
			fsmallRumble = itTimedSmall->fIntensity;
		if (itTimedSmall->fRemainingTime > afElapsedTime)
		{
			itTimedSmall->fRemainingTime -= afElapsedTime;
			++itTimedSmall;
		}
		else
			itTimedSmall = DAT_145b5bdd8.RemoveFast(itTimedSmall);
	}

	patternUpdater.FUN_141b26a10(fsmallRumble, DAT_145b5be38);

	fsmallRumble *= DAT_1438462f8;
	fbigRumble *= DAT_143846310;
	if (fsmallRumble > 1.0f)
		fsmallRumble = 1.0f;
	else if (fsmallRumble < 0.0f)
		fsmallRumble = 0.0f;
	if (fbigRumble > 1.0f)
		fbigRumble = 1.0f;
	else if (fbigRumble < 0.0f)
		fbigRumble = 0.0f;

	if (DAT_1438462e8)
	{
		uint16_t usBigRumble = (uint16_t)((float)DAT_1438462e0 * fbigRumble);
		uint16_t usSmallRumble = (uint16_t)((float)DAT_1438462e4 * fsmallRumble);
		BSGamepadDevice* pGamepad = DAT_145a5f668->FUN_141b2bfd0();
		if (pGamepad)
			pGamepad->SetVibration((float)usBigRumble, (float)usSmallRumble);
	}
}

}
}   // namespace f4m_141b264a0
