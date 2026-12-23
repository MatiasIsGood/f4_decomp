// src/f4staging/f4blk_140a10000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include <utility>

// @f4 0x140a144c0
namespace f4m_140a144c0 {
// src: PC_PDB_2019 0x140a144c0

template <class T>
struct BSTOptional_140a144c0 {
    BSTOptional_140a144c0() : m_hasValue(false) {}
    BSTOptional_140a144c0(const BSTOptional_140a144c0& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional_140a144c0& operator=(const BSTOptional_140a144c0& rhs) {
        if (&rhs != this) {
            if (rhs.m_hasValue) {
                if (m_hasValue) {
                    m_value = rhs.m_value;
                } else {
                    new (&m_value) T(rhs.m_value);
                    m_hasValue = true;
                }
            } else if (m_hasValue) {
                m_hasValue = false;
            }
        }
        return *this;
    }

    T m_value;
    bool m_hasValue;
};

struct EventData_140a144c0 {
    EventData_140a144c0(const BSTOptional_140a144c0<uint32_t>& opt)
        : m_opt(opt) {}

    BSTOptional_140a144c0<uint32_t> m_opt;
    bool m_dirty;
};

struct EventSource_140a144c0 {
    char m_unk00[0x1f8];
    BSTOptional_140a144c0<uint32_t> m_opt;
    bool m_dirty;
    char m_pad[3];
    BSSpinLock m_lock;

    EventData_140a144c0 ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData_140a144c0 out(m_opt);
        out.m_dirty = m_dirty;
        m_dirty = false;
        return out;
    }
};

class EventSink_140a144c0 {
public:
    const BSTOptional_140a144c0<EventData_140a144c0>& GetEventData_140a144c0();

    BSTOptional_140a144c0<EventData_140a144c0> m_data;
    EventSource_140a144c0* m_source;
};

const BSTOptional_140a144c0<EventData_140a144c0>& EventSink_140a144c0::GetEventData_140a144c0() {
    if (!m_data.m_hasValue) {
        EventData_140a144c0 tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData_140a144c0(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace f4m_140a144c0

// @f4 0x140a145c0
namespace f4m_140a145c0 {
// The two ammo counts shown on the HUD.
struct PlayerAmmoCountEvent
{
    uint32_t uiClipAmmo;
    uint32_t uiReserveAmmo;
};

template <class T>
class BSTOptional
{
public:
    BSTOptional() : bHasValue(false) {}

    BSTOptional(const BSTOptional& arOther) : bHasValue(false)
    {
        if (arOther.bHasValue)
        {
            new (&kValue) T(arOther.kValue);
            bHasValue = true;
        }
    }

    BSTOptional(BSTOptional&& arOther) : bHasValue(false)
    {
        if (arOther.bHasValue)
        {
            new (&kValue) T(std::move(arOther.kValue));
            bHasValue = true;
        }
    }

    BSTOptional& operator=(BSTOptional&& arOther)
    {
        if (&arOther != this)
        {
            if (arOther.bHasValue)
            {
                if (bHasValue)
                {
                    kValue = std::move(arOther.kValue);
                }
                else
                {
                    new (&kValue) T(std::move(arOther.kValue));
                    bHasValue = true;
                }
            }
            else if (bHasValue)
            {
                bHasValue = false;
            }
        }
        return *this;
    }

    T kValue;
    bool bHasValue;
};

template <class Event>
class BSTValueEventSink
{
public:
    struct BSTEventValueData
    {
        BSTEventValueData() : bChanged(false) {}
        BSTEventValueData(const BSTEventValueData& arOther) : kOptionalValue(arOther.kOptionalValue), bChanged(arOther.bChanged) {}
        BSTEventValueData(BSTEventValueData&& arOther) : kOptionalValue(std::move(arOther.kOptionalValue)), bChanged(arOther.bChanged) {}

        BSTEventValueData& operator=(BSTEventValueData&& arOther)
        {
            kOptionalValue = std::move(arOther.kOptionalValue);
            bChanged = arOther.bChanged;
            return *this;
        }

        BSTOptional<Event> kOptionalValue;
        bool bChanged;
    };

    uint8_t pad000[0x1c0];
    BSTEventValueData kEventData;
    BSSpinLock kDataLock;
};

// Reads the player's ammo count from its event sink when first asked.
struct PlayerAmmoCountCalculation
{
    BSTValueEventSink<PlayerAmmoCountEvent>* pSink;

    BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData operator()() const
    {
        BSTValueEventSink<PlayerAmmoCountEvent>* pAmmoSink = pSink;
        BSAutoLock<BSSpinLock> kLock(pAmmoSink->kDataLock);
        BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData kResult(pAmmoSink->kEventData);
        pAmmoSink->kEventData.bChanged = false;
        return kResult;
    }
};

template <class Calculation>
class BSTCachedCalculation
{
public:
    typedef BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData ValueType;

    ValueType& operator()();

    ValueType kValue;
    bool bCalculated;
    Calculation kCalculation;
};

// src: PC_PDB_2019 0x140a145c0
template <>
BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData& BSTCachedCalculation<PlayerAmmoCountCalculation>::operator()()
{
    if (!bCalculated)
    {
        ValueType kTemp = kCalculation();
        if (bCalculated)
        {
            kValue = std::move(kTemp);
        }
        else
        {
            new (&kValue) ValueType(std::move(kTemp));
            bCalculated = true;
        }
    }
    return kValue;
}
}   // namespace f4m_140a145c0

// @f4 0x140a146d0
namespace f4m_140a146d0 {
// src: PC_PDB_2019 0x140a146d0

template <class T>
struct BSTOptional_140a146d0 {
    BSTOptional_140a146d0() : m_hasValue(false) {}
    BSTOptional_140a146d0(const BSTOptional_140a146d0& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional_140a146d0& operator=(const BSTOptional_140a146d0& rhs) {
        if (&rhs != this) {
            if (rhs.m_hasValue) {
                if (m_hasValue) {
                    m_value = rhs.m_value;
                } else {
                    new (&m_value) T(rhs.m_value);
                    m_hasValue = true;
                }
            } else if (m_hasValue) {
                m_hasValue = false;
            }
        }
        return *this;
    }

    T m_value;
    bool m_hasValue;
};

struct EventData_140a146d0 {
    EventData_140a146d0(const BSTOptional_140a146d0<uint32_t>& opt)
        : m_opt(opt) {}

    BSTOptional_140a146d0<uint32_t> m_opt;
    bool m_dirty;
};

struct EventSource_140a146d0 {
    char m_unk00[0x218];
    BSTOptional_140a146d0<uint32_t> m_opt;
    bool m_dirty;
    char m_pad[3];
    BSSpinLock m_lock;

    EventData_140a146d0 ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData_140a146d0 out(m_opt);
        out.m_dirty = m_dirty;
        m_dirty = false;
        return out;
    }
};

class EventSink_140a146d0 {
public:
    const BSTOptional_140a146d0<EventData_140a146d0>& GetEventData_140a146d0();

    BSTOptional_140a146d0<EventData_140a146d0> m_data;
    EventSource_140a146d0* m_source;
};

const BSTOptional_140a146d0<EventData_140a146d0>& EventSink_140a146d0::GetEventData_140a146d0() {
    if (!m_data.m_hasValue) {
        EventData_140a146d0 tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData_140a146d0(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace f4m_140a146d0
