#include "f4_common.h"
#include "BSFixedString.h"

// src: PC_PDB_2019 0x14135d1d0
// Builds a "<object name>: <message>." line for a script error and hands it back to the caller.

namespace BSStringPool {
    class Entry
    {
    public:
        Entry* pLeft;           // 0x00
        unsigned int uiFlags;   // 0x08

        union
        {
            unsigned __int64 uiLengthOrPtr;   // 0x10

            struct
            {
                unsigned int uiUnused;   // 0x10
                unsigned int uiLength;   // 0x14
            };
        };
    };
}

// The fixed 520-character buffer the message is formatted into.
class __declspec(align(8)) StaticString520
{
public:
    StaticString520()
    {
        pString = 0;
        sLen = 0;
        sMaxLen = 0;
    }

    char pMemberString[520];   // 0x000
    char* pString;             // 0x208
    unsigned short sLen;       // 0x210
    unsigned short sMaxLen;    // 0x212
};

// src: PDB 1.10.155 - BSScript::IObjectHandlePolicy, the interface that turns script handles
// into printable names. Slot 15 (0x78) is the one the message formatter uses.
namespace BSScript {
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();                                                          // 0x00
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle);              // 0x08
        virtual bool GetHandleType(unsigned __int64 auiHandle, unsigned int* apuiType);            // 0x10
        virtual bool IsHandleLoaded(unsigned __int64 auiHandle);                                  // 0x18
        virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle);                          // 0x20
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiHandle);                       // 0x28
        virtual unsigned __int64 EmptyHandle();                                                   // 0x30
        virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void* apObject);   // 0x38
        virtual bool HasParent(unsigned __int64 auiHandle);                                       // 0x40
        virtual unsigned __int64 GetParentHandle(unsigned __int64 auiHandle);                     // 0x48
        virtual unsigned __int64 GetHandleScriptsMovedFrom(unsigned __int64 auiHandle);            // 0x50
        virtual unsigned __int64 GetSaveRemappedHandle(unsigned __int64 auiHandle);               // 0x58
        virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle);        // 0x60
        virtual void PersistHandle(unsigned __int64 auiHandle);                                   // 0x68
        virtual void ReleaseHandle(unsigned __int64 auiHandle);                                   // 0x70
        virtual void ConvertHandleToString(unsigned __int64 auiHandle, BSFixedString* apResult);   // 0x78
    };
}

struct GameVM
{
    unsigned char aucPadding[0x1e0];            // 0x000
    BSScript::IObjectHandlePolicy kHandlePolicy;   // 0x1e0
};

// GameScript::HandlePolicy::GetHandleForActiveEffectID // src: PDB 1.10.155
extern unsigned __int64 FUN_1412e3760(unsigned short ausHandleType, unsigned int auiHandleID);
// BSStringT<char,520,FixedLengthMemoryManagementPol>::SPrintF // src: PDB 1.10.155
extern int FUN_14136c5f0(StaticString520* apThis, const char* apFormat, ...);
extern void FUN_141b41ca0(BSFixedString* apThis);
extern void FUN_141b41e60(BSFixedString* apThis);
extern void FUN_141b41e70(BSFixedString* apThis, const char* apString);
// BSFixedString::QString // src: PDB 1.10.155
extern const char* FUN_141b41fe0(BSFixedString* apThis);

extern const char DAT_142c4bb83[];   // the empty string the message falls back to
extern const char DAT_142d919f8[];   // "%s: %s."
extern GameVM* DAT_1458d3308;        // the cached GameVM instance

void FUN_14135d1d0(BSFixedString* arMessage, BSFixedString* apResult)
{
    BSFixedString objectName;

    FUN_141b41ca0(&objectName);

    BSStringPool::Entry* pEntry = arMessage->pData;
    GameVM* pGameVM = DAT_1458d3308;
    BSScript::IObjectHandlePolicy* pHandlePolicy = &pGameVM->kHandlePolicy;
    BSStringPool::Entry* pFullEntry = pEntry->pLeft;

    unsigned int uiLength = pFullEntry ? pFullEntry->uiLength : 0;

    unsigned __int64 uiHandle = FUN_1412e3760((unsigned short)pEntry->uiFlags, uiLength);

    pHandlePolicy->ConvertHandleToString(uiHandle, &objectName);

    char errorBuffer[260];
    strncpy_s(errorBuffer, sizeof(errorBuffer), (const char*)arMessage[1].pData, sizeof(errorBuffer) - 1);
    errorBuffer[sizeof(errorBuffer) - 1] = 0;

    StaticString520 messageBuffer;
    const char* pObjectName = FUN_141b41fe0(&objectName);
    FUN_14136c5f0(&messageBuffer, DAT_142d919f8, pObjectName, errorBuffer);

    FUN_141b41e70(apResult, messageBuffer.pString ? messageBuffer.pString : DAT_142c4bb83);
    messageBuffer.pString = 0;
    FUN_141b41e60(&objectName);
}
