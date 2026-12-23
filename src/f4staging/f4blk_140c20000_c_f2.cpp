// src/f4staging/f4blk_140c20000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>

// @f4 0x140c2c0d0
namespace f4m_140c2c0d0 {
// src: PC_PDB_2019 0x140c2c0d0
// Game/Interface/PipboyMapData.cpp

class IPipboyThrottledValue;

class PipboyThrottleManager
{
public:
	void Register(IPipboyThrottledValue* apValue, unsigned int auiId);
};

class BSPrecisionTimer
{
public:
	BSPrecisionTimer() : iStartTime(0), iDuration(0) {}

	static __int64 GetTimer();

	__int64 iStartTime;
	__int64 iDuration;
};

extern float DAT_142c4b1f0;
extern float DAT_143845850;

class PipboyValue
{
public:
	PipboyValue(PipboyValue* apParent);
	virtual ~PipboyValue();

	unsigned int GetId() const;

	unsigned int uiId;
	bool IsDirtyToGame;
	bool IsDirtyToCompanion;
	PipboyValue* pParentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
	PipboyPrimitiveValue(T aValue, PipboyValue* apParent) : PipboyValue(apParent), Value(aValue) {}
	virtual void Serialize(void** apData);

protected:
	virtual void OnValueChanged();

	T Value;
};

class IPipboyThrottledValue
{
public:
	virtual ~IPipboyThrottledValue();
	virtual void Update() = 0;
};

template <class T>
struct PipboyThrottleSettings
{
	PipboyThrottleSettings();

	float DelayMs;
	std::function<bool (T, T)> Predicate;
};

template <class T>
class PipboyPrimitiveThrottledValue : public PipboyPrimitiveValue<T>, public IPipboyThrottledValue
{
public:
	PipboyPrimitiveThrottledValue(PipboyThrottleManager& arManager, T aValue, PipboyValue* apParent, const PipboyThrottleSettings<T>& arSettings) throw();
	virtual void Update();

	PipboyThrottleManager& rManager;
	T LastCleanValue;
	BSPrecisionTimer LastUpdateTimer;
	float DelayMs;
	std::function<bool (T, T)> Predicate;
};

template <>
PipboyPrimitiveThrottledValue<float>::PipboyPrimitiveThrottledValue(PipboyThrottleManager& arManager, float aValue, PipboyValue* apParent, const PipboyThrottleSettings<float>& arSettings) throw() :
	PipboyPrimitiveValue<float>(aValue, apParent),
	rManager(arManager),
	LastCleanValue(aValue),
	DelayMs(arSettings.DelayMs),
	Predicate(arSettings.Predicate)
{
	rManager.Register(this, GetId());
	const float fDelayMs = DelayMs;
	if (fDelayMs != DAT_142c4b1f0)
	{
		LastUpdateTimer.iStartTime = BSPrecisionTimer::GetTimer();
		LastUpdateTimer.iDuration = (__int64)(fDelayMs * DAT_143845850);
	}
}
}   // namespace f4m_140c2c0d0

// @f4 0x140c2c1b0
namespace f4m_140c2c1b0 {
// src: PC_PDB_2019 0x140c2c1b0
// Game/Interface/PipboyMapData.cpp

class IPipboyThrottledValue;

class PipboyThrottleManager
{
public:
	void Register(IPipboyThrottledValue* apValue, unsigned int auiId);
};

class BSPrecisionTimer
{
public:
	BSPrecisionTimer() : iStartTime(0), iDuration(0) {}

	static __int64 GetTimer();

	__int64 iStartTime;
	__int64 iDuration;
};

extern float DAT_142c4b1f0;
extern float DAT_143845850;

class PipboyValue
{
public:
	PipboyValue(PipboyValue* apParent);
	virtual ~PipboyValue();

	unsigned int GetId() const;

	unsigned int uiId;
	bool IsDirtyToGame;
	bool IsDirtyToCompanion;
	PipboyValue* pParentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
	PipboyPrimitiveValue(T aValue, PipboyValue* apParent) : PipboyValue(apParent), Value(aValue) {}
	virtual void Serialize(void** apData);

protected:
	virtual void OnValueChanged();

	T Value;
};

class IPipboyThrottledValue
{
public:
	virtual ~IPipboyThrottledValue();
	virtual void Update() = 0;
};

template <class T>
struct PipboyThrottleSettings
{
	PipboyThrottleSettings();

	float DelayMs;
	std::function<bool (T, T)> Predicate;
};

template <class T>
class PipboyPrimitiveThrottledValue : public PipboyPrimitiveValue<T>, public IPipboyThrottledValue
{
public:
	PipboyPrimitiveThrottledValue(PipboyThrottleManager& arManager, T aValue, PipboyValue* apParent, const PipboyThrottleSettings<T>& arSettings) throw();
	virtual void Update();

	PipboyThrottleManager& rManager;
	T LastCleanValue;
	BSPrecisionTimer LastUpdateTimer;
	float DelayMs;
	std::function<bool (T, T)> Predicate;
};

template <>
PipboyPrimitiveThrottledValue<bool>::PipboyPrimitiveThrottledValue(PipboyThrottleManager& arManager, bool aValue, PipboyValue* apParent, const PipboyThrottleSettings<bool>& arSettings) throw() :
	PipboyPrimitiveValue<bool>(aValue, apParent),
	rManager(arManager),
	LastCleanValue(aValue),
	DelayMs(arSettings.DelayMs),
	Predicate(arSettings.Predicate)
{
	rManager.Register(this, GetId());
	const float fDelayMs = DelayMs;
	if (fDelayMs != DAT_142c4b1f0)
	{
		LastUpdateTimer.iStartTime = BSPrecisionTimer::GetTimer();
		LastUpdateTimer.iDuration = (__int64)(fDelayMs * DAT_143845850);
	}
}
}   // namespace f4m_140c2c1b0
