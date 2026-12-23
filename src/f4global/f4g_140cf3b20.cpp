#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"
#include "BSExtraData.h"
#include "BSPointerHandle.h"
#include "BSScript_IVirtualMachine.h"
#include <intrin.h>
#include <new>

class BGSKeyword;
class TESContainer;

namespace BSScript {
    struct IObjectHandlePolicy {
        virtual ~IObjectHandlePolicy();
        virtual void unk08(); virtual void unk10(); virtual void unk18();
        virtual void unk20(); virtual void unk28(); virtual void unk30();
        virtual uint64_t GetHandleForObject(uint32_t auiTypeID, const void* apObject) = 0;
    };

    class MergedBoundScript {
    public:
        ~MergedBoundScript();   // 0x140cf8360
        uint64_t unk00;
        uint64_t unk08;
    };

    class ObjectBindPolicy {
    public:
        void CallGetBoundInfo(uint64_t auiHandle, bool abUnk, BSScrapArray<MergedBoundScript>& arScripts) const {
            GetBoundInfoImpl(auiHandle, abUnk, arScripts);
        }
    private:
        void GetBoundInfoImpl(uint64_t auiHandle, bool abUnk, BSScrapArray<MergedBoundScript>& arScripts) const; // 0x1426e4f60
    };
}

class ExtraLinkedRef : public BSExtraData {
public:
    bool HasLinkedRef(BGSKeyword* apKeyword) const; // 0x1400b9ff0
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t aeType) const; // 0x140080680
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class ExtraDataList {
public:
    uint64_t unk00;
    BaseExtraList baseExtra; // 0x8 (size 0x18)
    BSReadWriteLock lock;    // 0x20
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetContainerReferenceHandle() const; // 0x14008b660
};

struct InventoryEntry {
    uint64_t unk00;
    uint64_t unk08;
};

class BGSInventoryList {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    InventoryEntry* items;   // 0x58 (16 B elements)
    uint64_t unk60;
    uint32_t count;          // 0x68
    uint32_t unk6c;
    uint64_t unk70;
    BSReadWriteLock lock;    // 0x78

    struct SimpleIter {
        InventoryEntry* pCur;
        explicit SimpleIter(InventoryEntry* ap) : pCur(ap) {}
        InventoryEntry& operator*() const { return *pCur; }
        SimpleIter& operator++() { ++pCur; return *this; }
        bool operator!=(const SimpleIter& arOther) const { return pCur != arOther.pCur; }
    };

    SimpleIter begin() const { return SimpleIter(!count ? 0 : items); }
    SimpleIter end() const { return SimpleIter(!count ? 0 : items + count); }
};

struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { if (pLock) pLock->LockForRead(); }
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    ~BSScrapArray() {
        T* p = static_cast<T*>(QBuffer());
        if (p) {
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i) {
                p[i].~T();
            }
            Deallocate();
            size = 0;
        }
    }

    void push_back(const T& arVal) {
        uint32_t idx = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), QAllocSize(), sizeof(T));
        if (idx != 0xffffffff) {
            T* slot = static_cast<T*>(QBuffer()) + idx;
            if (slot) {
                new (slot) T(arVal);
            }
        }
    }

    T& operator[](uint32_t auiIdx) { return static_cast<T*>(QBuffer())[auiIdx]; }

    struct iterator : public BSTArrayIteratorBase {
        T* pCur;
        explicit iterator(T* ap) : pCur(ap) {}
        T& operator*() const { return *pCur; }
        iterator& operator++() { ++pCur; return *this; }
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
    };

    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(QBuffer())); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(QBuffer()) + size); }
};

struct FormEntry {
    uint64_t key;
    TESForm* value;
    FormEntry* next;
};

struct FormTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    FormEntry* sentinel;
    uint64_t unk20;
    FormEntry* entries;

    static inline bool IsEmpty(const FormEntry* apCur, const FormEntry* apBound) {
        return apCur < apBound && apCur->next == 0;
    }

    struct iterator {
        FormEntry* pCur;
        FormEntry* pBound;
        iterator() : pCur(0), pBound(0) {}
        iterator(FormEntry* apFirst, FormEntry* apLast) : pCur(apFirst), pBound(apLast) {}
        void SkipEmpty() {
            while (IsEmpty(pCur, pBound)) {
                ++pCur;
            }
        }
        TESForm* operator*() const { return pCur ? pCur->value : 0; }
        iterator& operator++() {
            do {
                ++pCur;
            } while (IsEmpty(pCur, pBound));
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
    };

    iterator begin() {
        iterator it;
        if (entries) {
            it.pCur = entries;
            it.pBound = entries + capacity;
            it.SkipEmpty();
        }
        return it;
    }

    iterator end() {
        FormEntry* pEnd = entries ? entries + capacity : 0;
        return iterator(pEnd, pEnd);
    }
};

