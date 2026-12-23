// src/f4staging/f4blk_141260000_4_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>

// @f4 0x141264300
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141264300 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class AIProcess;
class Actor;
class BGSInventoryItem;
class InventoryUserUIInterfaceEntry;
class PlayerCharacter;
class BGSInventoryInterface;
class BGSKeyword;
class BGSListForm;
class BGSSoundDescriptorForm;
class BSFixedString;
class TBO_InstanceData;
class TESObjectREFR;
class TESQuest;
class UIMessageQueue;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

class ExtraDataList {
public:
  volatile long uiRefCount;
};
extern void FUN_140080790(ExtraDataList *);
extern bool FUN_14008b240(const ExtraDataList *);
extern void *FUN_1400436a0(const ExtraDataList *, unsigned char);

template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer() : pPtr(0) {}
  BSTSmartPointer(const BSTSmartPointer &arOther) : pPtr(arOther.pPtr) {
    if (pPtr)
      _InterlockedIncrement(&pPtr->uiRefCount);
  }
  ~BSTSmartPointer() { Release(pPtr); }
  // __forceinline: the listing has this assignment expanded in place; with plain inline this compiler keeps a call
  // here (the function is past its inlining budget).
  __forceinline BSTSmartPointer &operator=(const BSTSmartPointer &arOther) {
    T *pnew = arOther.pPtr;
    if (pPtr != pnew) {
      if (pnew)
        _InterlockedIncrement(&pnew->uiRefCount);
      T *pold = pPtr;
      pPtr = pnew;
      Release(pold);
    }
    return *this;
  }
  T *operator->() const { return pPtr; }
  static void Release(T *apObject) {
    if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0) {
      FUN_140080790(apObject);
      MemoryManager::Instance().Deallocate(apObject, false);
    }
  }
  T *pPtr;
};

