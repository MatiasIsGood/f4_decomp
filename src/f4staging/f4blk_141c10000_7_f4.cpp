// src/f4staging/f4blk_141c10000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <string.h>
#include <stdlib.h>
#include <new>
#include <stddef.h>

// @f4 0x141c17040
namespace f4m_141c17040 {
// src: PC_PDB_2019 0x141c17040 (function name, local names)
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

// src: PDB 1.10.155 (member, constructors, destructor, both assignments, Acquire, Release and their parameters); an
// assignment takes the new object through Acquire, stores it, then lets the old one go through Release, as the
// game does
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr)
    {
        T* object = arPtr.m_pObject;
        if (object)
            object->IncRefCount();
        m_pObject = object;
    }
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

// src: PDB 1.10.155 (base, members, the nested InterpArrayItem and IDTag with their constructors and assignment,
// SortByBlendInterpolator)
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

        IDTag(const IDTag& kTag) { *this = kTag; }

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

    void SortByBlendInterpolator();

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

// Sorts the items, with their ID tags, by the address of their blend interpolator, lowest first (an insertion sort).
void NiControllerSequence::SortByBlendInterpolator()
{
    for (unsigned int index = 0; index < m_uiArraySize; index++)
    {
        // the held item's sort key, kept apart from the held copy
        NiBlendInterpolator* blendInterp = m_pkInterpArray[index].m_pkBlendInterp;
        InterpArrayItem kTempItem = m_pkInterpArray[index];
        IDTag kTempIDTag = m_pkIDTagArray[index];
        for (unsigned int earlier = 0; earlier < index; earlier++)
        {
            if (m_pkInterpArray[earlier].m_pkBlendInterp > blendInterp)
            {
                // the earlier item moves up, the held one takes its place, and the moved one is held next
                m_pkInterpArray[index] = m_pkInterpArray[earlier];
                m_pkIDTagArray[index] = m_pkIDTagArray[earlier];
                m_pkInterpArray[earlier] = kTempItem;
                m_pkIDTagArray[earlier] = kTempIDTag;
                blendInterp = m_pkInterpArray[index].m_pkBlendInterp;
                kTempItem = m_pkInterpArray[index];
                kTempIDTag = m_pkIDTagArray[index];
            }
        }
    }
}
}   // namespace f4m_141c17040

// @f4 0x141c17790
namespace f4m_141c17790 {
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);
    BSFixedString& operator=(BSFixedString&& arOther);
    static const BSFixedString& QEmptyString();

    void* pData;
};

// QEmptyString's function-local static: the object, its guard and its atexit thunk
extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
void __cdecl DAT_142b57d10();

inline const BSFixedString& BSFixedString::QEmptyString()
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        ::new (&DAT_1458d4170) BSFixedString("");
        atexit(DAT_142b57d10);
    }
    return DAT_1458d4170;
}

template <class T>
class NiPointer {
public:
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

    T* m_pObject;
};

inline int NiStrcpy(char* pcDest, size_t stDestSize, const char* pcSrc)
{
    return strcpy_s(pcDest, stDestSize, pcSrc);
}

class NiRTTI {
public:
    const char* GetName() const { return m_pcName; }

    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
};

class NiInterpolator : public NiObject {
};
class NiBlendInterpolator : public NiInterpolator {
};

class NiTimeController : public NiObject {
public:
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
};

class NiInterpController : public NiTimeController {
public:
    virtual void v48();
    virtual void v49();
    virtual unsigned short GetInterpolatorCount() const;
    virtual const char* GetInterpolatorID(unsigned short usIndex);
    virtual void v52();
    virtual void v53();
    virtual NiInterpolator* GetInterpolator(unsigned short usIndex) const;
    virtual void v55();
    virtual void v56();
    virtual const char* GetCtlrID();
};

class NiControllerSequence : public NiObject {
public:
    class InterpArrayItem {
    public:
        NiPointer<NiInterpolator> m_spInterpolator;
        NiPointer<NiInterpController> m_spInterpCtlr;
        NiBlendInterpolator* m_pkBlendInterp;
        unsigned char m_ucBlendIdx;
        unsigned char m_ucPriority;
    };

