// src/f4staging/f4blk_1409c0000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1409cfa50
namespace f4m_1409cfa50 {
template <int A, int B> class BSUntypedPointerHandle {
  public:
    unsigned handle;
};
template <class T, class U> class BSPointerHandle {
  public:
    unsigned handle;
    BSPointerHandle() : handle(0) {}
    BSPointerHandle(const BSPointerHandle &o) : handle(o.handle) {}
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESForm;
class TESObject;
class TESBoundObject;
class BGSKeyword;
class BGSSoundDescriptorForm;
class ExtraDataList;
class PlayerCharacter;
class ActorValueInfo;
class BSScrapArrayAllocator;
class BSTSmallArrayHeapAllocatorCore;

extern void FUN_141b114b0(BSScrapArrayAllocator *self);
extern void FUN_141b10d00(BSTArrayBase *self);
extern void FUN_141b10fc0(BSTArrayBase *self);
extern bool FUN_141b10d50(BSTArrayBase *self, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> &arFunctor,
                          unsigned auiReserveSize, unsigned auiElemSize);
extern void FUN_141b11be0(BSTSmallArrayHeapAllocatorCore *self);

class BSScrapArrayAllocator {
  public:
    void *heap;
    void *data;
    unsigned capacity;
    void Deallocate() { FUN_141b114b0(this); }
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  public:
    BSScrapArray(unsigned reserve, unsigned elemSize) {
        heap = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        FUN_141b10d50(this, functor, reserve, elemSize);
    }
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};

class ActorValueOwner {
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual float GetValue(const ActorValueInfo &arInfo);
    virtual void v4();
    virtual void v5();
    virtual void ModifyValue(int aeModifier, const ActorValueInfo &arInfo, float afDelta);
    virtual void v7();
    virtual void v8();
    virtual void SetBaseValue(const ActorValueInfo &arInfo, float afValue);
};

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
  public:
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void *heap;
        char buffer[Bytes];
    };
    void Deallocate() { FUN_141b11be0(reinterpret_cast<BSTSmallArrayHeapAllocatorCore *>(this)); }
};
struct SmallArray {
    BSTSmallArrayHeapAllocator<16> alloc;
    BSTArrayBase base;
    SmallArray() {
        alloc.capacity = 0;
        alloc.local = 1;
        FUN_141b10d00(&base);
    }
    ~SmallArray() {
        if (alloc.local || alloc.heap) {
            alloc.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
    void push(unsigned value) {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(&alloc);
        unsigned index = base.AddUninitialized(functor, alloc.capacity, 4);
        if (index != 0xFFFFFFFF) {
            unsigned *p = (alloc.local ? reinterpret_cast<unsigned *>(alloc.buffer) : static_cast<unsigned *>(alloc.heap)) + index;
            if (p)
                *p = value;
        }
    }
};
struct RemoveItemData {
    SmallArray stackData;
    TESBoundObject *object;
    int count;
    int reason;
    TESObjectREFR *otherContainer;
    void *dropLoc;
    void *rotate;
    RemoveItemData(TESBoundObject *apObject, int aiCount, int aeReason, TESObjectREFR *apOther)
        : object(apObject), count(aiCount), reason(aeReason), otherContainer(apOther), dropLoc(0), rotate(0) {}
};

class Actor {
  public:
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void a45();
    virtual void a46();
    virtual void a47();
    virtual void a48();
    virtual void a49();
    virtual void a50();
    virtual void a51();
    virtual void a52();
    virtual void a53();
    virtual void a54();
    virtual void a55();
    virtual void a56();
    virtual void a57();
    virtual void a58();
    virtual void a59();
    virtual void a60();
    virtual void a61();
    virtual void a62();
    virtual void a63();
    virtual void a64();
    virtual void a65();
    virtual void a66();
    virtual void a67();
    virtual void a68();
    virtual void a69();
    virtual void a70();
    virtual void a71();
    virtual void a72();
    virtual void a73();
    virtual void a74();
    virtual void a75();
    virtual void a76();
    virtual void a77();
    virtual void a78();
    virtual void a79();
    virtual void a80();
    virtual void a81();
    virtual void a82();
    virtual void a83();
    virtual void a84();
    virtual void a85();
    virtual void a86();
    virtual void a87();
    virtual void a88();
    virtual void a89();
    virtual void a90();
    virtual void a91();
    virtual void a92();
    virtual void a93();
    virtual void a94();
    virtual void a95();
    virtual void a96();
    virtual void a97();
    virtual void a98();
    virtual void a99();
    virtual void a100();
    virtual void a101();
    virtual void a102();
    virtual void a103();
    virtual void a104();
    virtual void a105();
    virtual void a106();
    virtual void a107();
    virtual void a108();
    virtual ObjectRefHandle RemoveItem(RemoveItemData &arData);
    char padData[0x58 - 8];
    ActorValueOwner avOwner;
};

class BGSInventoryItem {
  public:
    TESBoundObject *object;
};
class ActorValue {
  public:
    char pad[0x190];
    ActorValueInfo *pBatteryInfo;
};

extern ActorValue &FUN_14006b1f0();
extern void FUN_140e96010();
extern BGSSoundDescriptorForm *FUN_1401e2bb0();
extern void FUN_1409cdf90(BGSSoundDescriptorForm &arSoundDescriptor);
extern BGSKeyword *FUN_1401e29b0();
extern unsigned FUN_1403ffea0(Actor *self, BGSKeyword const *apKeyword, int aeFilterType, bool abEquippedOnly,
                              BSScrapArray<TESForm *> *apOutObjects);
extern BGSInventoryItem const *FUN_1403fdf70(Actor *self, TESBoundObject const *apObject);
extern ExtraDataList const *FUN_1401a6e50(BGSInventoryItem const *self, unsigned auiIndex);
extern float FUN_14008b320(ExtraDataList const *self);
extern void FUN_140df74d0(Actor *self, ActorValueInfo const &arInfo);
extern void FUN_140e9f180(PlayerCharacter *self, TESObject *pObject, TESObjectREFR *apRef, TESObjectREFR *apOwner,
                          int aeType);
extern BGSSoundDescriptorForm *FUN_1401e2bf0();
extern BGSSoundDescriptorForm *FUN_1401e2b90();
extern void FUN_1409ce4e0(Actor &arWearer, bool abAdd);
extern BGSSoundDescriptorForm *FUN_1401e2b30();
extern void FUN_140db7dd0(Actor *self);
extern Actor *DAT_1459d6fd0;
extern PlayerCharacter *DAT_145aa4388;
extern float DAT_14372a848;
extern float DAT_14372c660;

namespace PowerArmor {
// src: PC_PDB_2019 0x1409cfa50
void BatteryModifiedCallback(Actor *apActor, const ActorValueInfo &, float afOriginalValue, float afDelta,
                             const ActorValueInfo &) {
    if (!apActor)
        return;
    const ActorValueInfo &battery = *FUN_14006b1f0().pBatteryInfo;
    float current = apActor->avOwner.GetValue(battery);
    bool bUpdate = false;
    float afNewValue = afOriginalValue + afDelta;
    if (afOriginalValue >= 0.0f && afNewValue <= 0.01f && current > 0.0f) {
        FUN_140e96010();
        if (apActor == DAT_1459d6fd0) {
            if (FUN_1401e2bb0())
                FUN_1409cdf90(*FUN_1401e2bb0());
        }
        BSScrapArray<TESForm *> items(1, 8);
        unsigned count = FUN_1403ffea0(apActor, FUN_1401e29b0(), 0, false, &items);
        if (count) {
            const BGSInventoryItem *item = FUN_1403fdf70(apActor, reinterpret_cast<TESBoundObject *>(items[0]));
            if (item) {
                const ExtraDataList *extra = FUN_1401a6e50(item, 0);
                float healthPerc = extra ? FUN_14008b320(extra) : -1.0f;
                FUN_140df74d0(apActor, *FUN_14006b1f0().pBatteryInfo);
                float base = DAT_14372a848;
                const ActorValueInfo &setInfo = *FUN_14006b1f0().pBatteryInfo;
                apActor->avOwner.SetBaseValue(setInfo, base);
                if (healthPerc >= 0.0f) {
                    float full = DAT_14372a848;
                    const ActorValueInfo &modInfo = *FUN_14006b1f0().pBatteryInfo;
                    apActor->avOwner.ModifyValue(2, modInfo, full * healthPerc - full);
                }
                if (apActor == DAT_1459d6fd0) {
                    FUN_140e9f180(DAT_145aa4388, reinterpret_cast<TESObject *>(item->object), 0, 0, 2);
                    if (FUN_1401e2bf0())
                        FUN_1409cdf90(*FUN_1401e2bf0());
                    if (FUN_1401e2b90())
                        FUN_1409cdf90(*FUN_1401e2b90());
                }
                RemoveItemData data(item->object, 1, 0, 0);
                data.stackData.push(0);
                apActor->RemoveItem(data);
            }
        } else {
            FUN_1409ce4e0(*apActor, false);
            bUpdate = true;
        }
    } else if (apActor == DAT_1459d6fd0 && afDelta < 0.0f && afNewValue < DAT_14372c660 &&
               afOriginalValue > DAT_14372c660) {
        if (FUN_1401e2b30())
            FUN_1409cdf90(*FUN_1401e2b30());
    }
    if (bUpdate || (!(afOriginalValue > -1.0f) && afNewValue != -1.0f))
        FUN_140db7dd0(apActor);
    if (afNewValue < -1.0f)
        FUN_140df74d0(apActor, *FUN_14006b1f0().pBatteryInfo);
}
} // namespace PowerArmor
}   // namespace f4m_1409cfa50
