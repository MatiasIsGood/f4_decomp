// src/f4staging/f4blk_140180000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Setting.h"
#include "BSSpinLock.h"

// @f4 0x14018beb0
namespace f4m_14018beb0 {
class HandleManager;

// src: reasoned name (the memory context of the current thread; 100 is the context of reference persistence)
extern __declspec(thread) int32_t DAT_146a8c9c0;

// src: reasoned name (switches the thread's memory context for its scope and restores the previous one)
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(int32_t aiContext)
    {
        iPrevious = DAT_146a8c9c0;
        DAT_146a8c9c0 = aiContext;
    }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = iPrevious; }

    int32_t iPrevious;
};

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
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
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
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// src: PC_PDB_2019 (BGSDynamicPersistenceManager; 0x28 bytes, only the functions used here)
class BGSDynamicPersistenceManager
{
public:
    // src: PC_PDB_2019 0x14018c160
    bool DemoteReference(TESObjectREFR* apRef, TESForm* apOwner, bool abForce);
    void DemoteReferences(const BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>* apPromotedRefArray,
        TESForm* apOwner);
};

// src: PC_PDB_2019 0x14018beb0
// Demotes every reference of the array that still exists, under the persistence memory context.
void BGSDynamicPersistenceManager::DemoteReferences(
    const BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>* apPromotedRefArray, TESForm* apOwner)
{
    ScopedMemoryContext context(100);
    for (uint32_t i = 0; i < apPromotedRefArray->size; ++i)
    {
        // Look the reference up by its handle.
        // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
        // handed straight to GetSmartPointer keeps the pointer on the stack and gives other registers their roles.
        BSPointerHandle<TESObjectREFR> href = (*apPromotedRefArray)[i];
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(href));
        if (spref)
        {
            // Demote it; the holder drops the reference afterwards.
            DemoteReference(spref, apOwner, false);
        }
    }
}
}   // namespace f4m_14018beb0

// @f4 0x14018bf80
namespace f4m_14018bf80 {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    bool operator==(const BSUntypedPointerHandle& arHandle) const { return uiHandle == arHandle.uiHandle; }

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class Actor;
typedef BSPointerHandle<Actor> ActorHandle;

class ExtraDataList;

// src: PC_PDB_2019 (class name).  Reasoned layout.
class TESForm {
public:
    virtual ~TESForm();
    virtual void Virtual001();
    virtual void Virtual002();
    virtual void Virtual003();
    virtual void Virtual004();
    virtual void Virtual005();
    virtual void Virtual006();
    virtual void Virtual007();
    virtual void Virtual008();
    virtual void Virtual009();
    virtual void Virtual010();
    virtual void Virtual011();
    virtual void Virtual012();
    virtual void Virtual013();
    virtual void Virtual014();
    virtual void Virtual015();
    virtual void Virtual016();
    virtual void Virtual017();
    virtual void Virtual018();
    virtual void Virtual019();
    virtual void Virtual020();
    virtual void Virtual021();
    virtual void Virtual022();
    virtual void Virtual023();
    virtual void Virtual024();
    virtual void Virtual025();
    virtual void Virtual026();
    virtual void Virtual027();
    virtual void Virtual028();
    virtual void Virtual029();
    virtual void Virtual030();
    virtual void Virtual031();
    virtual void Virtual032();
    virtual void Virtual033();
    virtual void Virtual034();
    virtual void Virtual035();
    virtual void Virtual036();
    virtual void Virtual037();
    virtual void Virtual038();
    virtual void Virtual039();
    virtual void Virtual040();
    virtual void Virtual041();
    virtual void Virtual042();
    virtual void Virtual043();
    virtual void Virtual044();
    virtual void Virtual045();
    virtual void Virtual046();
    virtual void Virtual047();
    virtual void Virtual048();
    virtual void Virtual049();
    virtual void Virtual050();
    virtual void Virtual051();
    virtual void Virtual052();
    virtual void Virtual053();
    virtual void Virtual054();
    virtual void Virtual055();
    virtual void Virtual056();
    virtual void Virtual057();
    virtual void Virtual058();
    virtual void Virtual059();
    virtual void Virtual060();
    virtual void Virtual061();
    virtual void Virtual062();
    virtual void Virtual063();
    virtual void Virtual064();
    virtual void Virtual065();
    virtual void Virtual066();
    virtual void Virtual067();
    virtual void Virtual068();
    virtual void Virtual069();
    virtual void Virtual070();
    virtual void Virtual071();
    virtual void Virtual072();
    virtual void Virtual073();
    virtual void Virtual074();
    virtual void Virtual075();
    virtual void Virtual076();
    virtual void Virtual077();
    virtual void Virtual078();
    virtual void Virtual079();
    virtual void Virtual080();
    virtual void Virtual081();
    virtual void Virtual082();
    virtual void Virtual083();
    virtual void Virtual084();
    virtual void Virtual085();
    virtual void Virtual086();
    virtual void Virtual087();
    virtual void Virtual088();
    virtual bool CanBePromoted();

