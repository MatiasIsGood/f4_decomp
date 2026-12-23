// src/f4staging/f4blk_141dd0000_6_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSSpinLock.h"
#include <windows.h>

// @f4 0x141dd63a0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141dd63a0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class BSFixedString
{
public:
    const char* QString() const;
    operator const char*() const { return QString(); }

    void* pData;
};

class hkMemorySystem
{
public:
    enum FlagBits
    {
        FLAG_PERSISTENT = 1,
        FLAG_TEMPORARY = 2
    };

    static hkMemorySystem& getInstance();

    virtual ~hkMemorySystem();
    virtual hkMemoryRouter* mainInit(void* a, void* b);
    virtual hkResult mainQuit(hkFlags<FlagBits, int> aFlags) = 0;
    virtual void threadInit(hkMemoryRouter& r, const char* name, hkFlags<FlagBits, int> f);
    virtual void threadQuit(hkMemoryRouter& r, hkFlags<FlagBits, int> f);
};

namespace hkBaseSystem
{
    hkResult initThread(hkMemoryRouter* memoryRouter);
}

class hkThreadMemoryLocal
{
public:
    char m_pad[0x1b8];
};

class bhkMemoryRouterAccess : public hkMemoryRouter
{
public:
    void setUserData(void* p) { m_userData = p; }
};

class bhkThreadMemoryRouter
{
public:
    void Init();

    void* m_refCount;
    hkThreadMemoryLocal ThreadMemory;
    hkMemoryRouter Router;
    hkMemorySystem::FlagBits eMemFlags;
    BSFixedString Name;
    unsigned int uiStackSize;
    unsigned int iThreadID;
    bool bInit;
};

extern unsigned int DAT_1465655c0;
extern BSSpinLock DAT_1465655c8;

// src: PC_PDB_2019 0x141dd63a0
void bhkThreadMemoryRouter::Init()
{
    while (!DAT_1465655c0)
        Sleep(1);
    if (!bInit && !hkMemoryRouter::getInstancePtr())
    {
        DAT_1465655c8.Lock();
        if (eMemFlags & hkMemorySystem::FLAG_PERSISTENT)
            static_cast<bhkMemoryRouterAccess&>(Router).setUserData(&ThreadMemory);
        hkMemorySystem& system = hkMemorySystem::getInstance();
        system.threadInit(Router, Name, eMemFlags);
        hkBaseSystem::initThread(&Router);
        DAT_1465655c8.Unlock();
        iThreadID = GetCurrentThreadId();
        bInit = true;
    }
}
}   // namespace f4m_141dd63a0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141dd69b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141dd69b0 {
#define HK_DISABLE_MATH_CONSTRUCTORS


class hkMemorySystem
{
public:
    enum FlagBits
    {
        FLAG_PERSISTENT = 1,
        FLAG_TEMPORARY = 2
    };

    virtual ~hkMemorySystem();
    virtual hkMemoryRouter* mainInit(void* a, void* b);
    virtual hkResult mainQuit(hkFlags<FlagBits, int> aFlags) = 0;
    virtual void threadInit(hkMemoryRouter& r, const char* name, hkFlags<FlagBits, int> f);
    virtual void threadQuit(hkMemoryRouter& r, hkFlags<FlagBits, int> f);

    char m_pad8[0x10 - 0x8];
};

class hkSolverAllocator
{
public:
    void setBuffer(void* apBuffer, int aiSize);
    __forceinline int getBufferSize() const { return int(m_bufferEnd - m_bufferStart); }

    void* m_vtable;
    char* m_bufferStart;
    char* m_bufferEnd;
};

class bhkMemorySystem : public hkMemorySystem
{
public:
    virtual hkResult mainQuit(hkFlags<hkMemorySystem::FlagBits, int> aFlags);

    char ThreadMemorySource[0xf0 - 0x10];
    hkSolverAllocator SolverAllocator;
    char m_pad108[0x720 - 0x108];
    hkMemoryRouter MainRouter;
};

// src: PC_PDB_2019 0x141dd69b0
hkResult bhkMemorySystem::mainQuit(hkFlags<hkMemorySystem::FlagBits, int> aFlags)
{
    threadQuit(MainRouter, aFlags);
    if (aFlags.anyIsSet(FLAG_TEMPORARY))
    {
        if (SolverAllocator.getBufferSize())
        {
            VirtualFree(SolverAllocator.m_bufferStart, 0, MEM_RELEASE);
            SolverAllocator.setBuffer(0, 0);
        }
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141dd69b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
