// src/f4staging/f4blk_141250000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x14125eb80
namespace f4m_14125eb80 {
namespace BSStringUtilities
{
    bool IsWhitespace(char acChar);
}

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

class UI
{
public:
    static UI* GetSingleton();
    bool GetMenuOpen(const BSFixedString& arMenu);
};

namespace InterfaceStrings
{
    const BSFixedString& QConsole();
}

class CommandExecutor
{
public:
    virtual ~CommandExecutor();
    virtual void unknown008();
    virtual bool unknown010();
    virtual void unknown018();
    virtual bool unknown020(const char* apCommand);
};

namespace
{
    class ConsoleMacro
    {
    public:
        ConsoleMacro(const char* apName, const char* apReplacement, bool bDefault);
        ~ConsoleMacro();
        ConsoleMacro& operator=(const ConsoleMacro& arOther);

        // Q14: explicit default-init local preserves the pre-coalescing copy lifetime in the search and print loops
        const char* QName() const { const char* pRet = ""; if (name) pRet = name; return pRet; }
        const char* QReplacement() const { const char* pRet = ""; if (replacement) pRet = replacement; return pRet; }
        bool QDefault() const { return bDefault; }

        const char* name;
        uint64_t unk08;
        const char* replacement;
        uint64_t unk18;
        uint64_t unk20;
        bool unk28;
        bool bDefault;
    };

    class ConsoleHotkey
    {
    public:
        ConsoleHotkey(const char* apName, const char* apCommand, bool bDefault);
        ~ConsoleHotkey();
        ConsoleHotkey& operator=(const ConsoleHotkey& arOther);

        const char* QName() const { const char* pRet = ""; if (name) pRet = name; return pRet; }
        const char* QCommand() const { const char* pRet = ""; if (command) pRet = command; return pRet; }
        bool QDefault() const { return bDefault; }

        const char* name;
        uint64_t unk08;
        const char* command;
        uint64_t unk18;
        int32_t unk20;
        int32_t buttonID;
        int32_t unk28;
        bool bDefault;
    };

    void ReadConsoleFiles(const char* apFileName);
    void WriteConsoleFile(const char* apFileName);
    unsigned int ProcessMacros(const char* apInput, char* apOutput, unsigned int auiOutputSize);
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add();
    void Remove(unsigned int auiIndex, unsigned int auiCount);
    T& operator[](unsigned int auiIndex) { return reinterpret_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return reinterpret_cast<const T*>(this->data)[auiIndex]; }
};

// Q14: generic linear search over BSTArray matching the unit's kept Find instances
template<class T, class Functor, class Allocator, class Value>
unsigned int Find(const BSTArray<T, Allocator>& arArray, const Value& aValue, unsigned int auiStart, const Functor& arFunctor)
{
    unsigned int uiSize = arArray.size;
    unsigned int uiIndex = 0xFFFFFFFF;
    for (unsigned int i = auiStart; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (arFunctor(arArray[i], aValue))
            uiIndex = i;
    }
    return uiIndex;
}

// Q14: stand-in functors for the unit's out-of-line sort lambdas
class lambda_6eb8d34415857f5079bd5827ee92403f
{
public:
    int operator()(const ConsoleMacro& arLeft, const ConsoleMacro& arRight) const;
};

class lambda_56de112c0f2b8899963f6631f29c7f23
{
public:
    int operator()(const ConsoleHotkey& arLeft, const ConsoleHotkey& arRight) const;
};

extern ConsoleLog* DAT_1458e0ae0;
extern UI* DAT_1458d0898;
// Q14: inline singleton accessor matching BSTSingletonSDM<UI>
inline UI* UI::GetSingleton() { return DAT_1458d0898; }
extern CommandExecutor* DAT_145adb410;
extern const char* DAT_143805898;
extern const char* DAT_143805788[3];
extern BSTArray<ConsoleMacro, BSTArrayHeapAllocator> DAT_145adb450;
extern BSTArray<ConsoleHotkey, BSTArrayHeapAllocator> DAT_145adb468;

extern unsigned int FUN_14125fe00(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>&, const void*, unsigned int, unsigned int);
extern void FUN_1412601a0(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>&, const void*, unsigned int, unsigned int);
extern unsigned int FUN_14125fcc0(BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>&, const void*, unsigned int, unsigned int);
extern void FUN_141260110(BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>&, const void*, unsigned int, unsigned int);

// Q14: forwarders binding the out-of-line sort template instances to their addresses
inline unsigned int ArrayPartitionRecursive(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>& arArray, const lambda_6eb8d34415857f5079bd5827ee92403f& arFunctor, unsigned int auiStart, unsigned int auiEnd)
{
    return FUN_14125fe00(arArray, &arFunctor, auiStart, auiEnd);
}

inline void ArrayQuickSortRecursive(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>& arArray, const lambda_6eb8d34415857f5079bd5827ee92403f& arFunctor, unsigned int auiStart, unsigned int auiEnd)
{
    FUN_1412601a0(arArray, &arFunctor, auiStart, auiEnd);
}

inline unsigned int ArrayPartitionRecursive(BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>& arArray, const lambda_56de112c0f2b8899963f6631f29c7f23& arFunctor, unsigned int auiStart, unsigned int auiEnd)
{
    return FUN_14125fcc0(arArray, &arFunctor, auiStart, auiEnd);
}

inline void ArrayQuickSortRecursive(BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>& arArray, const lambda_56de112c0f2b8899963f6631f29c7f23& arFunctor, unsigned int auiStart, unsigned int auiEnd)
{
    FUN_141260110(arArray, &arFunctor, auiStart, auiEnd);
}

// @f4-second-body 0x141260b10
template<class T, class Functor>
void QuickSort(BSTArray<T, BSTArrayHeapAllocator>& arArray, const Functor& arFunctor)
{
    if (arArray.size > 1)
    {
        uint32_t uiLast = arArray.size - 1;
        if (uiLast != 0)
        {
            uint32_t uiPivot = ArrayPartitionRecursive(arArray, arFunctor, 0, uiLast);
            if (uiPivot != 0)
                ArrayQuickSortRecursive(arArray, arFunctor, 0, uiPivot - 1);
            if (uiPivot < arArray.size - 1)
                ArrayQuickSortRecursive(arArray, arFunctor, uiPivot + 1, uiLast);
        }
    }
}

namespace
{
    // Q14: stand-in functors for the unit's name-comparison lambdas
    struct MacroNameMatches
    {
        bool operator()(const ConsoleMacro& arMacro, const char* const& apMacroName) const
        {
            return _stricmp(arMacro.QName(), apMacroName) == 0;
        }
    };

