// src/f4staging/f4blk_140110000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <string.h>

// @f4 0x14011e240
namespace f4m_14011e240 {
// addr: 0x14011e240
// src: public symbols, PC_PDB_2019 0x14011e240
// Door reference visitor: records whether the door leads to a cell of the
// wanted kind and tells the caller to stop once that was seen.
extern "C" void* FUN_14047fc20(const void*);
extern "C" void* FUN_1400dffb0(void*);
unsigned int FUN_14011e240(bool** self, const void* apRef) {
    if (apRef) {
        void* teleport = FUN_14047fc20(apRef);
        if (teleport) {
            **self = FUN_1400dffb0(teleport) && *((unsigned char*)FUN_1400dffb0(teleport) + 0x44) == 8;
        }
    }
    return **self == false;
}
}   // namespace f4m_14011e240

// @f4 0x14011e4d0
namespace f4m_14011e4d0 {
extern "C" bool FUN_140130540(void* self);
extern "C" bool FUN_1401304d0(void* self);
extern "C" bool FUN_14292bbe0(void* self);

extern "C" bool FUN_14011e4d0(uint8_t** self, void* obj)
{
    if (obj != nullptr) {
        if (FUN_140130540(obj)) {
            if (FUN_1401304d0(obj)) {
                if (!FUN_14292bbe0(reinterpret_cast<uint8_t*>(obj) + 0x70)) {
                    *self[0] = 1;
                }
            }
        }
    }
    return *self[0] == 0;
}
}   // namespace f4m_14011e4d0

// @f4 0x14011e550
namespace f4m_14011e550 {
class TESFile
{
public:
    bool HasAllMasters() const;
    void SetChecked(bool checked);
};

class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    TESFile** data;             // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_14011e550 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

struct Manager_14011e550;
struct Name_14011e550;

extern Manager_14011e550* DAT_1458cf080;
Name_14011e550* FUN_141b41fe0(void* name);
TESFile* FUN_140115390(Manager_14011e550* manager, Name_14011e550* name);
bool FUN_140121eb0(void* context, void* name);

struct Closure_14011e550
{
    ScrapArray_14011e550* files;    // 0x00
    bool* failed;                   // 0x08
    void* context;                  // 0x10
    bool* found;                    // 0x18

    int FUN_14011e550(void* name);
};

int Closure_14011e550::FUN_14011e550(void* name)
{
    TESFile* file = FUN_140115390(DAT_1458cf080, FUN_141b41fe0(name));
    if (file && file->HasAllMasters())
    {
        ScrapArray_14011e550* array = files;
        uint32_t capacity = array->capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
        uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(TESFile*));
        if (index != 0xffffffff)
            new (array->data + index) TESFile*(file);
        if (!*failed && FUN_140121eb0(context, name))
        {
            file->SetChecked(true);
            *found = true;
        }
    }
    return 1;
}
}   // namespace f4m_14011e550

// @f4 0x14011e640
namespace f4m_14011e640 {
extern "C" bool FUN_14012e470(void* self, int param2, int param3);
extern "C" int DAT_1458d3058;

extern "C" int FUN_14011e640(void* self, void* obj)
{
    if (FUN_14012e470(obj, 0, 0)) {
        DAT_1458d3058 += *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(obj) + 0x32C);
    }
    return 1;
}
}   // namespace f4m_14011e640

// @f4 0x14011e6a0
namespace f4m_14011e6a0 {
uint64_t FUN_140118750(uint64_t, uint64_t, uint32_t);

uint32_t FUN_14011e6a0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value1);
    FUN_140118750(value2, arg2, static_cast<uint32_t>(value3));
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint8_t*>(value5) = 0;
    return 1;
}
}   // namespace f4m_14011e6a0

