// src/f4staging/f4blk_142930000_7_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <excpt.h>
#include <intrin.h>

// @f4 0x142937014
namespace f4m_142937014 {
typedef void (__cdecl* _PVFV)(void);
typedef int (__cdecl* _PIFV)(void);
typedef void (__stdcall* PIMAGE_TLS_CALLBACK_142937014)(void* DllHandle, unsigned long Reason, void* Reserved);

struct NT_TIB_142937014
{
    void* ExceptionList;
    void* StackBase;
};

struct HINSTANCE_142937014;
struct EXCEPTION_POINTERS_142937014;

enum NativeStartupState_142937014
{
    __uninitialized = 0,
    __initializing = 1,
    __initialized = 2
};

extern "C" unsigned short __cdecl __crtGetShowWindowMode();
extern "C" void __cdecl _amsg_exit(int rterrnum);
extern "C" int __cdecl _initterm_e(_PIFV* pfbegin, _PIFV* pfend);
extern "C" void __cdecl _initterm(_PVFV* pfbegin, _PVFV* pfend);
extern "C" int __cdecl _IsNonwritableInCurrentImage(unsigned char* pTarget);
extern "C" int __stdcall WinMain(HINSTANCE_142937014* hInstance, HINSTANCE_142937014* hPrevInstance, char* lpCmdLine, int nShowCmd);
extern "C" int __cdecl _XcptFilter(unsigned long xcptnum, EXCEPTION_POINTERS_142937014* pxcptinfoptrs);
extern "C" __declspec(dllimport) int __cdecl _ismbblead(unsigned int c);
extern "C" __declspec(dllimport) __declspec(noreturn) void __cdecl exit(int code);
extern "C" __declspec(dllimport) __declspec(noreturn) void __cdecl _exit(int code);
extern "C" __declspec(dllimport) void __cdecl _cexit();
extern "C" __declspec(dllimport) char* _acmdln;
extern "C" char __ImageBase;

extern void* DAT_1467362f0;                               // __native_startup_lock
extern volatile NativeStartupState_142937014 DAT_1467362f8;       // __native_startup_state
extern int DAT_1467347cc;                                 // has_cctor
extern int DAT_1467347c8;                                 // mainret
extern int DAT_1467347e8;                                 // managedapp
extern PIMAGE_TLS_CALLBACK_142937014 DAT_146736300;       // __dyn_tls_init_callback
extern _PIFV DAT_142c48858[];                             // __xi_a
extern _PIFV DAT_142c48880[];                             // __xi_z
extern _PVFV DAT_142c18670[];                             // __xc_a
extern _PVFV DAT_142c48850[];                             // __xc_z

// src: reasoned name unknown; kept as the placeholder (the CRT's __tmainCRTStartup for a WinMain image, crtexe.c)
int FUN_142937014()
{
    unsigned char* lpszCommandLine;
    int inDoubleQuote = 0;
    unsigned short showWindowMode;

    showWindowMode = __crtGetShowWindowMode();

    __try
    {
        void* lock_free = 0;
        void* fiberid = ((NT_TIB_142937014*)__readgsqword(0x30))->StackBase;
        int nested = 0;
        while ((lock_free = _InterlockedCompareExchangePointer(&DAT_1467362f0, fiberid, 0)) != 0)
        {
            if (lock_free == fiberid)
            {
                nested = 1;
                break;
            }
        }

        if (DAT_1467362f8 == __initializing)
        {
            _amsg_exit(31);
        }
        else if (DAT_1467362f8 == __uninitialized)
        {
            DAT_1467362f8 = __initializing;
            if (_initterm_e(DAT_142c48858, DAT_142c48880) != 0)
            {
                return 255;
            }
        }
        else
        {
            DAT_1467347cc = 1;
        }

        if (DAT_1467362f8 == __initializing)
        {
            _initterm(DAT_142c18670, DAT_142c48850);
            DAT_1467362f8 = __initialized;
        }

        if (!nested)
        {
            _InterlockedExchangePointer(&DAT_1467362f0, 0);
        }

        if (DAT_146736300 != 0 && _IsNonwritableInCurrentImage((unsigned char*)&DAT_146736300))
        {
            DAT_146736300(0, 2, 0);
        }

        lpszCommandLine = (unsigned char*)_acmdln;

        while (*lpszCommandLine > ' ' || (*lpszCommandLine && inDoubleQuote))
        {
            if (*lpszCommandLine == '"')
                inDoubleQuote = !inDoubleQuote;
            if (_ismbblead(*lpszCommandLine))
            {
                if (lpszCommandLine)
                {
                    lpszCommandLine++;
                }
            }
            ++lpszCommandLine;
        }

        while (*lpszCommandLine && (*lpszCommandLine <= ' '))
        {
            lpszCommandLine++;
        }

        DAT_1467347c8 = WinMain((HINSTANCE_142937014*)&__ImageBase, 0, (char*)lpszCommandLine, showWindowMode);

        if (!DAT_1467347e8)
            exit(DAT_1467347c8);

        if (DAT_1467347cc == 0)
            _cexit();
    }
    __except (_XcptFilter(GetExceptionCode(), (EXCEPTION_POINTERS_142937014*)GetExceptionInformation()))
    {
        DAT_1467347c8 = GetExceptionCode();
        if (!DAT_1467347e8)
            _exit(DAT_1467347c8);
        if (DAT_1467347cc == 0)
            _cexit();
    }
    return DAT_1467347c8;
}
}   // namespace f4m_142937014

