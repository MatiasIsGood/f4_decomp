// src/f4staging/f4blk_140fe0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140fe7100
namespace f4m_140fe7100 {
// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink;

// Sends events of one type to its sinks.  src: RTTI
template <class Event>
class BSTEventSource;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

namespace VATSEvents {
// class key unknown (no RTTI)
class ModeChange;
}

// src: RTTI
template <>
class BSTEventSource<VATSEvents::ModeChange> {
public:
    // BSTEventSource<VATSEvents::ModeChange>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void FUN_140fedb60(BSTEventSink<VATSEvents::ModeChange>* sink);
};

// `anonymous namespace'::QModeChangeSource: the event source.  src: modding community (Buffout 4 PDB)
BSTEventSource<VATSEvents::ModeChange>* FUN_140fe72b0();

namespace VATSEvents {

// Removes a sink from the event source.  src: modding community (Buffout 4 PDB)
void UnregisterForModeChange(BSTEventSink<VATSEvents::ModeChange>& sink)
{
    MemoryContextScope context(102);
    FUN_140fe72b0()->FUN_140fedb60(&sink);
}

}
}   // namespace f4m_140fe7100

// @f4 0x140fe7160
namespace f4m_140fe7160 {
// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink;

// Sends events of one type to its sinks.  src: RTTI
template <class Event>
class BSTEventSource;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class VATSCommand;

// src: RTTI
template <>
class BSTEventSource<VATSCommand> {
public:
    // BSTEventSource<VATSCommand>::RegisterSink  // src: modding community (Buffout 4 PDB)
    void FUN_140fed2c0(BSTEventSink<VATSCommand>* sink);
};

// `anonymous namespace'::QVATSCommandSource: the event source.  src: modding community (Buffout 4 PDB)
BSTEventSource<VATSCommand>* FUN_140fe7350();

namespace VATSEvents {

// Adds a sink to the event source.  src: modding community (Buffout 4 PDB)
void RegisterForCommandEvent(BSTEventSink<VATSCommand>& sink)
{
    MemoryContextScope context(102);
    FUN_140fe7350()->FUN_140fed2c0(&sink);
}

}
}   // namespace f4m_140fe7160

// @f4 0x140fe71c0
namespace f4m_140fe71c0 {
// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink;

// Sends events of one type to its sinks.  src: RTTI
template <class Event>
class BSTEventSource;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class VATSCommand;

// src: RTTI
template <>
class BSTEventSource<VATSCommand> {
public:
    // BSTEventSource<VATSCommand>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void FUN_140fedd00(BSTEventSink<VATSCommand>* sink);
};

// `anonymous namespace'::QVATSCommandSource: the event source.  src: modding community (Buffout 4 PDB)
BSTEventSource<VATSCommand>* FUN_140fe7350();

namespace VATSEvents {

// Removes a sink from the event source.  src: modding community (Buffout 4 PDB)
void UnregisterForCommandEvent(BSTEventSink<VATSCommand>& sink)
{
    MemoryContextScope context(102);
    FUN_140fe7350()->FUN_140fedd00(&sink);
}

}
}   // namespace f4m_140fe71c0
