// src/f4staging/f4blk_1407e0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x1407ed030
namespace f4m_1407ed030 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern void* DAT_145a57f28;

struct PendingArray {
    __forceinline ~PendingArray() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct CellEntryList {
    void FUN_140034fd0();

    __forceinline ~CellEntryList() {
        FUN_140034fd0();
    }

    uint8_t unk00;
};

struct CellBufferBase {
    void FUN_1407ee020(bool freeMemory);

    __forceinline ~CellBufferBase() {
        FUN_1407ee020(true);
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct CellBuffer : CellBufferBase {
    __forceinline ~CellBuffer() {
        DAT_145a57f28 = 0;
    }

    uint8_t unk18[8];
    CellEntryList entries;
    uint8_t unk21[0x27];
    PendingArray pending;
};

// Destroys the cell buffer in place.
void FUN_1407ed030(CellBuffer* buffer) {
    buffer->~CellBuffer();
}
}   // namespace f4m_1407ed030

// @f4 0x1407ed370
namespace f4m_1407ed370 {
class TESObjectREFR;
template <int I, int J>
class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle>
class BSPointerHandle : public Handle {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};

struct FormMethods {
  const void *m000[58];
  const char *(*GetFormEditorID)(const void *);
};

class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  const char *GetFormEditorID() const {
    return (*reinterpret_cast<const FormMethods *const *>(this))
        ->GetFormEditorID(this);
  }
};
class BGSKeyword : public TESForm {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <class T>
class NiPointer {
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
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <class Handle>
class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry
    DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                  NiPointer<T> &spSmartPointerOut);
};

// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;

template <class Interface> class BSPointerHandleSmartPointer;
template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> >
    : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > aHandle) {
    BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(aHandle, *this);
  }
};

extern int FUN_1400431d0(char *apDest, unsigned __int64 auiSize,
                         const char *apFormat, ...);

class BGSStoryEventMember {
public:
  unsigned eType;
  char pad04[0x14];
  const char *QName() const;
};

struct BGSStoryEventMemberArray {
  BSTArrayHeapAllocator alloc;
  BSTArrayBase base;
  const BGSStoryEventMember &operator[](unsigned i) const {
    return static_cast<const BGSStoryEventMember *>(alloc.data)[i];
  }
  unsigned size() const { return base.size; }
};

struct BGSRegisteredStoryEvent {
  void *pad00;
  BGSStoryEventMemberArray *pMembers;
  char pad10[0x18];
};

class BGSStoryEvent {
public:
  unsigned pad00;
  unsigned uiEventIndex;
  ObjectRefHandle QRef(unsigned auiMemberIndex) const;
  BGSKeyword *QKeyword(unsigned auiMemberIndex) const;
  TESForm *QForm(unsigned auiMemberIndex) const;
  unsigned QValue(unsigned auiMemberIndex) const;
  TESForm *QBaseForm(unsigned auiMemberIndex) const;
};
extern TESForm *FUN_1407ec720(const BGSStoryEvent *self,
                              unsigned auiMemberIndex);

template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};

class BGSStoryEventManager
    : public BSTSingletonImplicit<BGSStoryEventManager> {
public:
  struct RegisteredEventArrayType {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    BGSRegisteredStoryEvent &operator[](unsigned i) {
      return static_cast<BGSRegisteredStoryEvent *>(alloc.data)[i];
    }
  } RegisteredEventArray;
  void BuildDisplayStringsForEvent(char (*const apBuffer)[0x104],
                                   const BGSStoryEvent &arEvent);
};

// src: PC_PDB_2019 0x1407ed370
void BGSStoryEventManager::BuildDisplayStringsForEvent(
    char (*const apBuffer)[0x104], const BGSStoryEvent &arEvent) {
  for (unsigned i = 0; i < 6; ++i)
    apBuffer[i][0] = 0;
  const BGSStoryEventMemberArray &members =
      *QInstance().RegisteredEventArray[arEvent.uiEventIndex].pMembers;
  for (unsigned i = 0; i < members.size(); ++i) {
    const BGSStoryEventMember &member = members[i];
    strcpy_s(apBuffer[i], member.QName());
    strcat_s(apBuffer[i], ": ");
    switch (member.eType) {
    case 0: {
      BSPointerHandleSmartPointer<
          BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >
          spref(arEvent.QRef(i));
      strcat_s(apBuffer[i], spref ? spref->GetFormEditorID() : "nullptr");
      break;
    }
    case 1: {
      BGSKeyword *pKeyword = arEvent.QKeyword(i);
      strcat_s(apBuffer[i], pKeyword ? pKeyword->GetFormEditorID() : "nullptr");
      break;
    }
    case 2: {
      TESForm *pForm = arEvent.QForm(i);
      strcat_s(apBuffer[i], pForm ? pForm->GetFormEditorID() : "nullptr");
      break;
    }
    case 3: {
      char pvalue[16];
      FUN_1400431d0(pvalue, 16, "%u", arEvent.QValue(i));
      strcat_s(apBuffer[i], pvalue);
      break;
    }
    case 4: {
      TESForm *pForm = FUN_1407ec720(&arEvent, i);
      strcat_s(apBuffer[i], pForm ? pForm->GetFormEditorID() : "nullptr");
      break;
    }
    default:
      strcat_s(apBuffer[i], "UNKNOWN");
      break;
    }
  }
}
}   // namespace f4m_1407ed370

// @f4 0x1407edb30
namespace f4m_1407edb30 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A1, class A2>
    uint32_t Add(A1 first, A2 second);
};

// src: PC_PDB_2019
class BGSStoryEvent {
public:
    // src: PC_PDB_2019
    BGSStoryEvent(unsigned int, const void*);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

// src: PC_PDB_2019 0x1407edb30
template <>
template <>
uint32_t BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>::Add<unsigned int, const void*>(unsigned int first, const void* second)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSStoryEvent));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BGSStoryEvent*>(data) + index) BGSStoryEvent(first, second);
    }
    return index;
}
}   // namespace f4m_1407edb30

// @f4 0x1407edef0
namespace f4m_1407edef0 {
extern bool FUN_140044040(void* self, const char* apString, unsigned __int64 auiMaxLen);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct BGSRegisteredStoryEventAddFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template<class Char, int Max> class DynamicMemoryManagementPol {};
template<class Char, int Max, template<class, int> class Policy>
class BSStringT : public Policy<Char, Max> {
public:
    BSStringT(const BSStringT& arOther) {
        pString = 0;
        sLen = 0;
        sMaxLen = 0;
        FUN_140044040(this, arOther.c_str(), 0);
    }

    const Char* c_str() const { return pString ? pString : ""; }

    Char* pString;
    unsigned short sLen, sMaxLen;
};

template<class T, class Allocator> class BSTArray;
class BGSStoryEventMember;
class BGSRegisteredStoryEvent {
public:
    unsigned uiUniqueID;
    BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>* pMemberArray;
    BSStringT<char, -1, DynamicMemoryManagementPol> Name;
    bool bImmediate;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned Add(T&& amValue);
};

template<>
// src: PC_PDB_2019 0x1407edef0
unsigned BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator>::Add(BGSRegisteredStoryEvent&& amValue)
{
    unsigned uiCapacity = capacity;
    BGSRegisteredStoryEventAddFunctor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    unsigned index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), uiCapacity, sizeof(BGSRegisteredStoryEvent));
    functor.vtable = DAT_142c496c8;
    new (&static_cast<BGSRegisteredStoryEvent*>(data)[index]) BGSRegisteredStoryEvent(amValue);
    return index;
}
}   // namespace f4m_1407edef0
