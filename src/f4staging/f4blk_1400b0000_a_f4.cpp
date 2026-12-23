// src/f4staging/f4blk_1400b0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <new>
#include "BSExtraData.h"
#include "BSPointerHandle.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"

// @f4 0x1400ba060
namespace f4m_1400ba060 {
class BGSKeyword;

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm
{
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore: the allocated size and whether the local buffer is in use)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return bLocal ? static_cast<void*>(cLocal) : pHeap; }

    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
    typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

    T* begin() { return size == 0 ? 0 : static_cast<T*>(this->QBuffer()); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size; }
};

// src: PC_PDB_2019 (BSExtraData: 0x18 bytes)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;          // 0x08
    char cData10[0x18 - 0x10];
};

extern BGSKeyword* DAT_1458df790;   // a default keyword whose links are saved by form id
extern BGSKeyword* DAT_1458df6b0;   // a second one

// src: PC_PDB_2019 (ExtraLinkedRef: the linked references by keyword; the flag at 0x38 is reasoned)
class ExtraLinkedRef : public BSExtraData
{
public:
    // One link: its keyword and the reference (or, before it is resolved, the reference's form id).
    struct LinkedRef
    {
        explicit LinkedRef(BGSKeyword* apKeyword) : pKeyword(apKeyword) {}

        BGSKeyword* pKeyword;   // 0x0
        TESObjectREFR* pRef;    // 0x8
    };

    void SetLinkedRef(BGSKeyword* apKeyword, TESObjectREFR* apRef, bool abKeepPointer);

    BSTSmallArray<LinkedRef, 1> kLinkedRefs;   // 0x18
    bool bStoreFormIDs;                        // 0x38
};

// Sets the reference linked by the keyword, adding the link if there is none; unless asked to keep the pointer, a link
// that is stored by form id keeps the reference's form id.
// src: PC_PDB_2019 0x1400ba060
void ExtraLinkedRef::SetLinkedRef(BGSKeyword* apKeyword, TESObjectREFR* apRef, bool abKeepPointer)
{
    if (!abKeepPointer)
    {
        bool bByFormID = bStoreFormIDs;
        if (!bByFormID)
        {
            BGSKeyword* const pFirst = DAT_1458df790;
            BGSKeyword* const pSecond = DAT_1458df6b0;
            bByFormID = (pFirst && apKeyword == pFirst) || (pSecond && apKeyword == pSecond);
        }
        if (bByFormID)
            apRef = reinterpret_cast<TESObjectREFR*>(static_cast<unsigned __int64>(apRef ? apRef->iFormID : 0));
    }
    LinkedRef* pLink = 0;
    for (LinkedRef* pIt = kLinkedRefs.begin(), *pEnd = kLinkedRefs.end(); pIt != pEnd; ++pIt)
    {
        if (pIt->pKeyword == apKeyword)
        {
            pLink = pIt;
            break;
        }
    }
    if (!pLink)
    {
        BSTSmallArray<LinkedRef, 1>& rLinkedRefs = kLinkedRefs;   // Q14: the append goes through a reference to the array, which orders the functor set-up as in the game
        const unsigned int uiCapacity = rLinkedRefs.uiAllocSize;
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<sizeof(LinkedRef)> > kAllocFunctor(&rLinkedRefs);
        const unsigned int uiIndex = rLinkedRefs.AddUninitialized(kAllocFunctor, uiCapacity, sizeof(LinkedRef));
        if (uiIndex == static_cast<unsigned int>(-1))
            return;
        pLink = new (&static_cast<LinkedRef*>(kLinkedRefs.QBuffer())[uiIndex]) LinkedRef(apKeyword);
        if (!pLink)
            return;
    }
    pLink->pRef = apRef;
}
}   // namespace f4m_1400ba060

// @f4 0x1400ba510
namespace f4m_1400ba510 {
// One piece of extra data on a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// The block of a small array that starts in the object itself.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTSmallArrayHeapAllocator {
    BSTSmallArrayHeapAllocator() : capacity(0x80000000) {}

    uint32_t capacity;
    uint8_t local[0x14];
};

// The references linked to this one.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ExtraLinkedRefChildren : public BSExtraData {
public:
    ExtraLinkedRefChildren();
    ~ExtraLinkedRefChildren();

    // BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10d00(void* array);

    BSTSmallArrayHeapAllocator allocator;
    uint32_t size;
};

