// src/f4staging/f4blk_1412e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x1412e31e0
namespace f4m_1412e31e0 {
class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const char* apString) throw();
    const char* QString() const throw();
    uint32_t QLength() const throw();

    void* pData;
};

class TESForm {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57();
    virtual const char* GetEditorName();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    uint64_t unk08;
    uint32_t uiFlags;
    uint32_t uiFormID;
    uint16_t unk18;
    uint8_t ucFormType;
};

class TESQuest_1412e31e0 : public TESForm {
};

struct TopicParent_1412e31e0 : public TESForm {
    char unk20[0x20];
    TESQuest_1412e31e0* pQuest;

    bool TestBoolFlag(uint32_t auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
    bool IsInitialized() const { return TestBoolFlag(3); }
    TESQuest_1412e31e0* GetOwnerQuest() const { return pQuest; }
};
struct TopicInfo_1412e31e0 : public TESForm {
    TopicParent_1412e31e0* pParent;
    TopicParent_1412e31e0* GetParentTopic() const { return pParent; }
    TESQuest_1412e31e0* GetQuest() const {
        TopicParent_1412e31e0* pTopic = GetParentTopic();
        return (pTopic && pTopic->IsInitialized()) ? pTopic->GetOwnerQuest() : 0;
    }
};

struct Alias_1412e31e0 {
    void* pVtable;
    BSFixedString sName;
    TESForm* pQuest;
};

class BSInputEnableLayer {
public:
    uint32_t DecRef() throw();

    uint32_t uiLayerID;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

template <class T, class R>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* pHeld = pObject;
        if (pHeld && pHeld->DecRef() == 0) {
            MemoryManager::Instance().Deallocate(pHeld, false);
        }
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace GameScript {
class HandlePolicy;
}

class BSInputEnableManager {
public:
    bool GetLayer(uint32_t auiLayerID, BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arLayer) throw();

private:
    void GetLayerDebugName(uint32_t auiLayerID, BSFixedString& arName) const throw();

    friend class GameScript::HandlePolicy;
};

extern BSInputEnableManager* DAT_1458d0780;

int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...) throw();


struct MemoryContextScope_1412e31e0 {
    uint32_t uiPrevious;

