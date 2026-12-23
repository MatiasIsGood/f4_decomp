// src/f4staging/f4blk_141250000_b_f4_mbsscraparray-bstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x14125b4a0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14125b4a0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class DynamicMemoryManagementPol {
public:
    ~DynamicMemoryManagementPol() {
        char* p = this->pData;
        if (p) {
            MemoryManager::Instance().Deallocate(p, false);
            this->pData = 0;
        }
    }

    char* pData;
    uint16_t usSize;
    uint16_t usMaxSize;
};

template <class CharT, int N, class Policy>
class BSStringT : public Policy {
public:
    const CharT* Get() const {
        return this->pData ? this->pData : "";
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct Iterator {
        T* pCur;
        Iterator(T* apCur) : pCur(apCur) {}
        bool operator!=(const Iterator& aOther) const { return pCur != aOther.pCur; }
        Iterator& operator++() { ++pCur; return *this; }
        T* operator->() const { return pCur; }
        T& operator*() const { return *pCur; }
    };

    ~BSTArray() {
        Clear();
    }

    void Clear() {
        T* pItems = static_cast<T*>(this->QBuffer());
        if (pItems) {
            if (this->size) {
                size_t count = this->size;
                do {
                    pItems->~T();
                    ++pItems;
                } while (--count);
            }
            this->Deallocate();
            this->size = 0;
        }
    }

    uint32_t Add();

    T& operator[](uint32_t index) {
        return static_cast<T*>(this->QBuffer())[index];
    }

    Iterator begin() {
        return Iterator((this->size == 0) ? 0 : static_cast<T*>(this->QBuffer()));
    }

    Iterator end() {
        return Iterator((this->size == 0) ? 0 : static_cast<T*>(this->QBuffer()) + this->size);
    }
};

namespace BSStringUtilities {
    template <class StringT, class Allocator>
    void SplitString(const char* apInput, const char* apDelimiter, BSTArray<StringT, Allocator>& aOut, bool abKeepEmpty);
}

class Script {
public:
    uint8_t data[0x80];
    void SetText(const char* apText);
};

struct ConsoleCommand {
    Script kCommandScript;
    Script kConditionScript;
};

class ConsoleLog {
public:
    uint8_t pad00[0x18];
    bool bField18;
    void PrintLine(const char* apFormat, ...);
};

class UI {
public:
    bool GetMenuOpen(const BSFixedString& aMenuName);
};

namespace InterfaceStrings {
    const BSFixedString& QConsole();
}

class Main {
public:
    static void DoBeforeNewOrLoad();
};

namespace {
    bool ProcessCommand(const char* apCommand, char* apBuffer, uint32_t aBufferSize);
}

class Console {
public:
    static void ExecuteCommand(const char* apCommand);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern bool DAT_145aa425d;
extern UI* DAT_1458d0898;
extern ConsoleLog* DAT_1458e0ae0;
extern BSTArray<ConsoleCommand, BSTArrayHeapAllocator> DAT_145adb4b0;

struct AutoThreadState {
    uint32_t uiSavedState;
    AutoThreadState(uint32_t aNewState) : uiSavedState(DAT_146a8c9c0) {
        DAT_146a8c9c0 = aNewState;
    }
    ~AutoThreadState() {
        DAT_146a8c9c0 = uiSavedState;
    }
};

// src: PC_PDB_2019 0x14125b4a0
void Console::ExecuteCommand(const char* apCommand) {
    AutoThreadState kThreadState(0x42);

    if (!DAT_145aa425d) {
        Main::DoBeforeNewOrLoad();
    }

    UI* pUI = DAT_1458d0898;
    ConsoleLog* pLog = DAT_1458e0ae0;
    pLog->bField18 = !pUI->GetMenuOpen(InterfaceStrings::QConsole());
    DAT_1458e0ae0->PrintLine(apCommand);

    char processedCommand[1024];
    if (ProcessCommand(apCommand, processedCommand, sizeof(processedCommand))) {
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator> commandArray;
        BSStringUtilities::SplitString(processedCommand, "ForEachRef[", commandArray, false);

        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::Iterator pforEachCommand = commandArray.begin();
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::Iterator pEnd = commandArray.end();
        while (pforEachCommand != pEnd) {
            uint32_t uiCmdIndex = DAT_145adb4b0.Add();
            const char* pCommandText = pforEachCommand->Get();

            if (pCommandText != commandArray[0].Get() || _strnicmp(processedCommand, "ForEachRef[", 11) == 0) {
                const char* pEndBracket = strchr(pCommandText, ']');
                if (pEndBracket) {
                    char conditionText[1024];
                    memset(conditionText, 0, sizeof(conditionText));
                    strcpy_s(conditionText, sizeof(conditionText),
                             (pCommandText != pEndBracket)
                                 ? "float fresult\nref refr\nset refr to GetSelectedRef\nset fresult to "
                                 : "");
                    strncat_s(conditionText, sizeof(conditionText), pCommandText,
                              static_cast<uint32_t>(pEndBracket - pCommandText));
                    ConsoleCommand* pconsoleCommand = &DAT_145adb4b0[uiCmdIndex];
                    pconsoleCommand->kConditionScript.SetText(conditionText);
                    pCommandText = pEndBracket + 1;
                }
            }

            ConsoleCommand* pconsoleCommand = &DAT_145adb4b0[uiCmdIndex];
            pconsoleCommand->kCommandScript.SetText(pCommandText);
            ++pforEachCommand;
        }
    }

    DAT_1458e0ae0->bField18 = false;
}
}   // namespace f4m_14125b4a0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