// src: modding community (Buffout 4 PDB)
ExtraLinkedRefChildren::ExtraLinkedRefChildren() : BSExtraData(0x51)
{
    FUN_141b10d00(&size);
}
}   // namespace f4m_1400ba510

// @f4 0x1400ba550
namespace f4m_1400ba550 {
// The block of a BSTSmallArray while its elements are stored in the object itself.
const uint32_t kBlockIsInline = 0x80000000;

// The destructor of BSTArrayBase is not declared in the image, so it is called by placeholder
// as a free function taking the object pointer.
extern "C" void FUN_141b10fc0(BSTArrayBase* base);

// The heap block of a BSTSmallArray.  The elements live in the object while uiFlags has the
// inline bit, and on the heap otherwise.
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiFlags;
    union {
        void* data;
        uint64_t inlineBlock[2];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocatorCore allocator;
    BSTArrayBase base;

    ~BSTSmallArray()
    {
        void* block = (allocator.uiFlags & kBlockIsInline) ? (void*)allocator.inlineBlock : allocator.data;
        if (block) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};

class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint32_t type;
};

class ExtraLinkedRefChildren : public BSExtraData {
public:
    struct LinkedRefChild {
        void* object;
        void* reference;
    };

    virtual ~ExtraLinkedRefChildren();

    BSTSmallArray<LinkedRefChild, 1> LinkedChildrenA;
};

// src: PC_PDB_2019 0x1400ba550
ExtraLinkedRefChildren::~ExtraLinkedRefChildren()
{
}
}   // namespace f4m_1400ba550

// @f4 0x1400ba710
namespace f4m_1400ba710 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1400ba710Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator and BSTArrayBase constructors and destructors, and the allocator's growth.
// src: f4decomp_symbols.json
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A save game being read.  src: f4decomp_symbols.json (BGSLoadGameBuffer members)
class BGSLoadGameBuffer {
public:
    virtual void Unk_00();
    virtual uint8_t GetVersion();

    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// The save game buffer of one form.  src: PC_PDB_2019 0x1400ba710 (parameter type)
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

// The base of every extra data entry.  src: PC_PDB_2019 BSExtraData (layout)
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
};

// A BSTArray<ExtraPowerLinks::Element>.  src: f4decomp_symbols.json (Array_1400dd5d0::Resize)
template <class T>
class Unknown1400ba710Array {
public:
    T* Data() { return static_cast<T*>(allocator.data); }

    T* begin()
    {
        T* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return first;
    }
    T* end()
    {
        T* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return last;
    }

