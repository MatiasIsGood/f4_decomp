// src/f4staging/f4blk_1400f0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1400f3cb0
namespace f4m_1400f3cb0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct BSHandleRefObject {
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  long uiRefCount;
};

class TESObjectREFR;

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle,
                                                                  NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) {
    Interface::GetSmartPointer(aHandle, *this);
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class BGSKeyword;
class TBO_InstanceData;

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase() throw();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const throw();
};

class TESNPC
{
public:

    char pad000[0x160];
    IKeywordFormBase kKeywords;
};

enum SEX { SEX_MALE = 0, SEX_FEMALE = 1 };

class Actor
{
public:
    SEX GetSex() const throw();
};

extern const TESNPC* FUN_1405b3770(const TESNPC* self) throw();  // TESNPC::GetRootFaceNPC

namespace BSFaceGenUtils
{
    void ApplyGeneticsToActor(const TESNPC& arNPC1, const TESNPC& arNPC2, TESNPC& arFaceNPC, TESNPC* apBaseNPC) throw();
}

class BSFaceGenManager
{
public:
    static bool CheckNPCUsesPreCalcFace(TESNPC* apNPC) throw();
};

extern BGSKeyword* DAT_1459dadd0;
extern TESNPC* DAT_1459dad98;
extern TESNPC* DAT_1459dad60;
extern Actor* DAT_145aa4388;

class BSFaceGenPendingHeadData
{
public:
    virtual ~BSFaceGenPendingHeadData() throw();
protected:
    bool UpdateLoadState() throw();
public:

    char pad008[0x58];
    TESNPC* pNPC;                    // 60
    ObjectRefHandle hRef;            // 68
    char pad06c[0x17];
    bool bCancelled;                 // 83
    bool bFaceChanged;               // 84
    char pad085[0x3];
};

class QueuedHead : public BSFaceGenPendingHeadData
{
public:
    virtual bool TryCompleteTask();

    bool bGeneticsApplied;
    bool bCustomMorphsApplied;
};

// src: PC_PDB_2019 0x1400f3cb0
bool QueuedHead::TryCompleteTask()
{
    ScopedMemoryContext scope(0x4d);
    BSPointerHandleSmartPointer<RefManager> spref(hRef);
    TESNPC* pBaseNPC = pNPC;
    if (spref.m_pObject && pBaseNPC)
    {
        if (!bGeneticsApplied)
        {
            if (pBaseNPC->kKeywords.HasKeyword(DAT_1459dadd0, 0))
            {
                TESNPC* pMale = DAT_1459dad98;
                TESNPC* pFemale = DAT_1459dad60;
                const TESNPC* pFaceNPC = FUN_1405b3770(pBaseNPC);
                if (pMale && pFemale && pFaceNPC)
                {
                    if (DAT_145aa4388->GetSex() == 0)
                        BSFaceGenUtils::ApplyGeneticsToActor(*pFemale, *pMale, const_cast<TESNPC&>(*pFaceNPC), pBaseNPC);
                    else
                        BSFaceGenUtils::ApplyGeneticsToActor(*pMale, *pFemale, const_cast<TESNPC&>(*pFaceNPC), pBaseNPC);
                    bFaceChanged = true;
                }
            }
            bGeneticsApplied = true;
        }
        if (!bCustomMorphsApplied)
        {
            if (!BSFaceGenManager::CheckNPCUsesPreCalcFace(pBaseNPC))
                bFaceChanged = true;
            bCustomMorphsApplied = true;
        }
        return UpdateLoadState();
    }
    return bCancelled || !spref.m_pObject;
}
}   // namespace f4m_1400f3cb0
