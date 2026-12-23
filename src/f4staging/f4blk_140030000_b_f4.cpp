// src/f4staging/f4blk_140030000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSExtraData.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <string.h>

// @f4 0x14003b5c0
namespace f4m_14003b5c0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class TESForm;
class BGSKeyword;
class BSDataBufferHeapAllocator;
struct BSTObjectArenaScrapAlloc;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout), f4decomp_symbols.json (Deallocate)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14003b5c0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown14003b5c0Functor& functor, uint32_t count, uint32_t itemSize);
void FUN_141b10fc0(BSTArrayBase* base) throw();

// A BSTArray on the scrap allocator.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        FUN_141b10d00(this);
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

// A BSTTuple<BGSKeyword*, unsigned int>.  src: PC_PDB_2019 (element type)
struct Unknown14003b5c0KeywordChance {
    BGSKeyword* first;
    uint32_t second;
};

// The level and keyword chances an instance is made for.  src: PC_PDB_2019 INSTANCE_FILTER, f4decomp_symbols.json
struct INSTANCE_FILTER {
    INSTANCE_FILTER() : uiLevelOverride(0), cTierStartLevel(0), cAltLevelsPerTier(0), bEpic(false) {}

    const INSTANCE_FILTER& operator=(const INSTANCE_FILTER& arOther);

    uint32_t uiLevelOverride;
    uint8_t cTierStartLevel;
    uint8_t cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<Unknown14003b5c0KeywordChance> KeywordChanceA;
};

// A data buffer.  src: PC_PDB_2019 BSTDataBuffer
template <int N, class Allocator>
class BSTDataBuffer {
public:
    void* pBuffer;
    uint32_t uiSize;
};

// An arena of objects.  src: PC_PDB_2019 BSTObjectArena
template <class T, class Allocator, unsigned int N>
class BSTObjectArena;

// The base of every extra data entry.  src: PC_PDB_2019 BSExtraData (layout)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t acEtype) : pNext(nullptr), usFlags(0), cEtype(acEtype) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
};

// A form's name.  src: PC_PDB_2019 TESFullName
class TESFullName {
public:
    virtual ~TESFullName();

    void* sFullName;
};

namespace BGSMod {

namespace Attachment {

struct Instance;

}  // namespace Attachment

// A set of object modifications.  src: PC_PDB_2019 BGSMod::Container, f4decomp_symbols.json (MakeInstance)
class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator> {
public:
    static BSTDataBuffer<1, BSDataBufferHeapAllocator>* MakeInstance(const BSScrapArray<const Container*>& arContainers, BSTObjectArena<Attachment::Instance, BSTObjectArenaScrapAlloc, 32>* apArena, TESForm* apParentForm, const INSTANCE_FILTER& arFilter);
};

namespace Template {

class Items;

// One template of an object.  src: PC_PDB_2019 BGSMod::Template::Item
class Item : public TESFullName, public Container {
public:
    Items* pParentTemplate;
    BGSKeyword** pNameKeywordA;
    uint16_t usParent;
    uint8_t cLevelMin;
    uint8_t cLevelMax;
    uint8_t cKeywords;
    uint8_t cTierStartLevel;
    uint8_t cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

// A BSTArray<Item*> on the heap allocator.
class Unknown14003b5c0ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// The templates of an object.  src: PC_PDB_2019 BGSMod::Template::Items
class Items {
public:
    virtual ~Items();

