// src/f4staging/f4blk_1409d0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1409d3700
namespace f4m_1409d3700 {
struct NiAVObject {};
struct NiNode : NiAVObject {};

struct NiUpdateData {
    float time;
    void* parent;
    void* camera;
    uint32_t flags;

    NiUpdateData() : time(0.0f), parent(0), camera(0), flags(0) {}
};

class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
};

struct TESForm {
    const void* vfptr;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    bool TestFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }
    bool IsDeleted() const { return TestFlag(5); }
};

struct TESBoundObject : TESForm {};

namespace BGSMod {
namespace Attachment {
class Mod : public TESForm {
public:
    char pad[0xC2 - sizeof(TESForm)];
    uint8_t targetType;
};
}
}

struct ExtraDataList;
struct BSExtraData {
    BSExtraData(uint8_t extraType) : next(0), flags(0), type(extraType) {}
    virtual void Unk_00();
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSObjectInstanceExtra : public BSExtraData {
public:
    BGSObjectInstanceExtra() : BSExtraData(0x35), data(0) {}
    void* data;
    char pad[8];
};
struct TBO_InstanceData;

struct LoadedRefData {
    char pad[0x168];
    char furnitureData[8];
};

struct TESObjectREFR {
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
    virtual NiNode* Get3D() const;
    char pad[0xE0 - 8];
    LoadedRefData* loadedData;
    char pad2[0x100 - 0xE8];
    ExtraDataList* extraList;
};

struct ItemEntry {
    TESForm* item;
    uint32_t count;
};

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    bool empty() const { return base.size == 0; }
    ItemEntry* begin() { return empty() ? 0 : static_cast<ItemEntry*>(allocator.data); }
    ItemEntry* end() { return empty() ? 0 : static_cast<ItemEntry*>(allocator.data) + base.size; }
};

struct BGSConstructibleObject : TESForm {
    char pad[0x50 - sizeof(TESForm)];
    ItemArray* requiredItems;
    char pad2[8];
    TESForm* createdItem;
};

extern BSExtraData* FUN_1400436a0(ExtraDataList* self, unsigned char acType);
extern bool FUN_141b10d50(BSTArrayBase* self, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>& arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);
extern void FUN_141b10d00(BSTArrayBase* self);
extern void FUN_141b10fc0(BSTArrayBase* self);
extern unsigned int FUN_14003c3f0(BGSObjectInstanceExtra* self, BGSMod::Attachment::Mod* apMod, unsigned char aucAttachIndex);
extern void FUN_141ba3be0(NiAVObject* self, NiUpdateData& arData);
extern void FUN_141b114b0(BSScrapArrayAllocator* self);
extern bool FUN_14047c9a0(TESObjectREFR* self);
extern void* FUN_1400030d0(unsigned __int64 aSize);
extern BSExtraData* FUN_140042fa0(ExtraDataList* self, BSExtraData* apExtra);
extern void FUN_14003bf70(BGSObjectInstanceExtra* self, BGSMod::Attachment::Mod* arNewMod, unsigned char ucAttachIndex, unsigned char aucRank, bool abRemoveInvalidMods);
extern bool FUN_1402f3360(BGSMod::Attachment::Mod* self, NiNode* apRoot, const char* apSuffix, const TBO_InstanceData* apBaseInstanceData);
extern bool FUN_1409cb2f0(const TESBoundObject* apItemData);

