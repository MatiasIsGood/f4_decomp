// src/f4staging/f4blk_140490000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1404968a0
namespace f4m_1404968a0 {
// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// The memory contexts allocations are filed under. Only the one this function uses is listed; its name is reasoned.
enum MEM_CONTEXT
{
    MEM_CONTEXT_SKY_CELL = 0x67
};

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
// src: shared symbol map ??0AutoMemContext@@QEAA@W4MEM_CONTEXT@@_NPEBDH@Z (the constructor, which the game inlines
// here). Its last three parameters leave no code in this build, so their defaults are reasoned.
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool = false, const char* = 0, int = 0) : uiPreviousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

class TESWorldSpace;

// A cell; only what creating the sky cell touches is declared.  src: PC_PDB_2019 (size 0xF0)
class TESObjectCELL
{
public:
    TESObjectCELL();                                    // 0x1403acbd0

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pv) { MemoryManager::Instance().Deallocate(pv, false); }

    void SetInterior(bool abInterior);                  // 0x1403b5540
    void CreateCellData();                              // 0x1403aff30
    void SetWorldSpace(TESWorldSpace* apWorld);         // 0x1403bb640

    char cFormHeader[0x10];                             // 0x00 TESForm: vtable, source files
    uint32_t iFormFlags;                                // 0x10 TESForm::iFormFlags
    char cCellData[0xF0 - 0x14];                        // 0x14 the rest of TESForm and the cell
};

// A world space; only what this function reads is declared.  src: PC_PDB_2019 (names and offsets)
class TESWorldSpace
{
public:
    // What a child world space takes from its parent: one bit each in sParentUseFlags.
    enum PARENT_USE_FLAG
    {
        PARENT_USE_LAND = 0,
        PARENT_USE_LOD = 1,
        PARENT_USE_MAP = 2,
        PARENT_USE_WATER = 3,
        PARENT_USE_CLIMATE = 4,
        PARENT_USE_IMAGE_SPACE = 5,
        PARENT_USE_SKY_CELL = 6
    };

    TESObjectCELL* GetSkyCell();

    // The parent world when this one takes eFlag's data from it (or for a flag out of range), else null. The game
    // keeps a copy at 0x1404935a0 and inlines it here.
    TESWorldSpace* GetParentWorld(PARENT_USE_FLAG eFlag) const
    {
        if (pParentWorld && static_cast<uint32_t>(eFlag) <= PARENT_USE_SKY_CELL && !(sParentUseFlags & static_cast<uint8_t>(1 << eFlag)))
            return 0;
        return pParentWorld;
    }

    char cFormData[0x88];                               // 0x00 TESForm, TESFullName, TESTexture, CellMap, ...
    uint8_t cFlags;                                     // 0x88
    uint16_t sParentUseFlags;                           // 0x8A
    char cWorldData[0x110 - 0x8C];                      // 0x8C cWorldFlags, FixedCenter, the ref maps
    TESObjectCELL* pSkyCell;                            // 0x110
    char cLocationData[0x188 - 0x118];                  // 0x118 LocationMap, TeleportDoorCache, portal and multibound data
    TESWorldSpace* pParentWorld;                        // 0x188
};

// src: PC_PDB_2019 0x1404968a0
// The world's sky cell: the parent's when this world uses its parent's sky, else its own, created on first use.
TESObjectCELL* TESWorldSpace::GetSkyCell()
{
    AutoMemContext kMemContext(MEM_CONTEXT_SKY_CELL);
    TESObjectCELL* pResult = pSkyCell;
    if (!pResult)
    {
        TESWorldSpace* pParent = GetParentWorld(PARENT_USE_SKY_CELL);
        if (pParent)
        {
            pResult = pParent->GetSkyCell();
        }
        else
        {
            TESObjectCELL* pCell = new TESObjectCELL();
            pCell->SetInterior(false);
            pCell->iFormFlags |= 0x2000;
            pCell->CreateCellData();
            pCell->SetWorldSpace(this);
            pSkyCell = pCell;
            pResult = pCell;
        }
    }
    return pResult;
}
}   // namespace f4m_1404968a0