    Unknown14003b5c0ItemArray ItemA;
};

}  // namespace Template

}  // namespace BGSMod

// Returns the parent of a template item.  src: f4decomp_symbols.json
void* LookupElement(void* apElement);

// The object modifications of an object instance.  src: PC_PDB_2019 BGSObjectInstanceExtra
class BGSObjectInstanceExtra : public BSExtraData {
public:
    BGSObjectInstanceExtra(const BGSMod::Template::Item* apItem, TESForm* apParentForm, const INSTANCE_FILTER* apFilter);
    virtual ~BGSObjectInstanceExtra();

    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;
    uint16_t usItemIndex;
};

// Builds the instance data of a template item and its parents.  src: PC_PDB_2019 0x14003b5c0
BGSObjectInstanceExtra::BGSObjectInstanceExtra(const BGSMod::Template::Item* apItem, TESForm* apParentForm, const INSTANCE_FILTER* apFilter)
    : BSExtraData(0x35), pValues(nullptr), usItemIndex(0xffff)
{
    if (apItem) {
        INSTANCE_FILTER filter;
        if (apFilter) {
            filter = *apFilter;
        }
        uint16_t usIndex = 0xffff;
        BGSMod::Template::Items* pItems = apItem->pParentTemplate;
        if (pItems) {
            for (uint16_t i = 0; i < pItems->ItemA.size; ++i) {
                if (static_cast<BGSMod::Template::Item**>(pItems->ItemA.data)[i] == apItem) {
                    usIndex = i;
                    break;
                }
            }
        }
        usItemIndex = usIndex;
        BSScrapArray<const BGSMod::Container*> itemA;
        Unknown14003b5c0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &itemA;
        FUN_141b10d50(&itemA, functor, 16, sizeof(const BGSMod::Container*));
        do {
            if (filter.uiLevelOverride == 0 && (apItem->cLevelMin || apItem->cLevelMax)) {
                filter.uiLevelOverride = apItem->cLevelMin + (apItem->cLevelMax + apItem->cLevelMin) / 2;
            }
            if (!filter.cTierStartLevel) {
                filter.cTierStartLevel = apItem->cTierStartLevel;
            }
            if (!filter.cAltLevelsPerTier) {
                filter.cAltLevelsPerTier = apItem->cAltLevelsPerTier;
            }
            functor.vtable = DAT_142c49db8;
            functor.allocator = &itemA;
            uint32_t index = itemA.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), itemA.uiAllocSize, sizeof(const BGSMod::Container*));
            functor.vtable = DAT_142c496c8;
            if (index != 0xffffffff) {
                const BGSMod::Container** slot = static_cast<const BGSMod::Container**>(itemA.pBuffer) + index;
                if (slot) {
                    *slot = apItem;
                }
            }
            apItem = static_cast<const BGSMod::Template::Item*>(LookupElement(const_cast<BGSMod::Template::Item*>(apItem)));
        } while (apItem);
        pValues = BGSMod::Container::MakeInstance(itemA, nullptr, apParentForm, filter);
    }
}
}   // namespace f4m_14003b5c0

