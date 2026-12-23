// src/f4staging/f4blk_141440000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141449550
namespace f4m_141449550 {
namespace BSScript
{
// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    TypeInfo(RawType aeType)
    {
        uiData = 0;
        eRawType = aeType;
    }
    RawType GetRawType() const;

    union
    {
        unsigned int eRawType;
        unsigned __int64 uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    Variable(const TypeInfo& arType) : varType(arType) { value.u = 0; }
    ~Variable() { Cleanup(); }

    void SetBool(bool abValue)
    {
        if (varType.GetRawType() == TypeInfo::kBool)
            value.u = abValue;
    }

    TypeInfo varType;
    union
    {
        bool b;
        unsigned __int64 u;
    } value;

private:
    void Cleanup();
};

class ErrorLogger
{
public:
    enum Severity
    {
        kInfo,
        kWarning,
        kError,
        kFatal
    };
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void ReturnLatentResult(unsigned int auiStackID, Variable& arResult);
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
};
} // namespace BSScript

class FixedLengthMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT)
template <class T, unsigned int N, class Policy> class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    int SPrintF(const char* apFormat, ...);
    const T* c_str() const;

    T cBuffer[N];
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

extern const char DAT_142c4bb83[];

template <class T, unsigned int N, class Policy> inline const T* BSStringT<T, N, Policy>::c_str() const
{
    return pString ? pString : DAT_142c4bb83;
}

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned int GetFormID() const { return iFormID; }

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest : public TESForm
{
public:
    bool IsStopping() const { return (cQuestFlags & 1) == 0 && iStopStage != -1; }
    bool EnsureQuestStarted(bool& abWillBeStarting, bool abForce);
    bool SetStage(unsigned short ausStage);

    char pad020[0xd4];
    unsigned char cQuestFlags;
    char pad0F5[3];
    int iStopStage;
};

namespace GameScript
{
// src: PC_PDB_2019 (GameScript::QuestCallbackMgr)
class QuestCallbackMgr
{
public:
    void WaitForQuestStart(unsigned int auiQuestID, unsigned int auiStage, unsigned int auiStackID, BSScript::IVirtualMachine* apVM) { WaitForQuestStartImpl(auiQuestID, true, auiStage, auiStackID, apVM); }
    bool WaitForQuestStage(unsigned int auiQuestID, unsigned int auiStage, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);
    void ClearStageWait(unsigned int auiQuestID, unsigned int auiStage, unsigned int auiStackID);

private:
    void WaitForQuestStartImpl(unsigned int auiQuestID, bool abSetStage, unsigned int auiStage, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);
};
} // namespace GameScript

extern GameScript::QuestCallbackMgr* DAT_145adcff0;
extern const char DAT_142db1700[];
extern const char DAT_142db1740[];

namespace GameScript
{
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);
unsigned int GetQuestFormIDToTrack(const BSScript::IVirtualMachine& arVM);

// src: PC_PDB_2019 0x141449550
bool latentMem_Quest_SetCurrentStageID(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESQuest* apSelf, int arg1)
{
    bool bWaiting = false;
    bool willBeStartingQuest = false;
    if (apSelf->IsStopping())
    {
        LogFormError(apSelf, DAT_142db1700, apVM, auiStackID, BSScript::ErrorLogger::kError);
    }
    else if ((unsigned int)arg1 <= 0xffff)
    {
        if (apSelf->EnsureQuestStarted(willBeStartingQuest, false))
        {
            unsigned short usStage = (unsigned short)arg1;
            if (willBeStartingQuest)
            {
                bWaiting = true;
                DAT_145adcff0->WaitForQuestStart(apSelf->GetFormID(), usStage, auiStackID, apVM);
            }
            else
            {
                DAT_145adcff0->WaitForQuestStage(apSelf->GetFormID(), usStage, auiStackID, apVM);
                bWaiting = apSelf->SetStage(usStage);
                if (!bWaiting)
                    DAT_145adcff0->ClearStageWait(apSelf->GetFormID(), usStage, auiStackID);
            }
        }
    }
    else
    {
        BSStringT<char, 1024, FixedLengthMemoryManagementPol> errorBuffer;
        errorBuffer.SPrintF(DAT_142db1740, arg1);
        LogFormError(apSelf, errorBuffer.c_str(), apVM, auiStackID, BSScript::ErrorLogger::kError);
    }

    if (GetQuestFormIDToTrack(*apVM) == apSelf->GetFormID())
    {
        BSStringT<char, 1024, FixedLengthMemoryManagementPol> messageBuffer;
        messageBuffer.SPrintF("Stage %d set%s", arg1, willBeStartingQuest ? " (quest will be started first)" : DAT_142c4bb83);
        LogFormError(apSelf, messageBuffer.c_str(), apVM, auiStackID, BSScript::ErrorLogger::kInfo);
    }

    if (!bWaiting)
    {
        BSScript::Variable kResult(BSScript::TypeInfo::kBool);
        kResult.SetBool(false);
        apVM->ReturnLatentResult(auiStackID, kResult);
    }
    return true;
}
} // namespace GameScript
}   // namespace f4m_141449550