// @f4 0x142937244
namespace f4m_142937244 {
void __stdcall __ArrayUnwind(void* ptr, size_t size, int count, void (__stdcall* pDtor)(void*));

// src: reasoned name unknown; kept as the placeholder (the CRT's eh vector constructor iterator, __ehvec_ctor)
void __stdcall FUN_142937244(void* ptr, size_t size, int count, void (__stdcall* pCtor)(void*), void (__stdcall* pDtor)(void*))
{
    int i;
    int success = 0;

    __try
    {
        for (i = 0; i < count; i++)
        {
            (*pCtor)(ptr);
            ptr = (char*)ptr + size;
        }
        success = 1;
    }
    __finally
    {
        if (!success)
            __ArrayUnwind(ptr, size, i, pDtor);
    }
}
}   // namespace f4m_142937244

// @f4 0x1429372a8
namespace f4m_1429372a8 {
void __stdcall __ArrayUnwind(void* ptr, size_t size, int count, void (__stdcall* pDtor)(void*));

// src: reasoned name unknown; kept as the placeholder (the CRT's eh vector destructor iterator, __ehvec_dtor)
void __stdcall FUN_1429372a8(void* ptr, size_t size, int count, void (__stdcall* pDtor)(void*))
{
    int success = 0;

    ptr = (char*)ptr + size * count;
    __try
    {
        while (--count >= 0)
        {
            ptr = (char*)ptr - size;
            (*pDtor)(ptr);
        }
        success = 1;
    }
    __finally
    {
        if (!success)
            __ArrayUnwind(ptr, size, count, pDtor);
    }
}
}   // namespace f4m_1429372a8

// @f4 0x1429376b0
namespace f4m_1429376b0 {
struct RUNTIME_FUNCTION_1429376b0
{
    uint32_t BeginAddress;
    uint32_t EndAddress;
    uint32_t UnwindData;
};

struct DISPATCHER_CONTEXT_1429376b0
{
    uint64_t ControlPc;
    uint64_t ImageBase;
    RUNTIME_FUNCTION_1429376b0* FunctionEntry;
};

struct UNWIND_INFO_1429376b0
{
    uint8_t Version : 3;
    uint8_t Flags : 5;
    uint8_t SizeOfProlog;
    uint8_t CountOfCodes;
    uint8_t FrameRegister : 4;
    uint8_t FrameOffset : 4;
};

struct GS_HANDLER_DATA_1429376b0
{
    union
    {
        struct
        {
            uint32_t EHandler : 1;
            uint32_t UHandler : 1;
            uint32_t HasAlignment : 1;
        } Bits;
        int32_t CookieOffset;
    } u;
    int32_t AlignedBaseOffset;
    int32_t Alignment;
};

extern "C" void __security_check_cookie(uintptr_t cookie);

// src: PC_PDB_2019 0x1429376b0 (the CRT's GS cookie check for exception and unwind handlers)
extern "C" void __GSHandlerCheckCommon(void* EstablisherFrame, DISPATCHER_CONTEXT_1429376b0* DispatcherContext, GS_HANDLER_DATA_1429376b0* GSHandlerData)
{
    char* CookieFrameBase;
    uintptr_t Cookie;
    UNWIND_INFO_1429376b0* UnwindInfo;
    uint32_t CookieOffset;

    CookieFrameBase = (char*)EstablisherFrame;
    CookieOffset = GSHandlerData->u.CookieOffset & ~0x07;
    if (GSHandlerData->u.Bits.HasAlignment)
    {
        CookieFrameBase = (char*)((uintptr_t)((char*)EstablisherFrame + GSHandlerData->AlignedBaseOffset) & -GSHandlerData->Alignment);
    }

    Cookie = *(uintptr_t*)(CookieFrameBase + (int32_t)CookieOffset);

    UnwindInfo = (UNWIND_INFO_1429376b0*)(DispatcherContext->FunctionEntry->UnwindData + DispatcherContext->ImageBase);
    char* CookieXorValue = (char*)EstablisherFrame;
    if (UnwindInfo->FrameRegister != 0)
    {
        CookieXorValue += UnwindInfo->FrameOffset * 16;
    }

    Cookie ^= (uintptr_t)CookieXorValue;
    __security_check_cookie(Cookie);
}
}   // namespace f4m_1429376b0

