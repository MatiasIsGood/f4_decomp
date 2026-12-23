// src/f4staging/f4blk_1403c0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>

// @f4 0x1403ca2c0
namespace f4m_1403ca2c0 {
namespace BSVisit {
    enum BSVisitControl {
        BSVisit_Continue = 0,
        BSVisit_Stop = 1
    };
}

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer(T* apObject = 0) : m_pObject(apObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer(const NiPointer& arOther) {
        if (arOther.m_pObject)
            arOther.m_pObject->IncRefCount();
        m_pObject = arOther.m_pObject;
    }

    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& arOther) {
        if (m_pObject != arOther.m_pObject) {
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = arOther.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

class NiAVObject : public NiRefObject {
public:
    virtual ~NiAVObject();
};

class NiNode : public NiAVObject {
public:
    virtual ~NiNode();
    virtual void vfn_01(); virtual void vfn_02(); virtual void vfn_03(); virtual void vfn_04();
    virtual void vfn_05(); virtual void vfn_06(); virtual void vfn_07(); virtual void vfn_08();
    virtual void vfn_09(); virtual void vfn_0a(); virtual void vfn_0b(); virtual void vfn_0c();
    virtual void vfn_0d(); virtual void vfn_0e(); virtual void vfn_0f(); virtual void vfn_10();
    virtual void vfn_11(); virtual void vfn_12(); virtual void vfn_13(); virtual void vfn_14();
    virtual void vfn_15(); virtual void vfn_16(); virtual void vfn_17(); virtual void vfn_18();
    virtual void vfn_19(); virtual void vfn_1a(); virtual void vfn_1b(); virtual void vfn_1c();
    virtual void vfn_1d(); virtual void vfn_1e(); virtual void vfn_1f(); virtual void vfn_20();
    virtual void vfn_21(); virtual void vfn_22(); virtual void vfn_23(); virtual void vfn_24();
    virtual void vfn_25(); virtual void vfn_26(); virtual void vfn_27(); virtual void vfn_28();
    virtual void vfn_29(); virtual void vfn_2a(); virtual void vfn_2b(); virtual void vfn_2c();
    virtual void vfn_2d(); virtual void vfn_2e(); virtual void vfn_2f(); virtual void vfn_30();
    virtual void vfn_31(); virtual void vfn_32(); virtual void vfn_33(); virtual void vfn_34();
    virtual void vfn_35(); virtual void vfn_36(); virtual void vfn_37(); virtual void vfn_38();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);
};

class BSGeometry;

class BSFadeNode : public NiNode {
public:
    uint64_t unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88;
    uint64_t unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;
    uint64_t unkD0, unkD8, unkE0, unkE8, unkF0, unkF8, unk100;
    uint64_t uiFlags;
    uint64_t unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148;
    uint64_t unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198;
    float fCurrentFade;
    float fCurrentFadeTarget;
    uint32_t unk1A8;
    uint32_t unk1AC;
    uint32_t unk1B0;
    float fBoundRadius;
    uint32_t unk1B8;

    void OnVisibleFrameOnly();
};

class BSPortalGraph {
public:
    void AttachAlwaysRenderChild(NiAVObject* apChild);
};

class TESWorldSpace {
public:
    BSPortalGraph* GetPortalGraph();
};

class UI;
extern UI* DAT_1458d0898;

class UI {
public:
    static UI* QInstance() { return DAT_1458d0898; }
    bool GetMenuOpen(const BSFixedString& arName);
};

namespace InterfaceStrings {
    const BSFixedString& QFaderMenu();
}

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, uint64_t auiData, unsigned int auiSeed);
}

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
struct BSTScatterTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFirstFree;
    BSTScatterTableEntry<Key, Value>* pSentinel;
    void* pAllocator;
    BSTScatterTableEntry<Key, Value>* pEntries;

    const BSTScatterTableEntry<Key, Value>* GetAt(const BSTScatterTableEntry<Key, Value>* apEntries, unsigned int auiHash, const Key& arKey) const {
        const BSTScatterTableEntry<Key, Value>* pFound = 0;
        if (apEntries) {
            const BSTScatterTableEntry<Key, Value>* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool GetAt(const BSTScatterTableEntry<Key, Value>* apEntries, unsigned int auiHash, const Key& arKey, Value& arOut) const {
        const BSTScatterTableEntry<Key, Value>* pEntry = GetAt(apEntries, auiHash, arKey);
        bool bFound = (pEntry != 0);
        if (bFound) {
            arOut = pEntry->value;
        }
        return bFound;
    }

    bool GetAt(const Key& arKey, Value& arOut) const {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<uint64_t>(arKey), 0);
        return GetAt(pEntries, uiCRC, arKey, arOut);
    }
};

