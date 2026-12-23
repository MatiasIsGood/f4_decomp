// src/f4staging/f4blk_1409c0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1409cf570
namespace f4m_1409cf570 {
class BGSInventoryItem;
class BSExtraData;
class BSReadWriteLock;
class BSScrapArrayAllocator;
class BaseExtraList;
class MemoryManager;
class NiAVObject;
class NiUpdateData;
class TESContainer;
class TESObjectREFR;
extern void FUN_1403fb9f0(TESObjectREFR *self, class BGSInventoryItem & arItem);
extern void FUN_141b10930(BSReadWriteLock *self);
extern class BSExtraData * FUN_140080680(BaseExtraList const *self, unsigned char acType);
extern void FUN_141b10bf0(BSReadWriteLock *self);
extern bool FUN_141b10d50(BSTArrayBase *self, void * arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);
extern void FUN_141b114b0(BSScrapArrayAllocator *self);
extern void FUN_141b109b0(BSReadWriteLock *self);
extern bool FUN_1400804c0(BaseExtraList *self, unsigned char acType);
extern void FUN_141b10c00(BSReadWriteLock *self);
extern void FUN_141b0f450(char * apInstanceBuffer, unsigned int * apuiInitFence);
extern void * FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern class BSExtraData * FUN_140080410(BaseExtraList *self, class BSExtraData * apExtra);
extern class TESContainer * FUN_1404011f0(TESObjectREFR const *self);
extern class BGSInventoryItem & FUN_1401a5f80();
extern void FUN_141ba3be0(NiAVObject *self, class NiUpdateData & arData);
class BSReadWriteLock { public: unsigned state[2]; };
struct ReadGuard {
    BSReadWriteLock* lock;
    explicit ReadGuard(BSReadWriteLock& r) : lock(&r) { FUN_141b10930(lock); }
    ~ReadGuard() { if (lock) FUN_141b10bf0(lock); }
};
struct WriteGuard {
    BSReadWriteLock* lock;
    explicit WriteGuard(BSReadWriteLock& r) : lock(&r) { FUN_141b109b0(lock); }
    ~WriteGuard() { if (lock) FUN_141b10c00(lock); }
};
class BaseExtraList { public: void* entries[3]; };
struct ExtraDataList {
    void* references;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
    BSExtraData* Get(unsigned char type) {
        ReadGuard read(ExtraRWLock);
        return FUN_140080680(&ExtraData, type);
    }
    void Remove(unsigned char type) {
        WriteGuard write(ExtraRWLock);
        FUN_1400804c0(&ExtraData, type);
    }
    void Add(BSExtraData* extra) {
        WriteGuard write(ExtraRWLock);
        FUN_140080410(&ExtraData, extra);
    }
};
class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
    BSExtraData(unsigned char type) : pNext(0), usFlags(0), cEtype(type) {}
};
class BGSObjectInstanceExtra : public BSExtraData {
public:
    void* pValues;
    unsigned short usItemIndex;
    BGSObjectInstanceExtra() : BSExtraData(0x35), pValues(0) {}
};
class NiNode;
class NiAVObject {
public:
    struct Methods { void* base[4]; NiNode* (*IsNode)(NiAVObject*); } *methods;
    NiNode* IsNode() { return methods->IsNode(this); }
};
class NiNode : public NiAVObject {};
class NiUpdateData {
public:
    float time;
    void *parent, *camera;
    unsigned flags;
    NiUpdateData() : time(0), parent(0), camera(0), flags(0) {}
};
struct TESBoundObject {
    char formInfo[0x1a];
    unsigned char formType;
};
class BGSInventoryItem {
public:
    struct Stack {
        char references[0x10];
        Stack* spNextStack;
        ExtraDataList* spExtra;
        unsigned uiCount;
        unsigned short usFlags;
        bool TestFlag(unsigned bit) const { return ((usFlags >> bit) & 1) != 0; }
    };
    template<class F> void ForEachStack(const F& visit) {
        bool keepGoing = true;
        for (Stack* s = spStackData; keepGoing && s; s = s->spNextStack)
            keepGoing = visit(*s);
    }
    TESBoundObject* pObject;
    Stack* spStackData;
};
struct BGSInventoryList {
    char events[0x58];
    struct Items : BSTArrayHeapAllocator, BSTArrayBase {
        bool empty() const { return size == 0; }
        BGSInventoryItem* begin() const { return empty() ? 0 : static_cast<BGSInventoryItem*>(data); }
        BGSInventoryItem* end() const { return empty() ? 0 : static_cast<BGSInventoryItem*>(data) + size; }
        struct Iterator {
            BGSInventoryItem* ptr;
            explicit Iterator(BGSInventoryItem* p) : ptr(p) {}
            BGSInventoryItem& operator*() const { return *ptr; }
            void operator++() { ++ptr; }
            bool operator!=(const Iterator& other) const { return ptr != other.ptr; }
        };
    } DataA;
    float fCachedWeight;
    unsigned hOwner;
    BSReadWriteLock RWLock;
};
class TESObjectREFR {
public:
    struct Methods { void* base[0x8c]; NiAVObject* (*Get3D)(TESObjectREFR*); } *methods;
    char referenceState[0xf0];
    BGSInventoryList* inventoryList;
    ExtraDataList* spExtraList;
    NiAVObject* Get3D() { return methods->Get3D(this); }
};
namespace BGSMod { namespace Attachment { class Mod; } }
typedef BGSMod::Attachment::Mod Mod;
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    Mod** pBuffer;
    unsigned uiAllocSize;
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
};
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fc0(BSTArrayBase*);
struct ScrapMods : BSScrapArrayAllocator, BSTArrayBase {
    ScrapMods() {
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        FUN_141b10d50(this, &functor, 6, sizeof(Mod*));
    }
    ~ScrapMods() {
        if (pBuffer) {
            FUN_141b114b0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};
struct CollectMods { ScrapMods& mods; explicit CollectMods(ScrapMods& m) : mods(m) {} };
struct VisitMod { bool& stop; const CollectMods& collect; VisitMod(bool& b, const CollectMods& c) : stop(b), collect(c) {} };
struct VisitMods { const VisitMod& visit; explicit VisitMods(const VisitMod& m) : visit(m) {} };
extern void FUN_1409db220(BGSObjectInstanceExtra*, const VisitMods&);
struct ModIterator {
    BGSMod::Attachment::Mod** ptr;
    explicit ModIterator(BGSMod::Attachment::Mod** p) : ptr(p) {}
    BGSMod::Attachment::Mod* operator*() const { return *ptr; }
    ModIterator& operator++() { ++ptr; return *this; }
    bool operator!=(BGSMod::Attachment::Mod** end) const { return ptr != end; }
};

struct RemoveVisual { NiNode*& root; };
extern int FUN_1409d3100(const RemoveVisual&, Mod*);
static __forceinline void RemoveVisuals(NiNode* root, ScrapMods& amodsToRemove) {
    if (root) {
        const RemoveVisual visit = {root};
        Mod** data = amodsToRemove.pBuffer;
        unsigned count = amodsToRemove.size;
        Mod** begin = count == 0 ? 0 : data;
        Mod** end = count == 0 ? 0 : data + count;
        for (ModIterator it(begin); it != end; ++it) {
            if (FUN_1409d3100(visit, *it) != 1) break;
        }
    }
}
struct Preview {
    BGSInventoryItem*& item;
    BGSInventoryItem::Stack*& stack;
    int operator()(BGSInventoryItem& entry) const {
        if (entry.pObject && entry.pObject->formType == 0x1d) {
            BGSInventoryItem*& found = item;
            BGSInventoryItem::Stack*& selected = stack;
            const auto checkStack = [&](BGSInventoryItem::Stack& s) -> bool {
                if (s.TestFlag(5)) {
                    found = &entry;
                    selected = &s;
                }
                return !found;
            };
            entry.ForEachStack(checkStack);
        }
        return 1;
    }
};
struct ApplyVisuals {
    NiNode*& root;
    BGSInventoryItem*& preview;
    BGSInventoryItem::Stack*& stack;
    BGSObjectInstanceExtra*& extra;
    bool& hideCore;
    int operator()(BGSInventoryItem& item) const;
};
extern int FUN_1409d4e60(const ApplyVisuals*, BGSInventoryItem&);
inline int ApplyVisuals::operator()(BGSInventoryItem& item) const { return FUN_1409d4e60(this, item); }
template<class F> struct ContainerVisitor { BGSInventoryItem& scratch; const F& visit; };
extern void FUN_1409d9a50(TESContainer*, const ContainerVisitor<Preview>&);
extern void FUN_1409d9650(TESContainer*, const ContainerVisitor<ApplyVisuals>&);
inline void VisitContainer(TESContainer* container, const ContainerVisitor<Preview>& v) { FUN_1409d9a50(container, v); }
inline void VisitContainer(TESContainer* container, const ContainerVisitor<ApplyVisuals>& v) { FUN_1409d9650(container, v); }
template<class F>
__forceinline void ForEachItem(TESObjectREFR& ref, const F& visit) {
    if (BGSInventoryList* list = ref.inventoryList) {
        ReadGuard read(list->RWLock);
        for (BGSInventoryList::Items::Iterator it(list->DataA.begin()), end(list->DataA.end()); it != end; ++it) {
            if (visit(*it) != 1) break;
        }
    } else if (TESContainer* container = FUN_1404011f0(&ref)) {
        ContainerVisitor<F> v = {FUN_1401a5f80(), visit};
        VisitContainer(container, v);
    }
}
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
namespace PowerArmor {
// src: PC_PDB_2019 0x1409cf570
void SyncFurnitureVisualsToInventory(TESObjectREFR& arFurniture, bool abForce3dUpdate, BGSInventoryItem* apTempItemToAdd, bool abHideCore) {
    bool preview = apTempItemToAdd != 0;
    if (apTempItemToAdd) FUN_1403fb9f0(&arFurniture, *apTempItemToAdd);
    NiNode* pfurn3d = arFurniture.Get3D() ? arFurniture.Get3D()->IsNode() : 0;
    if (pfurn3d) {
        BGSObjectInstanceExtra* old = static_cast<BGSObjectInstanceExtra*>(arFurniture.spExtraList->Get(0x35));
        if (old) {
            ScrapMods amodsToRemove;
            {
                bool stop = false;
                FUN_1409db220(old, VisitMods(VisitMod(stop, CollectMods(amodsToRemove))));
            }
            RemoveVisuals(pfurn3d, amodsToRemove);
        }
    }
    arFurniture.spExtraList->Remove(0x35);
    if (arFurniture.inventoryList && arFurniture.inventoryList->DataA.size) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        void* mem = FUN_141b0efd0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), sizeof(BGSObjectInstanceExtra), 0, false);
        BGSObjectInstanceExtra* pfurnitureInstanceExtra = mem ? new(mem) BGSObjectInstanceExtra : 0;
        arFurniture.spExtraList->Add(pfurnitureInstanceExtra);
        BGSInventoryItem* ppreviewItem = 0;
        BGSInventoryItem::Stack* ppreviewStack = 0;
        if (preview) {
            Preview find = {ppreviewItem, ppreviewStack};
            ForEachItem(arFurniture, find);
        }
        ApplyVisuals apply = {pfurn3d, ppreviewItem, ppreviewStack, pfurnitureInstanceExtra, abHideCore};
        ForEachItem(arFurniture, apply);
    }
    if (pfurn3d && abForce3dUpdate) {
        NiUpdateData updateData;
        FUN_141ba3be0(pfurn3d, updateData);
    }
}
}
}   // namespace f4m_1409cf570

