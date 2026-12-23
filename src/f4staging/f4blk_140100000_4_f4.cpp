// src/f4staging/f4blk_140100000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140104020
namespace f4m_140104020 {
void FUN_1400244d0(BSSpinLock* lock, int spinCount);
int FUN_140107f50(void* context, void* item);

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct LockedContainer {
    char field_00[0x70];
    ItemArray items;
    char field_88[0x38];
    BSSpinLock lock;
};

struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        FUN_1400244d0(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Calls a function on each element, last to first, while it keeps returning one.
int FUN_140104020(LockedContainer* container, void* context)
{
    SpinLockGuard guard(&container->lock);
    int result = 1;
    for (int64_t index = static_cast<int>(container->items.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(container->items.allocator.data)[index];
        result = FUN_140107f50(context, item);
    }
    return result;
}
}   // namespace f4m_140104020

// @f4 0x140104160
namespace f4m_140104160 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140104160Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A placed object.  src: PC_PDB_2019 TESObjectREFR (usRefScale at 0x108, eModelState at 0x10a)
class TESObjectREFR {
public:
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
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
    void* pObjectReference;
    void* unke8;
    void* unkf0;
    void* unkf8;
    void* unk100;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

// A BSTArray<TESObjectREFR*> on the heap allocator.
class Unknown140104160Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(TESObjectREFR* apRef)
    {
        Unknown140104160Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(TESObjectREFR*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            TESObjectREFR** slot = static_cast<TESObjectREFR**>(data) + index;
            if (slot) {
                *slot = apRef;
            }
        }
    }
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown140104160Result {
    kStop = 0,
    kContinue = 1,
};

// Collects the references whose model is queued.  src: PC_PDB_2019 (anonymous namespace)::GatherQueuedRefFunctor
struct Unknown140104160Gather {
    Unknown140104160Result operator()(TESObjectREFR* apRef)
    {
        if (apRef->eModelState == 1) {
            kRefs.Add(apRef);
        }
        return kContinue;
    }

    Unknown140104160Array kRefs;
};

// A cell.  src: PC_PDB_2019 TESObjectCELL (ReferencesA at 0x70, kSpinLock at 0xc0)
class TESObjectCELL {
public:
    // Visits every reference of the cell, last first.  src: PC_PDB_2019 0x140104160 (TESObjectCELL::ForEachReference)
    Unknown140104160Result FUN_140104160(Unknown140104160Gather& aFunc);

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

Unknown140104160Result TESObjectCELL::FUN_140104160(Unknown140104160Gather& aFunc)
{
    BSAutoLock<BSSpinLock> kLock(kSpinLock);
    Unknown140104160Result eResult = kContinue;
    for (int32_t i = ReferencesA.size - 1; i >= 0 && eResult == kContinue; --i) {
        eResult = aFunc(static_cast<TESObjectREFR**>(ReferencesAllocator.data)[i]);
    }
    return eResult;
}
}   // namespace f4m_140104160

// @f4 0x140104310
namespace f4m_140104310 {
class Actor_140104310 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void SetFlag(bool a_flag);   // +0x168
};

class TESObjectREFR {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual Actor_140104310* AsActor();   // +0x460

    uint8_t unk08[0xe0 - 8];
    void* baseObject;                       // +0xe0
};

template <class T>
class NiPointer {
public:
    T* object;
};

struct SetCullMarkersMultiBoundFunctor_140104310 {
    void* form;
    bool flag;
};

struct TESObjectCELL {
    uint32_t FUN_140104310(const SetCullMarkersMultiBoundFunctor_140104310& a_functor);

    uint8_t unk00[0x70];
    NiPointer<TESObjectREFR>* refs;   // +0x70
    uint64_t capacity;                // +0x78
    uint32_t count;                   // +0x80
    uint8_t unk84[0xc0 - 0x84];
    BSSpinLock lock;                  // +0xc0
};

// TESObjectCELL::ForEachReference<(anonymous namespace)::SetCullMarkersMultiBoundFunctor> in the 2019 build's
// symbols (the functor's type has internal linkage, so this keeps its placeholder name). For every reference whose
// base is the functor's multibound (last first, under the cell lock): sets its cull-marker flag.
uint32_t TESObjectCELL::FUN_140104310(const SetCullMarkersMultiBoundFunctor_140104310& a_functor)
{
    BSAutoLock<BSSpinLock> guard(lock);
    for (int64_t i = static_cast<int32_t>(count - 1); i >= 0; --i) {
        NiPointer<TESObjectREFR>& ref = refs[i];
        if (ref.object && ref.object->AsActor() && ref.object->baseObject == a_functor.form) {
            ref.object->AsActor()->SetFlag(a_functor.flag);
        }
    }
    return 1;
}
}   // namespace f4m_140104310

// @f4 0x1401043f0
namespace f4m_1401043f0 {
class TESObjectREFR;

template <class T>
class NiPointer {
public:
    T* object;
};

namespace TESObjectREFR_Events {
    void SendInitScript(const NiPointer<TESObjectREFR>& a_ref);
}

struct TESObjectCELL_1401043f0 {
    uint8_t unk00[0x70];
    NiPointer<TESObjectREFR>* refs;   // +0x70
    uint64_t capacity;                // +0x78
    uint32_t count;                   // +0x80
    uint8_t unk84[0xc0 - 0x84];
    BSSpinLock lock;                  // +0xc0
};

// TESObjectCELL::ForEachReference<lambda> in the 2019 build's symbols (a lambda instantiation has no name to give it
// here). Sends the init-script event to every reference in the cell, last first, under the cell's lock.
uint32_t FUN_1401043f0(TESObjectCELL_1401043f0* a_cell)
{
    BSAutoLock<BSSpinLock> guard(a_cell->lock);
    for (int64_t i = static_cast<int32_t>(a_cell->count - 1); i >= 0; --i) {
        if (a_cell->refs[i].object) {
            TESObjectREFR_Events::SendInitScript(a_cell->refs[i]);
        }
    }
    return 1;
}
}   // namespace f4m_1401043f0
