// src/f4staging/f4blk_1403b0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "ENUM_FORM_ID.h"
#include "NiPoint3.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"

// @f4 0x1403b9210
namespace f4m_1403b9210 {
extern __declspec(thread) int32_t DAT_146a8c9c0; // current allocation context of this thread

// Sets the thread's allocation context for a scope.
struct Unknown1403b9210ContextScope {
    explicit Unknown1403b9210ContextScope(int32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~Unknown1403b9210ContextScope() { DAT_146a8c9c0 = previous; }

    int32_t previous;
};


// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1403b9210Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
class Unknown1403b9210Handle {
public:
    Unknown1403b9210Handle(const Unknown1403b9210Handle& arHandle) : iBits(arHandle.iBits) {}

    uint32_t iBits;
};

// A BSTArray of reference handles on the heap allocator.
class Unknown1403b9210Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown1403b9210Handle& item)
    {
        Unknown1403b9210Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1403b9210Handle));
        functor.vtable = DAT_142c496c8;
        new (static_cast<Unknown1403b9210Handle*>(data) + index) Unknown1403b9210Handle(item);
    }
};

class TESForm;
class MapMarkerData;

// The reference-counted part of a reference.  src: PC_PDB_2019 BSHandleRefObject (base NiRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed object.  src: PC_PDB_2019 TESObjectREFR (BSHandleRefObject at 0x20, data.pObjectReference at 0xe0)
class TESObjectREFR {
public:
    MapMarkerData* GetMapMarkerData();
    // src: f4decomp_symbols.json (TESObjectREFR::GetHandle)
    Unknown1403b9210Handle FUN_140411410();

    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    BSHandleRefObject kRefObject;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* pParentCell;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    TESForm* pObjectReference;
};

// Holds a reference to a TESObjectREFR.  src: PC_PDB_2019 NiPointer<TESObjectREFR>
class Unknown1403b9210RefPtr {
public:
    Unknown1403b9210RefPtr(TESObjectREFR* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->kRefObject.IncRefCount();
        }
    }
    ~Unknown1403b9210RefPtr()
    {
        if (m_pObject) {
            m_pObject->kRefObject.DecRefCount();
        }
    }
    TESObjectREFR* operator->() const { return m_pObject; }
    operator bool() const { return m_pObject != nullptr; }

    TESObjectREFR* m_pObject;
};

// The map marker static.
extern TESForm* DAT_1459d6f30;

// A cell.  src: PC_PDB_2019 TESObjectCELL (ReferencesA at 0x70, kSpinLock at 0xc0)
class TESObjectCELL {
public:
    // src: PC_PDB_2019 0x1403c4720 (TESObjectCELL::CellRefLockEnter)
    void FUN_1403c4720();
    void CellRefLockExit() { kSpinLock.Unlock(); }

    void AddMapMarkersToList(Unknown1403b9210Array& arOutArray);

    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    void* spExtraList;
    void* pCellData;
    void* pCellLand;
    float fWaterHeight;
    void* pNavMeshes;
    BSTArrayHeapAllocator ReferencesAllocator;
    BSTArrayBase ReferencesA;
    void* spAutoWater;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    BSSpinLock kSpinLock;
};

// Adds a handle to every map marker of the cell to arOutArray.  src: PC_PDB_2019 0x1403b9210
void TESObjectCELL::AddMapMarkersToList(Unknown1403b9210Array& arOutArray)
{
    Unknown1403b9210ContextScope kContext(0x60);
    FUN_1403c4720();
    for (int32_t i = ReferencesA.size - 1; i >= 0; --i) {
        TESObjectREFR* pRef = static_cast<TESObjectREFR**>(ReferencesAllocator.data)[i];
        if (pRef) {
            Unknown1403b9210RefPtr spRef(pRef);
            if (pRef->pObjectReference == DAT_1459d6f30 && pRef->GetMapMarkerData()) {
                arOutArray.Add(pRef->FUN_140411410());
            }
        }
    }
    CellRefLockExit();
}
}   // namespace f4m_1403b9210