class TESForm {
public:
  virtual ~TESForm();
  virtual void unresolved_vfunc_1(); virtual void unresolved_vfunc_2(); virtual void unresolved_vfunc_3(); virtual void unresolved_vfunc_4(); virtual void unresolved_vfunc_5(); virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7(); virtual void unresolved_vfunc_8(); virtual void unresolved_vfunc_9(); virtual void unresolved_vfunc_10(); virtual void unresolved_vfunc_11(); virtual void unresolved_vfunc_12();
  virtual void unresolved_vfunc_13(); virtual void unresolved_vfunc_14(); virtual void unresolved_vfunc_15(); virtual void unresolved_vfunc_16(); virtual void unresolved_vfunc_17(); virtual void unresolved_vfunc_18();
  virtual void unresolved_vfunc_19(); virtual void unresolved_vfunc_20(); virtual void unresolved_vfunc_21(); virtual void unresolved_vfunc_22(); virtual void unresolved_vfunc_23(); virtual void unresolved_vfunc_24();
  virtual void unresolved_vfunc_25(); virtual void unresolved_vfunc_26(); virtual void unresolved_vfunc_27(); virtual void unresolved_vfunc_28(); virtual void unresolved_vfunc_29(); virtual void unresolved_vfunc_30();
  virtual void unresolved_vfunc_31(); virtual void unresolved_vfunc_32(); virtual void unresolved_vfunc_33(); virtual void unresolved_vfunc_34(); virtual void unresolved_vfunc_35(); virtual void unresolved_vfunc_36();
  virtual void unresolved_vfunc_37(); virtual void unresolved_vfunc_38(); virtual void unresolved_vfunc_39(); virtual void unresolved_vfunc_40(); virtual void unresolved_vfunc_41(); virtual void unresolved_vfunc_42();
  virtual void unresolved_vfunc_43(); virtual void unresolved_vfunc_44(); virtual void unresolved_vfunc_45(); virtual void unresolved_vfunc_46(); virtual void unresolved_vfunc_47(); virtual void unresolved_vfunc_48();
  virtual void unresolved_vfunc_49(); virtual void unresolved_vfunc_50(); virtual void unresolved_vfunc_51(); virtual void unresolved_vfunc_52(); virtual void unresolved_vfunc_53(); virtual void unresolved_vfunc_54();
  virtual void unresolved_vfunc_55(); virtual void unresolved_vfunc_56(); virtual void unresolved_vfunc_57(); virtual void unresolved_vfunc_58(); virtual void unresolved_vfunc_59(); virtual void unresolved_vfunc_60();
  virtual void unresolved_vfunc_61(); virtual void unresolved_vfunc_62(); virtual void unresolved_vfunc_63(); virtual void unresolved_vfunc_64(); virtual void unresolved_vfunc_65(); virtual void unresolved_vfunc_66();
  virtual void unresolved_vfunc_67(); virtual void unresolved_vfunc_68(); virtual void unresolved_vfunc_69(); virtual void unresolved_vfunc_70(); virtual void unresolved_vfunc_71(); virtual void unresolved_vfunc_72();
  virtual void unresolved_vfunc_73();
  bool IsDisabled() const { return (uiFormFlags >> 11) & 1; }
  bool IsDeleted() const { return (uiFormFlags >> 5) & 1; }
  void *pSourceFiles;
  unsigned int uiFormFlags;
  unsigned int iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
  unsigned char pad1b[5];
};
class TESBoundObject : public TESForm {
public:
  virtual void unresolved_vfunc_74(); virtual void unresolved_vfunc_75(); virtual void unresolved_vfunc_76(); virtual void unresolved_vfunc_77(); virtual void unresolved_vfunc_78(); virtual void unresolved_vfunc_79();
  virtual void unresolved_vfunc_80(); virtual void unresolved_vfunc_81(); virtual void unresolved_vfunc_82(); virtual void unresolved_vfunc_83(); virtual void unresolved_vfunc_84(); virtual void unresolved_vfunc_85();
  virtual void unresolved_vfunc_86(); virtual void unresolved_vfunc_87(); virtual void unresolved_vfunc_88(); virtual void unresolved_vfunc_89(); virtual void unresolved_vfunc_90(); virtual void unresolved_vfunc_91();
  virtual void unresolved_vfunc_92(); virtual void unresolved_vfunc_93(); virtual void unresolved_vfunc_94(); virtual void unresolved_vfunc_95(); virtual void unresolved_vfunc_96(); virtual void unresolved_vfunc_97();
  virtual void HandleRemoveItemFromContainer(TESObjectREFR *apContainer);
};
class TESObjectCONT : public TESBoundObject {
public:
  char pad20[0x168 - 0x20];
  BGSListForm *pContentFilter;
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(const BGSKeyword *apKeyword, const TBO_InstanceData *apData) const;
};
struct TESObjectREFRSink0 {
  virtual ~TESObjectREFRSink0();
};
struct TESObjectREFRSink1 {
  virtual ~TESObjectREFRSink1();
};
struct TESObjectREFRSink2 {
  virtual ~TESObjectREFRSink2();
};
struct TESObjectREFRAnimHolder {
  virtual ~TESObjectREFRAnimHolder();
};
class BSTSmallArrayHeapAllocatorCore {
public:
  void Deallocate();
  unsigned uiCapacity : 31;
  unsigned bLocal : 1;
};
template <class T, unsigned N> class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
  BSTSmallArrayHeapAllocator() {
    uiCapacity = 0;
    bLocal = 1;
  }
  const T *GetBuffer() const { return bLocal ? aLocal : pHeap; }
  union {
    T *pHeap;
    T aLocal[N];
  };
};
template <class T, unsigned N> class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>, public BSTArrayBase {
public:
  ~BSTSmallArray() {
    if (this->bLocal || this->pHeap) {
      this->Deallocate();
      size = 0;
    }
  }
  const T &operator[](unsigned auiIndex) const { return this->GetBuffer()[auiIndex]; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject, public TESObjectREFRSink0, public TESObjectREFRSink1, public TESObjectREFRSink2, public TESObjectREFRAnimHolder, public IKeywordFormBase {
public:
  struct RemoveItemData {
    RemoveItemData(TESBoundObject *apObject, int aiNumber)
        : pObject(apObject), iNumber(aiNumber), eReason(0), pDropLoc(0), pRotate(0) {}
    BSTSmallArray<unsigned int, 4> StackDataA;
    TESBoundObject *pObject;
    int iNumber;
    int eReason;
    TESObjectREFR *pOtherContainer;
    const NiPoint3 *pDropLoc;
    const NiPoint3 *pRotate;
  };
  virtual void unresolved_vfunc_74(); virtual void unresolved_vfunc_75(); virtual void unresolved_vfunc_76(); virtual void unresolved_vfunc_77(); virtual void unresolved_vfunc_78(); virtual void unresolved_vfunc_79();
  virtual void unresolved_vfunc_80(); virtual void unresolved_vfunc_81(); virtual void unresolved_vfunc_82(); virtual void unresolved_vfunc_83(); virtual void unresolved_vfunc_84(); virtual void unresolved_vfunc_85();
  virtual void unresolved_vfunc_86(); virtual void unresolved_vfunc_87(); virtual void unresolved_vfunc_88(); virtual void unresolved_vfunc_89(); virtual void unresolved_vfunc_90(); virtual void unresolved_vfunc_91();
  virtual void unresolved_vfunc_92(); virtual void unresolved_vfunc_93(); virtual void unresolved_vfunc_94(); virtual void unresolved_vfunc_95(); virtual void unresolved_vfunc_96(); virtual void unresolved_vfunc_97();
  virtual void unresolved_vfunc_98(); virtual void unresolved_vfunc_99(); virtual void unresolved_vfunc_100(); virtual void unresolved_vfunc_101(); virtual void unresolved_vfunc_102(); virtual void unresolved_vfunc_103();
  virtual void unresolved_vfunc_104(); virtual void unresolved_vfunc_105(); virtual void unresolved_vfunc_106(); virtual void unresolved_vfunc_107(); virtual void unresolved_vfunc_108();
  virtual ObjectRefHandle RemoveItem(RemoveItemData &arData);
  virtual void unresolved_vfunc_110(); virtual void unresolved_vfunc_111(); virtual void unresolved_vfunc_112(); virtual void unresolved_vfunc_113(); virtual void unresolved_vfunc_114(); virtual void unresolved_vfunc_115();
  virtual void unresolved_vfunc_116(); virtual void unresolved_vfunc_117(); virtual void unresolved_vfunc_118();
  virtual void Set3DUpdateFlag(int aeFlag);
  ObjectRefHandle FUN_140411410();
  char pad58[0xe0 - 0x58];
  TESBoundObject *pObjectReference;
  char pade8[0x100 - 0xe8];
  ExtraDataList *pExtraList;
  char pad108[8];
};
class Actor : public TESObjectREFR {
public:
  virtual void unresolved_vfunc_120(); virtual void unresolved_vfunc_121(); virtual void unresolved_vfunc_122(); virtual void unresolved_vfunc_123(); virtual void unresolved_vfunc_124(); virtual void unresolved_vfunc_125();
  virtual void unresolved_vfunc_126(); virtual void unresolved_vfunc_127(); virtual void unresolved_vfunc_128(); virtual void unresolved_vfunc_129(); virtual void unresolved_vfunc_130(); virtual void unresolved_vfunc_131();
  virtual void unresolved_vfunc_132(); virtual void unresolved_vfunc_133(); virtual void unresolved_vfunc_134(); virtual void unresolved_vfunc_135(); virtual void unresolved_vfunc_136(); virtual void unresolved_vfunc_137();
  virtual void unresolved_vfunc_138(); virtual void unresolved_vfunc_139(); virtual void unresolved_vfunc_140(); virtual void unresolved_vfunc_141(); virtual void unresolved_vfunc_142(); virtual void unresolved_vfunc_143();
  virtual void unresolved_vfunc_144(); virtual void unresolved_vfunc_145(); virtual void unresolved_vfunc_146(); virtual void unresolved_vfunc_147(); virtual void unresolved_vfunc_148(); virtual void unresolved_vfunc_149();
  virtual void unresolved_vfunc_150(); virtual void unresolved_vfunc_151(); virtual void unresolved_vfunc_152(); virtual void unresolved_vfunc_153(); virtual void unresolved_vfunc_154(); virtual void unresolved_vfunc_155();
  virtual void unresolved_vfunc_156(); virtual void unresolved_vfunc_157(); virtual void unresolved_vfunc_158(); virtual void unresolved_vfunc_159(); virtual void unresolved_vfunc_160(); virtual void unresolved_vfunc_161();
  virtual void unresolved_vfunc_162(); virtual void unresolved_vfunc_163(); virtual void unresolved_vfunc_164(); virtual void unresolved_vfunc_165(); virtual void unresolved_vfunc_166(); virtual void unresolved_vfunc_167();
  virtual void unresolved_vfunc_168(); virtual void unresolved_vfunc_169(); virtual void unresolved_vfunc_170(); virtual void unresolved_vfunc_171(); virtual void unresolved_vfunc_172(); virtual void unresolved_vfunc_173();
  virtual void unresolved_vfunc_174(); virtual void unresolved_vfunc_175(); virtual void unresolved_vfunc_176(); virtual void unresolved_vfunc_177(); virtual void unresolved_vfunc_178(); virtual void unresolved_vfunc_179();
  virtual void unresolved_vfunc_180(); virtual void unresolved_vfunc_181(); virtual void unresolved_vfunc_182(); virtual void unresolved_vfunc_183(); virtual void unresolved_vfunc_184(); virtual void unresolved_vfunc_185();
  virtual void unresolved_vfunc_186(); virtual void unresolved_vfunc_187(); virtual void unresolved_vfunc_188(); virtual void unresolved_vfunc_189(); virtual void unresolved_vfunc_190(); virtual void unresolved_vfunc_191();
  virtual bool IsDead(bool abNotEssential) const;
  char pad110[0x300 - 0x110];
  AIProcess *pCurrentProcess;
  char pad308[0x440 - 0x308];
  unsigned int uiMoreFlags;
};
class PlayerCharacter : public Actor {
public:
  virtual void unresolved_vfunc_193(); virtual void unresolved_vfunc_194(); virtual void unresolved_vfunc_195(); virtual void unresolved_vfunc_196(); virtual void unresolved_vfunc_197();
  virtual void PlayPickUpSound(TESBoundObject *apObject, bool abPickUp, bool abUse);
  virtual void unresolved_vfunc_199(); virtual void unresolved_vfunc_200(); virtual void unresolved_vfunc_201(); virtual void unresolved_vfunc_202(); virtual void unresolved_vfunc_203(); virtual void unresolved_vfunc_204();
  virtual void unresolved_vfunc_205(); virtual void unresolved_vfunc_206(); virtual void unresolved_vfunc_207(); virtual void unresolved_vfunc_208(); virtual void unresolved_vfunc_209(); virtual void unresolved_vfunc_210();
  virtual void unresolved_vfunc_211(); virtual void unresolved_vfunc_212(); virtual void unresolved_vfunc_213(); virtual void unresolved_vfunc_214(); virtual void unresolved_vfunc_215(); virtual void unresolved_vfunc_216();
  virtual void unresolved_vfunc_217(); virtual void unresolved_vfunc_218(); virtual void unresolved_vfunc_219(); virtual void unresolved_vfunc_220(); virtual void unresolved_vfunc_221(); virtual void unresolved_vfunc_222();
  virtual void unresolved_vfunc_223(); virtual void unresolved_vfunc_224(); virtual void unresolved_vfunc_225(); virtual void unresolved_vfunc_226(); virtual void unresolved_vfunc_227(); virtual void unresolved_vfunc_228();
  virtual void unresolved_vfunc_229(); virtual void unresolved_vfunc_230(); virtual void unresolved_vfunc_231(); virtual void unresolved_vfunc_232(); virtual void unresolved_vfunc_233(); virtual void unresolved_vfunc_234();
  virtual void unresolved_vfunc_235();
  virtual void PickUpObject(TESObjectREFR *apObject, int aiCount, bool abPlaySound);
};

class BGSBaseAlias {
public:
  bool IsQuestObject() const { return (uiFlags >> 2) & 1; }
  char pad00[0x1c];
  unsigned int uiFlags;
};
struct BGSRefAliasInstanceData {
  TESQuest *pQuest;
  BGSBaseAlias *pAlias;
  void *pInstancedPackages;
};

// The kit array is an empty shell; this adds the engine's inline members on top of it (same layout).
template <class T, class ALLOC> class BSTArrayT : public ALLOC, public BSTArrayBase {
public:
  class iterator {
  public:
    iterator(T *apItem) : pItem(apItem) {}
    T &operator*() const { return *pItem; }
    iterator &operator++() {
      ++pItem;
      return *this;
    }
    bool operator!=(const iterator &arOther) const { return pItem != arOther.pItem; }
    bool operator!=(const T *apOther) const { return pItem != apOther; }
    T *pItem;
  };
  T *GetData() const { return static_cast<T *>(this->data); }
  iterator begin() { return iterator(!size ? 0 : GetData()); }
  // The end is a plain pointer: the listing computes it into a register with an early-out on an empty array and
  // keeps only the begin iterator in the frame.
  T *end() {
    if (!size)
      return 0;
    return GetData() + size;
  }
  ~BSTArrayT() {
    if (this->data) {
      this->Deallocate();
      size = 0;
    }
  }
  void Add(const T &arItem) {
    uint32_t uiIndex;
    {
      BSTArrayAllocatorFunctor<ALLOC> functor(this);
      uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
    }
    if (uiIndex != 0xffffffff)
      new (GetData() + uiIndex) T(arItem);
  }
  unsigned int Find(const T &arItem) const {
    unsigned int uiIndex = 0xffffffff;
    const T *pdata = GetData();
    for (uint32_t i = 0; i < size && uiIndex == 0xffffffff; ++i) {
      if (pdata[i] == arItem)
        uiIndex = i;
    }
    return uiIndex;
  }
};
class ExtraAliasInstanceArray {
public:
  char extraData[0x18];
  BSTArrayT<BGSRefAliasInstanceData, BSTArrayHeapAllocator> aAliases;
};

class BGSInventoryItem {
public:
  class Stack {
  public:
    virtual ~Stack();
    volatile long uiRefCount;
    Stack *spNextStack;
    BSTSmartPointer<ExtraDataList> spExtra;
  };
  TESBoundObject *pObject;
};
class InventoryUserUIInterfaceEntry {
public:
  unsigned int InvHandle;
  BSTSmallArray<unsigned short, 4> StackIndices;
};

extern const BGSInventoryItem *FUN_1401a3650(const BGSInventoryInterface *, const unsigned int &);
extern TESForm *FUN_1401a38c0(const BGSInventoryInterface *, const unsigned int &);
extern unsigned int FUN_1401a38f0(const BGSInventoryInterface *, const unsigned int &, unsigned int, TESObjectREFR *,
                                  int, bool);
// The second parameter is the smart pointer the game fills; this file's NiPointer holds exactly one object pointer
// at offset 0, so it is spelled as a reference to that pointer (the listing passes the address of the pointer slot).
extern bool FUN_14000ac90(const ObjectRefHandle &, TESObjectREFR *&);
inline TESObjectREFR *ResolveRef(const ObjectRefHandle &ahRef) {
  TESObjectREFR *pref = 0;
  FUN_14000ac90(ahRef, pref);
  return pref;
}
extern TBO_InstanceData *FUN_1401a61f0(const BGSInventoryItem *, unsigned int);
extern bool FUN_1401a6c20(const BGSInventoryItem *, unsigned int);
extern const BGSInventoryItem::Stack *FUN_1401a7c70(const BGSInventoryItem *, unsigned int);
extern bool FUN_1401a6390(const BGSInventoryItem *, unsigned int);
extern void FUN_1401a6e90(BGSInventoryItem *, bool);
extern void FUN_140ae1e90(const char *, const char *, bool, bool);
extern BGSKeyword *FUN_1401e29d0();
extern TESBoundObject *FUN_1401e2cd0();
extern bool FUN_140aecbb0(const InventoryUserUIInterfaceEntry *);
extern BGSSoundDescriptorForm *FUN_140147050(TESForm *, bool);
extern void FUN_1412be3f0(const BGSSoundDescriptorForm *, bool);
extern TESForm *FUN_14047ed20(const TESObjectREFR *);
extern bool FUN_140eb4d40(PlayerCharacter *, TESObjectREFR *, const InventoryUserUIInterfaceEntry &,
                          const BGSInventoryItem &, int, bool);
extern void FUN_140e9f220(PlayerCharacter *, TESBoundObject *, TESForm *, TESObjectREFR *, int);
extern void FUN_1409ce4e0(Actor &, bool);
extern void FUN_140db5cc0(Actor *);
extern void FUN_140e962e0(const Actor *, const Actor *, bool);
// The game passes the handle by value as the address of a copy (its handle class has a copy constructor). The shared
// handle is trivially copyable and would travel in a register, so the parameter is spelled as a reference.
extern void FUN_140e95cb0(const ObjectRefHandle &);
extern bool FUN_1409cb2f0(const TESBoundObject *);
extern const BSFixedString &FUN_14204ab90();
extern void FUN_14204cb90(UIMessageQueue *, const BSFixedString &, int);
extern void FUN_1409cc290(TESObjectREFR &, TESBoundObject &, bool, BSTSmartPointer<ExtraDataList>);
extern void FUN_140e3c9c0(AIProcess *, Actor *, bool);

extern BGSInventoryInterface *DAT_1458d4980;
extern PlayerCharacter *DAT_145aa4388;
extern UIMessageQueue *DAT_1458d0ac8;
extern const char *DAT_143731930;
extern const char *DAT_14372e708;
extern const char *DAT_14372e750;

// The closures of the function's lambdas; their bodies are out of line in the game and only called here.
struct CanContainFunc {
  CanContainFunc(TESBoundObject *&arpobj, bool &arcanContain, TBO_InstanceData *&arpinst)
      : pobj(arpobj), canContain(arcanContain), pinst(arpinst) {}
  TESBoundObject *&pobj;
  bool &canContain;
  TBO_InstanceData *&pinst;
};
extern void FUN_1412688a0(BGSListForm *, const CanContainFunc &);

class ContainerMenu;
struct StackFunc {
  StackFunc(unsigned int &aruistackCount, ContainerMenu *apthis, NiPointer<TESObjectREFR> &arspdroppedItem,
            NiPointer<TESObjectREFR> &arspcontainer, ExtraAliasInstanceArray *&arpitemAliasExtra,
            bool &arbanyTempStack, TESObjectREFR::RemoveItemData &ardata)
      : uistackCount(aruistackCount), pthis(apthis), spdroppedItem(arspdroppedItem), spcontainer(arspcontainer),
        pitemAliasExtra(arpitemAliasExtra), banyTempStack(arbanyTempStack), data(ardata) {}
  unsigned int &uistackCount;
  ContainerMenu *pthis;
  NiPointer<TESObjectREFR> &spdroppedItem;
  NiPointer<TESObjectREFR> &spcontainer;
  ExtraAliasInstanceArray *&pitemAliasExtra;
  bool &banyTempStack;
  TESObjectREFR::RemoveItemData &data;
};
template <class FUNC> struct EntryStackVisitor {
  const InventoryUserUIInterfaceEntry *pEntry;
  unsigned int *puiIndex;
  unsigned int *puiCount;
  const FUNC *pFunc;
};
extern void FUN_1412689e0(const BGSInventoryItem *, EntryStackVisitor<StackFunc> *);
template <class FUNC> inline void ForEachStack(const InventoryUserUIInterfaceEntry &arEntry, const FUNC &arFunc) {
  const BGSInventoryItem *pitem = FUN_1401a3650(DAT_1458d4980, arEntry.InvHandle);
  if (pitem) {
    unsigned int uiIndex = 0;
    unsigned int uiCount = 0;
    EntryStackVisitor<FUNC> visitor = {&arEntry, &uiIndex, &uiCount, &arFunc};
    FUN_1412689e0(pitem, &visitor);
  }
}
struct InspectFeaturedItemFunc {
  bool *pisFeaturedItem;
  bool *pabFromContainer;
  ContainerMenu *pthis;
  TESBoundObject **ppobj;
};
extern void FUN_141267580(InspectFeaturedItemFunc *);

// __forceinline: the listing has this search and its predicate expanded in place; with plain inline this compiler
// keeps a call (the function is past its inlining budget).
template <class ITER, class END, class PRED>
__forceinline void FindAny(ITER first, END last, bool &abFound, PRED pred) {
  // Q14: hand-shaped. The listing keeps the iterator in its frame slot and writes it back on every step; stepping
  // it through a pointer is the only spelling found that gives that store.
  ITER *pfirst = &first;
  for (; first != last && !abFound; ++*pfirst)
    abFound = pred(*first);
}
template <class T> inline T Max(T a, T b) { return a < b ? b : a; }

class ContainerMenuBase {
public:
  virtual ~ContainerMenuBase();
  char pad08[0x410 - 0x8];
  int eMode;
  char pad414[0x428 - 0x414];
  ObjectRefHandle hContainerRef;
  unsigned int pad42c;
};
class ContainerMenu : public ContainerMenuBase {
public:
  enum TRANSFER_RESULT { TRANSFER_0, TRANSFER_1, TRANSFER_2, TRANSFER_3, TRANSFER_4 };
  TRANSFER_RESULT TransferItem(const InventoryUserUIInterfaceEntry &arEntry, unsigned int auiAmount,
                               bool abFromContainer);
  void *pPickpocketInfo_mc;
  unsigned int uiValueStolenFromContainer;
  bool bContainerAccessed;
  bool bAddedTempItems;
  bool bPlantedExplosiveWeapon;
  bool ContainerIsAnimatingOpen;
};
extern bool FUN_1412668d0(const ContainerMenu *, const BGSInventoryItem &);
extern bool FUN_141266a70(ContainerMenu *, const BGSInventoryItem &);
extern void FUN_141266530(ContainerMenu *);

inline Actor *AsActor(TESObjectREFR *apRef) { return apRef->cFormType == 0x41 ? static_cast<Actor *>(apRef) : 0; }

// src: PC_PDB_2019 0x141264300
ContainerMenu::TRANSFER_RESULT ContainerMenu::TransferItem(const InventoryUserUIInterfaceEntry &arEntry,
                                                           unsigned int auiAmount, bool abFromContainer) {
  TRANSFER_RESULT eresult = TRANSFER_1;
  const BGSInventoryItem *pitem = FUN_1401a3650(DAT_1458d4980, arEntry.InvHandle);
  TESBoundObject *pobj = 0;
  NiPointer<TESObjectREFR> spcontainer;
  FUN_14000ac90(hContainerRef, spcontainer.m_pObject);
  bool bwasEquipped = abFromContainer;
  bool isFeaturedItem = false;
  if (pitem) {
    TBO_InstanceData *pinst = FUN_1401a61f0(pitem, arEntry.StackIndices[0]);
    pobj = pitem->pObject;
    bwasEquipped &= FUN_1401a6c20(pitem, arEntry.StackIndices[0]);
    eresult = (pobj && spcontainer) ? TRANSFER_4 : TRANSFER_0;
    if (!abFromContainer && eresult == TRANSFER_4) {
      TESBoundObject *pbase = spcontainer->pObjectReference;
      TESObjectCONT *pcont = pbase && pbase->cFormType == 0x1f ? static_cast<TESObjectCONT *>(pbase) : 0;
      if (pcont && pcont->pContentFilter) {
        bool canContain = false;
        FUN_1412688a0(pcont->pContentFilter, CanContainFunc(pobj, canContain, pinst));
        if (!canContain)
          FUN_140ae1e90(DAT_143731930, 0, true, true);
        eresult = canContain ? TRANSFER_4 : TRANSFER_0;
      }
    }
    if (eresult == TRANSFER_4) {
      const bool bplantExplosive = !abFromContainer && FUN_1412668d0(this, *pitem);
      BSTSmartPointer<ExtraDataList> spextra;
      if (spcontainer->HasKeyword(FUN_1401e29d0(), 0) && FUN_1401a7c70(pitem, arEntry.StackIndices[0])) {
        spextra = FUN_1401a7c70(pitem, arEntry.StackIndices[0])->spExtra;
        if (!abFromContainer && FUN_14008b240(spextra.pPtr)) {
          FUN_140ae1e90(DAT_14372e708, 0, true, true);
          eresult = TRANSFER_1;
        }
      }
      if (eresult == TRANSFER_4) {
        NiPointer<TESObjectREFR> spdroppedItem;
        ExtraAliasInstanceArray *pitemAliasExtra = 0;
        unsigned int uistackCount = 0;
        TESObjectREFR::RemoveItemData data(pobj, 1);
        if (abFromContainer)
          data.pOtherContainer = DAT_145aa4388;
        else
          data.pOtherContainer = spcontainer;
        isFeaturedItem = abFromContainer && FUN_140aecbb0(&arEntry);
        bool banyTempStack = false;
        ForEachStack(arEntry, StackFunc(uistackCount, this, spdroppedItem, spcontainer, pitemAliasExtra, banyTempStack,
                                        data));
        const unsigned int uicount = bplantExplosive ? 1 : (auiAmount < uistackCount ? auiAmount : uistackCount);
        data.iNumber = uicount;
        if (abFromContainer)
          DAT_145aa4388->PlayPickUpSound(pobj, true, false);
        else
          FUN_1412be3f0(FUN_140147050(pobj, true), true);
        InspectFeaturedItemFunc inspectFeaturedItemAfterLoot = {&isFeaturedItem, &abFromContainer, this, &pobj};
        if (abFromContainer && spdroppedItem && !spdroppedItem->IsDisabled() && !spdroppedItem->IsDeleted()) {
          DAT_145aa4388->PickUpObject(spdroppedItem, uicount, true);
          data.pOtherContainer = 0;
          spcontainer->RemoveItem(data);
          FUN_141267580(&inspectFeaturedItemAfterLoot);
        } else {
          Actor *pactor = AsActor(spcontainer);
          if (eMode == 2 && !FUN_140eb4d40(DAT_145aa4388, spcontainer, arEntry, *pitem, uicount, abFromContainer)) {
            eresult = TRANSFER_2;
          } else if (abFromContainer) {
            TESForm *powner = pactor ? spcontainer->pObjectReference : FUN_14047ed20(spcontainer);
            if (eMode == 2) {
              if (banyTempStack) {
                if (pobj == FUN_1401e2cd0() && pactor) {
                  FUN_1409ce4e0(*pactor, false);
                  FUN_140db5cc0(pactor);
                }
              }
              FUN_140e9f220(DAT_145aa4388, pobj, powner, spcontainer, 3);
              FUN_140e962e0(DAT_145aa4388, AsActor(spcontainer), !bContainerAccessed);
            } else if (pactor && pactor->IsDead(false)) {
              FUN_140e9f220(DAT_145aa4388, pobj, powner, spcontainer, 6);
            } else if (eMode == 1 || eMode == 8) {
              FUN_140e9f220(DAT_145aa4388, pobj, powner, spcontainer, 1);
            } else {
              FUN_140e9f220(DAT_145aa4388, pobj, powner, spcontainer, 5);
              if (!bContainerAccessed)
                FUN_140e95cb0(spcontainer->FUN_140411410());
            }
            bContainerAccessed = true;
            data.eReason = eMode == 3 ? 5 : ((eMode == 1 || eMode == 2 || eMode == 8) ? 1 : 4);
            if (eMode == 1 || eMode == 8) {
              TESForm *pplayerBase = DAT_145aa4388->pObjectReference;
              if (FUN_1401a38c0(DAT_1458d4980, arEntry.InvHandle) != pplayerBase) {
                uiValueStolenFromContainer += Max<unsigned int>(
                    1, FUN_1401a38f0(DAT_1458d4980, arEntry.InvHandle, arEntry.StackIndices[0], spcontainer, uicount,
                                     abFromContainer));
              }
            }
            if (bwasEquipped)
              FUN_1401a6e90(const_cast<BGSInventoryItem *>(pitem), false);
            spcontainer->RemoveItem(data);
            pobj->HandleRemoveItemFromContainer(spcontainer);
          } else {
            ExtraDataList *plist = spcontainer->pExtraList;
            ExtraAliasInstanceArray *paliasextra = static_cast<ExtraAliasInstanceArray *>(FUN_1400436a0(plist, 0x88));
            BSTArrayT<TESQuest *, BSScrapArrayAllocator> questarray;
            if (paliasextra) {
              BSTArrayT<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::iterator it = paliasextra->aAliases.begin();
              BGSRefAliasInstanceData *itend = paliasextra->aAliases.end();
              // Q14: hand-shaped. The listing keeps this iterator in a frame slot (written at the start and after
              // the loop); stepping it through a pointer is the only spelling found that gives those stores.
              BSTArrayT<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::iterator *pit = &it;
              for (; it != itend; ++*pit) {
                BGSRefAliasInstanceData &curr = *it;
                if (curr.pAlias->IsQuestObject())
                  questarray.Add(curr.pQuest);
              }
            }
            bool bsharedQuest = false;
            if (pitemAliasExtra) {
              FindAny(pitemAliasExtra->aAliases.begin(), pitemAliasExtra->aAliases.end(), bsharedQuest,
                      [&questarray](const BGSRefAliasInstanceData &arData) {
                        return arData.pAlias && arData.pAlias->IsQuestObject() &&
                               questarray.Find(arData.pQuest) != 0xffffffff;
                      });
            }
            if (!bsharedQuest && FUN_1401a6390(pitem, arEntry.StackIndices[0])) {
              FUN_140ae1e90(DAT_14372e750, 0, true, true);
              eresult = TRANSFER_3;
            } else {
              if (spcontainer->HasKeyword(FUN_1401e29d0(), 0) && FUN_1409cb2f0(pobj)) {
                FUN_141266530(this);
                UIMessageQueue *pqueue = DAT_1458d0ac8;
                FUN_14204cb90(pqueue, FUN_14204ab90(), 3);
              }
              data.eReason = eMode == 3 ? 5 : ((eMode == 1 || eMode == 2 || eMode == 8) ? 1 : 4);
              if (eMode == 8) {
                uiValueStolenFromContainer += Max<unsigned int>(
                    1, FUN_1401a38f0(DAT_1458d4980, arEntry.InvHandle, arEntry.StackIndices[0], spcontainer, uicount,
                                     abFromContainer));
              } else if (bplantExplosive) {
                if (FUN_141266a70(this, *pitem))
                  data.pOtherContainer = 0;
              }
              DAT_145aa4388->RemoveItem(data);
            }
            pobj->HandleRemoveItemFromContainer(DAT_145aa4388);
          }
          if (eresult == TRANSFER_4) {
            if (spcontainer->HasKeyword(FUN_1401e29d0(), 0))
              FUN_1409cc290(*spcontainer, *pobj, abFromContainer, spextra);
            if (pactor && pactor->pCurrentProcess) {
              if (bwasEquipped)
                pactor->Set3DUpdateFlag(1);
              FUN_140e3c9c0(pactor->pCurrentProcess, pactor, true);
            }
            FUN_141267580(&inspectFeaturedItemAfterLoot);
          }
        }
      }
    }
  }
  if (bwasEquipped && eresult == TRANSFER_4 && eMode == 3) {
    NiPointer<TESObjectREFR> spref;
    spref.m_pObject = ResolveRef(hContainerRef);
    if (spref) {
      Actor *pactor = AsActor(spref);
      if (pactor)
        pactor->uiMoreFlags |= 0x1000;
    }
  }
  return eresult;
}
}   // namespace f4m_141264300
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
