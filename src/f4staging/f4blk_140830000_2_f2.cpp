// src/f4staging/f4blk_140830000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1408329a0
namespace f4m_1408329a0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void IncRef() throw() { _InterlockedIncrement(&refCount); }
  void DecRef() throw() {
    if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
      DeleteThis();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
  BSPointerHandle() throw() { this->value = 0; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  explicit NiPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &h) throw();
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRef();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = ptr;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRef();
      ptr = apObject;
      if (pOld)
        pOld->DecRef();
    }
    return *this;
  }
  operator T *() const throw() { return ptr; }
  T *operator->() const throw() { return ptr; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.value;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.ptr);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned int)spSmartPointerOut.ptr->refCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

template <class T> NiPointer<T>::NiPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &h) throw() : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, *this);
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pPtr;
  ~BSTSmartPointer() throw() {
    T *p = pPtr;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
  const BSTSmartPointer &operator=(T *apRhs) throw() {
    T *old = pPtr;
    if (apRhs != old) {
      if (apRhs)
        _InterlockedIncrement(&apRhs->refCount);
      pPtr = apRhs;
      if (old && _InterlockedDecrement(&old->refCount) == 0)
        delete old;
    }
    return *this;
  }
};

class TESForm {
public:
  virtual ~TESForm() throw();
  char formData[0x18];
};

template <class CharT, int N, class Pol> class BSStringT {
public:
  CharT *pString;
  unsigned short sLen;
  unsigned short sMaxLen;
  const CharT *c_str() const throw() { return pString ? pString : ""; }
  bool Set(const CharT *apString, unsigned __int64 auiMaxLen) throw();
};
class DynamicMemoryManagementPol;
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

template <class CharT, int N, class Pol>
unsigned __int64 BSStrrchr(const BSStringT<CharT, N, Pol> &arString, CharT acCharToFind) throw();

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  bool GetActivateText(BSString &arstrResultString) throw();
};

class ViewCasterBase {
public:
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QActivatePickRef() const throw();
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  volatile long refCount;
};

class BGSObjectInstance {
public:
  TESForm *object;
  BSTSmartPointer<TBO_InstanceData> spInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
};

class Actor;
class BGSEntryPoint {
public:
  enum ENTRY_POINT { ACTIVATE = 0x51 };
  static bool HandleEntryPoint(ENTRY_POINT aEntryPoint, Actor *apPerkOwner, ...) throw();
};

class BGSLocalizedString {
public:
  void *data;
  const char *QString() const throw();
};

class BGSEntryPointFunctionData {
public:
  virtual ~BGSEntryPointFunctionData() throw();
  char pad[0x10];
};
class BGSEntryPointFunctionDataActivateChoice : public BGSEntryPointFunctionData {
public:
  BGSLocalizedString ButtonLabel;
};

template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned int uiCapacityFlags;
  union {
    T *pHeap;
    T local[N];
  };
  unsigned int uiSize;
  unsigned int size() const throw() { return uiSize; }
  T &operator[](unsigned int i) throw() {
    return ((uiCapacityFlags & 0x80000000) ? local : pHeap)[i];
  }
};

extern ViewCasterBase *DAT_1458e2b30;
extern Actor *DAT_145aa4388;

class IMultiActivateUser;
class MultiActivateManager {
public:
  enum BUTTON_INDEX {};
  struct ButtonInfo {
    BSString strText;
    BSTSmartPointer<IMultiActivateUser> spUser;
  };
};

class IMultiActivateUser {
public:
  virtual ~IMultiActivateUser() throw();
  volatile long refCount;
  virtual void PopulateData(MultiActivateManager::BUTTON_INDEX aIndex, MultiActivateManager::ButtonInfo &aData) = 0;
};

class ActivateChoiceListener : public IMultiActivateUser {
public:
  BSTSmallArray<BGSEntryPointFunctionDataActivateChoice *, 4> ActivateChoiceListA;
  float SkipDefaultChoice;
  virtual void PopulateData(MultiActivateManager::BUTTON_INDEX aIndex, MultiActivateManager::ButtonInfo &aData);
};

// src: PC_PDB_2019 0x1408329a0
void ActivateChoiceListener::PopulateData(MultiActivateManager::BUTTON_INDEX aIndex, MultiActivateManager::ButtonInfo &aData) {
  NiPointer<TESObjectREFR> sppickRef(DAT_1458e2b30->QActivatePickRef());
  if (sppickRef) {
    if (ActivateChoiceListA.size() != 0) {
      BGSObjectInstance pickRefInstance(sppickRef, 0);
      unsigned int uiIndex = SkipDefaultChoice == 0.0f ? aIndex - 1 : aIndex;
      if (aIndex == 0 && SkipDefaultChoice == 0.0f) {
        sppickRef->GetActivateText(aData.strText);
        unsigned __int64 uiPos = BSStrrchr(aData.strText, '\n');
        if (uiPos != (unsigned __int64)-1)
          aData.strText.Set(aData.strText.c_str() + 1 + uiPos, 0);
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ACTIVATE, DAT_145aa4388, &pickRefInstance, &aData.strText);
        aData.spUser = this;
      } else if (uiIndex < ActivateChoiceListA.size()) {
        aData.strText.Set(ActivateChoiceListA[uiIndex]->ButtonLabel.QString(), 0);
        aData.spUser = this;
      }
    }
  }
}
}   // namespace f4m_1408329a0

