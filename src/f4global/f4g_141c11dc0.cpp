#include "f4_common.h"
#include <intrin.h>

// src: PC_PDB_2019 0x141c11dc0 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)
class NiCloningProcess;

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PDB 1.10.155 (Instance, Allocate, UpdateInitState and their parameters); the main heap's instance buffer and
// init fence are the placeholders of Instance's statics
class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

// src: PDB 1.10.155 (the game's global array new over the memory manager, and its parameter)
inline void* operator new[](unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (constructors, destructor, assignment, QEmptyString and its static); a private stand-in until
// include/ has it
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arOther);

    static const BSFixedString& QEmptyString()
    {
        static BSFixedString empty("");
        return empty;
    }

private:
    void* pData;
};

// src: PDB 1.10.155 (members, virtual slots 0 and 1, IncRefCount, DecRefCount); the decremented count in a named local
// as CommonLibF4 NiRefObject.h spells it
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (member, constructor, destructor, both assignments, Acquire, Release and their parameters); an
// assignment takes the new object through Acquire, stores it, then lets the old one go through Release, as the
// game does
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* previous = m_pObject;
            m_pObject = Acquire(apObject);
            Release(previous);
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            T* previous = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(previous);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (base, slot 26 CreateClone, CopyMembers, CreateSharedClone and their parameters); the slots this
// function does not call are named by their vtable offsets
class NiObject : public NiRefObject
{
public:
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    void CopyMembers(NiObject* pkDest, NiCloningProcess& kCloning);
    NiObject* CreateSharedClone(NiCloningProcess& kCloning);
};

// src: PDB 1.10.155 (base)
class NiInterpolator : public NiObject
{
};

// src: PDB 1.10.155 (base)
class NiInterpController : public NiObject
{
};

// src: PDB 1.10.155 (base)
class NiTextKeyExtraData : public NiObject
{
};

// src: PDB 1.10.155 (base)
class BSAnimNote : public NiObject
{
};

class NiBlendInterpolator;
class NiControllerManager;

extern const unsigned char DAT_142e1ee78;   // NiBlendInterpolator::INVALID_INDEX (src: PDB 1.10.155)

// src: PDB 1.10.155 (the cycle types)
class NiTimeController
{
public:
    enum CycleType
    {
        LOOP = 0,
        REVERSE = 1,
        CLAMP = 2,
        MAX_CYCLE_TYPES = 3
    };
};

// src: PDB 1.10.155 (base, members, the nested InterpArrayItem and IDTag with their constructors, ClearValues and
// assignment, CopyMembers and its parameters)
class NiControllerSequence : public NiObject
{
public:
    class InterpArrayItem
    {
    public:
        InterpArrayItem() : m_pkBlendInterp(0), m_ucBlendIdx(DAT_142e1ee78), m_ucPriority(0xff) {}

        // no interpolator, controller or blend slot, the lowest priority
        void ClearValues()
        {
            m_spInterpolator = 0;
            m_spInterpCtlr = 0;
            m_pkBlendInterp = 0;
            m_ucBlendIdx = DAT_142e1ee78;
            m_ucPriority = 0xff;
        }

        NiPointer<NiInterpolator> m_spInterpolator;
        NiPointer<NiInterpController> m_spInterpCtlr;
        NiBlendInterpolator* m_pkBlendInterp;
        unsigned char m_ucBlendIdx;
        unsigned char m_ucPriority;
    };

    class IDTag
    {
    public:
        IDTag(const BSFixedString& kAVObjectName = BSFixedString::QEmptyString(),
              const BSFixedString& kPropertyType = BSFixedString::QEmptyString(),
              const BSFixedString& kCtlrType = BSFixedString::QEmptyString(),
              const BSFixedString& kCtlrID = BSFixedString::QEmptyString(),
              const BSFixedString& kInterpolatorID = BSFixedString::QEmptyString());

        IDTag& operator=(const IDTag& kTag)
        {
            m_kAVObjectName = kTag.m_kAVObjectName;
            m_kPropertyType = kTag.m_kPropertyType;
            m_kCtlrType = kTag.m_kCtlrType;
            m_kCtlrID = kTag.m_kCtlrID;
            m_kInterpolatorID = kTag.m_kInterpolatorID;
            return *this;
        }

    private:
        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    void CopyMembers(NiControllerSequence* pkDest, NiCloningProcess& kCloning);

private:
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
    uint8_t unknown050[0x10];
    NiControllerManager* m_pkOwner;
    uint8_t unknown068[0x20];
    BSFixedString m_kAccumRootName;
    uint8_t unknown090[0x10];
    short ssCurAnimNIdx;
    NiPointer<BSAnimNote>* spAnimNotesA;
    unsigned short usNumNotes;
};

// Copies this sequence into pkDest: name, new item and tag arrays of the same size, each item's interpolator and
// controller cloned (or, for a sequence a manager owns, the interpolator shared and its blend slot kept), the text
// keys, timing, accumulation root and the animation notes.
void NiControllerSequence::CopyMembers(NiControllerSequence* pkDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);

    pkDest->m_kName = m_kName;
    pkDest->m_uiArraySize = m_uiArraySize;
    pkDest->m_uiArrayGrowBy = m_uiArrayGrowBy;
    pkDest->m_pkInterpArray = new InterpArrayItem[m_uiArraySize];
    pkDest->m_pkIDTagArray = new IDTag[m_uiArraySize];

    for (unsigned int index = 0; index < m_uiArraySize; index++)
    {
        if (m_pkInterpArray[index].m_spInterpolator)
        {
            if (!m_pkOwner)
            {
                pkDest->m_pkInterpArray[index].m_spInterpolator =
                    static_cast<NiInterpolator*>(m_pkInterpArray[index].m_spInterpolator->CreateClone(kCloning));
                if (m_pkInterpArray[index].m_spInterpCtlr)
                {
                    pkDest->m_pkInterpArray[index].m_spInterpCtlr =
                        static_cast<NiInterpController*>(m_pkInterpArray[index].m_spInterpCtlr->CreateClone(kCloning));
                }
            }
            else
            {
                pkDest->m_pkInterpArray[index].m_spInterpolator =
                    static_cast<NiInterpolator*>(m_pkInterpArray[index].m_spInterpolator->CreateSharedClone(kCloning));
                pkDest->m_pkInterpArray[index].m_ucBlendIdx = m_pkInterpArray[index].m_ucBlendIdx;
            }
        }
        pkDest->m_pkInterpArray[index].m_ucPriority = m_pkInterpArray[index].m_ucPriority;
        pkDest->m_pkIDTagArray[index] = m_pkIDTagArray[index];
    }

    pkDest->m_fSeqWeight = m_fSeqWeight;
    pkDest->m_spTextKeys = m_spTextKeys;
    pkDest->m_eCycleType = m_eCycleType;
    pkDest->m_fFrequency = m_fFrequency;
    pkDest->m_fBeginKeyTime = m_fBeginKeyTime;
    pkDest->m_fEndKeyTime = m_fEndKeyTime;
    pkDest->m_kAccumRootName = m_kAccumRootName;
    pkDest->ssCurAnimNIdx = ssCurAnimNIdx;
    pkDest->usNumNotes = usNumNotes;
    if (usNumNotes)
    {
        pkDest->spAnimNotesA = new NiPointer<BSAnimNote>[usNumNotes];
    }
    for (unsigned short note = 0; note < usNumNotes; note++)
    {
        pkDest->spAnimNotesA[note] = spAnimNotesA[note];
    }
}
