// src/f4staging/f4blk_1402f0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1402f8410
namespace f4m_1402f8410 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_141b10fc0(BSTArrayBase*) throw();
void FUN_141b11250(BSTArrayHeapAllocator*) throw();

struct ScopedMemoryContext_1402f8410
{
    explicit ScopedMemoryContext_1402f8410(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1402f8410() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct StoredArray_1402f8410 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~StoredArray_1402f8410() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        FUN_141b10fc0(&entries);
        FUN_141b11250(&allocator);
    }
};

class TESForm_FUN_140152030
{
public:
    virtual ~TESForm_FUN_140152030();

    char pad08[0x20 - 0x8];
};

// src: RTTI (vtable ??_7BGSOutfit@@6B@)
class BGSOutfit : public TESForm_FUN_140152030
{
public:
    virtual ~BGSOutfit();

    StoredArray_1402f8410 items;    // 0x20
};

BGSOutfit::~BGSOutfit()
{
    StoredArray_1402f8410* a = &items;
    {
        ScopedMemoryContext_1402f8410 scope(0x62);
        if (a->allocator.data) {
            a->allocator.Deallocate();
            a->entries.size = 0;
        }
    }
}
}   // namespace f4m_1402f8410

// @f4 0x1402f84c0
namespace f4m_1402f84c0 {
// The thread-local dword at TLS offset 0x9C0.  src: reasoned name
// (the slot ScopedThreadValue swaps; DAT_146a8c9c0 is the .tls template slot)
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

// Saves the thread marker and replaces it for the object's lifetime.
// src: reasoned name (the engine's scoped thread value)
struct ScopedThreadValue {
    uint32_t saved;  // 0x00

    explicit ScopedThreadValue(uint32_t value)
    {
        uint32_t* address = &DAT_146a8c9c0;
        saved = *address;
        *address = value;
    }

    ~ScopedThreadValue()
    {
        DAT_146a8c9c0 = saved;
    }
};

// The pointer array the outfit keeps at +0x20.  src: reasoned name
struct Array {
    BSTArrayHeapAllocator alloc;  // 0x00
    BSTArrayBase base;            // 0x10
};

// The outfit whose array is released.  src: pack owner (BGSOutfit, vtable slot 8)
struct BGSOutfit {
    uint8_t pad000[0x20];  // 0x00
    Array array;           // 0x20
};

// Swaps the thread marker and releases the outfit's array block.
// src: reasoned name (BGSOutfit vtable slot 8)
void FUN_1402f84c0(BGSOutfit* self)
{
    ScopedThreadValue guard(0x62);

    Array* array = &self->array;
    if (array->alloc.data)
    {
        array->alloc.Deallocate();
        array->base.size = 0;
    }
}
}   // namespace f4m_1402f84c0

// @f4 0x1402f8530
namespace f4m_1402f8530 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's allocation context for the lifetime of the scope.
struct Unknown1402f8530ContextScope {
    explicit Unknown1402f8530ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown1402f8530ContextScope() { DAT_146a8c9c0 = saved; }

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
    CHUNK_INAM = 0x4d414e49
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

// A thread's scrap heap.  src: f4decomp_symbols.json
class ScrapHeap {
public:
    void* Allocate(size_t auiSize, size_t auiAlignment);
    void Deallocate(void* apMemory);
};

// The engine's memory manager.  src: f4decomp_symbols.json
class MemoryManager {
public:
    // A scrap-heap block freed when it goes out of scope.  src: f4decomp_symbols.json (MemoryManager::AutoScrapBuffer)
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();

        void* pPtr;
    };

    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static MemoryManager& GetSingleton();
};

// The memory manager and its init state.  src: f4decomp_symbols.json
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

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
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1402f8530Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, const Unknown1402f8530Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray<TESForm*, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (BSTArray layout)
class Unknown1402f8530FormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Reserve(uint32_t auiCount)
    {
        uint32_t newSize = size + auiCount;
        if (newSize > capacity) {
            Unknown1402f8530Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = this;
            FUN_141b10f40(this, functor, capacity, newSize, sizeof(TESForm*));
            functor.vtable = DAT_142c496c8;
        }
    }
};

// An outfit: the list of items it puts on an actor.  src: PC_PDB_2019 BGSOutfit
class BGSOutfit : public TESForm {
public:
    bool Load(TESFile* apFile);

    Unknown1402f8530FormArray OutfitItemA;
};

