// src/f4staging/f4blk_140260000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1402680c0
namespace f4m_1402680c0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long count, long* previous);

class hknpBSWorld;

extern bool DAT_1436de368;
extern bool DAT_1458e11dd;
extern char DAT_1458e1298;
extern float DAT_142c67c3c;
extern float DAT_1438457d0;
extern float DAT_1458e11d4;
extern float DAT_1458e11d0;
extern bool DAT_1458e11d8;
extern int DAT_1458e1248;

struct SolverSync_1402680c0
{
    char pad0[0x51];
    bool pending;       // 0x51
    char pad1[6];
    void* semaphore;    // 0x58
};
extern SolverSync_1402680c0* DAT_1458e11e0;

namespace NVFlex
{
    namespace timer { class CPU; }

    template <class T>
    class Timer
    {
    public:
        Timer(const char* name) throw();
        ~Timer() throw();
        char data[0x20];
    };

    const hknpBSWorld* getHavokWorld() throw();

    // src: PC_PDB_2019 0x1402680c0
    void BeginFrame(float dt)
    {
        if (DAT_1436de368 && !DAT_1458e11dd)
        {
            EnterCriticalSection(&DAT_1458e1298);
            {
            Timer<timer::CPU> t("NVFlex::BeginFrame");
            if (dt > DAT_142c67c3c)
                dt = DAT_142c67c3c;
            DAT_1458e11d0 = dt;
            DAT_1458e11d8 = true;
            if (DAT_1458e11d4 == DAT_1438457d0)
                DAT_1458e11d8 = false;
            DAT_1458e11d4 = DAT_1438457d0;
            if (DAT_1458e1248 && getHavokWorld())
            {
                ReleaseSemaphore(DAT_1458e11e0->semaphore, 1, 0);
                DAT_1458e11e0->pending = true;
            }
            }
            LeaveCriticalSection(&DAT_1458e1298);
        }
    }
}
}   // namespace f4m_1402680c0
