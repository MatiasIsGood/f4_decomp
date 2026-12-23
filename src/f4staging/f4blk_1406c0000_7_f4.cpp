// src/f4staging/f4blk_1406c0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1406c7250
namespace f4m_1406c7250 {
class BGSKeyword;
class HandleManager;
class TBO_InstanceData;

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
    // A handle is copied member by member; with this constructor it is passed and returned through memory.
    BSPointerHandle(const BSPointerHandle& arHandle) { m_handle.m_handle = arHandle.m_handle.m_handle; }

    bool operator==(const BSPointerHandle& arHandle) const { return m_handle.m_handle == arHandle.m_handle.m_handle; }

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

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; bit 11 of the form flags marks a disabled form)
class TESForm
{
public:
    virtual ~TESForm();

    // src: reasoned name (bit 11 of the form flags)
    bool IsDisabledForm() const { return ((uint8_t)(formFlags >> 11) & 1) != 0; }

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (IKeywordFormBase)
// src: modding-community layout (HasKeyword in virtual slot 1)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();   // src: PC_PDB_2019 0x140411410

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    IKeywordFormBase keywordFormBase;       // 50  IKeywordFormBase
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns the reference a handle lookup returned and drops it when it goes out of scope)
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

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);   // src: PC_PDB_2019 0x1409cc980
}

// src: PC_PDB_2019 0x1401e29d0 (PowerArmor::GetPipboyLightOverrideKeyword, a name not bound to its address yet)
BGSKeyword* FUN_1401e29d0();

namespace
{

// src: PC_PDB_2019 0x1406c7250
bool ShouldExitPowerArmor(Actor& arActor, BSPointerHandle<TESObjectREFR> ahTarget)
{
    // Only an actor in power armor has any to leave.
    if (PowerArmor::QActorInPowerArmor(arActor)) {
        // Find the target reference.
        // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
        // destructor handed straight to the lookup compiles to different code.
        NiPointer<TESObjectREFR> splookup;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahTarget, splookup);
        BSScopedHandleRef<TESObjectREFR> sptarget(splookup);

        // A target that is gone, or the actor itself, ends the power armor use.
        if (!sptarget || arActor.GetHandle() == ahTarget)
            return true;
        // So does a disabled target that carries the Pip-Boy light override keyword.
        if (sptarget->keywordFormBase.HasKeyword(FUN_1401e29d0(), 0) && sptarget->IsDisabledForm())
            return true;
        return false;
    }
    return false;
}

}
}   // namespace f4m_1406c7250

// @f4 0x1406c7cd0
namespace f4m_1406c7cd0 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);

struct UnkArray_1406c7cd0
{
    UnkArray_1406c7cd0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList_1406c7cd0
{
    UnkList_1406c7cd0() { unk18 = false; }

    UnkArray_1406c7cd0 unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    UnkList_1406c7cd0 unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureActivate : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureActivate();
};

BGSProcedureBase* FUN_1406c7cd0()
{
    return new BGSProcedureActivate();
}
}   // namespace f4m_1406c7cd0
