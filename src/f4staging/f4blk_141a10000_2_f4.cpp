// src/f4staging/f4blk_141a10000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141a12390
namespace f4m_141a12390 {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
class Debugger;

struct HksGlobal
{
    char pad[0x498];
    class DebugInstance* m_debugInstance;   // 0x498
};

class DebugInstance
{
public:
    void OnRegister(lua_State* s);

    char pad00[0x40];
    DebugInstance* m_next;      // 0x40
private:
    friend class Debugger;
    DebugInstance(Debugger* debugger, lua_State* s);
    char pad48[0x508 - 0x48];
};

class Debugger
{
public:
    virtual void Slot0();
    void Register(lua_State* s);
    void* Allocate(void* p, unsigned __int64 oldSize, unsigned __int64 newSize);

    char pad08[0x548 - 8];
    DebugInstance* m_head;      // 0x548
};
}

struct lua_State
{
    char pad00[0x10];
    hks::HksGlobal* m_global;   // 0x10
};
}

namespace hkbInternal { namespace hks {

// src: PC_PDB_2019 0x141a12390
void Debugger::Register(lua_State* s)
{
    void* mem = Allocate(0, 0, sizeof(DebugInstance));
    DebugInstance* instance = mem ? new (mem) DebugInstance(this, s) : 0;
    s->m_global->m_debugInstance = instance;
    instance->m_next = m_head;
    m_head = instance;
    instance->OnRegister(s);
}

} }
}   // namespace f4m_141a12390

// @f4 0x141a12b60
namespace f4m_141a12b60 {
namespace hkbInternal
{
struct hksInstruction;
struct HksObject;
struct lua_State;

namespace hks
{
class DebugInstance;
class Debugger;
struct cclosure;
struct HksGlobal;

// src: reasoned layout of the common script allocation header
class ChunkHeader
{
    ChunkHeader* m_next;
    uintptr_t m_gcMetadata;
};

class CallStack
{
    // src: ActivationRecord from the script visitor symbols, fields inferred from its role
    struct ActivationRecord
    {
        HksObject* m_base;
        HksObject* m_top;
        const hksInstruction* m_returnPC;
    };

    // src: reasoned names for the bounds and current frame of the call stack
    ActivationRecord* m_base;
    ActivationRecord* m_limit;
    ActivationRecord* m_current;

public:
    const hksInstruction* getPC(lua_State* state, int level) const; // src: PC_PDB_2019 0x141a07be0

    int getLevel() const // src: PC_PDB_2019
    {
        return static_cast<int>(m_current - m_base);
    }
};
}

struct lua_State
{
    // src: reasoned names for the script state and its embedded call stack
    hks::ChunkHeader m_header;
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
};

namespace hks
{
// src: PC_PDB_2019
class DebugInstance
{
    int m_savedObjects;
    int m_keepAliveObjects;

public:
    lua_State* m_activeState;
};

class Debugger
{
    // src: reasoned names for the unrecovered virtual slots preceding the C call callback
    virtual void UnidentifiedVirtual0();
    virtual void UnidentifiedVirtual1();
    virtual void UnidentifiedVirtual2();
    virtual void UnidentifiedVirtual3();
    virtual void UnidentifiedVirtual4();
    virtual void UnidentifiedVirtual5();
    virtual void UnidentifiedVirtual6();
    virtual void UnidentifiedVirtual7();
    virtual void UnidentifiedVirtual8();
    virtual bool CFunctionCallCallback(DebugInstance* instance, const cclosure* callee);

    // src: PC_PDB_2019
    enum RunMode
    {
        Stopped // src: reasoned name for the mode that skips the callback
    };

    const hksInstruction* m_entryPC;
    RunMode m_runMode;

    // src: reasoned name for the scope that temporarily sets the entry PC
    struct EntryPCGuard
    {
        Debugger* m_owner;

        ~EntryPCGuard()
        {
            if (m_owner)
                m_owner->m_entryPC = nullptr;
        }
    };

    int OnCFunctionCall(DebugInstance* instance, const cclosure* callee);
};

// src: PC_PDB_2019 0x141a12b60
int Debugger::OnCFunctionCall(DebugInstance* instance, const cclosure* callee)
{
    if (m_runMode != Stopped)
    {
        lua_State* state = instance->m_activeState;
        EntryPCGuard entryPC;
        if (m_entryPC == nullptr)
        {
            entryPC.m_owner = this;
            const CallStack& stack = state->m_callStack;
            const hksInstruction* pc = nullptr;
            const int level = stack.getLevel();
            if (level >= 0)
                pc = stack.getPC(state, level);
            const hksInstruction* const unknownPC =
                reinterpret_cast<const hksInstruction*>(static_cast<intptr_t>(-1));
            pc = pc == nullptr ? unknownPC : pc;
            m_entryPC = pc;
        }
        else
        {
            entryPC.m_owner = nullptr;
        }
        return CFunctionCallCallback(instance, callee);
    }
    return 0;
}
}
}
}   // namespace f4m_141a12b60