// @f4 0x140496a30
namespace f4m_140496a30 {
class BSScrapArrayAllocator {
public:
  void Deallocate();
  void *pHeap;
  void *data;
  uint32_t capacity;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ScrapArrayFunctor {
  const void *const *vtable;
  BSScrapArrayAllocator *allocator;
};
extern const void *DAT_142c49db8[]; // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable
extern const void *DAT_142c496c8[]; // BSTArrayBase::IAllocatorFunctor vtable

extern void FUN_141b10d00(BSTArrayBase *self);
extern void FUN_141b10fc0(BSTArrayBase *self);
extern bool FUN_141b10d50(BSTArrayBase *self, const BSTArrayBase::IAllocatorFunctor &arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);

class TESForm {
public:
  char pad00[0x14];
  uint32_t formID;
};
class TESObjectCELL : public TESForm {};
class TESWorldSpace : public TESForm {
public:
  char pad18[0x8a - 0x18];
  unsigned short sParentUseFlags;
  TESObjectCELL *GetSkyCell();
  static void SaveAllSkyCellIDs(class BGSSaveGameBuffer *apSaveGameBuffer);
};

struct FormArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;
  TESForm **begin() {
    TESForm **p = 0;
    if (base.size)
      p = static_cast<TESForm **>(allocator.data);
    return p;
  }
  TESForm **end() {
    TESForm **p;
    if (!base.size)
      p = 0;
    else
      p = static_cast<TESForm **>(allocator.data) + base.size;
    return p;
  }
};
class TESDataHandler {
public:
  char pad00[0x68];
  FormArray formArrays[0x80];
  unsigned int GetSizeOfFormList(unsigned char aeType);
};
extern TESDataHandler *DAT_1458cf080;

class BGSSaveGameBuffer {
public:
  void SaveVariableSizedValue(unsigned int aiVariableValue);
  void SaveFormID(const TESForm *apForm, unsigned int aiUnusuedMetaDataArg);
  void SaveFormID(unsigned int aiFormID, unsigned int aiUnusuedMetaDataArg);
};

struct SkyCellSaveData {
  TESWorldSpace *pWorldSpace;
  uint32_t uiSkyCellID;
  SkyCellSaveData() : pWorldSpace(0), uiSkyCellID(0) {}
};

struct SkyCellSaveArray {
  BSScrapArrayAllocator allocator;
  BSTArrayBase base;
  SkyCellSaveData *Data() const { return static_cast<SkyCellSaveData *>(allocator.data); }
  explicit SkyCellSaveArray(unsigned int auiCount) {
    allocator.pHeap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    FUN_141b10d00(&base);
    ScrapArrayFunctor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = &allocator;
    base.size = 0;
    if (FUN_141b10d50(&base, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), auiCount, sizeof(SkyCellSaveData)) && auiCount) {
      SkyCellSaveData *p = Data();
      for (unsigned int i = 0; i < auiCount; ++i)
        new (&p[i]) SkyCellSaveData;
      base.size = auiCount;
    }
  }
  ~SkyCellSaveArray() {
    if (allocator.data) {
      allocator.Deallocate();
      base.size = 0;
    }
    FUN_141b10fc0(&base);
  }
  void Push(const SkyCellSaveData &arItem) {
    ScrapArrayFunctor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), allocator.capacity, sizeof(SkyCellSaveData));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff)
      new (&Data()[index]) SkyCellSaveData(arItem);
  }
};

// src: PC_PDB_2019 0x140496a30
void TESWorldSpace::SaveAllSkyCellIDs(BGSSaveGameBuffer *apSaveGameBuffer) {
  SkyCellSaveArray savedataA(DAT_1458cf080->GetSizeOfFormList(0x4a));
  FormArray &worlds = DAT_1458cf080->formArrays[0x4a];
  for (TESForm **pIter = worlds.begin(), **pEnd = worlds.end(); pIter != pEnd; ++pIter) {
    TESWorldSpace *pWorldSpace = static_cast<TESWorldSpace *>(*pIter);
    if (pWorldSpace) {
      TESObjectCELL *pSkyCell = pWorldSpace->GetSkyCell();
      if (pSkyCell && !(pWorldSpace->sParentUseFlags & 0x40)) {
        SkyCellSaveData data;
        data.pWorldSpace = pWorldSpace;
        data.uiSkyCellID = pSkyCell->formID;
        savedataA.Push(data);
      }
    }
  }
  unsigned int uiCount = savedataA.base.size;
  apSaveGameBuffer->SaveVariableSizedValue(uiCount);
  for (unsigned int i = 0; i < uiCount; ++i) {
    SkyCellSaveData *pData = savedataA.Data();
    apSaveGameBuffer->SaveFormID(pData[i].pWorldSpace, 0);
    apSaveGameBuffer->SaveFormID(pData[i].uiSkyCellID, 0);
  }
}
}   // namespace f4m_140496a30

// @f4 0x140496c20
namespace f4m_140496c20 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;

    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
    void Deallocate() throw();
};

extern void FUN_141b10d00(BSTArrayBase*) throw();
extern void FUN_141b10fc0(BSTArrayBase*) throw();
extern bool FUN_14049e6d0(void* self, unsigned aiNewSize) throw();

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { FUN_141b10d00(this); }
    ~BSTArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    bool SetSize(unsigned aiNewSize) { return FUN_14049e6d0(this, aiNewSize); }
    T* GetData() { return static_cast<T*>(pBuffer); }
    T& operator[](unsigned aiIndex) { return GetData()[aiIndex]; }
};