struct GameVM {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    BSScript::IVirtualMachine* vm;
};

struct FindRefFunctor {
    TESObjectREFR* refer;
    uint8_t found;
    uint32_t unk0c;
};

struct DeferredContainerContext {
    void* scratch;
    FindRefFunctor* functor;
};

struct VMRefPtr {
    BSScript::IVirtualMachine* pPtr;
    explicit VMRefPtr(BSScript::IVirtualMachine* ap) : pPtr(0) {
        if (ap) {
            pPtr = ap;
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
        }
    }
    ~VMRefPtr() {
        if (pPtr && (_InterlockedExchangeAdd(reinterpret_cast<long*>(&pPtr->uiRefCount), -1) - 1) == 0) {
            delete pPtr;
        }
    }
    BSScript::IVirtualMachine* operator->() const { return pPtr; }
};

extern GameVM* DAT_1458d3308;
extern FormTable* DAT_1458d36c8;
extern BSReadWriteLock DAT_1458d4130;
extern BGSKeyword* DAT_1458df790;
extern void* DAT_1458d0888;

bool FUN_140153cc0(const TESForm* apForm);
bool FUN_1401f2e00(const TESObjectREFR* apRef);
bool FUN_1403f4da0(const TESObjectREFR* apRef);
bool FUN_1400b9ff0(const BSExtraData* apExtra, BGSKeyword* apKeyword);
bool FUN_1403f51d0(const TESObjectREFR* apRef);
class HandleManager;

// The handle table.  src: PC_PDB_2019 (class name, Entry members)
template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
public:
    class Entry {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into pointers.  src: PC_PDB_2019 (class name)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer  // src: PC_PDB_2019 0x14000ac90
    // Q14: the engine's own body, defined so the caller knows what the out-of-line call may write
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits) {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (static_cast<unsigned int>(spSmartPointerOut->m_uiRefCount) >> 11) != uiEntryIndex) {
                spSmartPointerOut = 0;
            }
        } else {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};


uint32_t FUN_140400bc0(FindRefFunctor* apFunctor, void* apItem);
TESContainer* FUN_1404011f0(TESObjectREFR* apRef);
void* FUN_1401a5f80();
void FUN_140cf55b0(TESContainer* apContainer, DeferredContainerContext* apContext);
void FUN_140cf8360(BSScript::MergedBoundScript* apScript);
void FUN_1403f4e00(TESObjectREFR* apRef, bool abPersists);
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* FUN_140411410(TESObjectREFR* apRef, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* apOut);
void FUN_140d241c0(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle);
void FUN_14018c160(void* apMgr, TESObjectREFR* apRef, TESForm* apForm, bool abUnk);
void FUN_1404115c0(TESObjectREFR* apRef, bool abWantsDelete);

static inline bool IsFormDeleted(const TESForm* apForm) {
    return (apForm->iFormFlags >> 5) & 1;
}

// Q14: the form-type check as a small inline helper returning the reference or null
static inline TESObjectREFR* AsReference(TESForm* apForm) {
    return apForm->cFormType == 0x41 ? static_cast<TESObjectREFR*>(apForm) : 0;
}

static inline bool IsFormFlagB(const TESForm* apForm) {
    return (apForm->iFormFlags >> 11) & 1;
}

// L0582: keep the handle resolver visible so the caller can track the output pointer.
static inline NiPointer<TESObjectREFR> Resolve(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& handle)
{
    NiPointer<TESObjectREFR> out;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, out);
    return out;
}

