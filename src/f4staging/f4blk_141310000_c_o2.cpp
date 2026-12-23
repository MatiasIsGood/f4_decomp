// src/f4staging/f4blk_141310000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x14131c310
namespace f4m_14131c310 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_14131c310 {
    uint8_t unk00[0x50];
    BSSpinLock lock;
    uint8_t flag58;
    uint8_t flag59;
};

void FUN_14131c310(Obj_14131c310* self) {
    LockGuard guard(&self->lock);
    self->flag58 = 0;
    self->flag59 = 1;
}
}   // namespace f4m_14131c310

// @f4 0x14131c370
namespace f4m_14131c370 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_14131c370 {
    uint8_t unk00[0x50];
    BSSpinLock lock;
    uint8_t flag58;
    uint8_t flag59;
};

extern "C" void FUN_14131c0c0(Obj_14131c370* self);

void FUN_14131c370(Obj_14131c370* self) {
    LockGuard guard(&self->lock);
    self->flag59 = 0;
    FUN_14131c0c0(self);
}
}   // namespace f4m_14131c370

// @f4 0x14131c3d0
namespace f4m_14131c3d0 {
// BSTScatterTableEntry<unsigned __int64, unsigned __int64, BSTSetKeyValuePolicy>  // src: PDB 1.10.155
struct ObjectBindEntry14031c3d0 {
    unsigned __int64 Item;                 // 00
    ObjectBindEntry14031c3d0* pNext;       // 08
};

// BSTSet<unsigned __int64, BSTScatterTableDefaultHashPolicy>  // src: PDB 1.10.155
struct InitiallyLoadedObjects14031c3d0 {
    char pad00[0x0C];
    unsigned int uiSize;                   // 0C
    char pad10[0x18];
    ObjectBindEntry14031c3d0* pTable;      // 28
};

// GameScript::ObjectBindPolicy::InitScripts  // src: PDB 1.10.155
extern void FUN_14131bee0(void* aThis, unsigned __int64 aItem) throw();

namespace GameScript {

// src: PC_PDB_2019 0x14131c3d0
class ObjectBindPolicy {
public:
    void ResetAllScripts();

private:
    char base00[0x50];
    BSSpinLock kQueueLock;                                  // 50
    bool bResolveCalled;                                    // 58
    bool bIgnoringClear;                                    // 59
    bool bInitialLoadDone;                                  // 5A
    char pad5B[5];
    char kQueuedObjects[0x30];                              // 60
    char kQueuedAliases[0x18];                              // 90
    InitiallyLoadedObjects14031c3d0 kInitiallyLoadedObjects; // A8
};

} // namespace GameScript

// src: PC_PDB_2019 0x14131c3d0
void GameScript::ObjectBindPolicy::ResetAllScripts()
{
    BSAutoLock<BSSpinLock> guard(kQueueLock);

    ObjectBindEntry14031c3d0* pTable = kInitiallyLoadedObjects.pTable;
    ObjectBindEntry14031c3d0* current = nullptr;
    ObjectBindEntry14031c3d0* scanEnd = nullptr;
    ObjectBindEntry14031c3d0* end;

    if (pTable != nullptr) {
        current = kInitiallyLoadedObjects.pTable;
        scanEnd = &pTable[kInitiallyLoadedObjects.uiSize];
        while (current < scanEnd ? current->pNext == nullptr : false)
            ++current;
    }
    if (kInitiallyLoadedObjects.pTable != nullptr)
        end = &pTable[kInitiallyLoadedObjects.uiSize];
    else
        end = nullptr;

    while (current != end) {
        FUN_14131bee0(this, current->Item);
        do
            ++current;
        while (current < scanEnd && current->pNext == nullptr);
    }
}
}   // namespace f4m_14131c3d0

