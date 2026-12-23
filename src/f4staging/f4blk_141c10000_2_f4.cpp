// src/f4staging/f4blk_141c10000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <float.h>
#include <intrin.h>

// @f4 0x141c121f0
namespace f4m_141c121f0 {
class BSFixedString {
public:
    BSFixedString(const char* pcString);
    ~BSFixedString();

    void* pData;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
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

    static void* operator new[](size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    static void operator delete[](void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, false); }

    T* m_pObject;
};

class NiObject;

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned int uiBytes);

    void BinaryRead(void* pvBuffer, unsigned int uiBytes) { m_uiAbsoluteCurrentPos += DoRead(pvBuffer, uiBytes); }

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

class BSStreamHeader {
public:
    unsigned int m_uiVersion;
    char m_acAuthor[64];
    char m_acProcessScript[64];
    char m_acExportScript[64];
    char m_acMaxFilePath[260];
};

class NiObjectGroup;
class NiSearchPath;

// stand-in for BSTSmallArray<NiObjectGroup*, 4>
class NiObjectGroupSmallArray {
public:
    unsigned int m_uiCapacityAndLocal;
    NiObjectGroup* m_apLocal[4];
    unsigned int m_uiSize;
};

template <class T>
class NiTLargeArray {
public:
    virtual ~NiTLargeArray();

    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

class NiStream {
public:
    virtual ~NiStream();

    void LoadFixedString(BSFixedString& kString);
    void ReadLinkID();
    NiBinaryStream& Istr() { return *m_pkIstr; }

    BSStreamHeader m_BSStreamHeader;
    NiObjectGroupSmallArray m_kGroups;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeArray<NiPointer<NiObject> > m_kObjects;
    NiTLargeArray<unsigned int> m_kObjectSizes;
    NiTLargeArray<NiPointer<NiObject> > m_kTopObjects;
    NiTLargeArray<BSFixedString> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
};

template <class T>
inline void NiStreamLoadBinary(NiStream& kStream, T& kValue)
{
    kStream.Istr().BinaryRead(&kValue, sizeof(T));
}

class NiObject : public NiRefObject {
};
class NiInterpolator : public NiObject {
};
class NiBlendInterpolator : public NiInterpolator {
};
class NiInterpController : public NiObject {
};
class NiTextKeyExtraData : public NiObject {
};
class NiStringPalette : public NiObject {
};
class BSAnimNote : public NiRefObject {
};
class NiControllerManager;
class NiAVObject;

void FUN_141b94a40(NiObject* pkThis, NiStream& kStream);

// Q14: NiBlendInterpolator::INVALID_INDEX has no name in the symbol map
extern const unsigned char DAT_142e1ee78;

class NiControllerSequence : public NiObject {
public:
    class InterpArrayItem {
    public:
        InterpArrayItem() : m_pkBlendInterp(0), m_ucBlendIdx(DAT_142e1ee78), m_ucPriority(0xff) {}
        void LoadBinary(NiStream& kStream);

        static void* operator new[](size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
        static void operator delete[](void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, false); }

        NiPointer<NiInterpolator> m_spInterpolator;
        NiPointer<NiInterpController> m_spInterpCtlr;
        NiBlendInterpolator* m_pkBlendInterp;
        unsigned char m_ucBlendIdx;
        unsigned char m_ucPriority;
    };

    class IDTag {
    public:
        IDTag(const BSFixedString& kAVObjectName = 0, const BSFixedString& kPropertyType = 0, const BSFixedString& kCtlrType = 0,
            const BSFixedString& kCtlrID = 0, const BSFixedString& kInterpolatorID = 0);
        void LoadBinary(NiStream& kStream)
        {
            kStream.LoadFixedString(m_kAVObjectName);
            kStream.LoadFixedString(m_kPropertyType);
            kStream.LoadFixedString(m_kCtlrType);
            kStream.LoadFixedString(m_kCtlrID);
            kStream.LoadFixedString(m_kInterpolatorID);
        }

