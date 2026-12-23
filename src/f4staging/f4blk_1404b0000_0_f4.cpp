// src/f4staging/f4blk_1404b0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1404b0270
namespace f4m_1404b0270 {
// src: PC_PDB_2019 0x1404b0270
// BGSListForm::~BGSListForm() (Shared/TESForms/Gameplay/BGSListForm.cpp): clears the list data, frees the form array,
// then the TESForm part.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    FUN_141b11250(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (TESForm, reduced; its destructor is out of line)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void ClearData();

    char unk08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BGSListForm)
class BGSListForm : public TESForm
{
public:
    virtual ~BGSListForm();
    virtual void ClearData();

    BSTArray<TESForm*, BSTArrayHeapAllocator> ArrayOfForms;                 // 20
    BSTArray<unsigned int, BSTArrayHeapAllocator>* pScriptAddedTempFormA;    // 38
    unsigned int iScriptAddedFormCount;                                      // 40
};

BGSListForm::~BGSListForm()
{
    ClearData();
}
}   // namespace f4m_1404b0270

// @f4 0x1404b03b0
namespace f4m_1404b03b0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's allocation context for the lifetime of the scope.
struct Unknown1404b03b0ContextScope {
    explicit Unknown1404b03b0ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown1404b03b0ContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// A plugin chunk type.  src: PC_PDB_2019 (CHUNK_ID)
enum CHUNK_ID {
    CHUNK_FULL = 0x4c4c5546,
    CHUNK_OBND = 0x444e424f,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414d56,
    CHUNK_OBTE = 0x4554424f,
    CHUNK_OBTL = 0x544c424f,
    CHUNK_OBML = 0x4c4d424f,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4e525450,
    CHUNK_LNAM = 0x4d414e4c
};

// The plugin file being read.  src: f4decomp_symbols.json (TESFile), PC_PDB_2019 (m_actualChunkSize)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint32_t unk2b0;
    CHUNK_ID m_currentchunkID;
    uint32_t m_actualChunkSize;
};

// A scrap-heap block freed when it goes out of scope.  src: f4decomp_symbols.json (MemoryManager::AutoScrapBuffer)
class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();

        void* pPtr;
    };
};

// src: f4decomp_symbols.json (BSFixedStringCS destructor)
class BSFixedStringCS {
public:
    ~BSFixedStringCS();

    const char* pString;
};

// src: f4decomp_symbols.json (BGSLocalizedString members)
class BGSLocalizedString : public BSFixedStringCS {
public:
    BGSLocalizedString();
    void LoadChunk(TESFile& arFile);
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

// src: PC_PDB_2019 TESForm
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
    uint64_t unk18;
};

// src: f4decomp_symbols.json (TESFullName::SetSparseFullName)
class TESFullName {
public:
    static void SetSparseFullName(TESForm* apForm, const BGSLocalizedString& arName);
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1404b03b0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<TESForm*>.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown1404b03b0Array {
    void Add(TESForm* const& item)
    {
        Unknown1404b03b0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(TESForm*));
        functor.vtable = DAT_142c496c8;
        TESForm** slot = static_cast<TESForm**>(allocator.data) + index;
        if (slot) {
            *slot = item;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSTArrayUInt;

// src: PC_PDB_2019 BGSListForm
class BGSListForm : public TESForm {
public:
    bool Load(TESFile* apFile);

    Unknown1404b03b0Array ArrayOfForms;
    BSTArrayUInt* pScriptAddedTempFormA;
    uint32_t iScriptAddedFormCount;
};

// Reads the list: the common form chunks and the form id of each entry (resolved later).
// src: PC_PDB_2019 0x1404b03b0
bool BGSListForm::Load(TESFile* apFile)
{
    Unknown1404b03b0ContextScope scope(0x62);
    LoadForm(apFile);
    SetInitialized(false);
    for (CHUNK_ID eChunk = apFile->GetTESChunk(); eChunk; eChunk = apFile->GetTESChunk()) {
        switch (eChunk) {
        case CHUNK_FULL: {
            BGSLocalizedString name;
            name.LoadChunk(*apFile);
            TESFullName::SetSparseFullName(this, name);
            break;
        }
        case CHUNK_OBND:
            Unk158(apFile);
            break;
        case CHUNK_EDID: {
            Unknown1404b03b0ContextScope editorScope(0x62);
            MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize, 8);
            char* pEditorID = static_cast<char*>(buffer.pPtr);
            apFile->GetChunkData(pEditorID, apFile->m_actualChunkSize);
            Unk1d8(pEditorID);
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(apFile);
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
        case CHUNK_LNAM: {
            uint32_t uiFormID = 0;
            apFile->GetChunkData(&uiFormID, 4);
            ArrayOfForms.Add(reinterpret_cast<TESForm*>(static_cast<uintptr_t>(uiFormID)));
            break;
        }
        }
        if (!apFile->NextChunk()) {
            break;
        }
    }
    return true;
}
}   // namespace f4m_1404b03b0

// @f4 0x1404b0ac0
namespace f4m_1404b0ac0 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);
class TESForm;
extern bool FUN_140153cc0(TESForm const *self);
extern unsigned FUN_1400b09c0(void *self, TESForm *const &aValue);
class TESForm {
public:
  struct Dispatch {
    void *beforeMark[13];
    void (*MarkAsModified)(TESForm *, unsigned);
    void *beforeReference[37];
    class TESObjectREFR *(*AsReference)(TESForm *);
  };
  Dispatch *vtable;
  void *SourceFiles;
  unsigned iFormFlags, iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
};

template <class T> class BSTArray {
public:
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;

  BSTArray() {
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
  }
  unsigned Find(const T &value) const {
    unsigned found = ~0u;
    for (unsigned i = 0; i < base.size && found == ~0u; ++i) {
      if (static_cast<T *>(allocator.data)[i] == value)
        found = i;
    }
    return found;
  }
  void Add(T value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    unsigned index =
        base.AddUninitialized(functor, allocator.capacity, sizeof(T));
    new (static_cast<T *>(allocator.data) + index) T(value);
  }
  static void *operator new(size_t size) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), size,
                         0, false);
  }
};
class BGSListForm : public TESForm {
  BSTArray<TESForm *> ArrayOfForms;
  BSTArray<unsigned> *pScriptAddedTempFormA;
  unsigned iScriptAddedFormCount;

public:
  void AddScriptAddedForm(TESForm *apAddedForm);
};

// src: PC_PDB_2019 0x1404b0ac0
void BGSListForm::AddScriptAddedForm(TESForm *apAddedForm) {
  TESForm *form = apAddedForm;
  if (!form)
    return;
  if (!form->vtable->AsReference(form) && !FUN_140153cc0(form)) {
    if (ArrayOfForms.Find(form) != ~0u)
      return;
    FUN_1400b09c0(&ArrayOfForms, apAddedForm);
    ++iScriptAddedFormCount;
    vtable->MarkAsModified(this, 0x80000000);
    return;
  } else {
    if (pScriptAddedTempFormA) {
      const unsigned id = form->iFormID;
      if (pScriptAddedTempFormA->Find(id) != ~0u)
        return;
    }
    if (!pScriptAddedTempFormA)
      pScriptAddedTempFormA = new BSTArray<unsigned>;
    pScriptAddedTempFormA->Add(form->iFormID);
  }
  ++iScriptAddedFormCount;
  vtable->MarkAsModified(this, 0x80000000);
}
}   // namespace f4m_1404b0ac0
