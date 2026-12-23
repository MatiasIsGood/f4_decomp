// src/f4staging/f4blk_140070000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140077740
namespace f4m_140077740 {
// Destroys a magic item: removes its effects, releases its preloaded file and frees its effect list.

// src: PC_PDB_2019 (class name)
class QueuedFile {
public:
    virtual void DeleteThis(uint32_t flags);

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis(1);
        }
    }

    uint32_t unk08;
    uint16_t unk0C;
    uint8_t unk0E;
    uint8_t cPriority;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
    uint32_t unk34;
};

// src: PC_PDB_2019 (class name)
struct BSTSmartPointerGamebryoRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRefCount(); }
    template <class T>
    static void Release(T* object) { object->DecRefCount(); }
};

// src: PC_PDB_2019 (class name)
template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object) {
            RefManager::Release(object);
        }
    }

    T* pObject;
};

void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

// src: PC_PDB_2019 (class name)
class BSFixedStringCS {
public:
    // src: PC_PDB_2019 0x141b427e0
    ~BSFixedStringCS();

    void* pString;
};

// src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};

// src: PC_PDB_2019 (class name)
class TESForm : public BaseFormComponent {
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// src: PC_PDB_2019 (class name)
class TESObject : public TESForm {
};

// src: PC_PDB_2019 (class name)
class TESBoundObject : public TESObject {
public:
    // src: PC_PDB_2019 0x140324400
    virtual ~TESBoundObject();

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
};

// src: PC_PDB_2019 (class name)
class TESFullName : public BaseFormComponent {
public:
    BSFixedStringCS sFullName;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase() {}
};

// src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 0x140140f30
    virtual ~BGSKeywordForm();

    uint64_t unk10;
    uint64_t unk18;
};

class EffectItem;
class EffectSetting;

// src: PC_PDB_2019 (layout)
class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm {
public:
    // src: PC_PDB_2019 0x140077740
    virtual ~MagicItem();

    // src: PC_PDB_2019 0x140078cf0
    void RemoveAllEffects();

    BSTArray<EffectItem*, BSTArrayHeapAllocator> listOfEffects;                 // 98
    int32_t iHostileCount;                                                      // B0
    EffectSetting* pAVEffectSetting;                                            // B8
    uint32_t uiPreloadCount;                                                    // C0
    BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount> spPreloadedItem;  // C8
};

// src: PC_PDB_2019 0x140077740
MagicItem::~MagicItem()
{
    RemoveAllEffects();
}
}   // namespace f4m_140077740

// @f4 0x140077e20
namespace f4m_140077e20 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, unsigned __int64, unsigned, bool);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);

enum CHUNK_ID { CHUNK_CTDA = 0x41445443, CHUNK_EFID = 0x44494645 };

class TESFile {
public:
  CHUNK_ID GetTESChunk();
  bool GetChunkData(void *apData, unsigned int auiMaxSize);
  bool NextChunk();
};

class TESForm {
public:
  virtual ~TESForm();
  static void AddCompileIndex(unsigned int &aiID, TESFile *apFile);
  static TESForm *GetFormByNumericID(unsigned int aiSearchID);
};
class EffectSetting : public TESForm {};

class EffectItem {
public:
  void *operator new(unsigned __int64 aSize) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, aSize, 0, false);
  }
  void operator delete(void *apMem) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, apMem, false);
  }
  EffectItem(EffectSetting *apEffectSetting, float afMagnitude, int aiArea,
             int aiDuration);
  ~EffectItem();
  bool Load(TESFile *apFile, const char *apSpellName);
  bool IsHostile();

  char data[0x28];
};

extern EffectItem *DAT_1458d04d0;

class MagicItem {
public:
  char boundObject[0xb0];
  int iHostileCount;
  void AddEffect(EffectItem *apEffect);
  void LoadEffectItemList(TESFile *apFile, const char *apSpellName);
};

// src: PC_PDB_2019 0x140077e20
void MagicItem::LoadEffectItemList(TESFile *apFile, const char *apSpellName) {
  switch (apFile->GetTESChunk()) {
  case CHUNK_EFID: {
    unsigned int ieffectID;
    apFile->GetChunkData(&ieffectID, 4);
    TESForm::AddCompileIndex(ieffectID, apFile);
    EffectSetting *pEffectSetting =
        dynamic_cast<EffectSetting *>(TESForm::GetFormByNumericID(ieffectID));
    if (pEffectSetting) {
      EffectItem *pEffect = new EffectItem(pEffectSetting, 0.0f, 0, 0);
      apFile->NextChunk();
      if (pEffect->Load(apFile, apSpellName)) {
        AddEffect(pEffect);
      } else {
        delete pEffect;
        pEffect = 0;
      }
      DAT_1458d04d0 = pEffect;
    }
    break;
  }
  case CHUNK_CTDA:
    if (DAT_1458d04d0) {
      DAT_1458d04d0->Load(apFile, apSpellName);
      if (DAT_1458d04d0->IsHostile())
        ++iHostileCount;
    }
    break;
  }
}
}   // namespace f4m_140077e20