// Reads the outfit: the common form chunks and the form IDs of its items, resolved later.  src: PC_PDB_2019 0x1402f8530
bool BGSOutfit::Load(TESFile* apFile)
{
    Unknown1402f8530ContextScope contextScope(0x62);
    LoadForm(apFile);
    SetInitialized(false);
    for (CHUNK_ID eChunk = apFile->GetTESChunk(); eChunk; eChunk = apFile->GetTESChunk()) {
        switch (eChunk) {
        case CHUNK_OBND:
            Unk158(apFile);
            break;
        case CHUNK_EDID: {
            Unknown1402f8530ContextScope editorScope(0x62);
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
        case CHUNK_INAM: {
            uint32_t uiChunkSize = apFile->m_actualChunkSize;
            uint32_t uiCount = uiChunkSize >> 2;
            uint32_t* pFormIDs = static_cast<uint32_t*>(MemoryManager::GetSingleton().GetThreadScrapHeap()->Allocate(uiChunkSize, 8));
            apFile->GetChunkData(pFormIDs, uiCount * 4);
            Unknown1402f8530FormArray& items = OutfitItemA;
            items.Reserve(uiCount);
            for (uint32_t i = 0; i < uiCount; ++i) {
                TESForm* pItem = reinterpret_cast<TESForm*>(static_cast<uintptr_t>(pFormIDs[i]));
                Unknown1402f8530Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &items;
                uint32_t index = items.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), items.capacity, sizeof(TESForm*));
                functor.vtable = DAT_142c496c8;
                TESForm** pSlot = static_cast<TESForm**>(items.data) + index;
                if (pSlot) {
                    *pSlot = pItem;
                }
            }
            MemoryManager::GetSingleton().GetThreadScrapHeap()->Deallocate(pFormIDs);
            break;
        }
        }
        if (!apFile->NextChunk()) {
            break;
        }
    }
    return true;
}
}   // namespace f4m_1402f8530

// @f4 0x1402f8880
namespace f4m_1402f8880 {
class TESFile;

enum FormType {
    kFormTypeArmor = 0x1D,
    kFormTypeLeveledItem = 0x38,
};

class TESForm {
public:
    virtual void InitItemImpl();
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
    static TESForm* GetFormByNumericID(uint32_t formID);

protected:
    bool IsInitialized() const { return (formFlags >> 3) & 1; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

public:
    FormType GetFormType() const { return static_cast<FormType>(formType); }
};

void SetDwordBitAt10Mask8(uint32_t* form, bool initialized);

enum MEM_CONTEXT { kFormMemoryContext = 0x62 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    MEM_CONTEXT previous;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

    void Remove(uint32_t index) {
        if (this->size == 1) {
            if (this->data)
                this->size = 0;
        } else {
            void* items = this->data;
            this->MoveItems(items, index, index + 1, this->size - index - 1, sizeof(T));
            --this->size;
        }
    }
};

class BGSOutfit : public TESForm {
public:
    virtual void InitItemImpl();

private:
    BSTArray<TESForm*> OutfitItemA;
};

// src: PC_PDB_2019 0x1402f8880
void BGSOutfit::InitItemImpl() {
    AutoMemContext memoryContext(kFormMemoryContext);
    if (!IsInitialized()) {
        for (uint32_t index = 0; index < OutfitItemA.size; ++index) {
            uint32_t uitempint = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(OutfitItemA[index]));
            TESFile* file = GetFile(-1);
            AddCompileIndex(uitempint, file);
            TESForm* item = GetFormByNumericID(uitempint);
            if (item) {
                switch (item->GetFormType()) {
                case kFormTypeArmor:
                case kFormTypeLeveledItem:
                    OutfitItemA[index] = item;
                    continue;
                default:
                    break;
                }
            }
            OutfitItemA.Remove(index);
            --index;
        }
        SetDwordBitAt10Mask8(reinterpret_cast<uint32_t*>(static_cast<TESForm*>(this)), true);
    }
}
}   // namespace f4m_1402f8880