    uint8_t unk08[0x10 - 0x08];
    uint32_t uiFormFlags;  // 10
    uint32_t uiFormID;     // 14
    uint8_t unk18[0x1A - 0x18];
    uint8_t ucFormType;    // 1A
};

enum {
    kFormType_ACHR = 0x41,
    kFormType_QUST = 0x3F
};

// src: PC_PDB_2019 (class and member names).  Layout from the 2019 symbols.
class TESObjectREFR : public TESForm {
public:
    void SetRefPersists(bool abPersists);
    bool GetPermanentlyPersistent() const;
    void EnsureStartingPosition();

    uint8_t unk20[0x100 - 0x20];
    ExtraDataList* pExtraList;  // 100
};

// src: PC_PDB_2019 (class and member names)
class Actor : public TESObjectREFR {
public:
    ActorHandle GetActorHandle();
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    void AddPromotedRefOwner(TESForm* apOwner);
};

// src: PC_PDB_2019 (class and member names)
class BGSSaveLoadGame {
public:
    bool LoadForm(TESForm* apForm);
};

// src: PC_PDB_2019 (class and member names)
class BGSLargeRefData {
public:
    static bool IsLargeRef(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 (class and member names)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    void RemoveAt(unsigned int auiIndex)
    {
        if (size == 1) {
            if (this->data) {
                size = 0;
            }
        } else {
            MoveItems(this->data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }
};

extern BGSSaveLoadGame* DAT_145a73360;  // the save/load manager
extern BSSpinLock DAT_1458d46d0;         // guards the promoted references
extern BSTArray<BSTTuple<ActorHandle, TESForm*>, BSTArrayHeapAllocator> DAT_1458d46d8;  // promoted actors and owners

// Whether a reference already persists (unnamed in the shared symbol map)
bool FUN_1403f4db0(TESObjectREFR* apRef);
void NotifyRegisteredManager_140152980(void* apRef, unsigned int auiFlags);

// src: PC_PDB_2019 (class and member names)
class BGSDynamicPersistenceManager {
public:
    bool PromoteReference(TESObjectREFR* apRef, TESForm* apOwner);
};

// src: PC_PDB_2019 0x14018bf80
bool BGSDynamicPersistenceManager::PromoteReference(TESObjectREFR* apRef, TESForm* apOwner)
{
    ScopedMemoryContext context(100);
    bool bPromoted = false;
    if (apRef->CanBePromoted()) {
        BSAutoLock<BSSpinLock> kLocker(DAT_1458d46d0);
        if (!FUN_1403f4db0(apRef)) {
            apRef->SetRefPersists(true);
        }
        apRef->pExtraList->AddPromotedRefOwner(apOwner);
        if (!apRef->GetPermanentlyPersistent() && !DAT_145a73360->LoadForm(apRef)) {
            apRef->uiFormFlags &= ~0x200000u;
        }
        if (!BGSLargeRefData::IsLargeRef(apRef) || (apOwner && apOwner->ucFormType != kFormType_QUST)) {
            NotifyRegisteredManager_140152980(apRef, 0x2000000);
            apRef->EnsureStartingPosition();
        }
        Actor* pActor = apRef->ucFormType == kFormType_ACHR ? static_cast<Actor*>(apRef) : nullptr;
        if (pActor) {
            const ActorHandle haref = pActor->GetActorHandle();
            int iCount = static_cast<int>(DAT_1458d46d8.size);
            for (int i = 0; i < iCount; ++i) {
                if (DAT_1458d46d8[i].second == apOwner && DAT_1458d46d8[i].first == haref) {
                    DAT_1458d46d8.RemoveAt(i);
                    --i;
                    --iCount;
                }
            }
        }
        bPromoted = true;
    }
    return bPromoted;
}
}   // namespace f4m_14018bf80
