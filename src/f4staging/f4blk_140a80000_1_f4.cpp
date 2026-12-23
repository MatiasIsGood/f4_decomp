// src/f4staging/f4blk_140a80000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x140a81ac0
namespace f4m_140a81ac0 {
template <class T>
class BSTOptional
{
public:
	BSTOptional() : bHasValue(false) {}
	BSTOptional(const BSTOptional& arOptional) : bHasValue(false)
	{
		if (arOptional.bHasValue)
		{
			new (&Data) T(arOptional.Data);
			bHasValue = true;
		}
	}
	~BSTOptional() { Reset(); }
	BSTOptional& operator=(const BSTOptional& arOptional)
	{
		bHasValue = false;
		if (arOptional.bHasValue)
		{
			new (&Data) T(arOptional.Data);
			bHasValue = true;
		}
		return *this;
	}

	void Reset()
	{
		if (bHasValue)
		{
			bHasValue = false;
		}
	}

	bool HasValue() const { return bHasValue; }
	const T& Value() const { return Data; }

	T Data;
	bool bHasValue;
};

struct CurrentRadsPercentOfLethal
{
};

// A value event as the sink hands it out: the latest value (if any) and whether it changed since the last read.
template <class T>
struct BSTValueEvent
{
	BSTValueEvent() : bChanged(false) {}

	BSTOptional<float> OptionalValue;
	bool bChanged;
};

template <class T>
class BSTValueEventSink
{
public:
	virtual ~BSTValueEventSink();

	// Takes the pending event, leaving the sink clean.
	void ConsumeEvent(BSTValueEvent<T>& arEvent)
	{
		BSAutoLock<BSSpinLock> lock(DataLock);
		arEvent.OptionalValue = OptionalValue;
		arEvent.bChanged = bDirty;
		bDirty = false;
		OptionalValue.Reset();
	}

	BSTOptional<float> OptionalValue;
	bool bDirty;
	BSSpinLock DataLock;
};

class BSGFxObject
{
public:
	void SetMemberFloat(const char* apName, float afValue);

	unsigned char pad00[0x38];
};

class BSTEventSinkBase
{
public:
	virtual ~BSTEventSinkBase();
};

class BSGFxShaderFXTarget : public BSTEventSinkBase, public BSGFxObject
{
};

class HUDPlayerHealthMeter
{
public:
	void UpdateRadsBar();

	unsigned char pad00[0x408];
	BSGFxShaderFXTarget RadsBar_mc;
	unsigned char pad448[0x4d0 - 0x448];
	BSTValueEventSink<CurrentRadsPercentOfLethal> RadsPercentOfLethal;
};

// src: PC_PDB_2019 0x140a81ac0
void HUDPlayerHealthMeter::UpdateRadsBar()
{
	BSTValueEvent<CurrentRadsPercentOfLethal> radsEvent;
	RadsPercentOfLethal.ConsumeEvent(radsEvent);
	if (radsEvent.bChanged)
	{
		if (radsEvent.OptionalValue.HasValue())
		{
			RadsBar_mc.SetMemberFloat("Percent", radsEvent.OptionalValue.Value());
		}
		else
		{
			RadsBar_mc.SetMemberFloat("Percent", 0.0f);
		}
	}
}
}   // namespace f4m_140a81ac0