// @f4 0x1403b93a0
namespace f4m_1403b93a0 {
extern __declspec(thread) int32_t DAT_146a8c9c0; // current allocation context of this thread

// Sets the thread's allocation context for a scope.
struct Unknown1403b93a0ContextScope {
    explicit Unknown1403b93a0ContextScope(int32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~Unknown1403b93a0ContextScope() { DAT_146a8c9c0 = previous; }

    int32_t previous;
};

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1403b93a0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
class Unknown1403b93a0Handle {
public:
    Unknown1403b93a0Handle(const Unknown1403b93a0Handle& arHandle) : iBits(arHandle.iBits) {}

    uint32_t iBits;
};

// A BSTArray of reference handles on the scrap heap.  src: PC_PDB_2019 BSScrapArray
class Unknown1403b93a0ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const Unknown1403b93a0Handle& item)
    {
        Unknown1403b93a0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(Unknown1403b93a0Handle));
        functor.vtable = DAT_142c496c8;
        new (static_cast<Unknown1403b93a0Handle*>(pBuffer) + index) Unknown1403b93a0Handle(item);
    }
};

class TESForm;
class MapMarkerData;

// The reference-counted part of a reference.  src: PC_PDB_2019 BSHandleRefObject (base NiRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed object.  src: PC_PDB_2019 TESObjectREFR (BSHandleRefObject at 0x20, data.pObjectReference at 0xe0)
class TESObjectREFR {
public:
    MapMarkerData* GetMapMarkerData();
    // src: f4decomp_symbols.json (TESObjectREFR::GetHandle)
    Unknown1403b93a0Handle FUN_140411410();

    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    BSHandleRefObject kRefObject;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* pParentCell;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    TESForm* pObjectReference;
};

// Holds a reference to a TESObjectREFR.  src: PC_PDB_2019 NiPointer<TESObjectREFR>
class Unknown1403b93a0RefPtr {
public:
    Unknown1403b93a0RefPtr(TESObjectREFR* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->kRefObject.IncRefCount();
        }
    }
    ~Unknown1403b93a0RefPtr()
    {
        if (m_pObject) {
            m_pObject->kRefObject.DecRefCount();
        }
    }
    TESObjectREFR* operator->() const { return m_pObject; }
    operator bool() const { return m_pObject != nullptr; }

    TESObjectREFR* m_pObject;
};

// The map marker static.
extern TESForm* DAT_1459d6f30;

// A cell.  src: PC_PDB_2019 TESObjectCELL (ReferencesA at 0x70, kSpinLock at 0xc0)
class TESObjectCELL {
public:
    // src: PC_PDB_2019 0x1403c4720 (TESObjectCELL::CellRefLockEnter)
    void FUN_1403c4720();
    void CellRefLockExit() { kSpinLock.Unlock(); }

    void AddMapMarkersToList(Unknown1403b93a0ScrapArray& arOutArray);

    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    void* spExtraList;
    void* pCellData;
    void* pCellLand;
    float fWaterHeight;
    void* pNavMeshes;
    BSTArrayHeapAllocator ReferencesAllocator;
    BSTArrayBase ReferencesA;
    void* spAutoWater;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    BSSpinLock kSpinLock;
};

// Adds a handle to every map marker of the cell to arOutArray.  src: PC_PDB_2019 0x1403b93a0
void TESObjectCELL::AddMapMarkersToList(Unknown1403b93a0ScrapArray& arOutArray)
{
    Unknown1403b93a0ContextScope kContext(0x60);
    FUN_1403c4720();
    for (int32_t i = ReferencesA.size - 1; i >= 0; --i) {
        TESObjectREFR* pRef = static_cast<TESObjectREFR**>(ReferencesAllocator.data)[i];
        if (pRef) {
            Unknown1403b93a0RefPtr spRef(pRef);
            if (pRef->pObjectReference == DAT_1459d6f30 && pRef->GetMapMarkerData()) {
                arOutArray.Add(pRef->FUN_140411410());
            }
        }
    }
    CellRefLockExit();
}
}   // namespace f4m_1403b93a0

