#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}
    bool operator!=(const BSUntypedPointerHandle& arRHS) const { return iHandle != arRHS.iHandle; }

    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

class ExtraDataList;
class BSExtraData;
BSExtraData* GetTextDisplayDataExtraData(const ExtraDataList* list);

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1b[5];
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

    long uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    const char* GetDisplayFullName();

    char pad30[0x100 - 0x30];
    ExtraDataList* pExtraList;
};

class TESActorBase;
class TESNPC;
class Actor;
inline Actor* AsActor(TESObjectREFR* apRef) { return apRef->formType == 0x41 ? (Actor*)apRef : 0; }

class Actor : public TESObjectREFR
{
public:
    TESActorBase* GetActorBase() const;
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual const char* GetFullName() const;
};

class TESNPC
{
public:
    const char* GetShortName() const;

    char pad00[0x120];
    TESFullName fullName;
};

class TESTopicInfo
{
public:
    TESNPC* GetSpeaker() const;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject);
};

class BSFixedStringCS
{
public:
    BSFixedStringCS(const char* apString);
    BSFixedStringCS(const BSFixedStringCS& arRHS);
    ~BSFixedStringCS();

    const char* data;
};

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();
    uint64_t data;
};

class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

struct HUDSubtitleDisplayData
{
    HUDSubtitleDisplayData(const char* apSpeakerName, const BSFixedStringCS& arSubtitle) : strSpeakerName(apSpeakerName), strSubtitle(arSubtitle) {}

    BSFixedStringCS strSpeakerName;
    BSFixedStringCS strSubtitle;
};

class HUDSubtitleDisplayEvent;

template <class T>
class BSTValueEventSource
{
public:
    bool SetValueIfDifferent(HUDSubtitleDisplayData& arValue);

    void* pEventSource;
};

struct SubtitleInfo
{
    BSPointerHandle<TESObjectREFR> hSpeaker;
    BSFixedStringCS strSubtitle;
    TESTopicInfo* pTopicInfo;
    int iPriority;
    float fDistanceSq;
};

extern bool DAT_143809e28;
extern bool DAT_143809e40;
inline bool ShowSubtitles(bool abDialogue)
{
    return (abDialogue && DAT_143809e40) || (!abDialogue && DAT_143809e28);
}

class MenuTopicManager
{
public:
    bool ShowSubtitles() const { return ::ShowSubtitles(bDialogueOpen); }
    char pad00[0x4c];
    bool bDialogueOpen;
};


extern BSReadWriteLock DAT_145adc4b8;
extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;
extern bool DAT_143809e28;
extern bool DAT_143809e40;
extern float DAT_143809e58;

extern MenuTopicManager* DAT_1458ceb30;
class SubtitleManager
{
protected:
    bool DisplayNextSubtitle();

    char pad00[8];
    struct SubtitleArray : BSTArrayHeapAllocator, BSTArrayBase {
        SubtitleInfo& operator[](uint32_t i) { return ((SubtitleInfo*)data)[i]; }
    } SubtitlePriorityArray;
    BSPointerHandle<TESObjectREFR> hCurrentSpeaker;
    BSTValueEventSource<HUDSubtitleDisplayEvent> SubtitleDisplayData;
};

bool SubtitleManager::DisplayNextSubtitle()
{
    BSAutoWriteLock lock(&DAT_145adc4b8);
    bool bResult = true;
    if (SubtitlePriorityArray.size) {
        bool bFound = false;
        for (uint32_t i = 0; !bFound && i < SubtitlePriorityArray.size; ++i) {
            SubtitleInfo& info = SubtitlePriorityArray[i];
            NiPointer<TESObjectREFR> spspeaker;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(info.hSpeaker, spspeaker);
            if (spspeaker) {
                if (info.iPriority == 3 || info.fDistanceSq <= DAT_143809e58 * DAT_143809e58) {
                    bFound = true;
                    if (SubtitlePriorityArray[i].hSpeaker != hCurrentSpeaker) {
                        if ((DAT_1458ceb30->bDialogueOpen && DAT_143809e40) || (!DAT_1458ceb30->bDialogueOpen && DAT_143809e28)) {

                            const char* pName;
                            if (info.pTopicInfo && info.pTopicInfo->GetSpeaker()) {
                                pName = info.pTopicInfo->GetSpeaker()->fullName.GetFullName();
                            } else if (AsActor(spspeaker) && !GetTextDisplayDataExtraData(spspeaker->pExtraList)) {
                                TESNPC* pNPC = (TESNPC*)AsActor(spspeaker)->GetActorBase();
                                pName = pNPC ? pNPC->GetShortName() : 0;
                            } else {
                                pName = spspeaker->GetDisplayFullName();
                            }
                            HUDSubtitleDisplayData newSubtitleDisplayData(pName, info.strSubtitle);
                            SubtitleDisplayData.SetValueIfDifferent(newSubtitleDisplayData);
                        }
                        hCurrentSpeaker = info.hSpeaker;
                    }
                }
            }
        }
        if (!bFound) {
            hCurrentSpeaker = DAT_1438cce04;
            bResult = false;
        }
    }
    return bResult;
}