    class IDTag {
    public:
        IDTag(const BSFixedString& kAVObjectName = BSFixedString::QEmptyString(),
            const BSFixedString& kPropertyType = BSFixedString::QEmptyString(),
            const BSFixedString& kCtlrType = BSFixedString::QEmptyString(),
            const BSFixedString& kCtlrID = BSFixedString::QEmptyString(),
            const BSFixedString& kInterpolatorID = BSFixedString::QEmptyString())
        {
            ClearValues();
            SetAVObjectName(kAVObjectName);
            SetPropertyType(kPropertyType);
            SetCtlrType(kCtlrType);
            SetCtlrID(kCtlrID);
            SetInterpolatorID(kInterpolatorID);
        }
        void ClearValues()
        {
            m_kAVObjectName = BSFixedString(static_cast<const char*>(0));
            m_kPropertyType = BSFixedString(static_cast<const char*>(0));
            m_kCtlrType = BSFixedString(static_cast<const char*>(0));
            m_kCtlrID = BSFixedString(static_cast<const char*>(0));
            m_kInterpolatorID = BSFixedString(static_cast<const char*>(0));
        }
        void SetAVObjectName(const BSFixedString& kAVObjectName) { m_kAVObjectName = kAVObjectName; }
        void SetPropertyType(const BSFixedString& kPropertyType) { m_kPropertyType = kPropertyType; }
        void SetCtlrType(const BSFixedString& kCtlrType) { m_kCtlrType = kCtlrType; }
        void SetCtlrID(const BSFixedString& kCtlrID) { m_kCtlrID = kCtlrID; }
        void SetInterpolatorID(const BSFixedString& kInterpolatorID) { m_kInterpolatorID = kInterpolatorID; }

        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    unsigned int AddInterpolator(NiInterpolator* pkInterpolator, const IDTag& kIDTag, unsigned char ucPriority);

protected:
    bool ConvertOldNameControllerPair(const char* pcObjectName, NiInterpController* pkController);

public:
    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
};

// src: PC_PDB_2019 0x141c17790
bool NiControllerSequence::ConvertOldNameControllerPair(const char* pcObjectName, NiInterpController* pkController)
{
    char acTargetType[260];
    char acTargetName[260];
    char acObjectName[260];
    NiStrcpy(acObjectName, 260, pcObjectName);
    acTargetType[0] = 0;
    acTargetName[0] = 0;
    char* pcPtr = strchr(acObjectName, '\n');
    if (pcPtr) {
        NiStrcpy(acTargetType, 260, pcPtr + 1);
        *pcPtr = 0;
        pcPtr = strchr(acTargetType, '\n');
        NiStrcpy(acTargetName, 260, pcPtr + 1);
        *pcPtr = 0;
    }
    for (unsigned short us = 0; us < pkController->GetInterpolatorCount(); us++) {
        IDTag kIDTag;
        kIDTag.SetAVObjectName(BSFixedString(acObjectName));
        if (strcmp(acTargetType, "PROP") == 0)
            kIDTag.SetPropertyType(BSFixedString(acTargetName));
        kIDTag.SetCtlrType(BSFixedString(pkController->GetRTTI()->GetName()));
        kIDTag.SetCtlrID(BSFixedString(pkController->GetCtlrID()));
        kIDTag.SetInterpolatorID(BSFixedString(pkController->GetInterpolatorID(us)));
        unsigned int uiIndex = AddInterpolator(pkController->GetInterpolator(us), kIDTag, 0xff);
        if (uiIndex == 0xffffffff)
            return false;
        m_pkInterpArray[uiIndex].m_spInterpCtlr = pkController;
    }
    return true;
}
}   // namespace f4m_141c17790

// @f4 0x141c17f40
namespace f4m_141c17f40 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
class NiMemObject {
public:
  static void *operator new[](size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
  }
  static void operator delete[](void *p) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, p, false);
  }
};
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&refCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};
template <class T> class NiPointer {
  T *ptr;

public:
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
};
class BSFixedString {
  const char *data;

public:
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &);
};
extern void FUN_141c19900(void *self);
extern const unsigned char DAT_142e1ee78;
class NiInterpolator : public NiRefObject {};
class NiInterpController : public NiRefObject {};
class NiBlendInterpolator;
class NiControllerSequence {
public:
  class InterpArrayItem : public NiMemObject {
    NiPointer<NiInterpolator> m_spInterpolator;
    NiPointer<NiInterpController> m_spInterpCtlr;
    NiBlendInterpolator *m_pkBlendInterp;
    unsigned char m_ucBlendIdx, m_ucPriority;

  public:
    InterpArrayItem()
        : m_pkBlendInterp(0), m_ucBlendIdx(DAT_142e1ee78), m_ucPriority(255) {}
    InterpArrayItem &operator=(const InterpArrayItem &);
  };
  class IDTag : public NiMemObject {
    BSFixedString m_kAVObjectName, m_kPropertyType, m_kCtlrType, m_kCtlrID,
        m_kInterpolatorID;

  public:
    IDTag() { FUN_141c19900(this); }
  };

protected:
  char objectState[16];
  BSFixedString m_kName;
  unsigned m_uiArraySize, m_uiArrayGrowBy;
  InterpArrayItem *m_pkInterpArray;
  IDTag *m_pkIDTagArray;
  bool ReallocateArrays();
};

// src: PC_PDB_2019 0x141c17f40
bool NiControllerSequence::ReallocateArrays() {
  if (!m_uiArrayGrowBy)
    return false;
  unsigned newSize = m_uiArraySize + m_uiArrayGrowBy;
  InterpArrayItem *items = new InterpArrayItem[newSize];
  IDTag *tags = new IDTag[newSize];
  for (unsigned i = 0; i < newSize; ++i) {
    if (i < m_uiArraySize) {
      items[i] = m_pkInterpArray[i];
      tags[i] = m_pkIDTagArray[i];
    }
  }
  delete[] m_pkInterpArray;
  delete[] m_pkIDTagArray;
  m_uiArraySize = newSize;
  m_pkInterpArray = items;
  m_pkIDTagArray = tags;
  return true;
}
}   // namespace f4m_141c17f40