// @f4 0x1403b98c0
namespace f4m_1403b98c0 {
template <class T>
class NiPointer {
public:
    NiPointer(T* apObj = 0) : m_pObject(apObj) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const {
        return reinterpret_cast<const T*>(data)[auiIndex];
    }
    T& operator[](uint32_t auiIndex) {
        return reinterpret_cast<T*>(data)[auiIndex];
    }
};

class TESFullName : public BaseFormComponent {
public:
    const char* cFullName;
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() {
        _InterlockedIncrement(&m_uiRefCount);
    }
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
    volatile long m_uiRefCount;
};

class NiUpdateData {
public:
    NiUpdateData(uint32_t afTime, void* apObj, uint64_t auiFlags, uint32_t auiTail)
        : fTime(afTime), pObject(apObj), uiFlags(auiFlags), uiTail(auiTail) {}
    uint32_t fTime;
    void* pObject;
    uint64_t uiFlags;
    uint32_t uiTail;
};

class NiAVObject {
public:
    void Update(NiUpdateData& arData);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void vf074(); virtual void vf075(); virtual void vf076(); virtual void vf077();
    virtual void vf078(); virtual void vf079(); virtual void vf080(); virtual void vf081();
    virtual void vf082(); virtual void vf083(); virtual void vf084(); virtual void vf085();
    virtual void vf086(); virtual void vf087(); virtual void vf088(); virtual void vf089();
    virtual void vf090(); virtual void vf091(); virtual void vf092(); virtual void vf093();
    virtual void vf094(); virtual void vf095(); virtual void vf096(); virtual void vf097();
    virtual void vf098(); virtual void vf099(); virtual void vf100(); virtual void vf101();
    virtual void vf102(); virtual void vf103(); virtual void vf104(); virtual void vf105();
    virtual void vf106(); virtual void vf107(); virtual void vf108(); virtual void vf109();
    virtual void vf110(); virtual void vf111(); virtual void vf112(); virtual void vf113();
    virtual void vf114(); virtual void vf115(); virtual void vf116(); virtual void vf117();
    virtual void vf118(); virtual void vf119(); virtual void vf120(); virtual void vf121();
    virtual void vf122(); virtual void vf123(); virtual void vf124(); virtual void vf125();
    virtual void vf126(); virtual void vf127(); virtual void vf128(); virtual void vf129();
    virtual void vf130(); virtual void vf131(); virtual void vf132(); virtual void vf133();
    virtual void vf134(); virtual void vf135(); virtual void vf136(); virtual void vf137();
    virtual void vf138(); virtual void vf139();
    virtual NiAVObject* Get3D();

    bool HasTemp3D();
    void IncRefCount() { BSHandleRefObject::IncRefCount(); }
    void DecRefCount() { BSHandleRefObject::DecRefCount(); }

    void* handleRefFields[22];
    TESForm* pObjectReference;
};

class TESObjectCELL : public TESForm, public TESFullName {
private:
    void CellRefLockEnter();

public:
    void UpdateTrees();

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    void* spExtraList;
    void* pCellData;
    void* pCellLand;
    float fWaterHeight;
    void* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
    void* spAutoWater;
    uint64_t WaterSet[6];
    BSSpinLock kSpinLock;
    void* pWorldSpace;
    void* pLoadedData;
    void* pLightingTemplate;
    uint64_t hVisibilityData;
    uint32_t RootVisibilityCellID;
    uint16_t usVisCalcDate;
    uint16_t usPreCombineDate;
};

// src: PC_PDB_2019 0x1403b98c0
void TESObjectCELL::UpdateTrees() {
    CellRefLockEnter();
    for (int i = ReferencesA.QSize() - 1; i >= 0; --i) {
        const NiPointer<TESObjectREFR>& rRef = ReferencesA[i];
        if (rRef) {
            NiPointer<TESObjectREFR> spRef(rRef);
            if (!spRef->HasTemp3D() &&
                spRef->pObjectReference->cFormType == static_cast<ENUM_FORM_ID>(0x28)) {
                if (spRef->Get3D()) {
                    NiAVObject* p3D = spRef->Get3D();
                    NiUpdateData updatedata(0, 0, 0x200, 0);
                    p3D->Update(updatedata);
                }
            }
        }
    }
    kSpinLock.Unlock();
}
}   // namespace f4m_1403b98c0

