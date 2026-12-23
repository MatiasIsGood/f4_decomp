// src/f4staging/f4blk_141db0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141dbb7c0
namespace f4m_141dbb7c0 {
// src: PDB 1.10.155 (function name; class, base, member, method and enumerator names, layouts)

// Private stand-ins until include/ has the types.

enum MEM_CONTEXT
{
    MC_HAVOK_SYSTEM = 0x32
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

namespace BSThreadEvent
{
struct ThreadEvent
{
};
}

class BSEventNotifyControl;

// src: PDB 1.10.155 (the event sink)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& arEvent, void* apSource) = 0;
};

// BSThreadEvent::RegisterSink (src: PDB 1.10.155), which the shared map does not name, called through its placeholder
void FUN_141b1d060(BSTEventSink<BSThreadEvent::ThreadEvent>* apSink);

namespace
{
class HavokThreadMemorySink;
}

// the singleton's static instance pointer, BSTSingletonSDM's static the shared map does not name, read through its
// placeholder (the only instance of the template here)
extern HavokThreadMemorySink* DAT_1465442f0;

// src: PDB 1.10.155 (the singleton base: its constructor sets the static instance pointer through InitSDM)
template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { InitSDM(); }

    void InitSDM() { DAT_1465442f0 = static_cast<T*>(this); }
};

namespace
{
// src: PDB 1.10.155 (bases, the constructor, ProcessEvent)
class HavokThreadMemorySink : public BSTEventSink<BSThreadEvent::ThreadEvent>, public BSTSingletonSDM<HavokThreadMemorySink>
{
public:
    HavokThreadMemorySink();

    virtual int ProcessEvent(const BSThreadEvent::ThreadEvent& arEvent, void* apSource);
};

HavokThreadMemorySink::HavokThreadMemorySink()
{
    AutoMemContext memContext(MC_HAVOK_SYSTEM, false, __FILE__, __LINE__);
    FUN_141b1d060(DAT_1465442f0);
}
}
}   // namespace f4m_141dbb7c0
