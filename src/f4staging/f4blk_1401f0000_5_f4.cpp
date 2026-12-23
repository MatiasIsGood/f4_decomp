// src/f4staging/f4blk_1401f0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1401f53c0
namespace f4m_1401f53c0 {
// A reference-counted object.  src: PC_PDB_2019 (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t uiRefCount;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

class TESObjectCELL;
class TESWorldSpace;

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // src: PC_PDB_2019 0x1403f4070
    bool IsSpline() const;
    // src: PC_PDB_2019 0x14040b760
    const char* GetDisplayFullName();
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// The body of this header template is written out here because the caller's code depends on seeing it.
// Points the smart pointer at the handle's object; a null or stale handle gives nothing and a stale one is cleared.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// The engine heap.  src: PC_PDB_2019 MemoryManager
class MemoryManager;

// The heap and its init fence.  src: PC_PDB_2019 (cbuffer, uiinitFence)
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    // Returns the heap, setting it up on first use.
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* apMemoryManager, unsigned int* apInitFence);
};

namespace Workshop {
    // src: PC_PDB_2019 Workshop::ContextData
    struct ContextData {
        NiPoint3 LookPos;
        NiPoint3 LookDir;
        float fZAngle;
        TESObjectCELL* pParentCell;
        TESWorldSpace* pWorldSpace;
    };

    // src: PC_PDB_2019 0x140213720
    bool CanStoreRef(TESObjectREFR& arRef);

    void RequestStorePlacementItem(const ContextData& arContext);
}

// A message box answer handler.  src: PC_PDB_2019 IMessageBoxCallback
class IMessageBoxCallback {
public:
    virtual ~IMessageBoxCallback();
};

namespace Workshop {
    // Stores the placed item when the player answers yes.  src: PC_PDB_2019 Workshop::RequestStoreCallback
    class RequestStoreCallback : public IMessageBoxCallback {
    public:
        // src: PC_PDB_2019 0x1402366d0
        RequestStoreCallback(TESObjectREFR& arRef, const ContextData& arContext);

        static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMem);

        uint64_t unk8;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
    };
}

enum WARNING_TYPES {
    WARNING_TYPE_26 = 0x1a,
};

// src: PC_PDB_2019 MessageMenuManager
class MessageMenuManager {
public:
    // src: PC_PDB_2019 0x1412ada60
    void CreateYesNoMessage(const char* apTitle, const char* apText, IMessageBoxCallback* apCallback,
                            WARNING_TYPES aeWarning, bool abShowWarningOnlyOnce, bool abForceToTop);
};

// src: PC_PDB_2019 MessageMenuManager::pinstanceS
extern MessageMenuManager* DAT_1458d0ae8;

// src: PC_PDB_2019 0x1400431d0
int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...);

// The handle of the item being placed.
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1458df96c;
// The store prompt and the name shown for splines (game settings).
extern SettingT<GameSettingCollection> DAT_1436dc1b0;
extern SettingT<GameSettingCollection> DAT_1436dc1c8;
// The empty title.
extern const char DAT_142c4bb83[];

// Asks the player whether to store the item being placed.
// src: PC_PDB_2019 0x1401f53c0
void Workshop::RequestStorePlacementItem(const ContextData& arContext)
{
    NiPointer<TESObjectREFR> spitem;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458df96c, spitem);
    if (spitem && CanStoreRef(*spitem)) {
        char cmessage[256];
        BSsprintf(cmessage, sizeof(cmessage), DAT_1436dc1b0.uValue.str,
                  spitem->IsSpline() ? DAT_1436dc1c8.uValue.str : spitem->GetDisplayFullName());
        DAT_1458d0ae8->CreateYesNoMessage(DAT_142c4bb83, cmessage, new RequestStoreCallback(*spitem, arContext),
                                          WARNING_TYPE_26, false, false);
    }
}
}   // namespace f4m_1401f53c0