// @f4 0x1403b99d0
namespace f4m_1403b99d0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) { return GetData()[auiIndex]; }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class NiCamera;

class NiAVObject;

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiAVObject
{
public:
    void Update(NiUpdateData& arData);
};

class NiNode : public NiAVObject
{
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };

// Virtual slot names come from the symbol map (TESForm and TESObjectREFR vtables);
// slots it does not name, and slots this function does not use, are UnknownVirtual<offset>.
class TESForm
{
public:
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void UnknownVirtual030();
    virtual void UnknownVirtual038();
    virtual void UnknownVirtual040();
    virtual void UnknownVirtual048();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8();
    virtual void UnknownVirtual0B0();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void UnknownVirtual0D0();
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual bool IsWater() const;
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESBoundObject;
class TESObjectCELL;

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct OBJ_REFR
{
    NiPoint3A kUnknown00;
    NiPoint3A kUnknown10;
    TESBoundObject* pUnknown20;   // the base object (compared with the three below)
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual void UnknownVirtual420();
    virtual void UnknownVirtual428();
    virtual void UnknownVirtual430();
    virtual void UnknownVirtual438();
    virtual void UnknownVirtual440();
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual void UnknownVirtual480();
    virtual void UnknownVirtual488();
    virtual void UnknownVirtual490();
    virtual void UnknownVirtual498();
    virtual void UnknownVirtual4A0();
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual void UnknownVirtual4B8();
    virtual void UnknownVirtual4C0();
    virtual void UnknownVirtual4C8();
    virtual void UnknownVirtual4D0();
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UnknownVirtual4F8();
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual void UnknownVirtual518();
    virtual void UnknownVirtual520();
    virtual void UnknownVirtual528();
    virtual void UnknownVirtual530();
    virtual void UnknownVirtual538();
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void UnknownVirtual550();
    virtual void UnknownVirtual558();
    virtual void UnknownVirtual560();
    virtual void UnknownVirtual568();
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void UnknownVirtual580();
    virtual void UnknownVirtual588();
    virtual void UnknownVirtual590();
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

// TESObjectREFR::IsLODWater
bool FUN_1403f40e0(TESObjectREFR* apRef);

extern TESBoundObject* DAT_1459d6f00;   // three base objects the first pass handles first (meaning unknown)
extern TESBoundObject* DAT_1459d6ef0;
extern TESBoundObject* DAT_1459d6f08;

enum IO_TASK_PRIORITY
{
};

class ModelLoader
{
public:
    void QueueReference(TESObjectREFR* apRef, IO_TASK_PRIORITY aePriority, bool abUnknown);
};

extern ModelLoader* DAT_1458cee90;   // ModelLoader::pinstanceS

class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abUnknown);
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPosition);
};

extern TES* DAT_145aa4288;   // the TES singleton

class NavMesh;

class NavMeshArray
{
public:
    BSTArray<BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> NavMeshes;
};

class DynamicNavmesh
{
public:
    void ApplyActivePrecutsToNavmesh(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& aspNavmesh);
};

extern DynamicNavmesh* DAT_1458e0ae8;   // DynamicNavmesh::pinstanceS

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

extern BSReadWriteLock DAT_145a05fd0;   // the lock taken around navmesh array walks

class TESObjectLAND
{
public:
    bool IsLoaded();
    void UpdateCullState();
};

class TESFullName
{
public:
    virtual ~TESFullName();
    void* pUnknown08;
};

namespace BGSWaterCollisionManager { class AutoWater; class BGSWaterUpdateI; }

template <class T> struct BSTScatterTableTraits {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};
template <class T> struct BSTHashMapTraits {};
template <class T> struct BSTScatterTableEntry;

template <class T>
struct BSTScatterTableKernel : BSTScatterTableTraits<T>, BSTScatterTableDefaultHashPolicy<T> {
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry<T>* pTerminator;
};