    struct HotkeyNameMatches
    {
        bool operator()(const ConsoleHotkey& arHotkey, const char* const& apHotkeyName) const
        {
            return _stricmp(arHotkey.QName(), apHotkeyName) == 0;
        }
    };

    // Q14: FindMacro and FindHotkey inline wrappers matching the unit's kept copies
    inline unsigned int FindMacro(const char* apName)
    {
        return Find(DAT_145adb450, apName, 0, MacroNameMatches());
    }

    inline unsigned int FindHotkey(const char* apName)
    {
        return Find(DAT_145adb468, apName, 0, HotkeyNameMatches());
    }

    // @f4-second-body 0x14125d710
    inline bool GetNextWord(const char*& apInput, char* apBuffer, const char* apDelimiters, const char* apEnd, bool bSkipWhitespace)
    {
        while (bSkipWhitespace && BSStringUtilities::IsWhitespace(*apInput))
            ++apInput;

        const char* pEnd = strpbrk(apInput, apDelimiters);
        if (apEnd && (apEnd < pEnd || !pEnd))
            pEnd = apEnd;

        int iLength = pEnd ? static_cast<int>(pEnd - apInput) : static_cast<int>(strlen(apInput));
        if (iLength > 0x3ff)
            iLength = 0x3ff;
        else if (iLength < 0)
            iLength = 0;

        strncpy_s(apBuffer, static_cast<size_t>(iLength) + 1, apInput, iLength);
        apBuffer[iLength] = '\0';

        apInput = pEnd ? pEnd + 1 : apInput + iLength;

        // Q14: conditional form keeps the game's register assignment in ProcessCommand
        return pEnd != 0 ? true : iLength > 0;
    }

