// src/f4staging/f4blk_1402d0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x1402d2810
namespace f4m_1402d2810 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's allocation context for the lifetime of the scope.
struct Unknown1402d2810ContextScope {
    explicit Unknown1402d2810ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown1402d2810ContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// A plugin chunk type.  src: PC_PDB_2019 (CHUNK_ID)
enum CHUNK_ID {
    CHUNK_OBND = 0x444e424f,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414d56,
    CHUNK_OBTE = 0x4554424f,
    CHUNK_OBTL = 0x544c424f,
    CHUNK_OBML = 0x4c4d424f,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4e525450,
    CHUNK_UNAM = 0x4d414e55,
    CHUNK_VNAM = 0x4d414e56,
    CHUNK_WNAM = 0x4d414e57,
    CHUNK_XNAM = 0x4d414e58,
    CHUNK_YNAM = 0x4d414e59,
    CHUNK_KSIZ = 0x5a49534b
};

// A form type.  src: PC_PDB_2019 (ENUM_FORM_ID)
enum ENUM_FORM_ID {
};

// A record header of a plugin file.  src: PC_PDB_2019 (FORM, 24 bytes)
struct Unknown1402d2810Form {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint32_t formVersion;
};

// The thread-safe file map of a plugin file: a BSTHashMap<unsigned int, TESFile*>.  src: PC_PDB_2019 (48 bytes)
struct Unknown1402d2810FileMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;
};

// The plugin file being read.  src: PC_PDB_2019 TESFile, f4decomp_symbols.json (TESFile methods)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);

    uint32_t m_lastError;
    TESFile* pThreadSafeParent;
    Unknown1402d2810FileMap ThreadSafeFileMap;
    void* spPageCache;
    void* m_pLockedFile;
    void* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    void* m_pCurrCell;
    uint32_t m_currRefOffset;
    Unknown1402d2810Form m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

// The engine heap.  src: f4decomp_symbols.json (MemoryManager::AutoScrapBuffer)
class MemoryManager {
public:
    // A scrap-heap block freed when it goes out of scope.
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();

        void* pPtr;
    };
};

namespace BGSMod {
namespace Template {
// src: f4decomp_symbols.json (BGSMod::Template::Items::Load)
class Items {
public:
    void Load(TESFile* apFile);
};
}
}

// A form read from a plugin.  src: PC_PDB_2019 TESForm, f4decomp_symbols.json (methods)
class TESForm {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158(TESFile* apFile);
    virtual void Unk160();
    virtual void Unk168(TESFile* apFile);
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8(const char* apEditorID);
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual BGSMod::Template::Items* Unk220();

    void LoadForm(TESFile* apFile);
    void SetInitialized(bool abInit);
    void LoadVMData(TESFile* apFile) const;
    void LoadSoundTagComponent(TESFile* apFile);

    uint64_t unk08;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};


// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1402d2810Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::SetAllocSize)
bool FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);

// The localized text of a rule.  src: PC_PDB_2019 BGSLocalizedString
class Unknown1402d2810Name {
public:
    void* unk00;
};

// A keyword list component.  src: PC_PDB_2019 BGSKeywordForm, f4decomp_symbols.json (BGSKeywordForm::Load)
class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();

    void Load(TESFile* apFile);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// One naming rule.  src: PC_PDB_2019 BGSInstanceNamingRules::RuleData
struct Unknown1402d2810Rule {
    Unknown1402d2810Name strText;
    BGSKeywordForm KeywordList;
    float fCompareVal;
    uint8_t ucPropertyBridgeArrayIndex;
    uint8_t ucOperator;
    uint16_t usIndex;
    bool bRevert;
};

// A BSTArray<BGSInstanceNamingRules::RuleData>.  src: PC_PDB_2019 BGSInstanceNamingRules::RuleSet
class Unknown1402d2810RuleSet {
public:
    Unknown1402d2810Rule& Last() { return static_cast<Unknown1402d2810Rule*>(allocator.data)[base.size - 1]; }

    // BSTArray<RuleData>::Add<TESFile&>: adds a rule read from the file.  src: f4decomp_symbols.json
    uint32_t FUN_1402d4590(TESFile& arFile);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The rules that build the names of weapon and armor instances.  src: PC_PDB_2019 BGSInstanceNamingRules
class BGSInstanceNamingRules : public TESForm {
public:
    bool Load(TESFile* apFile);

