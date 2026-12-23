// src/f4staging/f4blk_140ad0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x140ade770
namespace f4m_140ade770 {
// src: PC_PDB_2019 0x140ade770

template <class T>
struct BSTOptional_140ade770 {
    BSTOptional_140ade770() : m_hasValue(false) {}
    BSTOptional_140ade770(const BSTOptional_140ade770& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional_140ade770& operator=(const BSTOptional_140ade770& rhs) {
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

struct EventData_140ade770 {
    EventData_140ade770(const BSTOptional_140ade770<uint32_t>& opt)
        : m_opt(opt) {}

    BSTOptional_140ade770<uint32_t> m_opt;
    bool m_dirty;
};

struct EventSource_140ade770 {
    uint64_t m_unk00;
    BSTOptional_140ade770<uint32_t> m_opt;
    bool m_dirty;
    char m_pad11[3];
    BSSpinLock m_lock;

    EventData_140ade770 ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData_140ade770 out(m_opt);
        out.m_dirty = m_dirty;
        m_dirty = false;
        return out;
    }
};

class EventSink_140ade770 {
public:
    const BSTOptional_140ade770<EventData_140ade770>& GetEventData_140ade770();

    BSTOptional_140ade770<EventData_140ade770> m_data;
    EventSource_140ade770* m_source;
};

const BSTOptional_140ade770<EventData_140ade770>& EventSink_140ade770::GetEventData_140ade770() {
    if (!m_data.m_hasValue) {
        EventData_140ade770 tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData_140ade770(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace f4m_140ade770

// @f4 0x140ade860
namespace f4m_140ade860 {
// src: PC_PDB_2019 0x140ade860

template <class T>
struct BSTOptional_140ade860 {
    BSTOptional_140ade860() : m_hasValue(false) {}
    BSTOptional_140ade860(const BSTOptional_140ade860& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional_140ade860& operator=(const BSTOptional_140ade860& rhs) {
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

struct EventData_140ade860 {
    EventData_140ade860(const BSTOptional_140ade860<uint32_t>& opt)
        : m_opt(opt) {}

    BSTOptional_140ade860<uint32_t> m_opt;
    bool m_dirty;
};

struct EventSource_140ade860 {
    char m_unk00[0x28];
    BSTOptional_140ade860<uint32_t> m_opt;
    bool m_dirty;
    char m_pad[3];
    BSSpinLock m_lock;

    EventData_140ade860 ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData_140ade860 out(m_opt);
        out.m_dirty = m_dirty;
        m_dirty = false;
        return out;
    }
};

class EventSink_140ade860 {
public:
    const BSTOptional_140ade860<EventData_140ade860>& GetEventData_140ade860();

    BSTOptional_140ade860<EventData_140ade860> m_data;
    EventSource_140ade860* m_source;
};

const BSTOptional_140ade860<EventData_140ade860>& EventSink_140ade860::GetEventData_140ade860() {
    if (!m_data.m_hasValue) {
        EventData_140ade860 tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData_140ade860(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace f4m_140ade860

// @f4 0x140aded30
namespace f4m_140aded30 {
// src: PC_PDB_2019 0x140aded30

template <class T>
struct BSTOptional_140aded30 {
    BSTOptional_140aded30() : m_hasValue(false) {}
    BSTOptional_140aded30(const BSTOptional_140aded30& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional_140aded30& operator=(const BSTOptional_140aded30& rhs) {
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

struct EventData_140aded30 {
    EventData_140aded30(const BSTOptional_140aded30<uint32_t>& opt)
        : m_opt(opt) {}

    BSTOptional_140aded30<uint32_t> m_opt;
    bool m_dirty;
};

struct EventSource_140aded30 {
    char m_unk00[0x48];
    BSTOptional_140aded30<uint32_t> m_opt;
    bool m_dirty;
    char m_pad[3];
    BSSpinLock m_lock;

    EventData_140aded30 ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData_140aded30 out(m_opt);
        out.m_dirty = m_dirty;
        m_dirty = false;
        return out;
    }
};

class EventSink_140aded30 {
public:
    const BSTOptional_140aded30<EventData_140aded30>& GetEventData_140aded30();

    BSTOptional_140aded30<EventData_140aded30> m_data;
    EventSource_140aded30* m_source;
};

const BSTOptional_140aded30<EventData_140aded30>& EventSink_140aded30::GetEventData_140aded30() {
    if (!m_data.m_hasValue) {
        EventData_140aded30 tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData_140aded30(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace f4m_140aded30

// @f4 0x140adeec0
namespace f4m_140adeec0 {
// src: PC_PDB_2019 0x140adeec0

template <class T>
struct BSTOptional_140adeec0 {
    BSTOptional_140adeec0() : m_hasValue(false) {}
    BSTOptional_140adeec0(const BSTOptional_140adeec0& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional_140adeec0& operator=(const BSTOptional_140adeec0& rhs) {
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

struct EventData_140adeec0 {
    EventData_140adeec0(const BSTOptional_140adeec0<float>& opt)
        : m_opt(opt) {}

    BSTOptional_140adeec0<float> m_opt;
    bool m_dirty;
};

struct EventSource_140adeec0 {
    char m_unk00[0x68];
    BSTOptional_140adeec0<float> m_opt;
    bool m_dirty;
    char m_pad[3];
    BSSpinLock m_lock;

    EventData_140adeec0 ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData_140adeec0 out(m_opt);
        out.m_dirty = m_dirty;
        
        return out;
    }
};

class EventSink_140adeec0 {
public:
    const BSTOptional_140adeec0<EventData_140adeec0>& GetEventData_140adeec0();

    BSTOptional_140adeec0<EventData_140adeec0> m_data;
    EventSource_140adeec0* m_source;
};

const BSTOptional_140adeec0<EventData_140adeec0>& EventSink_140adeec0::GetEventData_140adeec0() {
    if (!m_data.m_hasValue) {
        EventData_140adeec0 tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData_140adeec0(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace f4m_140adeec0