// @f4 0x1409cfe60
namespace f4m_1409cfe60 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class ExtraDataList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0x50 - 0x30];
  IKeywordFormBase keywordBase; // 0x50
  char pad58[0x100 - 0x58];
  ExtraDataList *spExtraList; // 0x100
};
class AIProcess;
class Actor : public TESObjectREFR {
public:
  char pad108[0x300 - 0x108];
  AIProcess *currentProcess; // 0x300
};
class TESFurniture {
public:
  char pad[0xd8];
  IKeywordFormBase keywordBase; // 0xd8
};
class TESRace;

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &handle,
                              NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;
extern const RefHandle DAT_1438cce04;

class BSReadWriteLock {
public:
  unsigned state[2];
};
class BaseExtraList {
public:
  void *entries[3];
};
extern void FUN_141b109b0(BSReadWriteLock *self) throw();
extern void FUN_141b10c00(BSReadWriteLock *self) throw();
extern bool FUN_1400804c0(BaseExtraList *self, unsigned char acType) throw();
struct WriteGuard {
  BSReadWriteLock *lock;
  explicit WriteGuard(BSReadWriteLock &r) throw() : lock(&r) { FUN_141b109b0(lock); }
  ~WriteGuard() throw() {
    if (lock)
      FUN_141b10c00(lock);
  }
};
class ExtraDataList {
public:
  void *references;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  void Remove(unsigned char type) throw() {
    WriteGuard write(ExtraRWLock);
    FUN_1400804c0(&ExtraData, type);
  }
};