// @f4 0x14131c580
namespace f4m_14131c580 {
// BSScript::ObjectBindPolicy::ResolveNPCTemplate
// src: PDB 1.10.155

struct BSTSmartPointerIntrusiveRefCount;

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;

extern void* FUN_141320f70(void* a_form);
extern void FUN_141b0f450(char* a_manager, unsigned int* a_flags);
extern void FUN_141b0f2e0(void* a_manager, void* a_memory, bool a_flag);
extern void FUN_141b10d00(void* a_base);
extern void FUN_141b10fc0(void* a_base);

class BSFixedString {
public:
    ~BSFixedString();

private:
    void* m_data;
};

class NamedEntryList1426ff320 {
public:
    void Clear();
};

class TESForm {
public:
    bool IsCreated() const;
};

class BSScrapArrayAllocator {
public:
    void Deallocate();
};

class LookupManager;

class ObjectLookup {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual LookupManager* GetLookupManager();
};

class LookupManager {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual uint64_t GetObjectHandle(uint32_t a_type, TESForm* a_form);
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual TESForm* LookupForm(uint32_t a_type, uint64_t a_handle);
};

namespace BSScript {

class BoundScript : public NamedEntryList1426ff320 {
public:
    long refCount;
    int32_t unk04;
    BSFixedString name;
};

}  // namespace BSScript

template <class T, class TRefCountPolicy>
class BSTSmartPointer {
public:
    T* m_ptr;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator {
public:
    BSScrapArray() : m_unk00(0), m_data(0), m_capacity(0) { FUN_141b10d00(&m_base); }

    void* m_unk00;
    T* m_data;
    uint32_t m_capacity;
    uint32_t m_unk14;
    BSTArrayBase m_base;
};

namespace BSScript {

class ObjectBindPolicy {
public:
    void GetBoundInfoDiff(uint64_t a_handle,
        BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>>& a_diff) const;
    void AddBoundInfo(uint64_t a_handle,
        const BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>>& a_diff);

    void* m_unk00;
    void* m_unk08;
};

}  // namespace BSScript

void FUN_14131c580(BSScript::ObjectBindPolicy* a_self, uint64_t a_handle)
{
    typedef BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> BoundScriptPointer;
    typedef BSScrapArray<BoundScriptPointer> BoundScriptArray;

    ObjectLookup* lookup = static_cast<ObjectLookup*>(a_self->m_unk08);
    LookupManager* manager = lookup->GetLookupManager();
    TESForm* form = manager->LookupForm(0x2D, a_handle);
    if (!form)
        return;
    if (form->IsCreated())
        return;
    TESForm* base = static_cast<TESForm*>(FUN_141320f70(form));
    if (!base)
        return;
    if (base == form)
        return;

    uint64_t baseHandle = manager->GetObjectHandle(0x2D, base);
    BoundScriptArray diff;
    a_self->GetBoundInfoDiff(baseHandle, diff);
    a_self->AddBoundInfo(a_handle, diff);

    BoundScriptPointer* p = diff.m_data;
    if (p) {
        if (diff.m_base.size) {
            uint64_t n = diff.m_base.size;
            do {
                BSScript::BoundScript* object = p->m_ptr;
                if (object) {
                    if (_InterlockedDecrement(&object->refCount) == 0) {
                        object->Clear();
                        object->name.~BSFixedString();
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        FUN_141b0f2e0(&DAT_1438cc980, object, false);
                    }
                }
                ++p;
            } while (--n);
        }
        diff.Deallocate();
        diff.m_base.size = 0;
    }
    FUN_141b10fc0(&diff.m_base);
}
}   // namespace f4m_14131c580

// @f4 0x14131c7c0
namespace f4m_14131c7c0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned* apuiInitFence) throw();
extern void FUN_141b0f2e0(MemoryManager* self, void* apMem, bool abAlignmentRequired) throw();
extern void FUN_141b10d00(BSTArrayBase* self) throw();
extern void FUN_141b10fc0(BSTArrayBase* self) throw();
extern bool FUN_141b10d50(BSTArrayBase* self, void* arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize) throw();
extern void FUN_1426ff320(void* self) throw();

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable.  src: RTTI
extern const void* DAT_142c49db8[];

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* data;
};

class BSScrapArrayAllocator {
public:
    void Deallocate() throw();
    void* pAllocator;
    void* data;
    uint32_t capacity;
};

struct ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() throw() {
        pAllocator = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(this);
    }
    ~BSScrapArray() throw() {
        if (data) {
            T* p = static_cast<T*>(data);
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i)
                p[i].~T();
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    void reserve(uint32_t auiSize) {
        ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10d50(this, &functor, auiSize, sizeof(T));
    }
    void push_back(const T& item) throw() {
        ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject) throw() { _InterlockedIncrement(&apObject->refCount); }
    template <class T>
    static void Release(T* apObject) throw() {
        if (apObject && _InterlockedDecrement(&apObject->refCount) == 0)
            delete apObject;
    }
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pObject(other.pObject) {
        if (pObject)
            RefCount::Acquire(pObject);
    }
    ~BSTSmartPointer() throw() {
        RefCount::Release(pObject);
    }
    T* get() const { return pObject; }
    operator bool() const { return pObject != 0; }
    T* pObject;
};