// @f4 0x1402f8a40
namespace f4m_1402f8a40 {
// The constructor of ConcreteObjectFormFactory<BGSOutfit, 128, 83, 1>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 128 (0x80); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSOutfit;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1402f8a40 {
public:
    IFormFactory_1402f8a40(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1402f8a40();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1402f8a40* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1402f8a40 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1402f8a40(a_name) { FUN_140151bd0(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSOutfit, 128, 83, 1>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1402f8a40

// @f4 0x1402f8ab0
namespace f4m_1402f8ab0 {
// The destructor of ConcreteFormFactory<BGSOutfit, 128>: clears the factory slot of form type 128 (0x80), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1402f8ab0 {
public:
    virtual ~FormFactoryBase_1402f8ab0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSOutfit;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1402f8ab0 {
public:
    void FUN_1402f8ab0();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1402f8ab0()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSOutfit, 128>::FUN_1402f8ab0();
}   // namespace f4m_1402f8ab0

// @f4 0x1402f8e60
namespace f4m_1402f8e60 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct TESFile {
    int64_t field_0000;
    int64_t field_0008;
    int64_t field_0010;
    int64_t field_0018;
    int64_t field_0020;
    int64_t field_0028;
    int64_t field_0030;
    int64_t field_0038;
    int64_t field_0040;
    int64_t field_0048;
    int64_t field_0050;
    int64_t field_0058;
    int64_t field_0060;
    int64_t field_0068;
    int64_t field_0070;
    int64_t field_0078;
    int64_t field_0080;
    int64_t field_0088;
    int64_t field_0090;
    int64_t field_0098;
    int64_t field_00a0;
    int64_t field_00a8;
    int64_t field_00b0;
    int64_t field_00b8;
    int64_t field_00c0;
    int64_t field_00c8;
    int64_t field_00d0;
    int64_t field_00d8;
    int64_t field_00e0;
    int64_t field_00e8;
    int64_t field_00f0;
    int64_t field_00f8;
    int64_t field_0100;
    int64_t field_0108;
    int64_t field_0110;
    int64_t field_0118;
    int64_t field_0120;
    int64_t field_0128;
    int64_t field_0130;
    int64_t field_0138;
    int64_t field_0140;
    int64_t field_0148;
    int64_t field_0150;
    int64_t field_0158;
    int64_t field_0160;
    int64_t field_0168;
    int64_t field_0170;
    int64_t field_0178;
    int64_t field_0180;
    int64_t field_0188;
    int64_t field_0190;
    int64_t field_0198;
    int64_t field_01a0;
    int64_t field_01a8;
    int64_t field_01b0;
    int64_t field_01b8;
    int64_t field_01c0;
    int64_t field_01c8;
    int64_t field_01d0;
    int64_t field_01d8;
    int64_t field_01e0;
    int64_t field_01e8;
    int64_t field_01f0;
    int64_t field_01f8;
    int64_t field_0200;
    int64_t field_0208;
    int64_t field_0210;
    int64_t field_0218;
    int64_t field_0220;
    int64_t field_0228;
    int64_t field_0230;
    int64_t field_0238;
    int64_t field_0240;
    int64_t field_0248;
    int64_t field_0250;
    int64_t field_0258;
    int64_t field_0260;
    int64_t field_0268;
    int64_t field_0270;
    int64_t field_0278;
    int64_t field_0280;
    int64_t field_0288;
    int64_t field_0290;
    int64_t field_0298;
    int64_t field_02a0;
    int64_t field_02a8;
    int64_t field_02b0;
    uint32_t field_02b8;
};

struct ScrapBufferHolder {
    void* buffer;
};

struct ScopedTag {
    uint32_t saved;
    ScopedTag() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x62; }
    ~ScopedTag() { DAT_146a8c9c0 = saved; }
};

struct ChunkHandler {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43(TESFile* file);
    virtual void Slot44();
    virtual void Slot45(TESFile* file);
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59(void* buffer);
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void* Slot68();
};

void FUN_140154520(ChunkHandler* object, TESFile* file);
void FUN_140153d70(ChunkHandler* object, uint32_t flags);
int32_t FUN_1401316e0(TESFile* file);
bool FUN_140131730(TESFile* file);
void FUN_141b0ecc0(ScrapBufferHolder* holder, uint32_t size, uint32_t alignment);
void FUN_141b0ed40(ScrapBufferHolder* holder);
void FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void FUN_140154230(ChunkHandler* object, TESFile* file);
void FUN_1401544d0(ChunkHandler* object, TESFile* file);
void FUN_140051400(void* result, TESFile* file);

// Walks the chunks of a record and dispatches each one to its handler.
bool FUN_1402f8e60(ChunkHandler* object, TESFile* file)
{
    FUN_140154520(object, file);
    FUN_140153d70(object, 0);
    int32_t chunk = FUN_1401316e0(file);
    while (chunk != 0) {
        switch (chunk) {
        case 0x4c4d424f:
        case 0x544c424f:
        case 0x4554424f: {
            void* result = object->Slot68();
            if (result != 0) {
                FUN_140051400(result, file);
            }
            break;
        }
        case 0x44414d56:
            FUN_140154230(object, file);
            break;
        case 0x44494445: {
            ScopedTag tag;
            ScrapBufferHolder holder;
            FUN_141b0ecc0(&holder, file->field_02b8, 8);
            void* buffer = holder.buffer;
            FUN_1401317f0(file, buffer, file->field_02b8);
            object->Slot59(buffer);
            FUN_141b0ed40(&holder);
            break;
        }
        case 0x444e424f:
            object->Slot43(file);
            break;
        case 0x4e525450:
            object->Slot45(file);
            break;
        case 0x50435453:
            FUN_1401544d0(object, file);
            break;
        default:
            break;
        }
        if (!FUN_140131730(file)) {
            break;
        }
        chunk = FUN_1401316e0(file);
    }
    return true;
}
}   // namespace f4m_1402f8e60