// @f4 0x14011e700
namespace f4m_14011e700 {
// src: PC_PDB_2019 0x14011e700

class TESObjectWEAP;
class BGSEquipSlot;
class TESRace;
class BGSBodyPartData;
class TESDataHandler;
class ScrapHeap;

namespace BGSMod
{
namespace Attachment
{
class Mod;
}
}

class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

template <class T>
struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

class TESContainer {
public:
    uint8_t unk00[8];
    void* data;
    uint32_t count;
    uint32_t unk14;
};

class TESNPC {
public:
    uint8_t unk00[0xd0];
    TESContainer container;
    uint8_t unkD8[0xd0];
    TESRace* race;
};

class TESRace {
public:
    uint8_t unk00[0x1b8];
    BGSBodyPartData* bodyPartData;
};

class BGSBodyPart {
public:
    uint8_t unk00[0x100];
    BGSEquipSlot* equipSlot;
};

class BGSBodyPartData {
};

struct ModEntry {
    BGSMod::Attachment::Mod* mod;
    uint8_t slot;
    uint8_t pad[7];
};

struct OuterClosure {
    TESNPC** ppNpc;
    TESDataHandler* dataHandler;
};

struct PartClosure {
    const char* psearch;
    BSScrapArray<TESObjectWEAP*>* eresult;
    TESObjectWEAP** pneededweap;
    int* allmatchA;
    TESDataHandler** dataHandler;
};

void FUN_141b10d00(BSTArrayBase* self);
void FUN_141b10fc0(BSTArrayBase* self);
void FUN_141b114b0(BSScrapArrayAllocator* self);

TESObjectWEAP* FUN_14034c620(BGSMod::Attachment::Mod* mod, BGSEquipSlot* slot, BSScrapArray<TESObjectWEAP*>* result);
BGSBodyPartData* FUN_140602970(TESRace* race);
void FUN_140121620(BGSBodyPartData* bodyPartData, PartClosure* functor);
int FUN_14014f110(TESContainer* container, const TESObjectWEAP* weapon);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern const char DAT_142c572f4[];

int FUN_14011e700(OuterClosure* self, ModEntry* arMod)
{
    if (!arMod->mod)
        return true;

    BSScrapArray<TESObjectWEAP*> eresult;
    eresult.allocator.heap = 0;
    eresult.allocator.data = 0;
    eresult.allocator.capacity = 0;
    FUN_141b10d00(&eresult.base);

    TESObjectWEAP* pneededweap = FUN_14034c620(arMod->mod, 0, &eresult);
    if (pneededweap) {
        if (eresult.base.size > 1) {
            BGSBodyPartData* bodyPartData = FUN_140602970((*self->ppNpc)->race);
            if (bodyPartData) {
                char psearch[10];
                FormatTextBuffer(psearch, 10, DAT_142c572f4, arMod->slot);
                int allmatchA = 1;
                PartClosure functor;
                functor.psearch = psearch;
                functor.eresult = &eresult;
                functor.pneededweap = &pneededweap;
                functor.allmatchA = &allmatchA;
                functor.dataHandler = &self->dataHandler;
                FUN_140121620(bodyPartData, &functor);
            }
        }
        FUN_14014f110(&(*self->ppNpc)->container, pneededweap);
    }

    if (eresult.allocator.data) {
        FUN_141b114b0(&eresult.allocator);
        eresult.base.size = 0;
    }
    FUN_141b10fc0(&eresult.base);
    return true;
}
}   // namespace f4m_14011e700

// @f4 0x14011e870
namespace f4m_14011e870 {
struct FixedString
{
    const void* entry;
};

struct LinkedObject;
struct Form;
struct Candidate;
struct Component;

struct NamedObject
{
    FixedString name;
    unsigned char objectState[0xf8];
    LinkedObject* link;
};

struct FormList
{
    Form** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;

    Form** At(uint32_t index) const
    {
        if (!size)
            return 0;
        return entries + index;
    }