namespace {
// src: PC_PDB_2019 0x140cf3b20
void LoadGameCleanUp()
{
    VMRefPtr spVM(DAT_1458d3308->vm);
    BSScrapArray<NiPointer<TESObjectREFR> > deletedrefsA;
    BSScrapArray<NiPointer<TESObjectREFR> > demoteRefsA;

    DAT_1458d4130.LockForRead();

    // L0367: binding the global pointer by reference preserves the table and entry registers.
    FormTable* const& table = DAT_1458d36c8;
    FormTable::iterator start = table->begin();
    FormTable::iterator formiter;
    // Keep the cursor store separate from the bound, as in library entry 1423.
    (&formiter.pCur)[0] = start.pCur;
    formiter.pBound = start.pBound;
    FormTable::iterator formEnd = table->end();
    TESForm* findRef = 0;
    for (; formiter != formEnd; ) {
        if (formiter.pCur)
            findRef = formiter.pCur->value;
        ++formiter;
        if (findRef) {
            TESObjectREFR* rawRef = findRef->IsReference();
            if (rawRef) {
                NiPointer<TESObjectREFR> ref(rawRef);
                if (FUN_140153cc0(ref)) {
                    if (FUN_1401f2e00(ref) && FUN_1403f4da0(ref)) {
                        BGSKeyword* keyword = DAT_1458df790;
                        if (keyword) {
                            ExtraDataList* extra = ref->spExtraList.pPtr;
                            BSExtraData* linked = 0;
                            {
                                BSAutoReadLock lock(extra->lock);
                                linked = extra->baseExtra.GetExtraData(0x50);
                            }
                            if (linked && FUN_1400b9ff0(linked, keyword)) {
                                demoteRefsA.push_back(ref);
                            }
                        }
                    } else {
                        if ((IsFormDeleted(ref) || (AsReference(ref) && IsFormFlagB(ref))) && !FUN_1403f51d0(ref)) {
                        NiPointer<TESObjectREFR> spcontainer = Resolve(ref->spExtraList.pPtr->GetContainerReferenceHandle());

                        bool bAdd = true;
                        if (spcontainer) {
                            FindRefFunctor functor;
                            functor.refer = ref;
                            functor.found = 0;
                            functor.unk0c = 0;

                            BGSInventoryList* invList = spcontainer->pInventoryList;
                            if (invList) {
                                BSAutoReadLock lock(invList->lock);
                                for (InventoryEntry& item : *invList) {
                                    if (FUN_140400bc0(&functor, &item) != 1)
                                        break;
                                }
                            } else {
                                TESContainer* cont = FUN_1404011f0(spcontainer);
                                if (cont) {
                                    DeferredContainerContext ctx;
                                    ctx.scratch = FUN_1401a5f80();
                                    ctx.functor = &functor;
                                    FUN_140cf55b0(cont, &ctx);
                                }
                            }
                            if (functor.found)
                                bAdd = false;
                        }
                        if (bAdd) {
                            if (!IsFormDeleted(ref)) {
                                BSScrapArray<BSScript::MergedBoundScript> scriptsA;
                                BSScript::IObjectHandlePolicy& policy = spVM->GetObjectHandlePolicy();
                                uint64_t objHandle = policy.GetHandleForObject(0x40, ref);
                                BSScript::ObjectBindPolicy& bindPolicy = spVM->GetObjectBindPolicy();
                                bindPolicy.CallGetBoundInfo(objHandle, false, scriptsA);
                                if (scriptsA.size == 0) {
                                    deletedrefsA.push_back(ref);
                                }
                            } else {
                                deletedrefsA.push_back(ref);
                            }
                        }
                        }
                    }
                }
            }
        }
    }

    DAT_1458d4130.UnlockRead();

    for (uint32_t i = 0; i < deletedrefsA.size; ++i) {
        FUN_1404115c0(deletedrefsA[i], true);
    }

    // Q14: the elements read through the array's buffer member
    for (uint32_t i = 0; i < deletedrefsA.size; ++i) {
        if (FUN_1403f4da0(static_cast<NiPointer<TESObjectREFR>*>(deletedrefsA.data)[i])) {
            FUN_1403f4e00(static_cast<NiPointer<TESObjectREFR>*>(deletedrefsA.data)[i], false);
        }
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > h;
        FUN_140d241c0(*FUN_140411410(static_cast<NiPointer<TESObjectREFR>*>(deletedrefsA.data)[i], &h));
    }

    for (NiPointer<TESObjectREFR>& r : demoteRefsA) {
        if (r) {
            FUN_14018c160(DAT_1458d0888, r, r, false);
        }
    }
}
}