struct CombinedCellGeometryMap {
    uint64_t unk00, unk08, unk10, unk18;
    BSTScatterTable<BSGeometry*, NiPointer<BSFadeNode> >* pMap;

    bool GetClone(BSGeometry* apGeom, NiPointer<BSFadeNode>& arOut) const {
        return pMap->GetAt(apGeom, arOut);
    }
};

struct LOADED_CELL_DATA {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> kCombinedNodes;
    uint64_t unkD8, unkE0, unkE8, unkF0, unkF8, unk100, unk108, unk110;
    uint64_t unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150;
    uint64_t unk158, unk160, unk168, unk170, unk178, unk180;
    CombinedCellGeometryMap* pCombinedData;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0;
    BSPortalGraph* pPortalGraph;
};

class TESObjectCELL : public TESForm {
public:
    uint64_t unk20, unk28, unk30, unk38;
    uint8_t cCellFlags;
    uint8_t unk41;
    uint16_t unk42;
    uint32_t unk44;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    uint64_t unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0;
    TESWorldSpace* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;

    BSPortalGraph* GetPortalGraph() const {
        if (pLoadedData && pLoadedData->pPortalGraph)
            return pLoadedData->pPortalGraph;
        if (!(cCellFlags & 1) && pWorldSpace)
            return pWorldSpace->GetPortalGraph();
        return 0;
    }
};

struct FadeVisibilityState {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358;
    uint32_t uiFlags;

    bool IsFadeDisabled() const {
        return static_cast<bool>((uiFlags >> 1) & 1);
    }
};

extern bool DAT_1458d08b3;
extern FadeVisibilityState* DAT_145a73360;

// BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::Add<NiPointer<BSFadeNode>> (0x1403cd3c0),
// defined in-unit as in BSTArray.h so intra-TU alias analysis matches the original TU.
uint32_t FUN_1403cd3c0(BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>* apArray, NiPointer<BSFadeNode> aspItem) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(apArray);
    uint32_t uiIndex = apArray->AddUninitialized(functor, apArray->capacity, sizeof(NiPointer<NiNode>));
    if (uiIndex != 0xffffffffu) {
        NiNode* pNode = aspItem.get();
        if (pNode)
            pNode->IncRefCount();
        NiPointer<NiNode>* pSlot = &reinterpret_cast<NiPointer<NiNode>*>(apArray->data)[uiIndex];
        if (pSlot) {
            pSlot->m_pObject = pNode;
            if (pNode)
                pNode->IncRefCount();
        }
        if (pNode)
            pNode->DecRefCount();
    }
    return uiIndex;
}

struct lambda_27a7d64a6e564e677e0644a5f7a222ad {
    TESObjectCELL* pCell;
    uint32_t unk08;
    uint32_t* unk10;
    NiPointer<NiNode>* pspParent;

    BSVisit::BSVisitControl operator()(BSGeometry* apGeom) const;
};

// src: PC_PDB_2019 0x1403ca2c0
BSVisit::BSVisitControl lambda_27a7d64a6e564e677e0644a5f7a222ad::operator()(BSGeometry* apGeom) const {
    NiPointer<BSFadeNode> spFadeNode;
    pCell->pLoadedData->pCombinedData->GetClone(apGeom, spFadeNode);

    if (*pspParent) {
        (*pspParent)->AttachChild(spFadeNode, true);
    } else {
        pCell->GetPortalGraph()->AttachAlwaysRenderChild(spFadeNode);
    }

    if (!DAT_1458d08b3 && !DAT_145a73360->IsFadeDisabled() && !UI::QInstance()->GetMenuOpen(InterfaceStrings::QFaderMenu())) {
        spFadeNode->fCurrentFade = 0.0f;
        spFadeNode->fCurrentFadeTarget = 0.0f;
        spFadeNode->fBoundRadius = 1.0f;
        spFadeNode->unk1B8 = 0;
        spFadeNode->uiFlags &= ~0x2000000000ULL;
    } else {
        spFadeNode->fBoundRadius = 1.0f;
        spFadeNode->fCurrentFadeTarget = 1.0f;
        spFadeNode->fCurrentFade = 1.0f;
        spFadeNode->uiFlags |= 0x2000000000ULL;
    }

    spFadeNode->OnVisibleFrameOnly();
    FUN_1403cd3c0(&pCell->pLoadedData->kCombinedNodes, spFadeNode);
    return BSVisit::BSVisit_Continue;
}
}   // namespace f4m_1403ca2c0

