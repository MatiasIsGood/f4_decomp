// src/f4staging/f4blk_140cb0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140cbf610
namespace f4m_140cbf610 {
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void*, int, int, const char*);

class BSThread
{
public:
    enum StackSize { kStackSize_128K = 0x20000 };

    BSThread();
    virtual ~BSThread();
    bool Initialize(StackSize aeStackSize, const char* apName);

    char pad08[0x50 - 8];
};

namespace BSHavok
{
    void SetHavokStackSize(const BSThread* apThread, unsigned int auiMainStackSize, unsigned int auiSubStackSize);
}

namespace JobListManager { class ServingThread; }
extern JobListManager::ServingThread* DAT_145a6bd88;

template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { DAT_145a6bd88 = static_cast<T*>(this); }
    char pad;
};

struct BSEventFlag
{
    BSEventFlag(int manualReset, int initialState) : handle(CreateEventA(0, manualReset, initialState, 0)) {}
    void* handle;
};

namespace JobListManager {
class ServingThread : public BSThread, public BSTSingletonSDM<ServingThread>
{
public:
    ServingThread();
    virtual ~ServingThread();

    BSEventFlag NewWork;        // 0x58
    BSEventFlag WorkDone;       // 0x60
    int eState;                 // 0x68
    volatile bool bShutDown;    // 0x6c
    volatile bool bProcessing;  // 0x6d
    volatile bool bRunning;     // 0x6e
};
}

// src: PC_PDB_2019 0x140cbf610
JobListManager::ServingThread::ServingThread()
    : NewWork(0, 0), WorkDone(1, 1), eState(0), bShutDown(false), bProcessing(false), bRunning(false)
{
    BSHavok::SetHavokStackSize(this, 0x32000, 0);
    Initialize(kStackSize_128K, "JobListManager");
}
}   // namespace f4m_140cbf610
