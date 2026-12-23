// src/f4staging/f4blk_141c10000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include <new>

// @f4 0x141c132b0
namespace f4m_141c132b0 {
class NiRTTI
{
public:
    const char* m_pcName;
    NiRTTI* m_pkParent;
    unsigned int m_uiVersion;
    unsigned int m_uiPad;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkThisRTTI = GetRTTI();
        while (pkThisRTTI)
        {
            if (pkThisRTTI == pkRTTI)
                return true;
            pkThisRTTI = pkThisRTTI->m_pkParent;
        }
        return false;
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer(T* pObject) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        T* pOld = m_pObject;
        T* pNew = rhs.m_pObject;
        if (pOld != pNew)
        {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class NiControllerSequence;

template<class T>
class NiTLargeObjectArray
{
public:
    virtual ~NiTLargeObjectArray();
    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

class NiStream
{
public:
    const NiTLargeObjectArray<NiPointer<NiObject> >& GetTopObjects() const
    {
        // m_kTopObjects is at 0x358 in the PC layout; NiStream has no shared header yet.
        return *reinterpret_cast<const NiTLargeObjectArray<NiPointer<NiObject> >*>(
            reinterpret_cast<const char*>(this) + 0x358);
    }
};
extern NiRTTI DAT_145c0a7f0;

class NiControllerSequence : public NiObject
{
public:
    static void CreateSequenceFromFile(const NiStream& kStream, unsigned int uiIndex,
        NiPointer<NiControllerSequence>& aspControllerSequence);
};

// src: PC_PDB_2019 0x141c132b0
void NiControllerSequence::CreateSequenceFromFile(const NiStream& kStream,
    unsigned int uiIndex, NiPointer<NiControllerSequence>& aspControllerSequence)
{
    if (uiIndex >= kStream.GetTopObjects().m_uiSize)
    {
        aspControllerSequence = 0;
        return;
    }

    NiObject* pkObject = kStream.GetTopObjects().m_pBase[uiIndex].m_pObject;
    NiControllerSequence* pkSequence;
    if (!pkObject)
        pkSequence = 0;
    else
    {
        bool bIsSequence = pkObject->IsKindOf(&DAT_145c0a7f0);
        pkSequence = bIsSequence ? static_cast<NiControllerSequence*>(pkObject) : 0;
    }
    aspControllerSequence = NiPointer<NiControllerSequence>(pkSequence);
}
}   // namespace f4m_141c132b0

// @f4 0x141c13420
namespace f4m_141c13420 {
class BSFixedString;
class NiObjectGroup;
class NiSearchPath;
class NiBinaryStream;

class NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// src: PC_PDB_2019 BSTSmallArrayHeapAllocator<32> (size 40, ExtendedBuffer)
template<> class BSTSmallArrayHeapAllocator<32>
{
public:
    __declspec(align(8)) unsigned char ExtendedBuffer[0x28];
};

// src: PC_PDB_2019 BSTSmallArray<NiObjectGroup *,4> (size 48)
template<class T0, int V1> class BSTSmallArray;
template<> class BSTSmallArray<NiObjectGroup *,4> : public BSTArray<NiObjectGroup *,BSTSmallArrayHeapAllocator<32> >
{
};

// src: PC_PDB_2019 NiObject (base NiRefObject)
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: PC_PDB_2019 NiPointer<T> (size 8, m_pObject)
template<class T> class NiPointer
{
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer<T>& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pObject)
                pObject->IncRefCount();
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer<T>& operator=(const NiPointer<T>& ptr)
    {
        if (m_pObject != ptr.m_pObject)
        {
            if (ptr.m_pObject)
                ptr.m_pObject->IncRefCount();
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = ptr.m_pObject;
        }
        return *this;
    }
    bool operator==(const NiPointer<T>& ptr) const { return m_pObject == ptr.m_pObject; }
    bool operator!=(const NiPointer<T>& ptr) const { return m_pObject != ptr.m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template<class T> class NiTNewInterface;
template<class T> class NiTMallocInterface;

// src: PC_PDB_2019 NiTArray<T,TAlloc> (size 24, vtable)
template<class T, class TAlloc> class NiTArray
{
public:
    virtual ~NiTArray();
    void SetSize(unsigned int uiMaxSize);
    void SetAt(unsigned int uiIndex, const T& element);

    void RemoveAll()
    {
        for (unsigned short i = 0; i < m_usSize; i++)
            m_pBase[i] = 0;
        m_usSize = 0;
        m_usESize = 0;
    }

    unsigned int Add(const T& element)
    {
        unsigned int uiIndex = m_usSize;
        if (uiIndex >= m_usMaxSize)
            SetSize(uiIndex + m_usGrowBy);
        SetAt(uiIndex, element);
        return uiIndex;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template<class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

// src: PC_PDB_2019 NiTLargeArray<T,TAlloc> (size 32, vtable)
template<class T, class TAlloc> class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template<class T> class NiTLargeObjectArray : public NiTLargeArray<T, NiTNewInterface<T> >
{
};

template<class T> class NiTLargePrimitiveArray : public NiTLargeArray<T, NiTMallocInterface<T> >
{
};

// src: PC_PDB_2019 BSStreamHeader (size 456)
class BSStreamHeader
{
public:
    unsigned int uiVersion;
    char pAuthor[64];
    char pProcessScript[64];
    char pExportScript[64];
    char pMaxFilePath[260];
};

// src: PC_PDB_2019 NiStream (size up to m_pkOstr, vtable)
class NiStream
{
public:
    virtual ~NiStream();

    unsigned int GetObjectCount() const { return m_kTopObjects.m_uiSize; }
    NiObject* GetObjectAt(unsigned int uiIndex) const;

    BSStreamHeader m_BSStreamHeader;
    BSTSmallArray<NiObjectGroup *,4> m_kGroups;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;
    NiTLargePrimitiveArray<unsigned int> m_kObjectSizes;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;
    NiTLargeObjectArray<BSFixedString> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

// src: PC_PDB_2019 NiControllerSequence (base NiObject)
class NiControllerSequence : public NiObject
{
public:
    static const NiRTTI ms_RTTI;

    static void CreateSequenceFromFile(const NiStream& kStream, unsigned int uiIndex,
        NiPointer<NiControllerSequence>& spSequence);
    static bool CreateAllSequencesFromFile(const NiStream& kStream,
        NiTObjectArray<NiPointer<NiControllerSequence> >& kSequences);
};

template<class T, class TAlloc>
void NiTArray<T, TAlloc>::SetAt(unsigned int uiIndex, const T& element)
{
    static const T kNull(0);
    if (uiIndex >= m_usSize)
    {
        m_usSize = static_cast<unsigned short>(uiIndex + 1);
        if (element != kNull)
            m_usESize++;
    }
    else
    {
        if (element != kNull)
        {
            if (m_pBase[uiIndex] == kNull)
                m_usESize++;
        }
        else if (m_pBase[uiIndex] != kNull)
        {
            m_usESize--;
        }
    }
    m_pBase[uiIndex] = element;
}

// Companion static member in NiControllerSequence.cpp (0x141c132b0)
void NiControllerSequence::CreateSequenceFromFile(const NiStream& kStream, unsigned int uiIndex,
    NiPointer<NiControllerSequence>& spSequence)
{
    static const NiPointer<NiControllerSequence> kNull(0);
    if (uiIndex >= kStream.GetObjectCount())
    {
        spSequence = kNull;
        return;
    }
    NiObject* pkObject = kStream.GetObjectAt(uiIndex);
    if (!pkObject)
    {
        spSequence = kNull;
        return;
    }
    for (const NiRTTI* pkRTTI = pkObject->GetRTTI(); pkRTTI; pkRTTI = pkRTTI->m_pkBaseRTTI)
    {
        if (pkRTTI == &NiControllerSequence::ms_RTTI)
        {
            spSequence = static_cast<NiControllerSequence*>(pkObject);
            return;
        }
    }
    spSequence = kNull;
}

// src: PC_PDB_2019 0x141c13420
bool NiControllerSequence::CreateAllSequencesFromFile(const NiStream& kStream,
    NiTObjectArray<NiPointer<NiControllerSequence> >& kSequences)
{
    kSequences.RemoveAll();
    for (unsigned int ui = 0; ui < kStream.GetObjectCount(); ui++)
    {
        NiPointer<NiControllerSequence> spSequence;
        CreateSequenceFromFile(kStream, ui, spSequence);
        if (spSequence)
            kSequences.Add(spSequence);
    }
    return true;
}
}   // namespace f4m_141c13420

// @f4 0x141c13520
namespace f4m_141c13520 {
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);
    static const BSFixedString& QEmptyString();

    void* pData;
};

// The function-local static of QEmptyString ("empty", its guard and its atexit destructor) at the game's addresses.
extern BSFixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];
void FUN_142b57d10();

inline const BSFixedString& BSFixedString::QEmptyString()
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& kPtr)
    {
        T* pObject = kPtr.m_pObject;
        T* pOld = m_pObject;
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
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiObject : public NiRefObject {
public:
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    static void operator delete(void* pMem) { MemoryManager::Instance().Deallocate(pMem, false); }
};

class NiTextKeyExtraData : public NiObject {
};

class NiObjectNET;

class NiTimeController : public NiObject {
public:
    enum CycleType { LOOP, REVERSE, CLAMP, MAX_CYCLE_TYPES };
    CycleType GetCycleType() const { return static_cast<CycleType>((m_uFlags >> 1) & 3); }
    float GetFrequency() const { return m_fFrequency; }
    float GetBeginKeyTime() const { return m_fLoKeyTime; }
    float GetEndKeyTime() const { return m_fHiKeyTime; }

    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    void* m_spNext;
};

class NiTransformController : public NiTimeController {
};

template <class T>
class NiTArray {
public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiSequence : public NiObject {
public:
    const char* GetName() const { return m_pcName; }
    unsigned int GetNumControllers() const { return m_kObjectName.GetSize(); }
    const char* GetObjectName(unsigned int uiIndex) const { return m_kObjectName.GetAt(uiIndex); }
    NiTimeController* GetController(unsigned int uiIndex) const { return m_kCtrl.GetAt(uiIndex); }
    NiTextKeyExtraData* GetTextKeys() const { return m_spTextKeys; }

    char* m_pcName;
    NiTArray<char*> m_kObjectName;
    NiTArray<NiPointer<NiTransformController> > m_kCtrl;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    unsigned int m_uiTextKeyReference;
};

class NiControllerManager;
class NiAVObject;

class NiControllerSequence : public NiObject {
public:
    NiControllerSequence(const BSFixedString& kName, unsigned int uiArraySize, unsigned int uiArrayGrowBy);
    bool AddNameControllerPair(const char* pcName, NiTimeController* pkCtlr);
    void SetTextKeys(NiTextKeyExtraData* pkKeys) { m_spTextKeys = pkKeys; }
    bool SetCycleType(NiTimeController::CycleType eCycleType)
    {
        if (eCycleType == NiTimeController::CLAMP || eCycleType == NiTimeController::LOOP) {
            m_eCycleType = eCycleType;
            return true;
        }
        return false;
    }
    void SetAccumRootName(const BSFixedString& kAccumRootName) { m_kAccumRootName = kAccumRootName; }
    static void ConvertOldSequence(NiSequence* pkOldSequence, NiPointer<NiControllerSequence>& aspControllerSequence);

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    void* m_pkInterpArray;
    void* m_pkIDTagArray;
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
    int m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
    NiAVObject* m_pkAccumRoot;
    void* m_spDeprecatedStringPalette;
    short ssCurAnimNIdx;
    void* spAnimNotesA;
    unsigned short usNumNotes;
    bool bRemovableObjects;
};

// src: PC_PDB_2019 0x141c13520
void NiControllerSequence::ConvertOldSequence(NiSequence* pkOldSequence, NiPointer<NiControllerSequence>& aspControllerSequence)
{
    NiPointer<NiControllerSequence> spNewSequence = new NiControllerSequence(BSFixedString(pkOldSequence->GetName()),
        pkOldSequence->GetNumControllers(), pkOldSequence->GetNumControllers());
    bool bFirstController = true;
    for (unsigned int ui = 0; ui < pkOldSequence->GetNumControllers(); ui++) {
        const char* pcName = pkOldSequence->GetObjectName(ui);
        NiTimeController* pkCtlr = pkOldSequence->GetController(ui);
        if (pcName && pkCtlr) {
            if (bFirstController) {
                NiTimeController::CycleType eCycleType = pkCtlr->GetCycleType();
                if (eCycleType != NiTimeController::CLAMP && eCycleType != NiTimeController::LOOP)
                    eCycleType = NiTimeController::LOOP;
                spNewSequence->SetCycleType(eCycleType);
                spNewSequence->m_fFrequency = pkCtlr->GetFrequency();
                spNewSequence->m_fBeginKeyTime = pkCtlr->GetBeginKeyTime();
                spNewSequence->m_fEndKeyTime = pkCtlr->GetEndKeyTime();
                bFirstController = false;
            }
            spNewSequence->AddNameControllerPair(pcName, pkCtlr);
        }
    }
    spNewSequence->SetTextKeys(pkOldSequence->GetTextKeys());
    spNewSequence->SetAccumRootName(BSFixedString::QEmptyString());
    aspControllerSequence = spNewSequence;
}
}   // namespace f4m_141c13520

// @f4 0x141c137e0
namespace f4m_141c137e0 {
// src: PC_PDB_2019 0x141c137e0
// NiControllerSequence::AddInterpolator: fills an IDTag from the five name
// strings and forwards to the IDTag overload of AddInterpolator.

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& rhs);

private:
    const char* m_data;
};

class NiInterpolator;

class NiControllerSequence
{
public:
    class IDTag
    {
    public:
        void ClearValues();

        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    unsigned int AddInterpolator(NiInterpolator* pkInterpolator,
        const BSFixedString& kAVObjectName,
        const BSFixedString& kPropertyType,
        const BSFixedString& kCtlrType,
        const BSFixedString& kCtlrID,
        const BSFixedString& kInterpolatorID);

    unsigned int AddInterpolator(NiInterpolator* pkInterpolator,
        const IDTag& kIDTag,
        unsigned char ucFlags);
};

unsigned int NiControllerSequence::AddInterpolator(NiInterpolator* pkInterpolator,
    const BSFixedString& kAVObjectName,
    const BSFixedString& kPropertyType,
    const BSFixedString& kCtlrType,
    const BSFixedString& kCtlrID,
    const BSFixedString& kInterpolatorID)
{
    IDTag kIDTag;
    kIDTag.ClearValues();
    kIDTag.m_kAVObjectName = kAVObjectName;
    kIDTag.m_kPropertyType = kPropertyType;
    kIDTag.m_kCtlrType = kCtlrType;
    kIDTag.m_kCtlrID = kCtlrID;
    kIDTag.m_kInterpolatorID = kInterpolatorID;
    return AddInterpolator(pkInterpolator, kIDTag, 0xFF);
}
}   // namespace f4m_141c137e0

// @f4 0x141c13f50
namespace f4m_141c13f50 {
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
  void Deallocate(void *, bool);
  void FUN_141b0f450(unsigned *);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
struct NiMemObject {
  static MemoryManager &manager() {
    if (DAT_1438cce00 != 2)
      DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
    return DAT_1438cc980;
  }
  static void *operator new[](size_t bytes) {
    return manager().Allocate(bytes, 0, false);
  }
  static void operator delete[](void *p) { manager().Deallocate(p, false); }
};
class BSFixedString {
public:
  const char *data;
  BSFixedString() {}
  ~BSFixedString();
  BSFixedString &FUN_141b41ed0(const BSFixedString &);
  BSFixedString &operator=(const BSFixedString &s) { return FUN_141b41ed0(s); }
};
class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  volatile long m_uiRefCount;
  void DecRefCount() {
    unsigned long newRefCount = _InterlockedDecrement(&m_uiRefCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
};
extern const unsigned char DAT_142e1ee78;
class NiControllerSequence : public NiObject {
public:
  struct InterpArrayItem : NiMemObject {
    NiPointer<NiObject> m_spInterpolator, m_spInterpCtlr;
    void *m_pkBlendInterp;
    unsigned char m_ucBlendIdx, m_ucPriority;
    InterpArrayItem()
        : m_pkBlendInterp(0), m_ucBlendIdx(DAT_142e1ee78), m_ucPriority(0xff) {}
    InterpArrayItem &FUN_141c193f0(const InterpArrayItem &);
  };
  struct IDTag : NiMemObject {
    BSFixedString m_kAVObjectName, m_kPropertyType, m_kCtlrType, m_kCtlrID,
        m_kInterpolatorID;
    void FUN_141c19900();
    IDTag() { FUN_141c19900(); }
  };
  BSFixedString m_kName;
  unsigned m_uiArraySize, m_uiArrayGrowBy;
  InterpArrayItem *m_pkInterpArray;
  IDTag *m_pkIDTagArray;
  void SetArraySize(unsigned uiNewArraySize);
};
// src: PC_PDB_2019 0x141c13f50
void NiControllerSequence::SetArraySize(unsigned uiNewArraySize) {
  InterpArrayItem *items = new InterpArrayItem[uiNewArraySize];
  IDTag *tags = new IDTag[uiNewArraySize];
  for (unsigned i = 0; i < uiNewArraySize; ++i) {
    if (i < m_uiArraySize) {
      items[i].FUN_141c193f0(m_pkInterpArray[i]);
      tags[i] = m_pkIDTagArray[i];
    }
  }
  delete[] m_pkInterpArray;
  delete[] m_pkIDTagArray;
  m_uiArraySize = uiNewArraySize;
  m_pkInterpArray = items;
  m_pkIDTagArray = tags;
}
}   // namespace f4m_141c13f50