struct FurnitureClosure {
    BGSMod::Attachment::Mod** mod;
    bool* bFlag;
};
struct RootClosure {
    NiNode** root;
};
struct ScrapMods;
struct ModsClosure {
    BGSConstructibleObject** form;
    ScrapMods* mods;
    ModsClosure(BGSConstructibleObject** f, ScrapMods* m) : form(f), mods(m) {}
};
struct FlagClosure {
    bool* found;
    const ModsClosure* inner;
    FlagClosure(bool* f, const ModsClosure& i) : found(f), inner(&i) {}
};
struct OuterClosure {
    const FlagClosure* inner;
    explicit OuterClosure(const FlagClosure& i) : inner(&i) {}
};
struct AddClosure {
    BGSMod::Attachment::Mod** mod;
    bool* bfound;
    TESBoundObject* pconstructObject;
    bool* bBattery;
    TESObjectREFR* ref;
    bool* bneedToAddMod;
    ScrapMods* mods;
    AddClosure(BGSMod::Attachment::Mod** m, bool* f, TESBoundObject* o, bool* b, TESObjectREFR* r, bool* n, ScrapMods* s)
        : mod(m), bfound(f), pconstructObject(o), bBattery(b), ref(r), bneedToAddMod(n), mods(s) {}
};
struct AddFlagClosure {
    bool* bStop;
    const AddClosure* inner;
    AddFlagClosure(bool* s, const AddClosure& i) : bStop(s), inner(&i) {}
};
struct AddOuterClosure {
    const AddFlagClosure* inner;
    explicit AddOuterClosure(const AddFlagClosure& i) : inner(&i) {}
};
extern void FUN_1409db130(BGSObjectInstanceExtra* self, const OuterClosure& fn);
extern int FUN_1409d3100(RootClosure* self, BGSMod::Attachment::Mod* mod);
extern void FUN_1409daf20(char* self, FurnitureClosure* fn);
extern void FUN_1409db310(BGSObjectInstanceExtra* self, const AddOuterClosure& fn);