// @f4 0x14003bae0
namespace f4m_14003bae0 {
class NiNode;
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual NiNode *IsNode();
  long refCount;
  char pad[0xfc];
  uint64_t flags;
  bool GetFlagBit14() const { return ((flags >> 14) & 1) != 0; }
};
class NiNode : public NiAVObject {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(T *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~NiPointer() {
    T *held = ptr;
    if (held) {
      unsigned newRefCount = _InterlockedDecrement(&held->refCount);
      if (newRefCount == 0)
        held->DeleteThis();
    }
  }
};
namespace BSModelDB {
struct DBTraits {
  struct ArgsType;
};
class HandleListHead;
} // namespace BSModelDB
class TESObjectREFR {
public:
  char pad[0xf0];
  BSModelDB::HandleListHead *handles;
};
class Loaded3DHolder {
public:
  char pad[0x310];
  NiAVObject *p3D;
};
struct QueueData {
  TESObjectREFR *pRef;
  Loaded3DHolder *pHolder;
  const BSModelDB::DBTraits::ArgsType *pArgs;
};
struct ModelLoadData {
  const BSModelDB::DBTraits::ArgsType &args;
  NiPointer<NiAVObject> nodes[100];
  BSModelDB::HandleListHead *handles;
  TESObjectREFR *owner;
  NiPointer<NiNode> parent;
  unsigned count, flags;
  ModelLoadData(const BSModelDB::DBTraits::ArgsType &args,
                BSModelDB::HandleListHead *handles, TESObjectREFR *owner,
                NiNode *parent)
      : args(args), handles(handles), owner(owner), parent(parent), count(0),
        flags(0) {}
};
struct LoadMod {
  QueueData &data;
  unsigned &reqIndex;
  ModelLoadData &loadData;
};
struct AttachMod {
  unsigned &attached;
  ModelLoadData &data;
};
template <class T> struct ModVisitor {
  const T &visitor;
};
class BGSObjectInstanceExtra;
extern void FUN_140040e30(const BGSObjectInstanceExtra *,
                          const ModVisitor<LoadMod> &);
extern void FUN_140040f00(const BGSObjectInstanceExtra *,
                          const ModVisitor<AttachMod> &);
class BGSObjectInstanceExtra {
public:
  char extraData[24];
  const void *pValues;
  unsigned short usItemIndex;
  unsigned Attach3D(QueueData &arData) const;
};

// src: PC_PDB_2019 0x14003bae0
unsigned BGSObjectInstanceExtra::Attach3D(QueueData &arData) const {
  unsigned uiattached = 0;
  if (arData.pArgs) {
    NiAVObject *p3D = arData.pHolder->p3D;
    if (p3D) {
      ModelLoadData loadData(*arData.pArgs, arData.pRef->handles, arData.pRef,
                             p3D->GetFlagBit14() ? p3D->IsNode() : 0);
      unsigned uireqIndex = 0;
      {
        LoadMod load = {arData, uireqIndex, loadData};
        ModVisitor<LoadMod> loader = {load};
        FUN_140040e30(this, loader);
      }
      AttachMod attach = {uiattached, loadData};
      ModVisitor<AttachMod> attacher = {attach};
      FUN_140040f00(this, attacher);
    }
  }
  return uiattached;
}
}   // namespace f4m_14003bae0

// @f4 0x14003bf70
namespace f4m_14003bf70 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned value) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = value;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class BGSKeyword {
public:
  enum KeywordType { kAttachPoint = 2 };
  static BGSKeyword *GetTypedKeywordByIndex(KeywordType aeType,
                                            unsigned short aIndex);
};
template <int Type> class BGSTypedKeywordValue {
public:
  unsigned short KeywordIndex;
};
extern TESForm *FUN_140152c90(unsigned aiSearchID);
namespace BGSMod {
namespace Attachment {
class Mod : public TESForm {
public:
  char modData[0xc0 - sizeof(TESForm)];
  BGSTypedKeywordValue<2> pAttachPoint;
  bool HasFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
  BGSKeyword *GetAttachPoint() const {
    return BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kAttachPoint,
                                              pAttachPoint.KeywordIndex);
  }
};
} // namespace Attachment
struct ObjectIndexData {
  unsigned uiObjectID;
  unsigned char ucIndex, ucRank, bDisabled;
};
} // namespace BGSMod
typedef BGSMod::Attachment::Mod Mod;
typedef BGSMod::ObjectIndexData ObjectIndexData;

