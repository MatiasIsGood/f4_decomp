// src/f4staging/f4blk_141b20000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b20890
namespace f4m_141b20890 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class UserEventEnabledEvent;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink;

// src: RTTI
template <class Event>
class BSTEventSource;

template <>
class BSTEventSource<UserEventEnabledEvent> {
public:
    // BSTEventSource<UserEventEnabledEvent>::RegisterSink(BSTEventSink<UserEventEnabledEvent>*)  // src: modding community (Buffout 4 PDB)
    void FUN_141b25170(BSTEventSink<UserEventEnabledEvent>* value);
};

// class key unknown (no RTTI)
class BSInputEnableManager {
public:
    void RegisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent>* value);

    uint8_t pad00[0x8];
    BSTEventSource<UserEventEnabledEvent> source;
};

// Forwards to the source in memory context 86.  src: modding community (Buffout 4 PDB)
void BSInputEnableManager::RegisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent>* value)
{
    MemoryContextScope context(86);
    source.FUN_141b25170(value);
}
}   // namespace f4m_141b20890

// @f4 0x141b208e0
namespace f4m_141b208e0 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class UserEventEnabledEvent;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink;

// src: RTTI
template <class Event>
class BSTEventSource;

template <>
class BSTEventSource<UserEventEnabledEvent> {
public:
    // BSTEventSource<UserEventEnabledEvent>::UnregisterSink(BSTEventSink<UserEventEnabledEvent>*)  // src: modding community (Buffout 4 PDB)
    void FUN_141b25ab0(BSTEventSink<UserEventEnabledEvent>* value);
};

// class key unknown (no RTTI)
class BSInputEnableManager {
public:
    void UnregisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent>* value);

    uint8_t pad00[0x8];
    BSTEventSource<UserEventEnabledEvent> source;
};

// Forwards to the source in memory context 86.  src: modding community (Buffout 4 PDB)
void BSInputEnableManager::UnregisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent>* value)
{
    MemoryContextScope context(86);
    source.FUN_141b25ab0(value);
}
}   // namespace f4m_141b208e0

// @f4 0x141b20930
namespace f4m_141b20930 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class OtherEventEnabledEvent;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink;

// src: RTTI
template <class Event>
class BSTEventSource;

template <>
class BSTEventSource<OtherEventEnabledEvent> {
public:
    // BSTEventSource<OtherEventEnabledEvent>::RegisterSink(BSTEventSink<OtherEventEnabledEvent>*)  // src: modding community (Buffout 4 PDB)
    void FUN_141b24fc0(BSTEventSink<OtherEventEnabledEvent>* value);
};

// class key unknown (no RTTI)
class BSInputEnableManager {
public:
    void RegisterForOtherEventEnabled(BSTEventSink<OtherEventEnabledEvent>* value);

    uint8_t pad00[0x60];
    BSTEventSource<OtherEventEnabledEvent> source;
};

// Forwards to the source in memory context 86.  src: modding community (Buffout 4 PDB)
void BSInputEnableManager::RegisterForOtherEventEnabled(BSTEventSink<OtherEventEnabledEvent>* value)
{
    MemoryContextScope context(86);
    source.FUN_141b24fc0(value);
}
}   // namespace f4m_141b20930
