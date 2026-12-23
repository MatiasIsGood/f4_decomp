// src/f4staging/f4blk_141c10000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include "NiRefObject.h"

// @f4 0x141c15ba0
namespace f4m_141c15ba0 {
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);

    void* pData;
};

// the empty string literal "" the static below is built from (the terminator of another literal in the image)
extern const char DAT_142c4bb83[];
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
void FUN_142b57d10();

// Q14: the function-local static "empty" of the engine's empty-string accessor written out by hand, because the
// shared symbol map has no name for its guard yet
inline const BSFixedString& EmptyString()
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* pObject) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& ptr)
    {
        T* pObject = ptr.m_pObject;
        m_pObject = pObject;
        if (pObject)
            pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    NiPointer& operator=(const NiPointer& ptr)
    {
        T* pOld = m_pObject;
        T* pObject = ptr.m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject) {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class NiObject : public NiRefObject {
};

class NiInterpolator : public NiObject {
};

class NiBlendInterpolator;
class NiControllerManager;
class NiAVObject;
class NiTextKeyExtraData;
class NiStringPalette;
class BSAnimNote;
class NiInterpController;

namespace NiTimeController {
enum CycleType {
    LOOP,
    REVERSE,
    CLAMP
};
}

// the priority an interpolator slot is reset to
extern const unsigned char DAT_142e1ee78;
// NiInterpController::INVALID_INDEX, which the shared symbol map does not name yet
extern const unsigned short DAT_142e1cc04;

class NiControllerSequence : public NiObject {
public:
    enum AnimState {
        INACTIVE
    };

    class InterpArrayItem {
    public:
        void ClearValues();

        NiPointer<NiInterpolator> m_spInterpolator;
        NiPointer<NiInterpController> m_spInterpCtlr;
        NiBlendInterpolator* m_pkBlendInterp;
        unsigned char m_ucPriority;
        unsigned char m_ucBlendIdx;
    };

    class IDTag {
    public:
        IDTag(const BSFixedString& kAVObjectName = EmptyString(), const BSFixedString& kPropertyType = EmptyString(),
              const BSFixedString& kCtlrType = EmptyString(), const BSFixedString& kCtlrID = EmptyString(),
              const BSFixedString& kInterpolatorID = EmptyString())
        {
            ClearValues();
            m_kAVObjectName = kAVObjectName;
            m_kPropertyType = kPropertyType;
            m_kCtlrType = kCtlrType;
            m_kCtlrID = kCtlrID;
            m_kInterpolatorID = kInterpolatorID;
        }

        void ClearValues();

        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    void PopulatePoseSequence(NiControllerSequence* pkPoseSequence, unsigned int uiArraySize,
                              NiControllerSequence* pkSequenceToSynchronize, bool abRemInterps);
    unsigned int AddInterpolator(NiInterpolator* pkInterpolator, const IDTag& kIDTag, unsigned char ucPriority);

    // Empties one slot and hands back its interpolator; inline in this function, and its result is a copy of the
    // local, not the local itself
    __forceinline NiPointer<NiInterpolator> RemoveInterpolator(unsigned int uiIndex)
    {
        NiPointer<NiInterpolator> spInterp = m_pkInterpArray[uiIndex].m_spInterpolator;
        m_pkInterpArray[uiIndex].ClearValues();
        m_pkIDTagArray[uiIndex].ClearValues();
        return NiPointer<NiInterpolator>(spInterp);
    }
    bool SetCycleType(NiTimeController::CycleType eCycleType)
    {
        if (eCycleType == NiTimeController::LOOP || eCycleType == NiTimeController::CLAMP) {
            m_eCycleType = eCycleType;
            return true;
        }
        return false;
    }

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    float m_fSeqWeight;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    NiTimeController::CycleType m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    AnimState m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
    NiAVObject* m_pkAccumRoot;
    NiPointer<NiStringPalette> m_spDeprecatedStringPalette;
    short ssCurAnimNIdx;
    NiPointer<BSAnimNote>* spAnimNotesA;
    unsigned short usNumNotes;
    bool bRemovableObjects;
};

class NiInterpController : public NiObject {
public:
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual unsigned short GetInterpolatorIndexByIDTag(const NiControllerSequence::IDTag* pkIDTag) const;
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual NiInterpolator* CreatePoseInterpolator(unsigned short usIndex);
};

inline void NiControllerSequence::InterpArrayItem::ClearValues()
{
    m_spInterpolator = 0;
    m_spInterpCtlr = 0;
    m_pkBlendInterp = 0;
    m_ucPriority = DAT_142e1ee78;
    m_ucBlendIdx = 0xff;
}

// src: PC_PDB_2019 0x141c15ba0
void NiControllerSequence::PopulatePoseSequence(NiControllerSequence* pkPoseSequence, unsigned int uiArraySize,
                                                NiControllerSequence* pkSequenceToSynchronize, bool abRemInterps)
{
    if (abRemInterps) {
        for (unsigned int ui = 0; ui < pkPoseSequence->m_uiArraySize; ui++)
            pkPoseSequence->RemoveInterpolator(ui);
    }
    pkPoseSequence->SetCycleType(m_eCycleType);
    pkPoseSequence->m_fFrequency = m_fFrequency;
    pkPoseSequence->m_fBeginKeyTime = m_fBeginKeyTime;
    pkPoseSequence->m_fEndKeyTime = m_fEndKeyTime;
    for (unsigned int ui = 0; ui < m_uiArraySize; ui++) {
        InterpArrayItem& kItem = m_pkInterpArray[ui];
        NiInterpolator* pkInterp = kItem.m_spInterpolator;
        NiInterpController* pkInterpCtlr = kItem.m_spInterpCtlr;
        if (pkInterp && pkInterpCtlr) {
            IDTag* pkIDTag = &m_pkIDTagArray[ui];
            unsigned short usIndex = pkInterpCtlr->GetInterpolatorIndexByIDTag(pkIDTag);
            if (usIndex != DAT_142e1cc04) {
                NiInterpolator* pkPoseInterp = pkInterpCtlr->CreatePoseInterpolator(usIndex);
                unsigned int uiNewIndex = pkPoseSequence->AddInterpolator(pkPoseInterp, IDTag(), 0xff);
                InterpArrayItem& kNewItem = pkPoseSequence->m_pkInterpArray[uiNewIndex];
                kNewItem.m_pkBlendInterp = kItem.m_pkBlendInterp;
                kNewItem.m_spInterpCtlr = kItem.m_spInterpCtlr;
                kNewItem.m_ucBlendIdx = kItem.m_ucBlendIdx;
            }
        }
    }
}
}   // namespace f4m_141c15ba0