// @f4 0x1403ca960
namespace f4m_1403ca960 {
class TESObjectCELL;
class BGSMaterialSwap;
class BGSStaticCollection;
class ExtraDataList;

struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long refCount;
};

class NiAVObject : public NiRefObject {
public:
  char pad[0x70 - 0x10];
  char local[0x34];
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(T *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  NiPointer(const NiPointer &o) {
    T *p = o.ptr;
    if (p)
      _InterlockedIncrement(&p->refCount);
    ptr = p;
  }
  ~NiPointer() {
    T *p = ptr;
    if (p && !_InterlockedDecrement(&p->refCount))
      p->DeleteThis();
  }
};

struct BSExtraData {
  char pad[0x18];
  unsigned char value;
};

class TESFormBase {
public:
  virtual ~TESFormBase();
  char pad[0x20];
};
class TESForm {
public:
  char pad[0x1a];
  unsigned char formType;
};

class TESObjectREFR {
public:
  virtual ~TESObjectREFR();
  virtual void vfunc01();
  virtual void vfunc02();
  virtual void vfunc03();
  virtual void vfunc04();
  virtual void vfunc05();
  virtual void vfunc06();
  virtual void vfunc07();
  virtual void vfunc08();
  virtual void vfunc09();
  virtual void vfunc0a();
  virtual void vfunc0b();
  virtual void vfunc0c();
  virtual void vfunc0d();
  virtual void vfunc0e();
  virtual void vfunc0f();
  virtual void vfunc10();
  virtual void vfunc11();
  virtual void vfunc12();
  virtual void vfunc13();
  virtual void vfunc14();
  virtual void vfunc15();
  virtual void vfunc16();
  virtual void vfunc17();
  virtual void vfunc18();
  virtual void vfunc19();
  virtual void vfunc1a();
  virtual void vfunc1b();
  virtual void vfunc1c();
  virtual void vfunc1d();
  virtual void vfunc1e();
  virtual void vfunc1f();
  virtual void vfunc20();
  virtual void vfunc21();
  virtual void vfunc22();
  virtual void vfunc23();
  virtual void vfunc24();
  virtual void vfunc25();
  virtual void vfunc26();
  virtual void vfunc27();
  virtual void vfunc28();
  virtual void vfunc29();
  virtual void vfunc2a();
  virtual void vfunc2b();
  virtual void vfunc2c();
  virtual void vfunc2d();
  virtual void vfunc2e();
  virtual void vfunc2f();
  virtual void vfunc30();
  virtual void vfunc31();
  virtual void vfunc32();
  virtual void vfunc33();
  virtual void vfunc34();
  virtual void vfunc35();
  virtual void vfunc36();
  virtual void vfunc37();
  virtual void vfunc38();
  virtual void vfunc39();
  virtual void vfunc3a();
  virtual void vfunc3b();
  virtual void vfunc3c();
  virtual void vfunc3d();
  virtual void vfunc3e();
  virtual void vfunc3f();
  virtual void vfunc40();
  virtual void vfunc41();
  virtual void vfunc42();
  virtual void vfunc43();
  virtual void vfunc44();
  virtual void vfunc45();
  virtual void vfunc46();
  virtual void vfunc47();
  virtual void vfunc48();
  virtual void vfunc49();
  virtual void vfunc4a();
  virtual void vfunc4b();
  virtual void vfunc4c();
  virtual void vfunc4d();
  virtual void vfunc4e();
  virtual void vfunc4f();
  virtual void vfunc50();
  virtual void vfunc51();
  virtual void vfunc52();
  virtual void vfunc53();
  virtual void vfunc54();
  virtual void vfunc55();
  virtual void vfunc56();
  virtual void vfunc57();
  virtual void vfunc58();
  virtual void vfunc59();
  virtual void vfunc5a();
  virtual void vfunc5b();
  virtual void vfunc5c();
  virtual void vfunc5d();
  virtual void vfunc5e();
  virtual void vfunc5f();
  virtual void vfunc60();
  virtual void vfunc61();
  virtual void vfunc62();
  virtual void vfunc63();
  virtual void vfunc64();
  virtual void vfunc65();
  virtual void vfunc66();
  virtual void vfunc67();
  virtual void vfunc68();
  virtual void vfunc69();
  virtual void vfunc6a();
  virtual void vfunc6b();
  virtual void vfunc6c();
  virtual void vfunc6d();
  virtual void vfunc6e();
  virtual void vfunc6f();
  virtual void vfunc70();
  virtual void vfunc71();
  virtual void vfunc72();
  virtual void vfunc73();
  virtual void vfunc74();
  virtual void vfunc75();
  virtual void vfunc76();
  virtual void vfunc77();
  virtual void vfunc78();
  virtual void vfunc79();
  virtual void vfunc7a();
  virtual void vfunc7b();
  virtual void vfunc7c();
  virtual void vfunc7d();
  virtual void vfunc7e();
  virtual void vfunc7f();
  virtual void vfunc80();
  virtual void vfunc81();
  virtual void vfunc82();
  virtual void vfunc83();
  virtual void vfunc84();
  virtual void vfunc85();
  virtual void vfunc86();
  virtual void vfunc87();
  virtual void SetState88(unsigned, bool);
  virtual void vfunc89();
  virtual void vfunc8a();
  virtual void vfunc8b();
  virtual NiAVObject *Get3D();
  char pad0[0x8];
  unsigned flags;
  bool Is4() const { return (flags >> 4) & 1; }
  unsigned formID;
  char pad1[0xe0 - 0x18];
  TESForm *baseForm;
  char pad2[0x100 - 0xe8];
  ExtraDataList *extra;
};

struct LandData {
  unsigned char flags;
};
class TESObjectLAND : public TESFormBase {
public:
  LandData data;
};
struct NoOpPreviousValueFunctor {};
struct ScatterTable {
  char pad[0x20];
  void *entries;
};
struct KeyData {
  char pad[0x20];
  ScatterTable table;
};
struct Arena {};
struct CollectedObjectData {
  char pad[0x40];
  Arena arena;
};
struct BTEntry {
  unsigned key;
  CollectedObjectData *value;
};
struct BTNode {
  BTEntry entries[10];
  BTNode *children[11];
  unsigned count;
};
struct BTree {
  char pad[0x10];
  BTNode *root;
};

extern bool FUN_140401320(TESObjectREFR const *self);
extern unsigned FUN_1403b7b30(TESObjectCELL *self, TESObjectREFR const &arRef, void *arMap);
extern void FUN_141b107a0(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
extern bool FUN_1400345a0(void *self, void *apTable, unsigned auiHashValue, unsigned const &aKey, unsigned const &aValue, NoOpPreviousValueFunctor &h);
extern void FUN_1400363d0(void *self);
extern void *FUN_1403dd400(void *self);
extern CollectedObjectData *FUN_1403d3970(void *self);
extern float FUN_1403f8540(TESObjectREFR const *self);
extern void FUN_1402fdd10(BGSStaticCollection *self, NiPointer<NiAVObject> &arOut, void *arProcess, bool abMergeShapes, bool abLOD);
extern void FUN_1401c8e20(NiAVObject *self, void const *arTrans);
extern void FUN_141ba3be0(NiAVObject *self, void *arData);
extern void FUN_1401952f0(void *self);
extern void FUN_140195230(void *self);
extern BGSMaterialSwap *FUN_14009ab80(ExtraDataList const *self);
extern void FUN_1400531b0(NiAVObject *ap3D, BGSMaterialSwap const *apSwap, float a, float b, void *task);
extern BSExtraData *FUN_140045ee0(TESObjectREFR const *self, unsigned char aType);
extern void FUN_14281ccc0(NiAVObject *apRoot, unsigned short ausTestRef);
extern void FUN_1403d1d90(NiAVObject *root, void *functor);
extern TESObjectLAND *FUN_1403b1530(TESObjectCELL *self);
extern void *FUN_1403056e0(void *self);
extern bool FUN_1403ddd80(void *self, unsigned const &arKey, CollectedObjectData *const &arValue);
extern const float DAT_142c48d68;
extern unsigned DAT_145c08ea0;
extern unsigned char DAT_1438488fc;
extern char DAT_1436d8ca8;
extern char DAT_1436d8cac;

struct CloneTableA {
  unsigned f0;
  unsigned f4;
  unsigned f8;
  unsigned fc;
  void *sentinel;
  void *alloc;
  void *entries;
  void *tail;
  CloneTableA() : f4(0), f8(0), fc(0), sentinel(&DAT_1436d8ca8), entries(0) {}
  ~CloneTableA() { FUN_140195230(this); }
};
struct CloneTableB {
  unsigned f0;
  unsigned f4;
  unsigned f8;
  unsigned fc;
  void *sentinel;
  void *alloc;
  void *entries;
  CloneTableB() : f4(0), f8(0), fc(0), sentinel(&DAT_1436d8cac), entries(0) {}
  ~CloneTableB() { FUN_1401952f0(this); }
};
struct CloningProcess {
  void *pad;
  CloneTableA a;
  CloneTableB b;
  unsigned g;
  unsigned char h;
  NiPoint3 scale;
  CloningProcess(float s) : g(DAT_145c08ea0), h(DAT_1438488fc) {
    scale.z = s;
    scale.y = s;
    scale.x = s;
  }
};
struct UpdateData {
  float time;
  void *p8;
  void *p10;
  unsigned d18;
};
struct PobjFunctor {
  CollectedObjectData **ppData;
};


class lambda_40eac6fc85b88dcc6c01940b4d9ba373 {
public:
  TESObjectCELL *cell;
  void *map;
  KeyData **pKeys;
  BTree *tree;
  void *arena;
  int operator()(TESObjectREFR *apRef) const;
};

static __forceinline bool FindData(BTree *t, unsigned key, CollectedObjectData *&out) {
  BTNode *node = t->root;
  while (node) {
    unsigned count = node->count;
    unsigned lo = 0, hi = count;
    while (lo < hi) {
      unsigned mid = (lo + hi) >> 1;
      if (key <= node->entries[mid].key)
        hi = mid;
      else
        lo = mid + 1;
    }
    if (hi < count && node->entries[hi].key == key) {
      out = node->entries[hi].value;
      return true;
    }
    node = node->children[hi];
  }
  return false;
}

static __forceinline unsigned HashOf(unsigned id) {
  unsigned crc;
  FUN_141b107a0(crc, id, 0);
  return crc;
}

// src: PC_PDB_2019 0x1403ca960
int lambda_40eac6fc85b88dcc6c01940b4d9ba373::operator()(TESObjectREFR *apRef) const {
  if (apRef && FUN_140401320(apRef)) {
    unsigned uikey = FUN_1403b7b30(cell, *apRef, map);
    ScatterTable &table = (*pKeys)->table;
    unsigned formId = apRef->formID;
    unsigned crc = HashOf(formId);
    NoOpPreviousValueFunctor noop;
    while (!FUN_1400345a0(&table, table.entries, crc, formId, uikey, noop))
      FUN_1400363d0(&table);
    CollectedObjectData *pobjdata;
    if (!FindData(tree, uikey, pobjdata)) {
      void *p = FUN_1403dd400(arena);
      pobjdata = p ? FUN_1403d3970(p) : 0;
    }
    NiPointer<NiAVObject> spref3D(apRef->Get3D());
    if (apRef->baseForm->formType == 0x25) {
      CloningProcess cloneData(FUN_1403f8540(apRef));
      FUN_1402fdd10((BGSStaticCollection *)apRef->baseForm, spref3D, &cloneData, false, false);
      if (spref3D.ptr) {
        UpdateData ud;
        ud.time = 0.0f;
        ud.p8 = 0;
        ud.p10 = 0;
        ud.d18 = 0;
        FUN_1401c8e20(spref3D.ptr, apRef->Get3D()->local);
        FUN_141ba3be0(spref3D.ptr, &ud);
      }
    }
    if (BGSMaterialSwap *swap = FUN_14009ab80(apRef->extra)) {
      FUN_1400531b0(spref3D.ptr, swap, DAT_142c48d68, DAT_142c48d68, 0);
      if (BSExtraData *e = FUN_140045ee0(apRef, 0x9a))
        FUN_14281ccc0(spref3D.ptr, e->value);
    }
    PobjFunctor f = {&pobjdata};
    FUN_1403d1d90(spref3D.ptr, &f);
    if (!apRef->Is4() || !FUN_1403b1530(cell) ||
        !&FUN_1403b1530(cell)->data ||
        !(FUN_1403b1530(cell)->data.flags & 0x20)) {
      if (void *slot = FUN_1403056e0(&pobjdata->arena)) {
        *(NiAVObject **)slot = spref3D.ptr;
        new (slot) NiPointer<NiAVObject>(spref3D);
      }
    }
    FUN_1403ddd80(tree, uikey, pobjdata);
    apRef->SetState88(0, true);
  }
  return 1;
}
}   // namespace f4m_1403ca960
