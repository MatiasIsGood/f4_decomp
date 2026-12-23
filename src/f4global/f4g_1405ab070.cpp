// Source: disassembly of 0x1405ab070; PDB function facts (parameter apActionData) and PDB class layouts of
// TESIdleManager, BGSActionData, ActionInput, ActionOutput, TESIdleForm, IDLE_DATA; shared TESForm.h; decorated names of every callee.
#include "f4_common.h"
#include "TESForm.h"

namespace BSStringPool {
    class Entry;
}

// Q5: private copy of the layout-only shared BSFixedString (the shared header declares no members yet)
class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& arString);   // src: PC_PDB_2019 BSFixedString::operator= (decorated callee)
    BSStringPool::Entry* pData;   // 0x0
};
bool operator==(const BSFixedString& arString, const char* apText);   // src: decorated callee ??8@YA_NAEBVBSFixedString@@PEBD@Z

class TESObjectREFR;
class BGSAction;
class NiFormArray;

// src: PC_PDB_2019 NiPointer<T> (one pointer m_pObject); only the read is used here
template<class T> class NiPointer {
public:
    operator T*() const { return m_pObject; }   // src: reasoned (smart pointer read)
    T* m_pObject;   // 0x0
};

// src: PC_PDB_2019 class TESCondition (head pointer)
class TESConditionItem;
class TESCondition {
public:
    TESConditionItem* pHead;   // 0x0
};

// src: PC_PDB_2019 struct IDLE_DATA
struct IDLE_DATA {
    unsigned char cLoopMin;   // 0x0
    unsigned char cLoopMax;   // 0x1
    unsigned char cFlags;   // 0x2
    unsigned short sReplayDelay;   // 0x4
};

// src: PC_PDB_2019 class TESIdleForm (fields up to AnimEventName)
class TESIdleForm : public TESForm {
public:
    TESCondition Conditions;   // 0x20
    IDLE_DATA data;   // 0x28
    NiFormArray* pChildIdles;   // 0x30
    TESIdleForm* pParentIdle;   // 0x38
    TESIdleForm* pPrevIdle;   // 0x40
    BSFixedString BehaviorGraphName;   // 0x48
    BSFixedString AnimEventName;   // 0x50
};

// src: PC_PDB_2019 class ActionInput
class ActionInput {
public:
    enum ACTIONPRIORITY { };   // src: PDB class layout (enumerators not in the facts)
    union Data {   // src: PC_PDB_2019 ActionInput::Data
        float fData;
        int iData;
        unsigned int uiData;
    };
    virtual ~ActionInput();   // src: reasoned (the PDB class layout has a vtable pointer)
    NiPointer<TESObjectREFR> spRef;   // 0x8
    NiPointer<TESObjectREFR> spTargetRef;   // 0x10
    BGSAction* pAction;   // 0x18
    ACTIONPRIORITY ePriority;   // 0x20
    Data ActionData;   // 0x24
};

// src: PC_PDB_2019 class ActionOutput
class ActionOutput {
public:
    BSFixedString AnimEvent;   // 0x0
    BSFixedString TargetAnimEvent;   // 0x8
    int iResult;   // 0x10
    TESIdleForm* pSequence;   // 0x18
    const TESIdleForm* pAnimObjIdle;   // 0x20
    unsigned int uiSequenceIndex;   // 0x28
};

// src: PC_PDB_2019 class BGSActionData
class BGSActionData : public ActionInput, public ActionOutput {
public:
    unsigned int uiFlags;   // 0x58
};

// src: PC_PDB_2019 class TESIdleManager (only the members this function uses)
class TESIdleManager {
public:
    TESIdleForm* GetIdleToPlay(BGSActionData* apActionData);
    TESIdleForm* GetIdleToPlay(TESObjectREFR* apRef, TESObjectREFR* apTarget, const BGSAction* apAction);   // src: decorated callee
private:
    TESIdleForm* GetIdleForSequence(BGSActionData* apActionData, TESObjectREFR* apRef, TESObjectREFR* apTarget);   // src: decorated callee
};

// the PDB static member TESIdleManager::pCurrentActionData (thread .tls offset 0x8a0); the symbol map has no address for it
extern __declspec(thread) const BGSActionData* DAT_146a8c8a0;

TESIdleForm* TESIdleManager::GetIdleToPlay(BGSActionData* apActionData) {
    TESIdleForm* pIdle = 0;
    if (apActionData) {
        DAT_146a8c8a0 = apActionData;
        if (apActionData->spRef) {
            if (apActionData->pSequence) {
                pIdle = GetIdleForSequence(apActionData, apActionData->spRef, apActionData->spTargetRef);
            } else {
                pIdle = GetIdleToPlay(apActionData->spRef, apActionData->spTargetRef, apActionData->pAction);
            }
        }
        if (pIdle) {
            if (pIdle->data.cFlags & 2) {
                static_cast<ActionOutput*>(apActionData)->pSequence = pIdle;   // Q14: written through the ActionOutput base, which keeps both stores ahead of the call's argument loads as in the game
                static_cast<ActionOutput*>(apActionData)->uiSequenceIndex = 0;   // Q14: same base as the line above
                pIdle = GetIdleForSequence(apActionData, apActionData->spRef, apActionData->spTargetRef);
            }
            if (pIdle) {
                BSFixedString& rEvent = pIdle->AnimEventName;
                if (rEvent == 0) {
                    pIdle = 0;
                }
                apActionData->AnimEvent = rEvent;
                apActionData->pAnimObjIdle = pIdle;
            }
        } else {
            apActionData->pSequence = 0;
            apActionData->uiSequenceIndex = 0;
        }
        DAT_146a8c8a0 = 0;
    }
    return pIdle;
}
