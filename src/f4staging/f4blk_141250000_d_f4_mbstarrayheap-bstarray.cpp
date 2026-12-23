// src/f4staging/f4blk_141250000_d_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>

// @f4 0x14125dba0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14125dba0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const;

    uint64_t uiUnknown08;   // meaning unknown
};

class NiFile : public NiBinaryStream
{
public:
    enum OpenMode
    {
        READ_ONLY = 0
    };

    uint8_t pUnknown10[0x40];   // meaning unknown
};

class BSFile : public NiFile
{
public:
    BSFile(const char* apName, NiFile::OpenMode aeMode, uint64_t auiBufferSize, bool abArg);
    virtual ~BSFile();
    virtual bool Open(bool abArg1, bool abArg2);   // parameter meaning unknown
    virtual uint64_t GetLine(char* apBuffer, uint64_t auiMaxBytes, wchar_t acMark);

    uint8_t pUnknown50[0x160];   // meaning unknown
};

class DynamicMemoryManagementPol
{
};

template <class T, int N, class Policy>
class BSStringT : public Policy
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

namespace ConsoleFile
{
    template <class T, class Allocator>
    class BSTArray : public Allocator, public BSTArrayBase
    {
    public:
        uint32_t Add()
        {
            uint32_t uiIndex = Grow();
            if (uiIndex != 0xFFFFFFFF)
                new (static_cast<T*>(this->Allocator::data) + uiIndex) T;
            return uiIndex;
        }

        T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    private:
        uint32_t Grow()
        {
            BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
            return BSTArrayBase::AddUninitialized(kFunctor, this->capacity, sizeof(T));
        }
    };

}

using namespace ConsoleFile;

namespace
{
    // src: PDB 1.10.155
    class ConsoleMacro
    {
    public:
        ConsoleMacro() : iArgumentCount(0), iLineCount(0) {}
        ConsoleMacro(const char* apName, const char* apCommand, bool abDefault);
        ~ConsoleMacro();
        ConsoleMacro& operator=(const ConsoleMacro& arRHS);

        BSStringT<char, -1, DynamicMemoryManagementPol> Macro;
        BSStringT<char, -1, DynamicMemoryManagementPol> Text;
        int iArgumentCount;
        int iLineCount;
        bool bCommand;
        bool bDefault;
    };

    // src: PDB 1.10.155
    class ConsoleHotkey
    {
    public:
        ConsoleHotkey(const char* apKey, const char* apCommand, bool abDefault);
        ~ConsoleHotkey();
        ConsoleHotkey& operator=(const ConsoleHotkey& arRHS);

        BSStringT<char, -1, DynamicMemoryManagementPol> Hotkey;
        BSStringT<char, -1, DynamicMemoryManagementPol> Command;
        int eDevice;
        unsigned int uiKey;
        unsigned int uiFlags;
        bool bDefault;
    };

    struct lambda_d8c8190514f3781772220c634c45fc2f
    {
    };

    struct lambda_18d7ce68704a0c0c67912ab68e3b5c97
    {
    };

    uint32_t FindMacro(const char* apName);
    uint32_t FindHotkey(const char* apKey);
}


extern bool DAT_1438058e0;
extern BSTArray<ConsoleMacro, BSTArrayHeapAllocator> DAT_145adb450;    // ConsoleMacroArray
extern BSTArray<ConsoleHotkey, BSTArrayHeapAllocator> DAT_145adb468;   // ConsoleHotkeyArray

namespace BSStringUtilities
{
    char* Rstrip(char* apString);
}

uint32_t FUN_141261f30(BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>* apArray);   // BSTArray<ConsoleHotkey>::Add
uint32_t FUN_14125ff40(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>& arArray, const lambda_d8c8190514f3781772220c634c45fc2f& arFunctor, uint32_t auiLow, uint32_t auiHigh);
void FUN_141260230(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>& arArray, const lambda_d8c8190514f3781772220c634c45fc2f& arFunctor, uint32_t auiLow, uint32_t auiHigh);
uint32_t FUN_14125fb80(BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>& arArray, const lambda_18d7ce68704a0c0c67912ab68e3b5c97& arFunctor, uint32_t auiLow, uint32_t auiHigh);
void FUN_141260080(BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>& arArray, const lambda_18d7ce68704a0c0c67912ab68e3b5c97& arFunctor, uint32_t auiLow, uint32_t auiHigh);

namespace
{
// src: PC_PDB_2019 0x14125dba0
uint32_t ReadConsoleFile(const char* apFileName, bool abDefault)
{
    uint32_t uiCount = 0;
    BSFile consoleFile(apFileName, NiFile::READ_ONLY, 0x2800, false);
    if (DAT_1438058e0 && consoleFile && consoleFile.Open(false, false))
    {
        bool bMacros = true;
        char pline[0x400];
        while (consoleFile.GetLine(pline, 0x400, '\n'))
        {
            char* pEquals = strchr(pline, '=');
            if (pEquals)
            {
                char* pName = BSStringUtilities::Rstrip(pline);
                char* pCommand = BSStringUtilities::Rstrip(pEquals + 1);
                *pEquals = '\0';
                if (bMacros)
                {
                    uint32_t uiIndex = FindMacro(pName);
                    if (uiIndex == 0xFFFFFFFF)
                        uiIndex = DAT_145adb450.Add();
                    DAT_145adb450[uiIndex] = ConsoleMacro(pName, pCommand, abDefault);
                }
                else
                {
                    uint32_t uiIndex = FindHotkey(pName);
                    if (uiIndex == 0xFFFFFFFF)
                        uiIndex = FUN_141261f30(&DAT_145adb468);
                    DAT_145adb468[uiIndex] = ConsoleHotkey(pName, pCommand, abDefault);
                }
                ++uiCount;
            }
            else if (!_strnicmp(pline, "[Hotkeys]", 9))
            {
                bMacros = false;
            }
        }

        // ConsoleMacroArray.Sort: the partition and the first recursion level are inlined
        {
            lambda_d8c8190514f3781772220c634c45fc2f macroSort = {};
            if (DAT_145adb450.size > 1)
            {
                uint32_t uiHigh = DAT_145adb450.size - 1;
                if (0 < uiHigh)
                {
                    uint32_t uiPivot = FUN_14125ff40(DAT_145adb450, macroSort, 0, uiHigh);
                    if (uiPivot > 0)
                        FUN_141260230(DAT_145adb450, macroSort, 0, uiPivot - 1);
                    if (uiPivot < DAT_145adb450.size - 1)
                        FUN_141260230(DAT_145adb450, macroSort, uiPivot + 1, uiHigh);
                }
            }
        }

        // ConsoleHotkeyArray.Sort: the partition and the first recursion level are inlined
        {
            lambda_18d7ce68704a0c0c67912ab68e3b5c97 hotkeySort = {};
            if (DAT_145adb468.size > 1)
            {
                uint32_t uiHigh = DAT_145adb468.size - 1;
                if (0 < uiHigh)
                {
                    uint32_t uiPivot = FUN_14125fb80(DAT_145adb468, hotkeySort, 0, uiHigh);
                    if (uiPivot > 0)
                        FUN_141260080(DAT_145adb468, hotkeySort, 0, uiPivot - 1);
                    if (uiPivot < DAT_145adb468.size - 1)
                        FUN_141260080(DAT_145adb468, hotkeySort, uiPivot + 1, uiHigh);
                }
            }
        }
    }
    return uiCount;
}
}
}   // namespace f4m_14125dba0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