// @f4 0x1401f5a40
namespace f4m_1401f5a40 {
class BGSKeyword;
class TESObjectREFR;

class BaseFormComponent;
class TESFile;
class TBO_InstanceData;

enum FormType : uint8_t { kFormList = 0x5e };

class TESForm {
public:
    virtual ~TESForm();
    virtual void UnmodeledVirtual01();
    virtual void UnmodeledVirtual02();
    virtual void UnmodeledVirtual03();
    virtual void UnmodeledVirtual04();
    virtual void UnmodeledVirtual05();
    virtual void CopyComponent(BaseFormComponent* source);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual void UnmodeledVirtual10();
    virtual bool LoadEdit(TESFile* file);
    virtual void UnmodeledVirtual12();
    virtual void UnmodeledVirtual13();
    virtual void UnmodeledVirtual14();
    virtual void UnmodeledVirtual15();
    virtual void UnmodeledVirtual16();
    virtual void UnmodeledVirtual17();
    virtual void UnmodeledVirtual18();
    virtual void UnmodeledVirtual19();
    virtual void UnmodeledVirtual20();
    virtual void UnmodeledVirtual21();
    virtual void InitItemImpl();
    virtual void UnmodeledVirtual23();
    virtual void UnmodeledVirtual24();
    virtual void UnmodeledVirtual25();
    virtual void UnmodeledVirtual26();
    virtual void UnmodeledVirtual27();
    virtual void UnmodeledVirtual28();
    virtual void UnmodeledVirtual29();
    virtual void UnmodeledVirtual30();
    virtual void UnmodeledVirtual31();
    virtual void UnmodeledVirtual32();
    virtual void UnmodeledVirtual33();
    virtual void UnmodeledVirtual34();
    virtual void UnmodeledVirtual35();
    virtual void UnmodeledVirtual36();
    virtual void UnmodeledVirtual37();
    virtual void UnmodeledVirtual38();
    virtual void UnmodeledVirtual39();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void UnmodeledVirtual42();
    virtual void UnmodeledVirtual43();
    virtual void UnmodeledVirtual44();
    virtual void UnmodeledVirtual45();
    virtual bool IsBoundObject() const;

    void* formData;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

private:
    volatile long refCount;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, const TBO_InstanceData* instanceData) const;
};

template <class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase {};

template <class T> class NiPointer {
public:
    NiPointer() : ptr(0) {}
    T* get() const { return ptr; }

private:
    T* ptr;
};

template <class T> class RetainedRef {
public:
    explicit RetainedRef(T* ptr) : ptr(ptr) {}
    ~RetainedRef() {
        if (ptr) {
            ptr->DecRefCount();
        }
    }

    T* const ptr;
};

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Storage = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Storage {};

class HandleManager;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

struct ConditionCheckParams {
    ConditionCheckParams(TESObjectREFR* actionRef, TESObjectREFR* targetRef, const TESForm* sourceForm);

private:
    void* referencesAndData[12];
    uint32_t flags;
    bool useAliases;
};

class TESCondition {
public:
    bool IsTrueForAllButFunction(ConditionCheckParams& params, unsigned int function) const;

private:
    void* head;
};

template <int Type> class BGSTypedKeywordValueArray {
public:
    bool HasKeyword(BGSKeyword* keyword) const;

    uint16_t* indices;
    uint32_t size;
};

template <class T, class Allocator> class BSTArray;
template <class First, class Second> struct BSTTuple;
class BGSTypedFormValuePair {
public:
    union SharedVal;
};

class BGSSoundDescriptorForm;
class BGSPickupPutdownSounds {
public:
    virtual ~BGSPickupPutdownSounds();

private:
    BGSSoundDescriptorForm* pickupSound;
    BGSSoundDescriptorForm* putdownSound;
};

class TESDescription {
public:
    virtual ~TESDescription();

private:
    unsigned char descriptionData[0x10];
};

class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription {
public:
    struct ConstructibleObjectData {
        uint32_t countsAndFlags;
    };

    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pRequiredItemA;
    TESCondition Conditions;
    TESForm* pCreatedItem;
    BGSKeyword* pBenchKeyword;
    ConstructibleObjectData Data;
    BGSTypedKeywordValueArray<9> FilterKeywordA;
};

extern BSPointerHandle<TESObjectREFR> DAT_1458dfdbc;
extern TESObjectREFR* DAT_145aa4388;
extern BGSKeyword* DAT_1458df7c8;

namespace Workshop {
unsigned int GetStoredItemCount(const TESForm& item);

enum { kHasPerkCondition = 0x11c0 };

// src: PC_PDB_2019 0x1401f5a40
bool WorkshopCanShowRecipe(BGSConstructibleObject* apRecipe, BGSKeyword* apFilter) {
    bool canShow = false;
    NiPointer<TESObjectREFR> spworkshop;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458dfdbc, spworkshop);
    TESForm* createdItem = 0;
    if (apRecipe) {
        createdItem = apRecipe->pCreatedItem;
    }
    ConditionCheckParams params(DAT_145aa4388, DAT_145aa4388, 0);
    const RetainedRef<TESObjectREFR> workshop(spworkshop.get());
    if (createdItem && (createdItem->IsBoundObject() || createdItem->formType == kFormList) &&
        (GetStoredItemCount(*createdItem) != 0 ||
         apRecipe->Conditions.IsTrueForAllButFunction(params, kHasPerkCondition) ||
         apRecipe->FilterKeywordA.HasKeyword(DAT_1458df7c8)) &&
        workshop.ptr && workshop.ptr->HasKeyword(apRecipe->pBenchKeyword, 0) &&
        ((!apFilter && apRecipe->FilterKeywordA.size == 0) || (apFilter && apRecipe->FilterKeywordA.HasKeyword(apFilter)))) {
        canShow = true;
    }
    return canShow;
}
}
}   // namespace f4m_1401f5a40
