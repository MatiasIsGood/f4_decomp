// src/f4staging/f4blk_1425f0000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <intrin.h>
#include <atomic>

// @f4 0x1425fccc0
namespace f4m_1425fccc0 {
// src: PDB 1.10.155
extern "C" __declspec(dllimport) __int64 _Xtime_get_ticks();

namespace bnet
{

struct FixedString;
extern "C" void FUN_1425fc510(FixedString* fixedString, const char* text, size_t length);

// src: PDB 1.10.155 (class template name and arguments)
struct FixedString
{
    FixedString()
    {
        length = 0;
        data[0] = 0;
    }

    FixedString& operator=(const FixedString& other)
    {
        length = 0;
        data[0] = 0;
        FUN_1425fc510(this, other.data, other.length);
        return *this;
    }

    FixedString& operator=(FixedString&& other)
    {
        length = 0;
        data[0] = 0;
        FUN_1425fc510(this, other.data, other.length);
        other.length = 0;
        other.data[0] = 0;
        return *this;
    }

    unsigned __int64 unknown000;
    size_t length;
    char data[512];
};

// src: PDB 1.10.155 (class name)
struct User
{
    unsigned char unknown000[0x1628];
    __int64 expiryTick;
};

// src: PDB 1.10.155 (class name)
struct UserControl
{
    virtual void unknownVirtual000();
    virtual void unknownVirtual008();

    long refCount;
    long weakRefCount;
};

// src: PDB 1.10.155 (class name)
struct UserLock
{
    User* userObject;
    UserControl* controlBlock;
    void* unknown010;
};

// src: PDB 1.10.155 (class name)
struct UserProcessor;

// src: PDB 1.10.155 (member layout by offset)
struct UserEntry
{
    UserProcessor* userProcessor;
    unsigned __int64 unknown008;
};

// src: PDB 1.10.155 (class template name and arguments)
struct UserQueueVector
{
    UserEntry* heapBegin;
    UserEntry* heapEnd;
    unsigned __int64 unknown010;
    size_t elementCount;
    UserEntry inlineElements[2];

    UserEntry* begin()
    {
        return heapBegin != heapEnd ? heapBegin : inlineElements;
    }

    UserEntry* end()
    {
        return heapBegin != heapEnd ? heapBegin + elementCount : inlineElements + elementCount;
    }
};

// src: PDB 1.10.155 (class name)
struct UserQueue
{
    unsigned char unknown000[0x20];
    UserQueueVector users;
};

// src: PDB 1.10.155 (member layout by offset)
struct UserQueueScope
{
    void* unknown000;
};

// src: PDB 1.10.155 (class name)
struct GlobalInfo
{
    unsigned char unknown000[0x1a5cc];
    std::atomic<long> expiryFlag;
    unsigned char unknown1a5d0[0x21f0];
    long suspendFlag;
};

// src: PDB 1.10.155 (member layout by offset)
struct SuspendSteps
{
    SuspendSteps()
        : stepId((unsigned __int64)-1)
    {
    }

    SuspendSteps& operator=(SuspendSteps&& other)
    {
        stepId = other.stepId;
        firstText = static_cast<FixedString&&>(other.firstText);
        secondText = static_cast<FixedString&&>(other.secondText);
        return *this;
    }

    unsigned __int64 stepId;
    FixedString firstText;
    FixedString secondText;
};

// src: PDB 1.10.155 (member layout by offset)
struct SuspendState
{
    unsigned char unknown000[0x18];
    unsigned __int64 unknown018;
    SuspendSteps pendingSteps;
};

// src: PDB 1.10.155 (class name)
struct SuspendFlow
{
    unsigned char unknown000[0x148];
    SuspendState* suspendInfo;
    unsigned char unknown150[0x10];
    int unknown160;
    int unknown164;
    long unknown168;

    void PushSuspendSteps(const GlobalInfo& info);
};

// src: PDB 1.10.155 (member layout by offset)
struct QueueFrame
{
    UserQueueScope scope;
    UserLock userLock;
};

extern "C" GlobalInfo* DAT_1466a3978;
extern "C" UserQueue* FUN_14264bc90(UserQueueScope* queueScope);
extern "C" void FUN_1425fcae0(UserProcessor* userProcessor, UserLock* userLock);

inline void ReleaseControl(UserControl* control)
{
    if (control && _InterlockedDecrement(&control->refCount) == 0)
    {
        control->unknownVirtual000();
        if (_InterlockedDecrement(&control->weakRefCount) == 0)
            control->unknownVirtual008();
    }
}

// src: PDB 1.10.155
void SuspendFlow::PushSuspendSteps(const GlobalInfo& info)
{
    unknown160 = 0;
    _InterlockedExchange(&DAT_1466a3978->suspendFlag, 1);

    QueueFrame frame; // the queue scope and lock storage passed to the queue getter and user getter
    UserQueueVector& entries = FUN_14264bc90(&frame.scope)->users; // the queue entry storage being walked

    for (UserEntry& entry : entries) // the current user entry
    {
        // Q14: both branches make the same call. The compiler merges them only after
        // register allocation, which gives the original's choice of registers.
        if (entry.unknown008 == 0)
            FUN_1425fcae0(entry.userProcessor, &frame.userLock);
        else
            FUN_1425fcae0(entry.userProcessor, &frame.userLock);

        if (frame.userLock.userObject != nullptr && DAT_1466a3978->expiryFlag.load() == 0)
        {
            User* user = frame.userLock.userObject; // Q14: the user being stamped, kept for the bytes (the PDB lists no such local)
            // Q14: same as above, both branches store the same tick and are merged
            // after register allocation.
            if (entry.unknown008 == 0)
                user->expiryTick = _Xtime_get_ticks();
            else
                user->expiryTick = _Xtime_get_ticks();
        }

        ReleaseControl(frame.userLock.controlBlock);
    }

    suspendInfo->unknown018 = 0;
    SuspendSteps& pending = suspendInfo->pendingSteps; // Q14: the suspend steps being filled, kept for the bytes (the PDB lists no such local)
    pending = SuspendSteps();
    _InterlockedExchange(&unknown168, 0);

}

} // namespace bnet
}   // namespace f4m_1425fccc0