    ENUM_FORM_ID eType;
    Unknown1402d2810RuleSet pRuleSetA[10];
};

// Reads the naming rules: the common form chunks, the form type, then the rule sets and their rules.
// src: PC_PDB_2019 0x1402d2810
bool BGSInstanceNamingRules::Load(TESFile* apFile)
{
    LoadForm(apFile);
    SetInitialized(false);
    uint32_t uiRuleSetCount = 0;
    for (CHUNK_ID eChunk = apFile->GetTESChunk(); eChunk; eChunk = apFile->GetTESChunk()) {
        switch (eChunk) {
        case CHUNK_EDID: {
            Unknown1402d2810ContextScope scope(0x62);
            MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize, 8);
            char* pEditorID = static_cast<char*>(buffer.pPtr);
            apFile->GetChunkData(pEditorID, apFile->m_actualChunkSize);
            Unk1d8(pEditorID);
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(apFile);
            break;
        case CHUNK_OBND:
            Unk158(apFile);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBTL:
        case CHUNK_OBML: {
            BGSMod::Template::Items* pItems = Unk220();
            if (pItems) {
                pItems->Load(apFile);
            }
            break;
        }
        case CHUNK_STCP:
            LoadSoundTagComponent(apFile);
            break;
        case CHUNK_PTRN:
            Unk168(apFile);
            break;
        case CHUNK_UNAM: {
            uint32_t uint32IsGoodType = 0;
            apFile->GetChunkData(&uint32IsGoodType, sizeof(uint32IsGoodType));
            eType = static_cast<ENUM_FORM_ID>(uint32IsGoodType);
            break;
        }
        case CHUNK_VNAM: {
            uint32_t isize = 0;
            apFile->GetChunkData(&isize, sizeof(isize));
            if (uiRuleSetCount < 10) {
                Unknown1402d2810RuleSet& ruleSet = pRuleSetA[uiRuleSetCount++];
                Unknown1402d2810Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &ruleSet.allocator;
                FUN_141b10f40(&ruleSet.base, reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), ruleSet.allocator.capacity, isize, sizeof(Unknown1402d2810Rule));
                functor.vtable = DAT_142c496c8;
            }
            break;
        }
        case CHUNK_WNAM:
            if (uiRuleSetCount) {
                pRuleSetA[uiRuleSetCount - 1].FUN_1402d4590(*apFile);
            }
            break;
        case CHUNK_KSIZ:
            if (uiRuleSetCount) {
                pRuleSetA[uiRuleSetCount - 1].Last().KeywordList.Load(apFile);
            }
            break;
        case CHUNK_XNAM:
            if (uiRuleSetCount) {
                Unknown1402d2810RuleSet& ruleSet = pRuleSetA[uiRuleSetCount - 1];
                if (apFile->m_actualChunkSize == 6) {
                    apFile->GetChunkData(&ruleSet.Last().fCompareVal, 6);
                }
            }
            break;
        case CHUNK_YNAM:
            if (uiRuleSetCount) {
                apFile->GetChunkData(&pRuleSetA[uiRuleSetCount - 1].Last().usIndex, sizeof(uint16_t));
            }
            break;
        }
        if (!apFile->NextChunk()) {
            break;
        }
    }
    return true;
}
}   // namespace f4m_1402d2810

// @f4 0x1402d2e30
namespace f4m_1402d2e30 {
extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char *lpFileName);

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *current = ptr;
    if (current)
      current->release();
  }
  T *operator->() const { return ptr; }
  operator bool() const { return ptr != 0; }
};

namespace BSResource {
class Stream {
public:
  virtual ~Stream();
  virtual unsigned DoOpen();
  virtual void DoClose();
  long uiTotalSize;
  long flags;
  unsigned Open() {
    long previous;
    do {
      previous = flags;
    } while (_InterlockedCompareExchange(&flags, previous | 8, previous) != previous);
    return DoOpen();
  }
  void Close() {
    long previous;
    do {
      previous = flags;
    } while (_InterlockedCompareExchange(&flags, previous & ~14, previous) != previous);
    DoClose();
  }
  void release() {
    long value = flags, next, previous;
    do {
      previous = value;
      next = previous - 0x1000;
      value = _InterlockedCompareExchange(&flags, next, previous);
    } while (value != previous);
    if (!(next & 0xfffff000))
      delete this;
  }
};
typedef BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;
}

extern int FUN_141b7d440(const char *apNameText, BSResource::StreamPtr &arpResult, bool abWriteable, void *apOptionalStart);

class BGSInstanceNamingRules;
struct ExportVisitor {
  BSResource::StreamPtr *pStream;
};
extern int FUN_1402d3de0(ExportVisitor *self, const BGSInstanceNamingRules *apRules);

class BSTIteratorBase {
public:
  ~BSTIteratorBase() {}
};
template <class T> struct ArrayIterator : BSTIteratorBase {
  T *current;
  ArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  bool operator!=(const ArrayIterator &rhs) const { return current != rhs.current; }
  void operator++() { ++current; }
};
template <class T, class Allocator> class BSTArrayT : public Allocator, public BSTArrayBase {
public:
  ArrayIterator<T> begin() {
    T *first = 0;
    if (size)
      first = static_cast<T *>(data);
    return first;
  }
  ArrayIterator<T> end() { return !size ? 0 : static_cast<T *>(data) + size; }
};

struct DataHandlerState {
  char state[0xe30];
  BSTArrayT<BGSInstanceNamingRules *, BSTArrayHeapAllocator> kNamingRulesA;
};
extern DataHandlerState *DAT_1458cf080;

class BGSInstanceNamingRules {
public:
  static void Export();
};

// src: PC_PDB_2019 0x1402d2e30
void BGSInstanceNamingRules::Export() {
  char pfilename[260];
  strcpy_s(pfilename, sizeof(pfilename), "INRExport.txt");
  DeleteFileA(pfilename);
  BSResource::StreamPtr spStream;
  FUN_141b7d440(pfilename, spStream, true, 0);
  if (spStream) {
    if (spStream->Open() == 0) {
      ExportVisitor kVisitor = {&spStream};
      for (BGSInstanceNamingRules *pRules : DAT_1458cf080->kNamingRulesA) {
        if (pRules && !FUN_1402d3de0(&kVisitor, pRules))
          break;
      }
    }
    spStream->Close();
  }
}
}   // namespace f4m_1402d2e30