    Form** Begin() const { return At(0); }
    Form** End() const { return At(size); }
};

struct FormRegistry
{
    void* registryHeader;
    FormList formLists[129];
};

struct MatchContext
{
    NamedObject* object;
    Candidate* candidates;
    Component** matchedComponent;
    int32_t* status;
};

const char* FUN_141b41fe0(const FixedString* name);
const char* FUN_140053f30(const char* text, const char* substring);
int32_t FUN_14011e970(MatchContext* context, Form* form);

struct ObjectSearch
{
    const char* nameFilter;
    Candidate* candidates;
    Component** matchedComponent;
    int32_t* status;
    FormRegistry** registry;

    bool FUN_14011e870(NamedObject* object) const;
};

bool ObjectSearch::FUN_14011e870(NamedObject* object) const
{
    if (FUN_141b41fe0(&object->name) &&
        FUN_140053f30(FUN_141b41fe0(&object->name), nameFilter) && object->link)
    {
        MatchContext context = {object, candidates, matchedComponent, status};
        const FormList& list = (*registry)->formLists[128];
        Form** current = list.Begin();
        Form** end = list.End();

        for (; current != end; ++current)
        {
            Form* form = *current;
            if (form && FUN_14011e970(&context, form) == 0)
                break;
        }
    }
    return *status == 1;
}
}   // namespace f4m_14011e870

// @f4 0x14011e970
namespace f4m_14011e970 {
struct ExtraList;
struct SearchItem;

// Component at 0xf0 of a member: slot 7 returns its extra data list.
class ExtraOwner
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual ExtraList* GetExtraList(int index);
};

// A group member.
struct Member
{
    uint8_t unk000[0xf0];
    ExtraOwner extras;  // 0xf0
};

// BSTArray<Member*>.
struct MemberArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Member** begin() const { return size == 0 ? 0 : static_cast<Member**>(data); }
    Member** end() const { return size == 0 ? 0 : static_cast<Member**>(data) + size; }
};

struct MemberGroup
{
    uint64_t unk00;
    MemberArray members;  // 0x08
};

struct GroupOwner
{
    uint8_t unk000[0x100];
    void* parent;  // 0x100
};

struct SearchItem
{
    uint8_t unk00[0x40];
    void* parent;  // 0x40
};

// What the callback searches with.
struct MemberSearch
{
    GroupOwner* owner;
    MemberGroup* group;  // 0x08
    Member** found;      // 0x10
    int* status;         // 0x18
};

bool FUN_1405641b0(ExtraList* list, SearchItem* item, bool exact);

// For items under the owner, finds the member whose extra list holds the item; returns the status (0 once found).
int FUN_14011e970(MemberSearch* search, SearchItem* item)
{
    if (item->parent == search->owner->parent)
    {
        MemberArray& members = search->group->members;
        Member** it = members.begin();
        Member** last = members.end();
        for (; it != last; ++it)
        {
            Member* member = *it;
            ExtraList* list = member->extras.GetExtraList(0);
            if (list && FUN_1405641b0(list, item, true))
            {
                *search->found = member;
                *search->status = 0;
                break;
            }
        }
    }
    return *search->status;
}
}   // namespace f4m_14011e970

// @f4 0x14011ea60
namespace f4m_14011ea60 {
void FUN_1405e07d0(void*, void*);

int FUN_14011ea60(void* apArg1, void* apArg2)
{
    FUN_1405e07d0(apArg2, apArg2);
    return 1;
}
}   // namespace f4m_14011ea60

// @f4 0x14011ea80
namespace f4m_14011ea80 {
void FUN_1405e07d0();

int FUN_14011ea80()
{
    FUN_1405e07d0();
    return 1;
}
}   // namespace f4m_14011ea80

// @f4 0x14011eab0
namespace f4m_14011eab0 {
uint64_t FUN_140603780(uint64_t);

uint32_t FUN_14011eab0(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1a);
    if (value1 != 0x11) {
        return 1;
    }
    FUN_140603780(arg2);
    return 1;
}
}   // namespace f4m_14011eab0