    void Add(const T& item)
    {
        Unknown1400ba710Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) T(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class ExtraPowerLinks : public BSExtraData {
public:
    // src: PC_PDB_2019 ExtraPowerLinks::Element
    struct Element {
        Element(uint32_t auiFormID, uint32_t auiLinkType) : FormID(auiFormID), LinkType(auiLinkType) {}
        Element(const Element& arElement) : FormID(arElement.FormID), LinkType(arElement.LinkType) {}

        uint32_t FormID;
        uint32_t LinkType;
    };

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    Unknown1400ba710Array<Element> PowerLinksA;
};

// The element array of ExtraPowerLinks.  src: f4decomp_symbols.json (Array_1400dd5d0::Resize)
class Array_1400dd5d0 : public Unknown1400ba710Array<ExtraPowerLinks::Element> {
public:
    bool Resize(uint32_t auiSize);
};

// A BSTArray<unsigned int> on the stack.
class Unknown1400ba710FormIDArray {
public:
    Unknown1400ba710FormIDArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~Unknown1400ba710FormIDArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    uint32_t* Data() { return static_cast<uint32_t*>(allocator.data); }
    uint32_t& operator[](uint32_t index) { return Data()[index]; }

    uint32_t* begin()
    {
        uint32_t* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return first;
    }
    uint32_t* end()
    {
        uint32_t* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return last;
    }

    bool SetSize(uint32_t auiSize)
    {
        if (auiSize && auiSize != base.size && auiSize > allocator.capacity) {
            bool bResult;
            if (allocator.capacity == 0) {
                bResult = FUN_141b10ff0(&allocator, auiSize, sizeof(uint32_t));
            } else {
                bResult = FUN_141b11070(&allocator, auiSize, base.size, 0, 0, sizeof(uint32_t));
            }
            if (!bResult) {
                return false;
            }
        }
        base.size = auiSize;
        return true;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Reads the power links from a save game; saves older than version 63 hold only form IDs.  src: PC_PDB_2019 0x1400ba710
void ExtraPowerLinks::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (apLoadGameBuffer->GetVersion() >= 63) {
        uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
        static_cast<Array_1400dd5d0&>(PowerLinksA).Resize(uiCount);
        for (uint32_t i = 0; i < uiCount; ++i) {
            Element& element = PowerLinksA.Data()[i];
            apLoadGameBuffer->LoadFormID(element.FormID);
            apLoadGameBuffer->LoadDataEndian(&element.LinkType, 4, 4);
        }
    } else {
        Unknown1400ba710FormIDArray formIDA;
        uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
        formIDA.SetSize(uiCount);
        for (uint32_t i = 0; i < uiCount; ++i) {
            apLoadGameBuffer->LoadFormID(formIDA[i]);
        }
        for (auto& formID : formIDA) {
            if (formID) {
                PowerLinksA.Add(Element(formID, 0));
            }
        }
    }
}
}   // namespace f4m_1400ba710

// @f4 0x1400baaf0
namespace f4m_1400baaf0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class TESObjectREFR;

struct AutoMemContext {
    uint32_t uiOldContext;

    AutoMemContext(uint32_t auiContext) : uiOldContext(DAT_146a8c9c0) {
        DAT_146a8c9c0 = auiContext;
    }

    ~AutoMemContext() {
        DAT_146a8c9c0 = uiOldContext;
    }
};

struct REF_ACTIVATE_DATA {
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActivateRef;
    float fActivateDelay;

    REF_ACTIVATE_DATA() : fActivateDelay(0.0f) {
        hActivateRef.iBits = 0;
    }

    void* operator new(size_t auiSize) {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }
};

void FreeActivateList(BSSimpleList<REF_ACTIVATE_DATA*>* apList);

static inline bool IsActivateListEmpty(const BSSimpleList<REF_ACTIVATE_DATA*>* apList) {
    return !apList->m_pkNext && !apList->m_item;
}

static inline void AddHeadActivateList(BSSimpleList<REF_ACTIVATE_DATA*>& arList, REF_ACTIVATE_DATA* const& arItem) {
    // Q14: Pointer order check against null preserves the post-assignment null test emitted by the game.
    if (arItem > static_cast<REF_ACTIVATE_DATA*>(0)) {
        if (!arList.m_item) {
            arList.m_item = arItem;
        } else {
            BSSimpleList<REF_ACTIVATE_DATA*>* pNew = static_cast<BSSimpleList<REF_ACTIVATE_DATA*>*>(
                MemoryManager::Instance().Allocate(sizeof(BSSimpleList<REF_ACTIVATE_DATA*>), 0, false));
            if (pNew) {
                pNew->m_item = arList.m_item;
                pNew->m_pkNext = 0;
            } else {
                pNew = 0;
            }
            pNew->m_pkNext = arList.m_pkNext;
            arList.m_pkNext = pNew;
            arList.m_item = arItem;
        }
    }
}

class ExtraActivateRef : public BSExtraData {
public:
    void Copy(BSExtraData* apCopy);

    unsigned char cActivateFlags;
    BSSimpleList<REF_ACTIVATE_DATA*> ParentList;
};

// src: PC_PDB_2019 0x1400baaf0
void ExtraActivateRef::Copy(BSExtraData* apCopy) {
    AutoMemContext kMemContext(0x5e);

    if (cEtype == apCopy->cEtype) {
        ExtraActivateRef* pCopy = static_cast<ExtraActivateRef*>(apCopy);
        FreeActivateList(&ParentList);

        BSSimpleList<REF_ACTIVATE_DATA*>* pNode = &pCopy->ParentList;
        while (pNode && !IsActivateListEmpty(pNode)) {
            REF_ACTIVATE_DATA* pSrc = pNode->m_item;
            pNode = pNode->m_pkNext;
            REF_ACTIVATE_DATA* pNew = new REF_ACTIVATE_DATA();
            *pNew = *pSrc;
            AddHeadActivateList(ParentList, pNew);
        }

        cActivateFlags = pCopy->cActivateFlags;
    }
}
}   // namespace f4m_1400baaf0