template <class T>
struct BSTScatterTableBase : BSTScatterTableKernel<T> {
    BSTScatterTableHeapAllocator<T> allocator;
    BSTScatterTableEntry<T>* pTable;
};

template <class T>
struct BSTSet : BSTHashMapTraits<T>, BSTScatterTableBase<T> {};

class ExtraDataList;

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    void AttachModels(bool abSetupMopp);

    NiNode* Load3D();
    void UpdateReferences3DandProcess();
    static bool CheckRefWants3D(const TESObjectCELL* apCell, const TESObjectREFR* apRef);
    void AttachReference3D(TESObjectREFR* apRef, bool abUnknown1, bool abUnknown2);
    void QueueCombinedObjectArt();
    void QueueVisibilityData();
    void SetupCellHfCollision();
    void SetWaterObjectsDisabled(bool abDisabled);

private:
    void CellRefLockEnter();
    void CellRefLockLeave() { kSpinLock.Unlock(); }

public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    void* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater> spAutoWater;
    BSTSet<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI> > WaterSet;
    BSSpinLock kSpinLock;
};

// src: PC_PDB_2019 0x1403b99d0
void TESObjectCELL::AttachModels(bool abSetupMopp)
{
    AutoMemContext kContext(static_cast<MEM_CONTEXT>(100), false, 0, 0);

    NiNode* p3D = Load3D();
    if (DAT_145aa4288->IsCellLoaded(this, false)) {
        if (p3D) {
            NiUpdateData UpdateData;
            p3D->Update(UpdateData);
        }
        UpdateReferences3DandProcess();
    } else {
        CellRefLockEnter();
        IO_TASK_PRIORITY ePriority = DAT_145aa4288->GetCellPriority(this, 0);
        // The first pass handles references to the three base objects above, the second pass all others.
        for (unsigned int uiPass = 0; uiPass < 2; ++uiPass) {
            for (int i = (int)ReferencesA.size - 1; i >= 0; --i) {
                TESObjectREFR* pRef = ReferencesA[i];
                if (pRef) {
                    NiPointer<TESObjectREFR> spRef(pRef);
                    TESBoundObject* pObject = spRef->data.pUnknown20;
                    bool bListedObject = pObject && (pObject == DAT_1459d6f00 || pObject == DAT_1459d6ef0 || pObject == DAT_1459d6f08);
                    if (uiPass == 0) {
                        if (!bListedObject)
                            continue;
                    } else if (uiPass == 1) {
                        if (bListedObject)
                            continue;
                    }
                    if (CheckRefWants3D(this, spRef)) {
                        spRef->UnknownVirtual5C0();
                        DAT_1458cee90->QueueReference(spRef, ePriority, false);
                        if (spRef->Get3D() && (!spRef->IsWater() || !FUN_1403f40e0(spRef)))
                            AttachReference3D(spRef, false, false);
                    }
                }
            }
        }
        CellRefLockLeave();
    }

    QueueCombinedObjectArt();
    QueueVisibilityData();
    if (abSetupMopp)
        SetupCellHfCollision();

    NavMeshArray* pNavMeshArray = pNavMeshes;
    if (pNavMeshArray) {
        DAT_145a05fd0.LockForRead();
        for (BSTArray<BSTSmartPointer<NavMesh> >::iterator it = pNavMeshArray->NavMeshes.begin(), itEnd = pNavMeshArray->NavMeshes.end(); it != itEnd; ++it)
            DAT_1458e0ae8->ApplyActivePrecutsToNavmesh(*it);
        DAT_145a05fd0.UnlockRead();
    }

    cCellState = 8;
    if (pCellLand && pCellLand->IsLoaded())
        pCellLand->UpdateCullState();
    SetWaterObjectsDisabled(false);
}
}   // namespace f4m_1403b99d0

// @f4 0x1403b9e00
namespace f4m_1403b9e00 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x1404819b0
    bool UpdateChildActivates();
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

typedef BSSimpleList<BSPointerHandle<TESObjectREFR> > RefHandleList;