struct ScrapMods {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapMods() {
        allocator.allocator = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        FUN_141b10d00(&base);
    }
    ~ScrapMods() {
        if (allocator.data) {
            FUN_141b114b0(&allocator);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};

struct ModIterator {
    BGSMod::Attachment::Mod** ptr;
    explicit ModIterator(BGSMod::Attachment::Mod** p) : ptr(p) {}
    BGSMod::Attachment::Mod* operator*() const { return *ptr; }
    ModIterator& operator++() { ++ptr; return *this; }
    bool operator!=(BGSMod::Attachment::Mod** end) const { return ptr != end; }
};

struct Closure {
    TESBoundObject* pconstructObject;
    TESObjectREFR* ref;
    bool* bFound;
    bool* bRemove;
    bool* bNeedCheck;
    bool* bBattery;
};

// src: PC_PDB_2019 0x1409d3700
int FUN_1409d3700(Closure* self, TESForm* apForm)
{
    if (apForm && apForm->formType == 0x8F && !apForm->IsDeleted()) {
        BGSConstructibleObject* pconstructObject = static_cast<BGSConstructibleObject*>(apForm);
        ItemArray* items = pconstructObject->requiredItems;
        if (items) {
            ItemEntry* it = items->begin();
            if (it != items->end()) {
                TESForm* first = it->item;
                if (first && first->formID == self->pconstructObject->formID) {
                    if (pconstructObject->createdItem && pconstructObject->createdItem->formType == 0x90) {
                        ExtraDataList* extraList = self->ref->extraList;
                        BGSObjectInstanceExtra* extra = static_cast<BGSObjectInstanceExtra*>(FUN_1400436a0(extraList, 0x35));
                        *self->bFound = true;
                        if (*self->bRemove) {
                            if (extra) {
                                ScrapMods modsToRemoveA;
                                {
                                    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&modsToRemoveA.allocator);
                                    FUN_141b10d50(&modsToRemoveA.base, functor, 1, 8);
                                }
                                {
                                    bool bfoundAttachMatch = false;
                                    FUN_1409db130(extra, OuterClosure(FlagClosure(&bfoundAttachMatch, ModsClosure(&pconstructObject, &modsToRemoveA))));
                                }
                                if (modsToRemoveA.base.size > 0) {
                                    BGSMod::Attachment::Mod* modToRemoveA = *static_cast<BGSMod::Attachment::Mod**>(modsToRemoveA.allocator.data);
                                    FUN_14003c3f0(extra, modToRemoveA, 0xFF);
                                    NiNode* p3D = self->ref->Get3D();
                                    if (p3D) {
                                        NiNode* root = p3D;
                                        RootClosure rc = { &root };
                                        BGSMod::Attachment::Mod** mData = static_cast<BGSMod::Attachment::Mod**>(modsToRemoveA.allocator.data);
                                        uint32_t mCount = modsToRemoveA.base.size;
                                        BGSMod::Attachment::Mod** mBegin = mCount == 0 ? 0 : mData;
                                        BGSMod::Attachment::Mod** mEnd = mCount == 0 ? 0 : mData + mCount;
                                        for (ModIterator m(mBegin); m != mEnd; ++m) {
                                            if (FUN_1409d3100(&rc, *m) != 1)
                                                break;
                                        }
                                        NiUpdateData updateData;
                                        FUN_141ba3be0(p3D, updateData);
                                    }
                                }
                            }
                        } else {
                            BGSMod::Attachment::Mod* pconstructedMod = static_cast<BGSMod::Attachment::Mod*>(pconstructObject->createdItem);
                            if (pconstructedMod->targetType == 0x1D) {
                                TESObjectREFR* ref = self->ref;
                                if (ref->loadedData && FUN_14047c9a0(ref)) {
                                    FurnitureClosure fc = { &pconstructedMod, self->bNeedCheck };
                                    FUN_1409daf20(self->ref->loadedData->furnitureData, &fc);
                                }
                                if (*self->bNeedCheck) {
                                    bool bneedToAddMod = true;
                                    if (extra) {
                                        bool bfoundAttachMatch = false;
                                        ScrapMods modsToRemoveA;
                                        {
                                            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&modsToRemoveA.allocator);
                                            FUN_141b10d50(&modsToRemoveA.base, functor, 1, 8);
                                        }
                                        {
                                            bool bStop = false;
                                            FUN_1409db310(extra, AddOuterClosure(AddFlagClosure(&bStop, AddClosure(&pconstructedMod, &bfoundAttachMatch, self->pconstructObject, self->bBattery, self->ref, &bneedToAddMod, &modsToRemoveA))));
                                        }
                                        if (modsToRemoveA.base.size) {
                                            NiNode* p3D = self->ref->Get3D();
                                            if (p3D) {
                                                RootClosure rc = { &p3D };
                                                BGSMod::Attachment::Mod** mData = static_cast<BGSMod::Attachment::Mod**>(modsToRemoveA.allocator.data);
                                                uint32_t mCount = modsToRemoveA.base.size;
                                                BGSMod::Attachment::Mod** mBegin = mCount == 0 ? 0 : mData;
                                                BGSMod::Attachment::Mod** mEnd = mCount == 0 ? 0 : mData + mCount;
                                                for (ModIterator m(mBegin); m != mEnd; ++m) {
                                                    if (FUN_1409d3100(&rc, *m) != 1)
                                                        break;
                                                }
                                            }
                                            BGSMod::Attachment::Mod** rData = static_cast<BGSMod::Attachment::Mod**>(modsToRemoveA.allocator.data);
                                            uint32_t rCount = modsToRemoveA.base.size;
                                            BGSMod::Attachment::Mod** rBegin = rCount == 0 ? 0 : rData;
                                            BGSMod::Attachment::Mod** rEnd = rCount == 0 ? 0 : rData + rCount;
                                            for (ModIterator m(rBegin); m != rEnd; ++m)
                                                FUN_14003c3f0(extra, *m, 0xFF);
                                        }
                                    } else {
                                        void* mem = FUN_1400030d0(0x28);
                                        extra = mem ? new (mem) BGSObjectInstanceExtra() : 0;
                                        FUN_140042fa0(self->ref->extraList, extra);
                                    }
                                    if (bneedToAddMod) {
                                        FUN_14003bf70(extra, pconstructedMod, 0, 1, true);
                                        NiNode* p3D = self->ref->Get3D();
                                        if (p3D) {
                                            FUN_1402f3360(pconstructedMod, p3D, 0, 0);
                                            if (FUN_1409cb2f0(self->pconstructObject))
                                                *self->bBattery = true;
                                            NiUpdateData updateData;
                                            FUN_141ba3be0(p3D, updateData);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return !*self->bFound;
}
}   // namespace f4m_1409d3700
