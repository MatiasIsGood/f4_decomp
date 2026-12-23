// src/f4staging/f4blk_1404a0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1404a70c0
namespace f4m_1404a70c0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1404a70c0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class ScrapHeap;
class TESFile;
class BGSCollisionLayer;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

void FUN_141b10fc0(BSTArrayBase* base) throw();

// A BSTArray of collision layers on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown1404a70c0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(BGSCollisionLayer* const& item)
    {
        Unknown1404a70c0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSCollisionLayer*));
        functor.vtable = DAT_142c496c8;
        BGSCollisionLayer** slot = static_cast<BGSCollisionLayer**>(data) + index;
        if (slot) {
            *slot = item;
        }
    }

    void Free()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class Unknown1404a70c0ScrapArray;

// BSTArray<BGSCollisionLayer*, BSScrapArrayAllocator>::BSTArray(const BSTArray<BGSCollisionLayer*, BSTArrayHeapAllocator>&)
// src: PC_PDB_2019 0x1404a73b0
void FUN_1404a73b0(Unknown1404a70c0ScrapArray* array, const Unknown1404a70c0Array* aCopy);

// A BSTArray of collision layers on the scrap heap.  src: PC_PDB_2019 (BSScrapArray layout)
class Unknown1404a70c0ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    explicit Unknown1404a70c0ScrapArray(const Unknown1404a70c0Array& aCopy) { FUN_1404a73b0(this, &aCopy); }
    ~Unknown1404a70c0ScrapArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    BGSCollisionLayer*& operator[](uint32_t index) { return static_cast<BGSCollisionLayer**>(pBuffer)[index]; }
};

// A form.  src: PC_PDB_2019 TESForm
class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& aruiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    bool IsInitialized() const { return ((iFormFlags >> 3) & 1) != 0; }

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sFormEditorIDFlags;
    uint8_t cFormType;
};

// TESForm::SetInitialized  src: PC_PDB_2019 0x140153d70
void FUN_140153d70(TESForm* form, bool abInit);

namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// The description component.  src: PC_PDB_2019 TESDescription
class TESDescription {
public:
    virtual ~TESDescription();

    uint32_t uiFileOffset;
    uint32_t uiChunkOffset;
    uint32_t uiDescriptionText;
};

struct NoOpPreviousValueFunctor {
};

struct Unknown1404a70c0Entry;
class Unknown1404a70c0Map;

// BSTScatterTableKernel<...>::SetAt<NoOpPreviousValueFunctor> and BSTScatterTableBase<...>::Rehash.
// src: PC_PDB_2019 0x1404a7600, 0x1404a83a0
bool FUN_1404a7600(Unknown1404a70c0Map* map, Unknown1404a70c0Entry* apTable, unsigned int auiHashValue, const unsigned int& aKey,
                   BGSCollisionLayer* const& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler);
void FUN_1404a83a0(Unknown1404a70c0Map* map);

// A BSTHashMap<unsigned int, BGSCollisionLayer*>.  src: PC_PDB_2019 (BSTScatterTable layout)
class Unknown1404a70c0Map {
public:
    void Insert(unsigned int aKey, BGSCollisionLayer* aValue)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, aKey, 0);
        unsigned int hash = crc;
        NoOpPreviousValueFunctor handler;
        while (!FUN_1404a7600(this, pTable, hash, aKey, aValue, handler)) {
            FUN_1404a83a0(this);
        }
    }

    uint64_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint32_t unk14;
    uint64_t unk18;
    Unknown1404a70c0Entry* pTable;
};

extern Unknown1404a70c0Map DAT_1436ebac0;

static const uint8_t kFormTypeCollisionLayer = 0x88;

// A collision layer.  src: PC_PDB_2019 BGSCollisionLayer
class BGSCollisionLayer : public TESForm, public TESDescription {
public:
    virtual void InitItemImpl();

    uint32_t uiCollisionIdx;
    uint32_t uiDebugColor;
    uint32_t uiFlags;
    const char* Name;
    Unknown1404a70c0Array CollidesWithA;
};

// Turns the form IDs read for the layers this one collides with into layers and registers the layer by its index.
// src: PC_PDB_2019 0x1404a70c0
void BGSCollisionLayer::InitItemImpl()
{
    if (!IsInitialized()) {
        Unknown1404a70c0ScrapArray tempA(CollidesWithA);
        CollidesWithA.Free();
        for (uint32_t i = 0; i < tempA.size; ++i) {
            unsigned int uicompileIdx = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(tempA[i]));
            AddCompileIndex(uicompileIdx, GetFile(-1));
            TESForm* form = GetFormByNumericID(uicompileIdx);
            if (form && form->cFormType == kFormTypeCollisionLayer) {
                CollidesWithA.Add(static_cast<BGSCollisionLayer*>(form));
            }
        }
        DAT_1436ebac0.Insert(uiCollisionIdx, this);
        FUN_140153d70(this, true);
    }
}
}   // namespace f4m_1404a70c0

// @f4 0x1404a7970
namespace f4m_1404a7970 {
// The constructor of ConcreteObjectFormFactory<BGSCollisionLayer, 136, 99, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 136 (0x88); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSCollisionLayer;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1404a7970 {
public:
    IFormFactory_1404a7970(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1404a7970();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1404a7970* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1404a7970 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1404a7970(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSCollisionLayer, 136, 99, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1404a7970

// @f4 0x1404a7bc0
namespace f4m_1404a7bc0 {
// The destructor of ConcreteFormFactory<BGSCollisionLayer, 136>: clears the factory slot of form type 136 (0x88), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1404a7bc0 {
public:
    virtual ~FormFactoryBase_1404a7bc0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSCollisionLayer;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1404a7bc0 {
public:
    void FUN_1404a7bc0();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1404a7bc0()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSCollisionLayer, 136>::FUN_1404a7bc0();
}   // namespace f4m_1404a7bc0