// src: PC_PDB_2019 0x1400b4530 (BSSimpleList<BSPointerHandle<TESObjectREFR> >::Remove)
void FUN_1400b4530(RefHandleList* apList, const BSPointerHandle<TESObjectREFR>& arItem,
                   void (*apFunc)(RefHandleList*, void*), void* apData);
// src: PC_PDB_2019 0x1400b4c40 (BSSimpleList<BSPointerHandle<TESObjectREFR> >::RemoveAll)
void FUN_1400b4c40(RefHandleList* apList, void (*apFunc)(RefHandleList*, void*), void* apData);

extern "C" char DAT_1438cc980[];            // cbuffer: the storage of the heap
extern "C" unsigned int DAT_1438cce00;      // uiinitFence: 2 once the heap is set up

// src: PC_PDB_2019 0x141b0f450 (MemoryManager::UpdateInitState)
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);

// src: reasoned name (the heap, set up on first use)
inline MemoryManager& GetHeapManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

// src: PC_PDB_2019 (UI)
// src: reasoned layout (the count of open menus that hold the game in menu mode at 1e0)
class UI
{
public:
    uint64_t unk00[0x1e0 / 8];              // 00
    uint32_t uiMenuModeCount;               // 1e0
};

extern "C" UI* DAT_1458d0898;               // pinstanceS: the UI singleton

// src: PC_PDB_2019 (LOADED_CELL_DATA)
// src: reasoned layout (the list of references whose activate children still have to be set up, at 198)
class LOADED_CELL_DATA
{
public:
    uint64_t unk00[0x198 / 8];              // 00
    RefHandleList ActivateParentList;       // 198
};

// src: PC_PDB_2019 (TESObjectCELL; 0xf0 bytes, the members up to the loaded data)
class TESObjectCELL : public TESForm
{
public:
    void UpdateActivateParents();

    void* fullNameVtbl;                     // 20  TESFullName (its virtual table pointer)
    void* fullName;                         // 28  TESFullName::strFullName
    BSSpinLock GrassCreateLock;             // 30
    BSSpinLock GrassTaskLock;               // 38
    uint16_t sCellFlags;                    // 40
    uint16_t sCellGameFlags;                // 42
    uint8_t cCellState;                     // 44
    bool bAutoWaterLoaded;                  // 45
    bool bCellDetached;                     // 46
    void* spExtraList;                      // 48  BSTSmartPointer<ExtraDataList>
    void* pCellData;                        // 50
    void* pCellLand;                        // 58  TESObjectLAND*
    float fWaterHeight;                     // 60
    void* pNavMeshes;                       // 68  NavMeshArray*
    // src: PC_PDB_2019 (ReferencesA: BSTArray<NiPointer<TESObjectREFR> >, 70 to 88)
    void* ReferencesData;                   // 70
    uint64_t ReferencesCapacity;            // 78
    uint64_t ReferencesSize;                // 80
    void* spAutoWater;                      // 88  BSTSmartPointer<BGSWaterCollisionManager::AutoWater>
    // src: PC_PDB_2019 (WaterSet: BSTSet<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI> >, 90 to c0)
    uint64_t WaterSet90;                    // 90
    uint64_t WaterSet98;                    // 98
    uint64_t WaterSetA0;                    // a0
    uint64_t WaterSetA8;                    // a8
    uint64_t WaterSetB0;                    // b0
    uint64_t WaterSetB8;                    // b8
    BSSpinLock kSpinLock;                   // c0
    void* pWorldSpace;                      // c8  TESWorldSpace*
    LOADED_CELL_DATA* pLoadedData;          // d0
};