    // src: PC_PDB_2019 0x14125eb80
    bool ProcessCommand(const char* apInput, char* apOutput, unsigned int auiOutputSize)
    {
        *apOutput = '\0';

        bool bNotPrefix = true;
        for (unsigned int uiPrefix = 0; uiPrefix < 3 && bNotPrefix; ++uiPrefix)
            bNotPrefix = _strnicmp(apInput, DAT_143805788[uiPrefix], strlen(DAT_143805788[uiPrefix])) != 0;

        if (bNotPrefix)
        {
            if (_strnicmp(apInput, "reload console", 14) == 0)
            {
                ReadConsoleFiles(apInput + 14);
            }
            else if (_strnicmp(apInput, "macro", 5) == 0)
            {
                char pmacro[1024];

                apInput += 5;
                while (BSStringUtilities::IsWhitespace(*apInput))
                    ++apInput;

                if (GetNextWord(apInput, pmacro, " ", 0, true))
                {
                    unsigned int iIndex = FindMacro(pmacro);

                    if (apInput && *apInput != '\0')
                    {
                        const char* apOld = "";
                        if (iIndex != -1 && DAT_145adb450[iIndex].replacement)
                            apOld = DAT_145adb450[iIndex].replacement;

                        DAT_1458e0ae0->PrintLine(iIndex == -1 ? "Macro '%s' for '%s' added" : "Macro '%s' for '%s' added to replace '%s'", pmacro, apInput, apOld);

                        if (iIndex == -1)
                            iIndex = DAT_145adb450.Add();

                        ConsoleMacro* pMacro = reinterpret_cast<ConsoleMacro*>(DAT_145adb450.data);
                        pMacro[iIndex] = ConsoleMacro(pmacro, apInput, false);
                    }
                    else if (iIndex != -1)
                    {
                        DAT_145adb450.Remove(iIndex, 1);
                        DAT_1458e0ae0->PrintLine("Macro '%s' removed", pmacro);
                    }

                    QuickSort(DAT_145adb450, lambda_6eb8d34415857f5079bd5827ee92403f());
                    WriteConsoleFile(DAT_143805898);
                }
                else
                {
                    for (unsigned int i = 0; i < DAT_145adb450.size; ++i)
                    {
                        DAT_1458e0ae0->PrintLine("%s%s = %s%s",
                            DAT_145adb450[i].QDefault() ? "* " : "",
                            DAT_145adb450[i].QName(),
                            DAT_145adb450[i].QReplacement(),
                            DAT_145adb450[i].QDefault() ? " *" : "");
                    }
                }
            }
            else if (_strnicmp(apInput, "hotkey", 6) == 0)
            {
                char photkey[1024];

                apInput += 6;
                while (BSStringUtilities::IsWhitespace(*apInput))
                    ++apInput;

                if (GetNextWord(apInput, photkey, " ", 0, true))
                {
                    unsigned int iIndex = FindHotkey(photkey);

                    if (apInput && *apInput != '\0')
                    {
                        ConsoleHotkey hotKey(photkey, apInput, false);
                        if (hotKey.buttonID != -1)
                        {
                            const char* apOld = "";
                            if (iIndex != -1 && DAT_145adb468[iIndex].command)
                                apOld = DAT_145adb468[iIndex].command;

                            DAT_1458e0ae0->PrintLine(iIndex == -1 ? "Hotkey '%s' for '%s' added" : "Hotkey '%s' for '%s' added to replace '%s'", photkey, apInput, apOld);

                            if (iIndex == -1)
                                iIndex = DAT_145adb468.Add();

                            DAT_145adb468[iIndex] = hotKey;
                        }
                        else
                        {
                            DAT_1458e0ae0->PrintLine("'%s' is not a valid hotkey", photkey);
                        }
                    }
                    else if (iIndex != -1)
                    {
                        DAT_145adb468.Remove(iIndex, 1);
                        DAT_1458e0ae0->PrintLine("Hotkey '%s' removed", photkey);
                    }

                    QuickSort(DAT_145adb468, lambda_56de112c0f2b8899963f6631f29c7f23());
                    WriteConsoleFile(DAT_143805898);
                }
                else
                {
                    for (unsigned int i = 0; i < DAT_145adb468.size; ++i)
                    {
                        DAT_1458e0ae0->PrintLine("%s%s = %s%s",
                            DAT_145adb468[i].QDefault() ? "* " : "",
                            DAT_145adb468[i].QName(),
                            DAT_145adb468[i].QCommand(),
                            DAT_145adb468[i].QDefault() ? " *" : "");
                    }
                }
            }
            else if (DAT_145adb410 == 0 || !DAT_145adb410->unknown010())
            {
                char input[1024];
                memset(input, 0, sizeof(input));

                unsigned int uiCount = 0;
                bool bContinue = true;
                while (bContinue)
                {
                    if (ProcessMacros(input[0] ? input : apInput, apOutput, auiOutputSize) != 0 && uiCount++ < 10)
                    {
                        strcpy_s(input, apOutput);
                        *apOutput = '\0';
                    }
                    else
                    {
                        bContinue = false;
                    }
                }

                if (strcmp("sof", apOutput) != 0 && strcmp("tgp", apOutput) != 0)
                {
                    if (input[0] != '\0' || !UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QConsole()))
                        DAT_1458e0ae0->PrintLine("Command: %s", apOutput);
                }
            }
        }
        else
        {
            strcpy_s(apOutput, auiOutputSize, apInput);
        }

        CommandExecutor* pExec = DAT_145adb410;
        if (pExec && pExec->unknown010())
        {
            strcpy_s(apOutput, auiOutputSize, apInput);
            return pExec->unknown020(apOutput);
        }

        char* pFound = strpbrk(apOutput, ";#");
        while (pFound)
        {
            *pFound = (*pFound == ';') ? '\n' : ' ';
            pFound = strpbrk(pFound + 1, ";#");
        }

        return apOutput[0] != '\0';
    }
}
}   // namespace f4m_14125eb80