// @f4 0x142937714
namespace f4m_142937714 {
struct EXCEPTION_RECORD_142937714
{
    uint32_t ExceptionCode;
    uint32_t ExceptionFlags;
};

struct DISPATCHER_CONTEXT_142937714
{
    uint64_t ControlPc;
    uint64_t ImageBase;
    void* FunctionEntry;
    uint64_t EstablisherFrame;
    uint64_t TargetIp;
    void* ContextRecord;
    void* LanguageHandler;
    void* HandlerData;
};

struct GS_HANDLER_DATA_142937714;

enum EXCEPTION_DISPOSITION_142937714
{
    ExceptionContinueExecution_142937714 = 0,
    ExceptionContinueSearch_142937714 = 1
};

extern "C" void __GSHandlerCheckCommon(void* EstablisherFrame, DISPATCHER_CONTEXT_142937714* DispatcherContext, GS_HANDLER_DATA_142937714* GSHandlerData);
extern "C" EXCEPTION_DISPOSITION_142937714 __CxxFrameHandler3(EXCEPTION_RECORD_142937714* ExceptionRecord, void* EstablisherFrame, void* ContextRecord, DISPATCHER_CONTEXT_142937714* DispatcherContext);

// src: PC_PDB_2019 0x142937714 (the CRT's GS-checking frame handler for functions with C++ exception handling)
extern "C" EXCEPTION_DISPOSITION_142937714 __GSHandlerCheck_EH(EXCEPTION_RECORD_142937714* ExceptionRecord, void* EstablisherFrame, void* ContextRecord, DISPATCHER_CONTEXT_142937714* DispatcherContext)
{
    GS_HANDLER_DATA_142937714* GSHandlerData;
    uint32_t GSUnwindInfo;
    EXCEPTION_DISPOSITION_142937714 Disposition;

    GSHandlerData = (GS_HANDLER_DATA_142937714*)((uint32_t*)DispatcherContext->HandlerData + 1);

    __GSHandlerCheckCommon(EstablisherFrame, DispatcherContext, GSHandlerData);

    GSUnwindInfo = *(uint32_t*)GSHandlerData;
    if (((ExceptionRecord->ExceptionFlags & 0x66) == 0)
            ? (GSUnwindInfo & 1)
            : (GSUnwindInfo & 2))
    {
        Disposition = __CxxFrameHandler3(ExceptionRecord, EstablisherFrame, ContextRecord, DispatcherContext);
    }
    else
    {
        Disposition = ExceptionContinueSearch_142937714;
    }
    return Disposition;
}
}   // namespace f4m_142937714

// @f4 0x14293792c
namespace f4m_14293792c {
extern int DAT_1438cc1a0;   // __isa_available
extern int DAT_1438cc1a4;   // __isa_enabled
extern int DAT_146734d64;   // __favor

// src: PC_PDB_2019 0x14293792c (the CRT's instruction-set detection for its optimised routines)
extern "C" int __cdecl __isa_available_init()
{
    int CPUInfo[4];
    int FeatureInformation;
    unsigned int Family;

    DAT_1438cc1a4 = 2;
    DAT_1438cc1a0 = 1;

    __cpuid(CPUInfo, 1);
    FeatureInformation = CPUInfo[2];
    if (FeatureInformation & (1 << 20))
    {
        DAT_1438cc1a0 = 2;
        DAT_1438cc1a4 = 6;
        if (FeatureInformation & (1 << 28))
        {
            DAT_1438cc1a0 = 3;
            DAT_1438cc1a4 = 0xe;
        }
    }

    __cpuidex(CPUInfo, 7, 0);
    if (CPUInfo[1] & (1 << 9))
    {
        DAT_146734d64 |= 2;
    }

    __cpuid(CPUInfo, 0);
    if (CPUInfo[1] == 0x756e6547 && CPUInfo[3] == 0x49656e69 && CPUInfo[2] == 0x6c65746e)
    {
        __cpuid(CPUInfo, 1);
        Family = CPUInfo[0] & 0x0FFF3FF0;
        if (Family == 0x106c0 || Family == 0x20660 || Family == 0x20670 ||
            Family == 0x30650 || Family == 0x30660 || Family == 0x30670)
        {
            DAT_146734d64 |= 1;
        }
    }
    return 0;
}
}   // namespace f4m_14293792c