// src: PC_PDB_2019 0x1403b9e00
// Sets up the activate children of the references waiting in the loaded cell's list and drops those that are done.
void TESObjectCELL::UpdateActivateParents()
{
    // Nothing to do for a cell that is not loaded, or while a menu holds the game.
    if (!pLoadedData || DAT_1458d0898->uiMenuModeCount > 0)
        return;

    RefHandleList* pPrev = 0;
    RefHandleList* pNode = &pLoadedData->ActivateParentList;
    while (pNode)
    {
        // An empty list is a head node without a handle and without a next node.
        if (!pNode->m_pkNext && !pNode->m_item.m_handle.m_handle)
            break;

        // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
        // handed straight to GetSmartPointer gives other registers their roles and 338 bytes instead of 344.
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(pNode->m_item));

        // A reference whose activate children are all set up leaves the list; a missing one stays for later.
        if (spref && !spref->UpdateChildActivates())
        {
            if (pPrev)
            {
                FUN_1400b4530(pPrev, pNode->m_item, 0, 0);
                pNode = pPrev->m_pkNext;
            }
            else
            {
                // Removing the head: the second node moves into the head and is freed.
                RefHandleList* pNext = pNode->m_pkNext;
                if (pNext)
                {
                    pNode->m_pkNext = pNext->m_pkNext;
                    pNode->m_item = pNext->m_item;
                    pNext->m_pkNext = 0;
                    FUN_1400b4c40(pNext, 0, 0);
                    GetHeapManager().Deallocate(pNext, false);
                }
                else
                {
                    pNode->m_item.m_handle.m_handle = 0;
                }
            }
        }
        else
        {
            pPrev = pNode;
            pNode = pNode->m_pkNext;
        }
    }
}
}   // namespace f4m_1403b9e00

// @f4 0x1403b9f60
namespace f4m_1403b9f60 {
template <class T>
class NiPointer {
public:
    NiPointer(T* apObj = 0) : m_pObject(apObj) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const {
        return reinterpret_cast<const T*>(data)[auiIndex];
    }
    T& operator[](uint32_t auiIndex) {
        return reinterpret_cast<T*>(data)[auiIndex];
    }
};

class TESFullName : public BaseFormComponent {
public:
    const char* cFullName;
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() {
        _InterlockedIncrement(&m_uiRefCount);
    }
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
    volatile long m_uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void IncRefCount() { BSHandleRefObject::IncRefCount(); }
    void DecRefCount() { BSHandleRefObject::DecRefCount(); }

    void* handleRefFields[20];
    NiPoint3 dataLocation;
    uint32_t pad_loc;
    TESForm* pObjectReference;
};

class TESWorldSpace;

class TESObjectCELL : public TESForm, public TESFullName {
private:
    void CellRefLockEnter();

public:
    void AssignPersistentRefsToCellsInWorld(TESWorldSpace* apWorld);
    void AddReference(TESObjectREFR* apReference, bool abNoLock);

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    void* spExtraList;
    void* pCellData;
    void* pCellLand;
    float fWaterHeight;
    void* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
    void* spAutoWater;
    uint64_t WaterSet[6];
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;
    void* pLoadedData;
    void* pLightingTemplate;
    uint64_t hVisibilityData;
    uint32_t RootVisibilityCellID;
    uint16_t usVisCalcDate;
    uint16_t usPreCombineDate;
};

class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* GetCellFromKey(uint32_t auiKey) const;
};

static inline int32_t FastFloor(float afVal) {
    float fInt = static_cast<float>(static_cast<int32_t>(afVal));
    return static_cast<int32_t>((afVal - fInt >= 0.0f) ? fInt : (fInt - 1.0f));
}

// src: PC_PDB_2019 0x1403b9f60
void TESObjectCELL::AssignPersistentRefsToCellsInWorld(TESWorldSpace* apWorld) {
    if (!apWorld || (iFormFlags & 0x400) == 0) {
        return;
    }
    CellRefLockEnter();
    for (int i = ReferencesA.QSize() - 1; i >= 0; --i) {
        TESObjectREFR* pRef = ReferencesA[i];
        if (pRef) {
            NiPointer<TESObjectREFR> spRef(pRef);
            int32_t iX = FastFloor(spRef->dataLocation.x) >> 12;
            int32_t iY = FastFloor(spRef->dataLocation.y) >> 12;
            uint32_t uiKey = static_cast<uint16_t>(iY) | (static_cast<int16_t>(iX) << 16);
            TESObjectCELL* pCell = apWorld->GetCellFromKey(uiKey);
            if (pCell) {
                pCell->AddReference(spRef, false);
            }
        }
    }
    kSpinLock.Unlock();
}
}   // namespace f4m_1403b9f60
