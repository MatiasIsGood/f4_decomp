// src/f4staging/f4blk_1402d0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1402da1e0
namespace f4m_1402da1e0 {
// The destructor of ConcreteFormFactory<BGSSoundCategorySnapshot, 152>: clears the factory slot of form type 152 (0x98), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1402da1e0 {
public:
    virtual ~FormFactoryBase_1402da1e0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSSoundCategorySnapshot;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1402da1e0 {
public:
    void FUN_1402da1e0();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1402da1e0()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSSoundCategorySnapshot, 152>::FUN_1402da1e0();
}   // namespace f4m_1402da1e0

// @f4 0x1402daeb0
namespace f4m_1402daeb0 {
class ScrapHeap;
class BGSKeyword;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1402daeb0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, InitialReserve, SetAllocSize and destructor.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, const Unknown1402daeb0Functor& functor, uint32_t count, uint32_t itemSize);
bool FUN_141b10f40(BSTArrayBase* base, const Unknown1402daeb0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void FUN_141b10fc0(BSTArrayBase* base) throw();

// src: f4decomp_symbols.json
namespace BSTArrayInternal {
void SwapElements(void* apA, void* apB, void* apTemp, uint32_t auiSize);
}

// A BSTArray on the scrap heap.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray(uint32_t auiReserve)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        FUN_141b10d00(this);
        Unknown1402daeb0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10d50(this, functor, auiReserve, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    T* GetData() { return static_cast<T*>(pBuffer); }

    void SetAllocSize(uint32_t auiCount)
    {
        Unknown1402daeb0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10f40(this, functor, uiAllocSize, auiCount, sizeof(T));
    }

    T* begin()
    {
        T* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<T*>(pBuffer);
        }
        return first;
    }
    T* end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(pBuffer) + size;
        }
        return last;
    }
};

// A keyword and its sort key.  src: PC_PDB_2019 BSTTuple<unsigned int,BGSKeyword const *>
struct Unknown1402daeb0Tuple {
    uint32_t first;
    const BGSKeyword* second;
};

typedef BSScrapArray<Unknown1402daeb0Tuple> Unknown1402daeb0TupleArray;

// The lambda that adds each keyword of the set to the tuple array.
struct Unknown1402daeb0AddFunctor {
    explicit Unknown1402daeb0AddFunctor(Unknown1402daeb0TupleArray* apTupleArray) : pTupleArray(apTupleArray) {}

    Unknown1402daeb0TupleArray* pTupleArray;
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls the lambda with the key of each entry.
struct Unknown1402daeb0Shim {
    explicit Unknown1402daeb0Shim(const Unknown1402daeb0AddFunctor& arFunctor) : pFunctor(&arFunctor) {}

    const Unknown1402daeb0AddFunctor* pFunctor;
};

// The lambda that orders the tuples by their keys.
struct Unknown1402daeb0Compare {
    int32_t operator()(const Unknown1402daeb0Tuple& arA, const Unknown1402daeb0Tuple& arB) const { return arA.first - arB.first; }
};

// ArrayQuickSortRecursive<BSTTuple<unsigned int,BGSKeyword const *>, lambda, BSScrapArrayAllocator>.
// src: PC_PDB_2019 0x1402dc0a0
void FUN_1402dc0a0(Unknown1402daeb0TupleArray& arArray, const Unknown1402daeb0Compare& arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex);

// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword*, ...> >.  src: PC_PDB_2019 (BSTScatterTable layout)
class Unknown1402daeb0ScatterTable {
public:
    uint32_t GetSize() const { return uiCapacity - uiFree; }

    // ForEachImpl<SetForEachConstShimFunctor<lambda> >.  src: PC_PDB_2019 0x1402dc450
    void FUN_1402dc450(const Unknown1402daeb0Shim& aFunctor) const;

    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    void* pAllocatorPad;
    void* pEntries;
};

// BSTSet<BGSKeyword*, BSTScatterTableDefaultHashPolicy>.  src: PC_PDB_2019
class Unknown1402daeb0KeywordSet {
public:
    template <class F>
    void ForEach(const F& aFunctor) const { kTable.FUN_1402dc450(Unknown1402daeb0Shim(aFunctor)); }

    void* pHashPolicyPad;
    Unknown1402daeb0ScatterTable kTable;
};

// src: PC_PDB_2019 (TESForm layout)
class TESForm {
public:
    virtual ~TESForm();

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t ucPad1B;
    uint32_t uiPad1C;
};

// src: PC_PDB_2019 BGSSoundKeywordMapping (KeywordSet at 0x20)
class BGSSoundKeywordMapping : public TESForm {
public:
    void GetSortedKeywordArray(BSScrapArray<const BGSKeyword*>& arOutputArray) const;

    Unknown1402daeb0KeywordSet KeywordSet;
};

// Fills arOutputArray with the keywords of the mapping, sorted by their keys.
// src: PC_PDB_2019 0x1402daeb0
void BGSSoundKeywordMapping::GetSortedKeywordArray(BSScrapArray<const BGSKeyword*>& arOutputArray) const
{
    if (arOutputArray.pBuffer) {
        arOutputArray.Deallocate();
        arOutputArray.size = 0;
    }
    arOutputArray.SetAllocSize(KeywordSet.kTable.GetSize());
    Unknown1402daeb0TupleArray kTupleArray(KeywordSet.kTable.GetSize());
    {
        Unknown1402daeb0AddFunctor kAdd(&kTupleArray);
        KeywordSet.ForEach(kAdd);
    }
    {
        Unknown1402daeb0Compare kCompare = {};
        if (kTupleArray.size > 1) {
            uint32_t uiEnd = kTupleArray.size - 1;
            if (0 < uiEnd) {
                const Unknown1402daeb0Tuple& kPivot = kTupleArray.GetData()[0];
                uint32_t i = 0;
                uint32_t j = uiEnd;
                while (i < j) {
                    while (i < j && kCompare(kPivot, kTupleArray.GetData()[j]) > 0) {
                        --j;
                    }
                    while (i < j && kCompare(kPivot, kTupleArray.GetData()[i]) <= 0) {
                        ++i;
                    }
                    if (i < j) {
                        Unknown1402daeb0Tuple kTemp;
                        BSTArrayInternal::SwapElements(&kTupleArray.GetData()[i], &kTupleArray.GetData()[j], &kTemp, sizeof(Unknown1402daeb0Tuple));
                    }
                }
                Unknown1402daeb0Tuple kTemp;
                BSTArrayInternal::SwapElements(&kTupleArray.GetData()[0], &kTupleArray.GetData()[j], &kTemp, sizeof(Unknown1402daeb0Tuple));
                uint32_t uiPivot = j;
                if (uiPivot > 0) {
                    FUN_1402dc0a0(kTupleArray, kCompare, 0, uiPivot - 1);
                }
                if (uiPivot < kTupleArray.size - 1) {
                    FUN_1402dc0a0(kTupleArray, kCompare, uiPivot + 1, uiEnd);
                }
            }
        }
    }
    for (Unknown1402daeb0Tuple* it = kTupleArray.begin(), *last = kTupleArray.end(); it != last; ++it) {
        Unknown1402daeb0Functor addFunctor;
        addFunctor.vtable = DAT_142c49db8;
        addFunctor.allocator = &arOutputArray;
        uint32_t index = arOutputArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(addFunctor), arOutputArray.uiAllocSize, sizeof(const BGSKeyword*));
        addFunctor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            const BGSKeyword** slot = arOutputArray.GetData() + index;
            if (slot) {
                *slot = it->second;
            }
        }
    }
}
}   // namespace f4m_1402daeb0