// @f4 0x142937b90
namespace f4m_142937b90 {
void __stdcall __ArrayUnwind(void* ptr, size_t size, int count, void (__stdcall* pDtor)(void*));

// src: reasoned name unknown; kept as the placeholder (the CRT's eh vector copy constructor iterator, __ehvec_copy_ctor)
void __stdcall FUN_142937b90(void* dst, void* src, size_t size, int count, void (__stdcall* pCopyCtor)(void*, void*), void (__stdcall* pDtor)(void*))
{
    int i;
    int success = 0;

    __try
    {
        for (i = 0; i < count; i++)
        {
            (*pCopyCtor)(dst, src);
            dst = (char*)dst + size;
            src = (char*)src + size;
        }
        success = 1;
    }
    __finally
    {
        if (!success)
            __ArrayUnwind(dst, size, i, pDtor);
    }
}
}   // namespace f4m_142937b90

// @f4 0x142937d7c
namespace f4m_142937d7c {
struct FILETIME_142937d7c
{
    uint32_t dwLowDateTime;
    uint32_t dwHighDateTime;
};

union LARGE_INTEGER_142937d7c
{
    struct
    {
        uint32_t LowPart;
        int32_t HighPart;
    } u;
    int64_t QuadPart;
};

union FT_142937d7c
{
    unsigned __int64 ft_scalar;
    FILETIME_142937d7c ft_struct;
};

extern "C" __declspec(dllimport) void __stdcall GetSystemTimeAsFileTime(FILETIME_142937d7c* lpSystemTimeAsFileTime);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(LARGE_INTEGER_142937d7c* lpPerformanceCount);

extern "C" uintptr_t __security_cookie;
extern uintptr_t DAT_1438cc198;   // __security_cookie_complement

// src: reasoned name unknown; kept as the placeholder (the CRT's __security_init_cookie)
void FUN_142937d7c()
{
    uintptr_t cookie;
    FT_142937d7c systime = { 0 };
    LARGE_INTEGER_142937d7c perfctr;

    if (__security_cookie != 0x2B992DDFA232)
    {
        DAT_1438cc198 = ~__security_cookie;
        return;
    }

    GetSystemTimeAsFileTime(&systime.ft_struct);
    cookie = systime.ft_scalar;
    cookie ^= GetCurrentThreadId();
    cookie ^= ((uintptr_t)GetTickCount64()) << 24;
    cookie ^= (uintptr_t)GetTickCount64();
    QueryPerformanceCounter(&perfctr);
    cookie ^= (((uintptr_t)perfctr.u.LowPart << 32) ^ perfctr.QuadPart);
    cookie ^= (uintptr_t)&cookie;
    cookie &= 0x0000FFFFFFFFFFFFi64;

    if (cookie == 0x2B992DDFA232)
    {
        cookie = 0x2B992DDFA232 + 1;
    }

    __security_cookie = cookie;
    DAT_1438cc198 = ~cookie;
}
}   // namespace f4m_142937d7c

// @f4 0x142937e40
namespace f4m_142937e40 {
typedef void (*HookFn)();

extern HookFn DAT_143264118[];

namespace N
{
    extern HookFn DAT_143264118[];
}

void FUN_142937e40()
{
    HookFn* f = DAT_143264118;
    HookFn* const last = N::DAT_143264118;
    goto test;

next:
    if (HookFn hook = *f)
        hook();
    ++f;

test:
    if (f < last)
        goto next;
}
}   // namespace f4m_142937e40

// @f4 0x142937e78
namespace f4m_142937e78 {
typedef void (*HookFn)();

extern HookFn DAT_143264128[];

namespace N
{
    extern HookFn DAT_143264128[];
}

void FUN_142937e78()
{
    HookFn* f = DAT_143264128;
    HookFn* const last = N::DAT_143264128;
    goto test;

next:
    if (HookFn hook = *f)
        hook();
    ++f;

test:
    if (f < last)
        goto next;
}
}   // namespace f4m_142937e78