class TESForm {
public:
    virtual void Pad00();
    virtual void Pad01();
    virtual void Pad02();
    virtual void Pad03();
    virtual void Pad04();
    virtual void Pad05();
    virtual void Pad06();
    virtual void Pad07();
    virtual void Pad08();
    virtual void Pad09();
    virtual void Pad0a();
    virtual void Pad0b();
    virtual void Pad0c();
    virtual void Pad0d();
    virtual void Pad0e();
    virtual void Pad0f();
    virtual void Pad10();
    virtual void Pad11();
    virtual void Pad12();
    virtual void Pad13();
    virtual void Pad14();
    virtual void Pad15();
    virtual void Pad16();
    virtual void Pad17();
    virtual void Pad18();
    virtual void Pad19();
    virtual void Pad1a();
    virtual void Pad1b();
    virtual void Pad1c();
    virtual void Pad1d();
    virtual void Pad1e();
    virtual void Pad1f();
    virtual void Pad20();
    virtual void Pad21();
    virtual void Pad22();
    virtual void Pad23();
    virtual void Pad24();
    virtual void Pad25();
    virtual void Pad26();
    virtual void Pad27();
    virtual void Pad28();
    virtual void Pad29();
    virtual void Pad2a();
    virtual void Pad2b();
    virtual void Pad2c();
    virtual void Pad2d();
    virtual void Pad2e();
    virtual void Pad2f();
    virtual void Pad30();
    virtual void Pad31();
    virtual void Pad32();
    virtual void Pad33();
    virtual void Pad34();
    virtual void Pad35();
    virtual void Pad36();
    virtual void Pad37();
    virtual void Pad38();
    virtual void Pad39();
    virtual void Pad3a();
    virtual void Pad3b();
    virtual void Pad3c();
    virtual void Pad3d();
    virtual void Pad3e();
    virtual void Pad3f();
    virtual void Pad40();
    virtual void SetFormID(unsigned aiFormID, bool abUpdateFile);
    static TESForm* GetFormByNumericID(unsigned aiSearchID) throw();
};
class TESObjectCELL : public TESForm {
};
class BGSLoadGameBuffer {
public:
    unsigned LoadVariableSizedValue() throw();
    bool LoadFormID(unsigned& aiFormID) throw();
};
class BGSSaveLoadGame {
public:
    void ClearFormID(unsigned aiFormID) throw();
    void ClearChanges(unsigned aiFormID) throw();
};
extern BGSSaveLoadGame* DAT_145a73360;

class TESWorldSpace : public TESForm {
public:
    char pad08[0x80];
    unsigned char cFlags;
    unsigned short sParentUseFlags;
    TESObjectCELL* GetSkyCell() throw();
    static void LoadAllSkyCellIDs(BGSLoadGameBuffer* apLoadGameBuffer);
};

namespace {
struct WorldSkyCellSaveData {
    TESWorldSpace* pWorld;
    unsigned uiSkyCellID;
};
}

// src: PC_PDB_2019 0x140496c20
void TESWorldSpace::LoadAllSkyCellIDs(BGSLoadGameBuffer* apLoadGameBuffer)
{
    BSTArray<WorldSkyCellSaveData, BSScrapArrayAllocator> savedataA;
    unsigned uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    savedataA.SetSize(uiCount);
    for (unsigned i = 0; i < uiCount; ++i) {
        WorldSkyCellSaveData& data = savedataA[i];
        unsigned uiFormID = 0;
        apLoadGameBuffer->LoadFormID(uiFormID);
        data.pWorld = dynamic_cast<TESWorldSpace*>(TESForm::GetFormByNumericID(uiFormID));
        apLoadGameBuffer->LoadFormID(data.uiSkyCellID);
    }
    unsigned uiSize = savedataA.size;
    for (unsigned i = 0; i < uiSize; ++i) {
        TESWorldSpace* pWorld = savedataA[i].pWorld;
        if (pWorld && !(pWorld->sParentUseFlags & 0x40))
            pWorld->GetSkyCell()->SetFormID(0, true);
    }
    for (unsigned i = 0; i < uiSize; ++i) {
        if (savedataA[i].pWorld && !(savedataA[i].pWorld->sParentUseFlags & 0x40)) {
            DAT_145a73360->ClearFormID(savedataA[i].uiSkyCellID);
            DAT_145a73360->ClearChanges(savedataA[i].uiSkyCellID);
            savedataA[i].pWorld->GetSkyCell()->SetFormID(savedataA[i].uiSkyCellID, true);
        }
    }
}
}   // namespace f4m_140496c20