    MemoryContextScope_1412e31e0(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) {
        DAT_146a8c9c0 = auiContext;
    }
    ~MemoryContextScope_1412e31e0() {
        DAT_146a8c9c0 = uiPrevious;
    }
};

template <uint32_t N>
inline void CopyName_1412e31e0(char (&arDest)[N], const char* apSource) {
    strncpy_s(arDest, N, apSource, N - 1);
    arDest[N - 1] = 0;
}

namespace BSScript {
class IObjectHandlePolicy {
public:
    virtual void V00();
    virtual bool HandleIsType(uint32_t auiType, uint64_t auiHandle) const;
    virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual uint64_t EmptyHandle() const;
    virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void* GetObjectForHandle(uint32_t auiType, uint64_t auiHandle) const;
    virtual void V13(); virtual void V14();
};
}

namespace GameScript {
class HandlePolicy : public BSScript::IObjectHandlePolicy {
public:
    virtual void ConvertHandleToString(uint64_t auiHandle, BSFixedString& arsString) const;
};
}

// src: PC_PDB_2019 0x1412e31e0
void GameScript::HandlePolicy::ConvertHandleToString(uint64_t auiHandle, BSFixedString& arsString) const {
    char sbuffer[0x104];
    TESForm* pQuest;
    if (auiHandle == EmptyHandle()) {
        strcpy_s(sbuffer, 0x104, "None");
    } else {
        char snameBuffer[0x50];
        uint16_t usType = (uint16_t)(auiHandle >> 48);
        if (usType == 0) {
            if (HandleIsType(0, auiHandle)) {
                TESForm* pForm = (TESForm*)GetObjectForHandle(0, auiHandle);
                if (pForm) {
                    if (pForm->ucFormType == 0x4f) {
                        pQuest = ((TopicInfo_1412e31e0*)pForm)->GetQuest();
                        if (pQuest) {
                            CopyName_1412e31e0(snameBuffer, pQuest->GetEditorName());
                            FormatTextBuffer(sbuffer, 0x104, "topic info %08X on quest %s (%08X)", pForm->uiFormID, snameBuffer, pQuest->uiFormID);
                        } else {
                            FormatTextBuffer(sbuffer, 0x104, "topic info %08X on <nullptr quest>", pForm->uiFormID);
                        }
                    } else {
                        CopyName_1412e31e0(snameBuffer, pForm->GetEditorName());
                        FormatTextBuffer(sbuffer, 0x104, "%s (%08X)", snameBuffer, pForm->uiFormID);
                    }
                    goto done;
                }
            } else if (HandleIsType(0xa0, auiHandle)) {
                Alias_1412e31e0* pAlias = (Alias_1412e31e0*)GetObjectForHandle(0xa0, auiHandle);
                if (pAlias) {
                    CopyName_1412e31e0(snameBuffer, pAlias->sName.QString());
                    if (pAlias->pQuest) {
                        char squestNameBuffer[0x50];
                        CopyName_1412e31e0(squestNameBuffer, pAlias->pQuest->GetEditorName());
                        FormatTextBuffer(sbuffer, 0x104, "alias %s on quest %s (%08X)", snameBuffer, squestNameBuffer, pAlias->pQuest->uiFormID);
                    } else {
                        FormatTextBuffer(sbuffer, 0x104, "alias %s on <nullptr quest> (%08X)", snameBuffer, (uint32_t)auiHandle);
                    }
                    goto done;
                }
            }
            uint16_t usAlias = (uint16_t)(auiHandle >> 32);
            if (usAlias != 0xffff) {
                pQuest = TESForm::GetFormByNumericID((uint32_t)auiHandle);
                if (pQuest) {
                    const char* pName = pQuest->GetEditorName();
                    FormatTextBuffer(sbuffer, 0x104, "<nullptr alias> (%hu) on %squest %s (%08X)", usAlias, pQuest->ucFormType == 0x50 ? "" : "NON-", pName, (uint32_t)auiHandle);
                } else {
                    FormatTextBuffer(sbuffer, 0x104, "<nullptr alias> (%hu) on <nullptr quest> (%08X)", usAlias, (uint32_t)auiHandle);
                }
            } else {
                FormatTextBuffer(sbuffer, 0x104, "<nullptr form> (%08X)", (uint32_t)auiHandle);
            }
        } else if (usType == 1) {
            uint16_t usItem = (uint16_t)(auiHandle >> 32);
            pQuest = TESForm::GetFormByNumericID((uint32_t)auiHandle);
            if (pQuest) {
                CopyName_1412e31e0(snameBuffer, pQuest->GetEditorName());
                FormatTextBuffer(sbuffer, 0x104, "Item %hu in container %s (%08X)", usItem, snameBuffer, pQuest->uiFormID);
            } else {
                FormatTextBuffer(sbuffer, 0x104, "Item %hu in <nullptr container> (%08X)", usItem, (uint32_t)auiHandle);
            }
        } else if (usType == 2) {
            uint16_t usEffect = (uint16_t)(auiHandle >> 32);
            pQuest = TESForm::GetFormByNumericID((uint32_t)auiHandle);
            if (pQuest) {
                CopyName_1412e31e0(snameBuffer, pQuest->GetEditorName());
                FormatTextBuffer(sbuffer, 0x104, "Active effect %hu on %s (%08X)", usEffect, snameBuffer, pQuest->uiFormID);
            } else {
                FormatTextBuffer(sbuffer, 0x104, "Active effect %hu on <nullptr actor> (%08X)", usEffect, (uint32_t)auiHandle);
            }
        } else if (usType == 3) {
            BSTSmartPointer<BSInputEnableLayer> penableLayer;
            if (DAT_1458d0780->GetLayer((uint32_t)auiHandle, penableLayer) && penableLayer != 0) {
                BSFixedString sdebugName;
                DAT_1458d0780->GetLayerDebugName(penableLayer->uiLayerID, sdebugName);
                if (sdebugName.QLength() == 0) {
                    FormatTextBuffer(sbuffer, 0x104, "Input enable layer <no name> (%08X)", (uint32_t)auiHandle);
                } else {
                    FormatTextBuffer(sbuffer, 0x104, "Input enable layer %s (%08X)", sdebugName.QString(), (uint32_t)auiHandle);
                }
            } else {
                FormatTextBuffer(sbuffer, 0x104, "Invalid input enable layer (%08X)", (uint32_t)auiHandle);
            }
        } else {
            FormatTextBuffer(sbuffer, 0x104, "Unknown handle (%016I64X)", auiHandle);
        }
    }
done:
    MemoryContextScope_1412e31e0 context(0x12);
    arsString = sbuffer;
}
}   // namespace f4m_1412e31e0

// @f4 0x1412e3720
namespace f4m_1412e3720 {
extern "C" uint64_t FUN_1412e3720(uint32_t ecx)
{
    uint64_t result = static_cast<uint64_t>(ecx);
    uint64_t mask = 0xffff00000000;

    return result | mask;
}
}   // namespace f4m_1412e3720

// @f4 0x1412e3740
namespace f4m_1412e3740 {
// Reasoned: packs a 16-bit high part and a 32-bit low part into a 64-bit key.
uint64_t FUN_1412e3740(uint16_t high, uint32_t low)
{
    return ((uint64_t)high << 32) | low;
}
}   // namespace f4m_1412e3740

// @f4 0x1412e3760
namespace f4m_1412e3760 {
extern "C" uint64_t FUN_1412e3760(uint16_t cx, uint32_t edx)
{
    uint64_t low = static_cast<uint64_t>(edx);
    uint64_t high = static_cast<uint64_t>(cx) << 32;

    uint64_t combined = high | low;
    uint64_t mask = 0x1000000000000ULL;

    return combined | mask;
}
}   // namespace f4m_1412e3760

// @f4 0x1412e3780
namespace f4m_1412e3780 {
extern "C" uint64_t FUN_1412e3780(uint16_t cx, uint32_t edx)
{
    uint64_t low = static_cast<uint64_t>(edx);
    uint64_t high = static_cast<uint64_t>(cx) << 32;

    uint64_t combined = low | high;
    uint64_t mask = 0x2000000000000ULL;

    return combined | mask;
}
}   // namespace f4m_1412e3780

// @f4 0x1412e37a0
namespace f4m_1412e37a0 {
extern "C" uint64_t FUN_1412e37a0(uint32_t ecx)
{
    uint64_t result = static_cast<uint64_t>(ecx);
    uint64_t mask = 0x3000000000000;

    return result | mask;
}
}   // namespace f4m_1412e37a0