// @f4 0x14011eae0
namespace f4m_14011eae0 {
extern "C" {
    void FUN_140603780(void* param_rcx);
}

struct FUN_14011eae0_Struct {
    uint8_t unk00[0x1a];
    uint8_t flag;
};

int32_t FUN_14011eae0(void* param_rcx)
{
    if (param_rcx != nullptr)
    {
        FUN_14011eae0_Struct* p_struct = (FUN_14011eae0_Struct*)param_rcx;
        if (p_struct->flag == 0x11)
        {
            FUN_140603780(param_rcx);
        }
    }

    return 1;
}
}   // namespace f4m_14011eae0

// @f4 0x14011eb20
namespace f4m_14011eb20 {
void FUN_1403b3110(void*);
void FUN_1403b8ee0(void*);
void FUN_1403b8fb0(void*);
void FUN_1403bfe60(void*, unsigned char, int);

int FUN_14011eb20(void* apArg1, void* apArg2)
{
    FUN_1403bfe60(apArg2, 1, 0);
    FUN_1403b8ee0(apArg2);
    FUN_1403b8fb0(apArg2);
    FUN_1403b3110(apArg2);
    return 1;
}
}   // namespace f4m_14011eb20

// @f4 0x14011eb60
namespace f4m_14011eb60 {
void FUN_1403b3110(void*);
void FUN_1403b8ee0(void*);
void FUN_1403b8fb0(void*);
void FUN_1403bfe60(void*, unsigned char, int);

int FUN_14011eb60(void* apArg1)
{
    FUN_1403bfe60(apArg1, 1, 0);
    FUN_1403b8ee0(apArg1);
    FUN_1403b8fb0(apArg1);
    FUN_1403b3110(apArg1);
    return 1;
}
}   // namespace f4m_14011eb60

// @f4 0x14011ebb0
namespace f4m_14011ebb0 {
void FUN_1403b3110(void*);
void FUN_1403b8ee0(void*);
void FUN_1403b8fb0(void*);
void FUN_1403bfe60(void*, unsigned char, int);

int FUN_14011ebb0(void* apArg1, void* apArg2)
{
    FUN_1403bfe60(apArg2, 1, 0);
    FUN_1403b8ee0(apArg2);
    FUN_1403b8fb0(apArg2);
    FUN_1403b3110(apArg2);
    return 1;
}
}   // namespace f4m_14011ebb0

// @f4 0x14011ebf0
namespace f4m_14011ebf0 {
void FUN_1403b3110(void*);
void FUN_1403b8ee0(void*);
void FUN_1403b8fb0(void*);
void FUN_1403bfe60(void*, unsigned char, int);

int FUN_14011ebf0(void* apArg1)
{
    FUN_1403bfe60(apArg1, 1, 0);
    FUN_1403b8ee0(apArg1);
    FUN_1403b8fb0(apArg1);
    FUN_1403b3110(apArg1);
    return 1;
}
}   // namespace f4m_14011ebf0

// @f4 0x14011ec40
namespace f4m_14011ec40 {
extern "C" void* DAT_145aa4288;
extern "C" void FUN_1403b1af0(void* self, void* arg);
extern "C" void FUN_1403b99d0(void* self, bool flag);

extern "C" int FUN_14011ec40(void* self, void* arg)
{
    void* p = DAT_145aa4288;
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x20);
    FUN_1403b1af0(arg, q);
    FUN_1403b99d0(arg, true);
    return 1;
}
}   // namespace f4m_14011ec40

// @f4 0x14011ec80
namespace f4m_14011ec80 {
uint64_t FUN_1403b1af0(uint64_t, uint64_t);
uint64_t FUN_1403b99d0(uint64_t, uint8_t);

extern uint64_t DAT_145aa4288;

uint32_t FUN_14011ec80(uint64_t arg1)
{
    const uint64_t value1 = DAT_145aa4288;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x20);
    FUN_1403b1af0(arg1, value2);
    FUN_1403b99d0(arg1, 1);
    return 1;
}
}   // namespace f4m_14011ec80

