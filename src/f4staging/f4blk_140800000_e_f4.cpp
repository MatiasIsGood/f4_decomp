// src/f4staging/f4blk_140800000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14080e450
namespace f4m_14080e450 {
class BSFixedString {
public:
  unsigned int QLength() const throw();
  const char *pString;
};

class NiMatrix3 {
public:
  float entry[3][4];
};
class NiQuaternion {
public:
  float w, x, y, z;
  void ToRotation(NiMatrix3 &rot) const throw();
};
class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
  void MakeIdentity() throw();
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  volatile long uiRefCount;
};
class BSTEventSinkBase {
public:
  virtual ~BSTEventSinkBase();
  void *sinkData[2];
};

class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  volatile long refCount;
};
template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer() throw() : ptr(0) {}
  ~BSTSmartPointer() throw() {
    T *object = ptr;
    if (object) {
      if (_InterlockedDecrement(&object->refCount) == 0)
        delete object;
    }
  }
  operator T *() const throw() { return ptr; }
  T *ptr;
};

class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual void Unk1();
  virtual void Unk2();
  virtual void Unk3();
  virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager> &arspGraphManager) const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSinkBase, public IAnimationGraphManagerHolder {};
class Actor : public TESObjectREFR {};

template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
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
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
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
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
class BSScrapArrayAllocator {
public:
  void *heap;
  void *data;
  unsigned int capacity;
  BSScrapArrayAllocator() throw() : heap(0), data(0), capacity(0) {}
  void Deallocate() throw();
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() { FUN_141b10d00(this); }
  ~BSScrapArray() throw() {
    T *items = static_cast<T *>(data);
    if (items) {
      unsigned int count = size;
      if (count != 0) {
        unsigned long long n = count;
        do {
          items->~T();
          ++items;
          --n;
        } while (n != 0);
      }
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  T &operator[](unsigned int i) throw() { return static_cast<T *>(data)[i]; }
};

namespace AnimationSystemUtils {
struct UtilsClipData {
  ~UtilsClipData() throw();
  char clipData[0x18];
  float fLocalTime;
  char pad1c[4];
};
template <class F> struct VisithkbGraphFunctor {
  F &functor;
};
bool SumAnimationDataToTime(const BSScrapArray<UtilsClipData> &arClipData, float afTime, NiPoint3 &arTranslate,
                            NiQuaternion &arRotation) throw();
} // namespace AnimationSystemUtils

namespace {
struct GetAnimTimeFunctor {
  const BSFixedString &animName;
  BSScrapArray<AnimationSystemUtils::UtilsClipData> &clipData;
};
} // namespace

extern void FUN_140816250(const BSAnimationGraphManager *self,
                          const AnimationSystemUtils::VisithkbGraphFunctor<GetAnimTimeFunctor> &arFunctorC) throw();

struct CharacterData {
  char pad[0x108];
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
  char pad10c[0x128 - 0x10c];
  BSFixedString strAnimName;
};

class BGSSynchronizedAnimationInstance {
public:
  bool GetAnimTransformForCharacter(CharacterData *apCharData, NiTransform &arAnimTransform, float &afAnimTime) const;
};

// src: PC_PDB_2019 0x14080e450
bool BGSSynchronizedAnimationInstance::GetAnimTransformForCharacter(CharacterData *apCharData,
                                                                     NiTransform &arAnimTransform,
                                                                     float &afAnimTime) const {
  bool bresult = false;
  NiPointer<TESObjectREFR> spref;
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(apCharData->hRef, spref);
  if (spref) {
    Actor *pactor = spref->cFormType == 0x41 ? static_cast<Actor *>(spref.m_pObject) : 0;
    if (pactor) {
      BSScrapArray<AnimationSystemUtils::UtilsClipData> allClipData;
      BSTSmartPointer<BSAnimationGraphManager> spgraphManager;
      pactor->GetAnimationGraphManagerImpl(spgraphManager);
      if (spgraphManager) {
        GetAnimTimeFunctor getTimeFunc = {apCharData->strAnimName, allClipData};
        AnimationSystemUtils::VisithkbGraphFunctor<GetAnimTimeFunctor> myhkbVisitor = {getTimeFunc};
        FUN_140816250(spgraphManager, myhkbVisitor);
        if (allClipData.size == 1 && apCharData->strAnimName.QLength()) {
          NiQuaternion animTotalRotationQ;
          AnimationSystemUtils::SumAnimationDataToTime(allClipData, allClipData[0].fLocalTime,
                                                       arAnimTransform.m_Translate, animTotalRotationQ);
          animTotalRotationQ.ToRotation(arAnimTransform.m_Rotate);
          arAnimTransform.m_fScale = 1.0f;
          afAnimTime = allClipData[0].fLocalTime;
          bresult = true;
        } else {
          arAnimTransform.MakeIdentity();
        }
      }
    }
  }
  return bresult;
}
}   // namespace f4m_14080e450

// @f4 0x14080e620
namespace f4m_14080e620 {
// src: PC_PDB_2019 0x14080e620

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arString);
    const char* QString() const;
    unsigned int QLength() const;
    void* pData;
};