// @f4 0x140832b40
namespace f4m_140832b40 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void IncRef() throw() { _InterlockedIncrement(&refCount); }
  void DecRef() throw() {
    if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
      DeleteThis();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
  BSPointerHandle() throw() { this->value = 0; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  NiPointer(T *p) throw() : ptr(p) {
    if (ptr)
      ptr->IncRef();
  }
  explicit NiPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &h) throw();
  NiPointer(const NiPointer &other) throw() : ptr(other.ptr) {
    T *object = other.ptr;
    if (object)
      object->IncRef();
    ptr = object;
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (value != old) {
      if (value)
        value->IncRef();
      ptr = value;
      if (old)
        old->DecRef();
    }
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRef();
  }
  operator T *() const throw() { return ptr; }
  T *operator->() const throw() { return ptr; }
};

class ExtraDataList;
class TESBoundObject;
class MagicItem;
class BGSPerk {
public:
  char pad[0x14];
  unsigned int formID;
};

class TESForm {
public:
  virtual ~TESForm() throw();
  char formData[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0x100 - 0x30];
  ExtraDataList *extraList;
  bool ActivateRef(TESObjectREFR *apActionRef, TESBoundObject *apObjecttoGet, int aiCount,
                   bool abDefaultProcessingOnly, bool abFromScript, bool abLooping) throw();
  void QuickRelease(MagicItem *apSpell, TESObjectREFR *apTarget, TESBoundObject *apSource) throw();
};

namespace TESObjectREFR_Events {
void SendPerkEntryRun(unsigned int auiPerkFormID, unsigned short ausPerkEntryID,
                      const NiPointer<TESObjectREFR> &apTargetRef,
                      const NiPointer<TESObjectREFR> &apPerkOwner) throw();
}

class ViewCasterBase {
public:
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QActivatePickRef() const throw();
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > H;
  static bool GetSmartPointer(const H &h, NiPointer<T> &out) {
    if (h.value) {
      unsigned index = h.value & 0x1fffff;
      unsigned age = h.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index)
        out.Set(0);
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
extern short FUN_14008b350(const ExtraDataList *self) throw();
class BGSEntryPointFunctionData;
extern unsigned short FUN_1405620e0(const BGSEntryPointFunctionData *self) throw();
extern BGSPerk *FUN_140562100(const BGSEntryPointFunctionData *self) throw();

extern ViewCasterBase *DAT_1458e2b30;
extern TESObjectREFR *DAT_145aa4388;

class BGSEntryPointFunctionData {
public:
  virtual ~BGSEntryPointFunctionData() throw();
  char pad[0x18];
};
class BGSEntryPointFunctionDataActivateChoice : public BGSEntryPointFunctionData {
public:
  MagicItem *pSpell;
};

template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned int uiCapacityFlags;
  union {
    T *pHeap;
    T local[N];
  };
  unsigned int uiSize;
  unsigned int size() const throw() { return uiSize; }
  T &operator[](unsigned int i) throw() {
    return ((uiCapacityFlags & 0x80000000) ? local : pHeap)[i];
  }
};

class MultiActivateManager {
public:
  enum BUTTON_INDEX {};
};

class IMultiActivateUser {
public:
  virtual ~IMultiActivateUser() throw();
  void *pad;
};

class ActivateChoiceListener : public IMultiActivateUser {
public:
  BSTSmallArray<BGSEntryPointFunctionDataActivateChoice *, 4> ActivateChoiceListA;
  float SkipDefaultChoice;
  virtual void OnButtonRelease(MultiActivateManager::BUTTON_INDEX aIndex);
};

template <class T> NiPointer<T>::NiPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &h) throw() : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, *this);
}

// src: PC_PDB_2019 0x140832b40
void ActivateChoiceListener::OnButtonRelease(MultiActivateManager::BUTTON_INDEX aIndex) {
  NiPointer<TESObjectREFR> sppickRef(DAT_1458e2b30->QActivatePickRef());
  if (sppickRef) {
    unsigned int uiIndex = SkipDefaultChoice == 0.0f ? aIndex - 1 : aIndex;
    if (aIndex == 0 && SkipDefaultChoice == 0.0f) {
      TESObjectREFR *pPlayer = DAT_145aa4388;
      sppickRef->ActivateRef(pPlayer, 0, FUN_14008b350(sppickRef->extraList), false, false, false);
    } else if (uiIndex < ActivateChoiceListA.size()) {
      BGSEntryPointFunctionDataActivateChoice *pChoice = ActivateChoiceListA[uiIndex];
      unsigned short usEntryID = FUN_1405620e0(pChoice);
      BGSPerk *pPerk = FUN_140562100(pChoice);
      if (usEntryID != 0xffff && pPerk)
        TESObjectREFR_Events::SendPerkEntryRun(pPerk->formID, usEntryID, NiPointer<TESObjectREFR>(sppickRef),
                                               NiPointer<TESObjectREFR>(DAT_145aa4388));
      if (pChoice->pSpell)
        DAT_145aa4388->QuickRelease(pChoice->pSpell, sppickRef, 0);
    }
  }
}
}   // namespace f4m_140832b40
