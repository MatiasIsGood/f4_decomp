// BSScript_ErrorLogger.h: BSScript::ErrorLogger (bsscript/bsscripterrorlogger.h, class, 0xa0) and its Severity
// Header wave, 10 Dec 2026 (requested by contributor #900310 and xwcg): written from the PC_PDB_2019 facts (credit: mathisto).
// The compiler's own layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB: vfptr at 0, base
// BSTEventSource<BSScript::LogEvent> at 8, sLogName 0x60, DataLock 0x68, ThreadErrors 0x70, size 0xa0.
// ThreadErrors is a BSTHashMap<unsigned int,PerThreadErrorCounts,BSTDefaultScatterTable> in the game (0x30 bytes); no shared
// header defines BSTHashMap yet, so it is written as six 64-bit words that keep the offsets.
// Severity's enumerators: from the PDB 1.10.155 names in the verified 0x14140c030 (ERR_ERROR = 2 is in its bytes); the 2019
// PDB facts carry no enumerators.
// Table ??_7ErrorLogger@BSScript@@6B@ (0x14307b708): slot 0 the destructor, slot 1 the pure PostErrorImpl (named from
// GameScript::Logger's override 0x14131bba0), slot 2 ResetImpl (0x14131be10). Other methods: the ones the PDB links to a
// 1.10.163 address. PostCachedError is private, as in the game; VirtualMachine calls it (declared a friend here).
// Flag-only under Q5: a private copy stays accepted (counted as Q5 debt); including this header is preferred.
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTEventSource.h"

namespace BSScript
{
    class ICachedErrorMessage;
    struct LogEvent;
    namespace Internal { class VirtualMachine; }

    class ErrorLogger : public BSTEventSource<LogEvent>
    {
    public:
        enum Severity
        {
            ERR_INFO = 0,
            ERR_WARNING = 1,
            ERR_ERROR = 2,
            ERR_FATAL = 3
        };

        struct PerThreadErrorCounts
        {
            unsigned int uiFatalCount;   // 0x0
            unsigned int uiErrorCount;   // 0x4
            unsigned int uiWarningCount;   // 0x8
        };

        ErrorLogger(const char* apLogName);   // 0x14270a160
        virtual ~ErrorLogger();   // slot 0; 0x14270a220 (scalar deleting destructor 0x14270c580)
        unsigned int GetThreadFatalCount() const;   // 0x14270a260
        unsigned int GetThreadErrorCount() const;   // 0x14270a340
        unsigned int GetThreadWarningCount() const;   // 0x14270a430
        unsigned int GetGlobalFatalCount() const;   // 0x14270a510
        unsigned int GetGlobalErrorCount() const;   // 0x14270a5e0
        unsigned int GetGlobalWarningCount() const;   // 0x14270a6b0
        void Reset();   // 0x14270a780

    protected:
        virtual void PostErrorImpl(const ICachedErrorMessage& arMessage, Severity aeSeverity) = 0;   // slot 1

    private:
        friend class Internal::VirtualMachine;
        virtual void ResetImpl();   // slot 2, 0x14131be10
        void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);   // 0x14270a8f0
        void PostCachedError(const ICachedErrorMessage& arMessage, const char*, Severity aeSeverity);   // 0x14270ab20
        void PostCachedError(const ICachedErrorMessage& arMessage, const char*, unsigned int, Severity aeSeverity);   // 0x14270ab90

    public:
        const BSFixedString sLogName;   // 0x60
        BSSpinLock DataLock;   // 0x68
        unsigned __int64 ThreadErrors[6];   // 0x70: BSTHashMap<unsigned int,PerThreadErrorCounts,BSTDefaultScatterTable> in the game
    };
}