extern TESRace *FUN_1401e2c10() throw();
extern void FUN_140099c30(ExtraDataList *self, TESRace *pRace) throw();
extern int FUN_140db8920(const Actor *self) throw();
extern bool FUN_140e74980(const AIProcess *self, int aeFlag) throw();
extern void FUN_140e74960(AIProcess *self) throw();
extern void FUN_140e74920(AIProcess *self, int aeFlag) throw();
extern void FUN_140436010(void *apSink) throw();
extern void FUN_140437cc0(void *apSink) throw();
extern void FUN_140437dc0(void *apSink) throw();
extern bool FUN_140099b90(const ExtraDataList *self, RefHandle &arPowerArmorFurnitureHandle) throw();
extern TESFurniture *FUN_1401e2c70() throw();
extern void FUN_14009bc50(ExtraDataList *self, const IKeywordFormBase &arRefrC, int aePriority) throw();

extern BSSpinLock DAT_143758a08;
extern unsigned DAT_143758a10;
extern char DAT_1437589f0[];
extern char DAT_1437589f8[];
extern char DAT_143758a00[];
extern Actor *DAT_1459d6fd0;
extern bool DAT_146732e05;

static __forceinline NiPointer<TESObjectREFR> GetFurniture(Actor &arWearer) {
  RefHandle hfurniture(DAT_1438cce04);
  FUN_140099b90(arWearer.spExtraList, hfurniture);
  NiPointer<TESObjectREFR> sp;
  RefManager::GetSmartPointer(hfurniture, sp);
  return sp;
}
namespace PowerArmor {
// src: PC_PDB_2019 0x1409cfe60
void LoadGame(Actor &arWearer) {
  FUN_140099c30(arWearer.spExtraList, FUN_1401e2c10());
  if (arWearer.currentProcess) {
    int flags = 0x500;
    if (FUN_140db8920(&arWearer) <= 1 && !FUN_140e74980(arWearer.currentProcess, 0x400))
      flags = 0x520;
    FUN_140e74960(arWearer.currentProcess);
    FUN_140e74920(arWearer.currentProcess, flags);
  }
  {
    BSAutoLock<BSSpinLock> lock(DAT_143758a08);
    if (!DAT_143758a10) {
      FUN_140436010(DAT_1437589f0);
      FUN_140437cc0(DAT_1437589f8);
      FUN_140437dc0(DAT_143758a00);
    }
    ++DAT_143758a10;
  }
  NiPointer<TESObjectREFR> spfurnitureRef = GetFurniture(arWearer);
  if (spfurnitureRef.ptr) {
    spfurnitureRef.ptr->spExtraList->Remove(0x35);
    FUN_14009bc50(arWearer.spExtraList, spfurnitureRef.ptr->keywordBase, 0);
  } else if (FUN_1401e2c70()) {
    TESFurniture *pfurniture = FUN_1401e2c70();
    FUN_14009bc50(arWearer.spExtraList, *(pfurniture ? &pfurniture->keywordBase : 0), 0);
  }
  if (&arWearer == DAT_1459d6fd0)
    DAT_146732e05 = true;
}
} // namespace PowerArmor
}   // namespace f4m_1409cfe60
