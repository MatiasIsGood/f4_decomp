// __report_securityfailure: the statically linked C runtime's report of a security failure (a /GS or range-check
// failure code): fail fast where the processor supports it, otherwise record where it happened in the runtime's
// exception record and context and raise it.
#include <intrin.h>

// src: Windows SDK 8.0 winnt.h (the public x64 layouts, written out with only the members this code touches named)
struct _EXCEPTION_RECORD
{
    unsigned long ExceptionCode;
    unsigned long ExceptionFlags;
    struct _EXCEPTION_RECORD* ExceptionRecord;
    void* ExceptionAddress;
    unsigned long NumberParameters;
    unsigned __int64 ExceptionInformation[15];
};

struct _CONTEXT
{
    unsigned char unknown000[0x98];
    unsigned __int64 Rsp;
    unsigned char unknown0A0[0x58];
    unsigned __int64 Rip;
    unsigned char unknown100[0x3D0];
};

struct _EXCEPTION_POINTERS
{
    struct _EXCEPTION_RECORD* ExceptionRecord;
    struct _CONTEXT* ContextRecord;
};

// src: f4decomp symbol map (kernel32's IsProcessorFeaturePresent; this runtime object calls it directly, not through
// the import table)
int __stdcall IsProcessorFeaturePresent(unsigned long ProcessorFeature);
// src: f4decomp symbol map
void __cdecl __crtCaptureCurrentContext(struct _CONTEXT* pContextRecord);
// src: f4decomp symbol map
void __cdecl __raise_securityfailure(struct _EXCEPTION_POINTERS* exceptionPointers);

// The runtime's own exception record, context record and the pair of pointers to them (file-static in the runtime,
// not named by the shared symbol map).
extern struct _EXCEPTION_RECORD DAT_1467347f0;
extern struct _CONTEXT DAT_146734890;
extern struct _EXCEPTION_POINTERS DAT_1430a2cf8;

// src: PC_PDB_2019 0x1429374a4
void __cdecl __report_securityfailure(unsigned long FailureCode)
{
    if (IsProcessorFeaturePresent(23))   // PF_FASTFAIL_AVAILABLE
        __fastfail(FailureCode);

    __crtCaptureCurrentContext(&DAT_146734890);
    DAT_146734890.Rip = (unsigned __int64)_ReturnAddress();
    DAT_146734890.Rsp = (unsigned __int64)_AddressOfReturnAddress() + 8;

    DAT_1467347f0.ExceptionAddress = (void*)DAT_146734890.Rip;
    DAT_1467347f0.ExceptionCode = 0xC0000409;   // STATUS_STACK_BUFFER_OVERRUN
    DAT_1467347f0.ExceptionFlags = 1;           // EXCEPTION_NONCONTINUABLE
    DAT_1467347f0.NumberParameters = 1;
    DAT_1467347f0.ExceptionInformation[0] = FailureCode;

    __raise_securityfailure(&DAT_1430a2cf8);
}