namespace BSScript {
class BoundScript {
public:
    ~BoundScript() throw() { FUN_1426ff320(this); }
    static void operator delete(void* p) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, p, false);
    }
    volatile long refCount;
    BSFixedString sClassName;
};

class MergedBoundScript {
public:
    MergedBoundScript(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arChild) : spChildScript(arChild) {}
    ~MergedBoundScript() throw() {}
    BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> spChildScript;
    BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> spParentScript;
};

class IObjectHandlePolicy {
public:
    virtual void Unk00();
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle);
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle);
};

class IVirtualMachine {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

class ObjectBindPolicy {
public:
    virtual ~ObjectBindPolicy();
    IVirtualMachine* pVM;
};
}

class TESForm {
public:
    uint8_t pad00[0x14];
    uint32_t formID;
};

namespace GameScript {
class FragmentSystem {
public:
    bool GetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>& arBoundScript) const throw();
};

class ObjectBindPolicy : public BSScript::ObjectBindPolicy {
public:
    void InitScripts(unsigned __int64 auiCObjHandle) throw();
protected:
    virtual void EnsureBaseDataLoaded(unsigned __int64 auiCObjHandle);
private:
    void InitScriptsImpl(unsigned __int64 auiObject, const BSScrapArray<BSScript::MergedBoundScript>& aBoundInfoA, bool abCreateIfNecessary) throw();
};
}

class GameVM {
public:
    uint8_t pad00[0x368];
    GameScript::FragmentSystem fragmentSystem;
};
extern GameVM* DAT_1458d3308;

// src: PC_PDB_2019 0x14131c7c0
void GameScript::ObjectBindPolicy::EnsureBaseDataLoaded(unsigned __int64 auiCObjHandle)
{
    InitScripts(auiCObjHandle);
    BSScript::IObjectHandlePolicy* pHandlePolicy = pVM->GetObjectHandlePolicy();
    if (pHandlePolicy->HandleIsType(0, auiCObjHandle)) {
        TESForm* pForm = static_cast<TESForm*>(pHandlePolicy->GetObjectForHandle(0, auiCObjHandle));
        if (pForm) {
            BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> pfragmentBindInfo;
            if (DAT_1458d3308->fragmentSystem.GetFragmentBoundInfo(pForm->formID, pfragmentBindInfo) && pfragmentBindInfo) {
                BSScrapArray<BSScript::MergedBoundScript> fragmentScriptA;
                fragmentScriptA.reserve(1);
                fragmentScriptA.push_back(BSScript::MergedBoundScript(pfragmentBindInfo));
                InitScriptsImpl(auiCObjHandle, fragmentScriptA, false);
            }
        }
    }
}
}   // namespace f4m_14131c7c0

// @f4 0x14131c9c0
namespace f4m_14131c9c0 {
// rewrite: w16 (insights R1880)

// src: PC_PDB_2019 0x14131c9c0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d8fcc8[];
extern uint8_t DAT_142d8fce0[];
bool FUN_1412c6d60(uint8_t*);
uint8_t* FUN_1412c6590(uint8_t*, uint64_t);
void FUN_140153c60(uint8_t*, bool);
void FUN_1403fb460(uint8_t*, uint8_t*, uint8_t*, bool);

void FUN_14131c9c0(uint8_t* self, uint64_t a1)
{
    uint64_t l48[2];
    uint64_t l38[2];
    uint64_t l28[2];
    bool r0;
    uint64_t t1;
    FUN_1412c6590(((uint8_t*)l28), a1);
    if ((*(uint64_t*)((uint8_t*)l28) != (uint64_t)0)) {
        FUN_140153c60((uint8_t*)*(uint64_t*)((uint8_t*)l28), false);
    }
    r0 = FUN_1412c6d60(((uint8_t*)l28));
    if (((uint8_t)r0 != (uint8_t)0x0)) {
        t1 = *(uint64_t*)((uint8_t*)l28 + 0x8);
        *(uint64_t*)((uint8_t*)l38) = (uint64_t)DAT_142d8fcc8;
        *(uint16_t*)((uint8_t*)l38 + 0x8) = (uint16_t)*(uint16_t*)((uint8_t*)l28 + 0x10);
        *(uint64_t*)((uint8_t*)l48) = (uint64_t)DAT_142d8fce0;
        *(uint8_t*)((uint8_t*)l48 + 0x8) = (uint8_t)0x0; *(uint8_t*)(((uint8_t*)l48 + 0x8) + 1) = (uint8_t)0x0;
        FUN_1403fb460((uint8_t*)t1, ((uint8_t*)l38), ((uint8_t*)l48), false);
    }
}
}   // namespace f4m_14131c9c0