        static void* operator new[](size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
        static void operator delete[](void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, false); }

        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    virtual void LoadBinary(NiStream& kStream);

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    float m_fSeqWeight;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    int m_eCycleType;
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
    NiPointer<NiStringPalette> m_spDeprecatedStringPalette;
    short ssCurAnimNIdx;
    NiPointer<BSAnimNote>* spAnimNotesA;
    unsigned short usNumNotes;
    bool bRemovableObjects;
};

// src: PC_PDB_2019 0x141c121f0
void NiControllerSequence::LoadBinary(NiStream& kStream)
{
    FUN_141b94a40(this, kStream);
    kStream.LoadFixedString(m_kName);
    NiStreamLoadBinary(kStream, m_uiArraySize);
    NiStreamLoadBinary(kStream, m_uiArrayGrowBy);
    m_pkInterpArray = new InterpArrayItem[m_uiArraySize];
    m_pkIDTagArray = new IDTag[m_uiArraySize];
    for (unsigned int ui = 0; ui < m_uiArraySize; ui++) {
        m_pkInterpArray[ui].LoadBinary(kStream);
        m_pkIDTagArray[ui].LoadBinary(kStream);
    }
    NiStreamLoadBinary(kStream, m_fSeqWeight);
    kStream.ReadLinkID();
    NiStreamLoadBinary(kStream, m_eCycleType);
    NiStreamLoadBinary(kStream, m_fFrequency);
    NiStreamLoadBinary(kStream, m_fBeginKeyTime);
    NiStreamLoadBinary(kStream, m_fEndKeyTime);
    kStream.ReadLinkID();
    kStream.LoadFixedString(m_kAccumRootName);
    m_spDeprecatedStringPalette = 0;
    if (kStream.m_BSStreamHeader.m_uiVersion >= 22 && kStream.m_BSStreamHeader.m_uiVersion <= 28)
        kStream.ReadLinkID();
    if (kStream.m_BSStreamHeader.m_uiVersion > 28) {
        NiStreamLoadBinary(kStream, usNumNotes);
        if (usNumNotes)
            spAnimNotesA = new NiPointer<BSAnimNote>[usNumNotes];
        for (unsigned short us = 0; us < usNumNotes; us++)
            kStream.ReadLinkID();
    }
}
}   // namespace f4m_141c121f0

// @f4 0x141c12d00
namespace f4m_141c12d00 {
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
  void FUN_141b41ca0();
  BSFixedString() { FUN_141b41ca0(); }
  ~BSFixedString();
  BSFixedString &FUN_141b41ed0(const BSFixedString &);
  BSFixedString &operator=(const BSFixedString &s) { return FUN_141b41ed0(s); }
};
class NiObject;
void FUN_141b94ee0(NiObject *);
class __declspec(novtable) NiObject {
public:
  NiObject() { FUN_141b94ee0(this); }
  virtual ~NiObject();
  virtual void DeleteThis();
  long m_uiRefCount;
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
  };
  struct IDTag : NiMemObject {
    const char *m_kAVObjectName, *m_kPropertyType, *m_kCtlrType, *m_kCtlrID,
        *m_kInterpolatorID;
    ~IDTag();
    void FUN_141c19900();
    IDTag() { FUN_141c19900(); }
  };
  BSFixedString m_kName;
  unsigned m_uiArraySize, m_uiArrayGrowBy;
  InterpArrayItem *m_pkInterpArray;
  IDTag *m_pkIDTagArray;

  float m_fSeqWeight;
  NiPointer<NiObject> m_spTextKeys;
  unsigned m_eCycleType;
  float m_fFrequency, m_fBeginKeyTime, m_fEndKeyTime, m_fLastTime,
      m_fWeightedLastTime, m_fLastScaledTime;
  class NiControllerManager *m_pkOwner;
  unsigned m_eState;
  float m_fOffset, m_fStartTime, m_fEndTime, m_fDestFrame;
  NiControllerSequence *m_pkPartnerSequence;
  BSFixedString m_kAccumRootName;
  class NiAVObject *m_pkAccumRoot;
  NiPointer<NiObject> m_spDeprecatedStringPalette;
  short ssCurAnimNIdx;
  NiPointer<NiObject> *spAnimNotesA;
  unsigned short usNumNotes;
  bool bRemovableObjects;
  virtual ~NiControllerSequence();
  NiControllerSequence(const BSFixedString &, unsigned, unsigned);
};
// src: PC_PDB_2019 0x141c12d00
NiControllerSequence::NiControllerSequence(const BSFixedString &kName,
                                           unsigned uiArraySize,
                                           unsigned uiArrayGrowBy)
    : m_uiArraySize(uiArraySize), m_uiArrayGrowBy(uiArrayGrowBy),
      m_pkInterpArray(0), m_pkIDTagArray(0), m_fSeqWeight(1.0f),
      m_eCycleType(0), m_fFrequency(1.0f), m_fBeginKeyTime(FLT_MAX),
      m_fEndKeyTime(-FLT_MAX), m_fLastTime(-FLT_MAX),
      m_fWeightedLastTime(-FLT_MAX), m_fLastScaledTime(-FLT_MAX), m_pkOwner(0),
      m_eState(0), m_fOffset(-FLT_MAX), m_fStartTime(-FLT_MAX),
      m_fEndTime(-FLT_MAX), m_fDestFrame(-FLT_MAX), m_pkPartnerSequence(0),
      m_pkAccumRoot(0), ssCurAnimNIdx(-1), spAnimNotesA(0), usNumNotes(0),
      bRemovableObjects(false) {
  m_kName = kName;
  if (m_uiArraySize) {
    m_pkInterpArray = new InterpArrayItem[m_uiArraySize];
    m_pkIDTagArray = new IDTag[m_uiArraySize];
  }
}
}   // namespace f4m_141c12d00