// @f4 0x14011ecd0
namespace f4m_14011ecd0 {
struct ActorProcess;

struct ReferenceHandle
{
    uint32_t value;
};

struct HandleRefObject
{
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    long packedRefCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

struct Actor
{
    void* formVtable;
    void* formOwner;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t formType;
    HandleRefObject handleRef;
};

bool FUN_140023740(const ReferenceHandle* handle, Actor** actor);
void FUN_140db7dd0(Actor* actor);

uint32_t FUN_14011ecd0(ActorProcess* process, const ReferenceHandle* actorHandle)
{
    Actor* resolvedActor = 0;
    FUN_140023740(actorHandle, &resolvedActor);
    Actor* actor = resolvedActor;
    if (actor)
    {
        FUN_140db7dd0(actor);
        actor->handleRef.Release();
    }
    return 1;
}
}   // namespace f4m_14011ecd0

// @f4 0x14011ed30
namespace f4m_14011ed30 {
// Resolves a weak actor handle and refreshes the cached movement type.

extern "C" {
void FUN_140023740(void* handle, void* outPointer);
void FUN_140db7dd0(void* actor);
}

struct BSPointerHandle
{
    unsigned int value;
};

struct NiPointerActor
{
    void* m_pObject;
};

// BSHandleRefObject subobject of Actor. // src: PDB 1.10.155
struct BSHandleRefObject
{
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount; // +8
};

struct ActorObject
{
    char pad[0x20];
    BSHandleRefObject handleRefObject; // +0x20
};

__int64 FUN_14011ed30(unsigned int* ahActor)
{
    BSPointerHandle handle;
    NiPointerActor spActor;
    handle.value = *ahActor;
    spActor.m_pObject = nullptr;
    FUN_140023740(&handle, &spActor);

    ActorObject* actor = (ActorObject*)spActor.m_pObject;
    if (actor != nullptr)
    {
        FUN_140db7dd0(actor);
        BSHandleRefObject* refObject = &actor->handleRefObject;
        if ((_InterlockedDecrement(&refObject->m_uiRefCount) & 0x3FF) == 0)
            refObject->DeleteThis();
    }
    return 1;
}
}   // namespace f4m_14011ed30

// @f4 0x14011edc0
namespace f4m_14011edc0 {
struct TESForm {
    void* vtable;
};

struct TESObjectCELL {
    void* vtable;
    char pad_8[0x12];
    unsigned char cFormType; // offset 0x1a
    char pad_1b[0xd2];
    unsigned short usPreCombineDate; // offset 0xee
};

struct TESObjectREFR {
    void* vtable;
    virtual void* slot00() {}
    virtual void* slot01() {}
    virtual void* slot02() {}
    virtual void* slot03() {}
    virtual void* slot04() {}
    virtual void* slot05() {}
    virtual void* slot06() {}
    virtual void* slot07() {}
    virtual void* slot08() {}
    virtual void* slot09() {}
    virtual void* slot10() {}
    virtual void* slot11() {}
    virtual void* slot12() {}
    virtual void* slot13() {}
    virtual void* slot14() {}
    virtual void* slot15() {}
    virtual void* slot16() {}
    virtual void* slot17() {}
    virtual void* slot18() {}
    virtual void* slot19() {}
    virtual void* slot20() {}
    virtual void* slot21() {}
    virtual void* slot22() {}
    virtual void* slot23() {}
    virtual void* slot24() {}
    virtual void* slot25() {}
    virtual void* slot26() {}
    virtual void* slot27() {}
    virtual void* slot28() {}
    virtual void* slot29() {}
    virtual void* slot30() {}
    virtual void* slot31() {}
    virtual void* slot32() {}
    virtual void* slot33() {}
    virtual void* slot34() {}
    virtual void* slot35() {}
    virtual void* slot36() {}
    virtual void* slot37() {}
    virtual void* slot38() {}
    virtual void* slot39() {}
    virtual void* slot40() {}
    virtual void* slot41() {}
    virtual void* slot42() {}
    virtual void* slot43() {}
    virtual void* slot44() {}
    virtual void* slot45() {}
    virtual void* slot46() {}
    virtual void* slot47() {}
    virtual void* slot48() {}
    virtual void* slot49() {}
    virtual void* slot50() {}
    virtual TESObjectREFR* IsReference_2() = 0; // slot 51 (offset 0x198)
};

// TESObjectCELL::ClearPreCalcedData  // src: PDB 1.10.155
void FUN_1403bcfc0(TESObjectCELL* aThis);

// TESObjectREFR::InvalidatesPreCalcDataForCell  // src: PDB 1.10.155
char FUN_140401940(TESObjectCELL* apCell, TESObjectCELL* a3);

// <lambda_38d013ea106a30b312362fc105a42149>::operator()  // src: PDB 1.10.155
void FUN_14011edc0(TESForm* apChildForm, TESObjectCELL* apCell, TESObjectCELL* a3)
{
    if (a3 != nullptr) {
        void** vtable = (void**)apChildForm->vtable;
        void* dtr_BaseFormComponent = vtable[0];
        if (dtr_BaseFormComponent != nullptr) {
            unsigned int preCombineDate = a3->usPreCombineDate;
            if (preCombineDate != 0) {
                unsigned int v6 = *(unsigned short*)((char*)dtr_BaseFormComponent + 0x2ac);
                if (v6 == 0 || preCombineDate < v6) {
                    char v7 = 1;
                    if (apCell != nullptr) {
                        TESObjectREFR* pRef = (TESObjectREFR*)apCell;
                        TESObjectREFR* refResult = pRef->IsReference_2();
                        if (refResult != nullptr) {
                            v7 = FUN_140401940(apCell, a3);
                        } else {
                            v7 = (apCell->cFormType != 0x4c);
                        }
                    }
                    if (v7) {
                        FUN_1403bcfc0(a3);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14011edc0

// @f4 0x14011ee50
namespace f4m_14011ee50 {
class TESForm
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual const char* GetEditorID();
};

namespace {
// src: PC_PDB_2019 0x14011ee50
int SortGlobArray(TESForm* apFormID1, TESForm* apFormID2)
{
    const char* a = apFormID2->GetEditorID();
    const char* b = apFormID1->GetEditorID();
    int result = _stricmp(b, a);
    if (result > 0)
        return 1;
    return result < 0 ? -1 : 0;
}
}
}   // namespace f4m_14011ee50

// @f4 0x14011eec0
namespace f4m_14011eec0 {
extern "C" int (__cdecl* DAT_142c18038)(const char*, const char*);

struct Vtbl_14011eec0 {
    uint8_t unk00[0x40];
    const char* (__fastcall* getString)(void* self);
};

struct Obj_14011eec0 {
    uint8_t unk00[0x20];
    Vtbl_14011eec0* vtbl;
};

extern "C" int FUN_14011eec0(Obj_14011eec0* self, Obj_14011eec0* other)
{
    const char* a = other->vtbl->getString(&other->vtbl);
    const char* b = self->vtbl->getString(&self->vtbl);
    int cmp = DAT_142c18038(b, a);
    if (cmp > 0) {
        return 1;
    }
    return cmp >= 0 ? 0 : -1;
}
}   // namespace f4m_14011eec0

// @f4 0x14011ef40
namespace f4m_14011ef40 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14011ef40(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14011ef40

// @f4 0x14011efc0
namespace f4m_14011efc0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14011efc0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14011efc0