// @f4 0x141449790
namespace f4m_141449790 {
namespace BSScript
{
// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    TypeInfo(RawType aeType)
    {
        uiData = 0;
        eRawType = aeType;
    }
    RawType GetRawType() const;

    union
    {
        unsigned int eRawType;
        unsigned __int64 uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    Variable(const TypeInfo& arType) : varType(arType) { value.u = 0; }
    ~Variable() { Cleanup(); }

    void SetBool(bool abValue)
    {
        if (varType.GetRawType() == TypeInfo::kBool)
            value.u = abValue ? 1 : 0;
    }

    TypeInfo varType;
    union
    {
        bool b;
        unsigned __int64 u;
    } value;

private:
    void Cleanup();
};

class ErrorLogger
{
public:
    enum Severity
    {
        kInfo,
        kWarning,
        kError,
        kFatal
    };
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void ReturnLatentResult(unsigned int auiStackID, Variable& arResult);
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
};
} // namespace BSScript

class FixedLengthMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT)
template <class T, unsigned int N, class Policy> class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    int SPrintF(const char* apFormat, ...);
    const T* c_str() const;

    T cBuffer[N];
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

extern const char DAT_142c4bb83[];

template <class T, unsigned int N, class Policy> inline const T* BSStringT<T, N, Policy>::c_str() const
{
    return pString ? pString : DAT_142c4bb83;
}

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned int GetFormID() const { return iFormID; }

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest : public TESForm
{
public:
    bool IsStopping() const { return (cQuestFlags & 1) == 0 && iStopStage != -1; }
    bool HasPendingStop() const { return iStopStage != -1; }
    bool EnsureQuestStarted(bool& abWillBeStarting, bool abForce);
    bool SetStage(unsigned short ausStage);

    char pad020[0xd4];
    unsigned char cQuestFlags;
    char pad0F5[3];
    int iStopStage;
};

namespace GameScript
{
// src: PC_PDB_2019 (GameScript::QuestCallbackMgr)
class QuestCallbackMgr
{
public:
    void WaitForQuestStart(unsigned int auiQuestID, unsigned int auiStage, unsigned int auiStackID, BSScript::IVirtualMachine* apVM) { WaitForQuestStartImpl(auiQuestID, true, auiStage, auiStackID, apVM); }
    void WaitForQuestStart(unsigned int auiQuestID, unsigned int auiStackID, BSScript::IVirtualMachine* apVM) { WaitForQuestStartImpl(auiQuestID, false, 0, auiStackID, apVM); }
    bool WaitForQuestStage(unsigned int auiQuestID, unsigned int auiStage, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);
    void ClearStageWait(unsigned int auiQuestID, unsigned int auiStage, unsigned int auiStackID);

private:
    void WaitForQuestStartImpl(unsigned int auiQuestID, bool abSetStage, unsigned int auiStage, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);
};
} // namespace GameScript

extern GameScript::QuestCallbackMgr* DAT_145adcff0;
extern const char DAT_142db1700[];

namespace GameScript
{
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);
unsigned int GetQuestFormIDToTrack(const BSScript::IVirtualMachine& arVM);

// src: PC_PDB_2019 0x141449790
bool latentMem_Quest_Start(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESQuest* apSelf)
{
    bool bResult = false;
    bool bReturnNow = true;
    bool bwillBeStartingQuest = false;
    if (apSelf->HasPendingStop())
    {
        LogFormError(apSelf, DAT_142db1700, apVM, auiStackID, BSScript::ErrorLogger::kError);
    }
    else if (apSelf->EnsureQuestStarted(bwillBeStartingQuest, false))
    {
        bResult = true;
        if (bwillBeStartingQuest)
        {
            bReturnNow = false;
            DAT_145adcff0->WaitForQuestStart(apSelf->GetFormID(), auiStackID, apVM);
        }
    }

    if (GetQuestFormIDToTrack(*apVM) == apSelf->GetFormID())
        LogFormError(apSelf, "Quest started", apVM, auiStackID, BSScript::ErrorLogger::kInfo);

    if (bReturnNow)
    {
        BSScript::Variable kResult(BSScript::TypeInfo::kBool);
        kResult.SetBool(bResult);
        apVM->ReturnLatentResult(auiStackID, kResult);
    }
    return true;
}
} // namespace GameScript
}   // namespace f4m_141449790