class BSDataBufferHeapAllocator;
template <unsigned N, class Allocator> class BSTDataBuffer {
  void _AllocateBuffer(unsigned);
  char *_AllocateBlock(unsigned char, unsigned);

protected:
  void FreeBuffer();

public:
  struct Block {
    unsigned size : 24;
    unsigned id : 8;
    Block() : size(0), id(0xff) {}
  };
  char *pBuffer;
  unsigned uiSize;
  static void *operator new(size_t bytes) {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
  static void operator delete(void *memory) {
    MemoryManager::Instance().Deallocate(memory, false);
  }
  BSTDataBuffer(unsigned bytes) : pBuffer(0), uiSize(0) {
    _AllocateBuffer(bytes);
  }
  // The first record has a fixed size, so its allocation and block setup are
  // inline.
  __forceinline BSTDataBuffer() : pBuffer(0), uiSize(sizeof(ObjectIndexData)) {
    pBuffer = static_cast<char *>(MemoryManager::Instance().Allocate(
        sizeof(ObjectIndexData) + N * sizeof(Block), 0, false));
    Block *end = pBuffer ? reinterpret_cast<Block *>(pBuffer + uiSize) : 0;
    for (unsigned i = 0; i < N; ++i)
      if (end)
        new (end + i) Block;
  }
  ~BSTDataBuffer() { FreeBuffer(); }
  ObjectIndexData *AllocateMods(unsigned bytes) {
    return reinterpret_cast<ObjectIndexData *>(_AllocateBlock(0, bytes));
  }
  template <class T>
  unsigned FindBlock(unsigned char id, const T *&mods) const {
    const Block *header =
        pBuffer ? reinterpret_cast<const Block *>(pBuffer + uiSize) : 0;
    if (header) {
      unsigned offset = 0;
      for (unsigned i = 0; i < N; ++i, ++header) {
        if (header->id == id) {
          mods = reinterpret_cast<const T *>(pBuffer + offset);
          return header->size / sizeof(T);
        }
        if (header->id == 0xff)
          break;
        offset += header->size;
      }
    }
    mods = 0;
    return 0;
  }
};
typedef BSTDataBuffer<1, BSDataBufferHeapAllocator> ModBuffer;
class BGSObjectInstanceExtra : public BSExtraData {
public:
  const ModBuffer *pValues;
  unsigned short usItemIndex;
  void AddMod(const Mod &arNewMod, unsigned char ucAttachIndex,
              unsigned char aucRank, bool abRemoveInvalidMods);
  unsigned GetMods(const ObjectIndexData *&mods) const {
    return pValues->FindBlock(0, mods);
  }
  unsigned RemoveMod(const Mod *apMod, unsigned char aucAttachIndex);
};

// src: PC_PDB_2019 0x14003bf70
void BGSObjectInstanceExtra::AddMod(const Mod &arNewMod,
                                    unsigned char ucAttachIndex,
                                    unsigned char aucRank,
                                    bool abRemoveInvalidMods) {
  MemoryContext context(0x5e);
  BGSKeyword *attachPoint = arNewMod.GetAttachPoint();
  if (pValues && abRemoveInvalidMods) {
    const ObjectIndexData *mods;
    unsigned count = GetMods(mods);
    for (unsigned i = 0; i < count;) {
      if (!pValues)
        break;
      const ObjectIndexData &entry = mods[i];
      TESForm *form = FUN_140152c90(entry.uiObjectID);
      const Mod *mod =
          form && form->cFormType == 0x90 ? static_cast<const Mod *>(form) : 0;
      if (mod && mod->GetAttachPoint() == attachPoint &&
          ucAttachIndex == entry.ucIndex && !mod->HasFlag(7)) {
        RemoveMod(mod, entry.ucIndex);
        if (pValues) {
          i = 0;
          count = GetMods(mods);
        }
      } else {
        ++i;
      }
    }
  }
  if (pValues) {
    const ObjectIndexData *mods;
    unsigned count = GetMods(mods);
    const unsigned newCount = count + 1;
    unsigned bytes = newCount * sizeof(ObjectIndexData);
    ModBuffer *next = new ModBuffer(bytes);
    ObjectIndexData *data = next->AllocateMods(bytes);
    memcpy_s(data, bytes, mods, count * sizeof(ObjectIndexData));
    data[newCount - 1].ucRank = aucRank;
    data[newCount - 1].ucIndex = ucAttachIndex;
    data[newCount - 1].uiObjectID = arNewMod.GetFormID();
    data[newCount - 1].bDisabled = 0;
    delete pValues;
    pValues = next;
  } else {
    ModBuffer *next = new ModBuffer;
    ObjectIndexData *data = next->AllocateMods(sizeof(ObjectIndexData));
    data->ucRank = aucRank;
    data->ucIndex = ucAttachIndex;
    data->uiObjectID = arNewMod.GetFormID();
    data->bDisabled = 0;
    pValues = next;
  }
}
}   // namespace f4m_14003bf70