struct ClipGen {
    char pad00[0x28];
    BSFixedString kAnimName;
};

class NiPoint4 {
public:
    float x, y, z, w;
    NiPoint4& operator=(const NiPoint4& o) { float fW = o.w; float fZ = o.z; float fY = o.y; float fX = o.x; x = fX; y = fY; z = fZ; w = fW; return *this; }
};

class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform {
public:
    NiTransform operator*(const NiTransform& arXform) const;
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    unsigned int uiRefCount;
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESFormBase {
public:
    virtual ~TESFormBase();
    char pad08[0x18];
};

class TESObjectREFR : public TESFormBase, public BSHandleRefObject {
public:
    void GetTransform(NiTransform& arTransform) const;
};

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

template <int A, int B> class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {
};

class HandleManager;

template <class T, class M> class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

template <unsigned int N> class BSStaticStringT {
public:
    BSStaticStringT() : pString(0), sLen(0), sMaxLen(0) {}
    const char* c_str() const { return pString ? pString : ""; }
    char cBuffer[N];
    const char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};


namespace FilePathUtilities {
    bool SplitPath(const char* apPath, BSStaticStringT<260>& arPath, BSStaticStringT<260>& arFilename);
}

namespace AnimationSystemUtils {
    struct UtilsClipData {
        UtilsClipData();
        ~UtilsClipData();
        void* p0;
        ClipGen* pClip;
        void* p10;
        void* p18;
    };
    bool GetClipInfoFromEvent(const TESObjectREFR& arRef, const BSFixedString& arEvent, UtilsClipData& arData);
}

struct __declspec(align(16)) CharacterData {
    char pad00[0x80];
    NiTransform kWorldTransform;     // 0x80
    NiTransform kOffset;             // 0xc0
    BSFixedString kEvent;            // 0x100
    BSPointerHandle<TESObjectREFR> kHandle;  // 0x108
    char pad10c[0x128 - 0x10c];
    BSFixedString kClipName;         // 0x128
    char pad130[0x150 - 0x130];
};

template <class T> class BSTArray {
public:
    T* begin() { if (!uiSize) return 0; return pData; }
    T* end() { if (!uiSize) return 0; return pData + uiSize; }
    T* pData;
    unsigned int uiCapacity;
    unsigned int pad14;
    unsigned int uiSize;
};

class BGSSynchronizedAnimationInstance {
public:
    void UpdateCurrentWorldSpacePosition();
    void* vtbl;
    unsigned int uiRefCount;
    BSTArray<CharacterData> CurSceneCharactersA;
};

void BGSSynchronizedAnimationInstance::UpdateCurrentWorldSpacePosition()
{
    for (CharacterData* p = CurSceneCharactersA.begin(), *e = CurSceneCharactersA.end(); p != e; ++p) {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(p->kHandle, spref);
        if (spref) {
            if (p->kClipName.QLength() == 0) {
                AnimationSystemUtils::UtilsClipData clipData;
                if (AnimationSystemUtils::GetClipInfoFromEvent(*spref, p->kEvent, clipData)) {
                    BSStaticStringT<260> path;
                    BSStaticStringT<260> filename;
                    FilePathUtilities::SplitPath(clipData.pClip->kAnimName.QString(), path, filename);
                    p->kClipName = BSFixedString(filename.c_str());
                }
            }
            spref->GetTransform(p->kWorldTransform);
            p->kWorldTransform = p->kWorldTransform * p->kOffset;
        }
    }
}
}   // namespace f4m_14080e620
