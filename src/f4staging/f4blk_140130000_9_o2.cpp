// src/f4staging/f4blk_140130000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x140139080
namespace f4m_140139080 {
// Base of the game's forms; the type code is at 0x1A.
class TESForm {
public:
    virtual ~TESForm();

    uint32_t GetFormType() const { return formType; }

    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

// The part that forms of type 0x1D and 0x2B have in common and that instance data is set up from.
class SharedFormPart {
public:
    uint64_t unk00;
};

// The first part of a form of type 0x1D.
class Form1DFirstPart : public TESForm {
public:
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
};
class Form1D : public Form1DFirstPart, public SharedFormPart {};

// The first part of a form of type 0x2B.
class Form2BFirstPart : public TESForm {
public:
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
};
class Form2B : public Form2BFirstPart, public SharedFormPart {};

// The shared part of a form, or null for forms that have none.
inline SharedFormPart* GetSharedPart(TESForm* form)
{
    if (form) {
        switch (form->GetFormType()) {
        case 0x1D:
            return static_cast<Form1D*>(form);
        case 0x2B:
            return static_cast<Form2B*>(form);
        }
    }
    return 0;
}

// The data an owner keeps while it has something attached.
class AttachedData {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void InitFrom(SharedFormPart* part);

    void* unk08;
    TESForm* attached;
};

// What refers to the form that is attached.
struct FormReference {
    TESForm* form;
};

// Something a form of type 0x66 can be attached to.
class AttachmentOwner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual AttachedData* GetData();
    virtual void DestroyData();
    virtual void CreateData();

    void FUN_140139080(const FormReference& reference, TESForm* source);
};

// Attaches the referenced form when it is of type 0x66, creating the owner's data (set up from the source form's
// shared part) when there is none yet; with any other form the attachment is cleared and data that holds nothing
// else is destroyed.
void AttachmentOwner::FUN_140139080(const FormReference& reference, TESForm* source)
{
    TESForm* form = reference.form;
    TESForm* attached = form && form->formType == 0x66 ? form : 0;
    AttachedData* data = GetData();
    if (attached && !data) {
        CreateData();
        data = GetData();
        SharedFormPart* part = GetSharedPart(source);
        if (part) {
            data->InitFrom(part);
        }
    }
    if (data) {
        data->attached = attached;
        if (!data->unk08 && !attached) {
            DestroyData();
        }
    }
}
}   // namespace f4m_140139080

// @f4 0x140139150
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_140139150 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* FUN_140139150(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140139150
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x140139240
namespace f4m_140139240 {
uint64_t FUN_141b41e60(uint64_t);
class DispatchInterface140139240_1a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_140139240(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value1 == 0) {
        return FUN_141b41e60(arg1 + 0x28);
    }
    reinterpret_cast<DispatchInterface140139240_1a*>(value1)->Invoke(1);
    return FUN_141b41e60(arg1 + 0x28);
}
}   // namespace f4m_140139240

// @f4 0x1401392e0
namespace f4m_1401392e0 {
// Copy-assignment of a polymorphic record with a smart pointer and an owned array.
// src: reasoned name

extern "C" {
    void FUN_141b0f450(void* manager, void* state);
    void* FUN_141b0efd0(void* manager, uint32_t size, uint32_t count, uint32_t flags);
    void* FUN_140052c50(void* block);
    void FUN_141b41ed0(void* dst, void* src);
}

extern int DAT_1438cce00;
extern char DAT_1438cc980[];

struct Clonable {
    virtual void Release(uint32_t amount) = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual void vf06() = 0;
    virtual void CopyFrom(void* other) = 0;
};

struct OwnedArray {
    uint32_t size;
};

struct Record {
    uint8_t f00;
    uint8_t f01;
    uint8_t f02;
    uint8_t pad03;
    uint32_t f04;
    uint64_t f08;
    uint64_t f10;
    uint32_t f18;
    uint32_t pad1c;
    Clonable* ptr20;
    OwnedArray arr28;
};

void FUN_1401392e0(Record* self, Record* src)
{
    if (!src) return;

    self->f01 = src->f01;
    self->f04 = src->f04;
    self->f00 = src->f00;
    self->f02 = src->f02;
    self->f08 = src->f08;
    self->f10 = src->f10;
    self->f18 = src->f18;

    if (self->ptr20) {
        self->ptr20->Release(1);
        self->ptr20 = nullptr;
    }

    if (src->ptr20) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        void* block = FUN_141b0efd0(DAT_1438cc980, 0x40, 0, 0);
        Clonable* clone = nullptr;
        if (block)
            clone = static_cast<Clonable*>(FUN_140052c50(block));
        self->ptr20 = clone;
        Clonable*& target = self->ptr20;
        target->CopyFrom(src->ptr20);
    }

    FUN_141b41ed0(&self->arr28, &src->arr28);
}
}   // namespace f4m_1401392e0

// @f4 0x1401393d0
namespace f4m_1401393d0 {
int FUN_141b42170(const void* holder);

// Block a reference holder points at; only its first field matters to the callers here.
struct RefHolder
{
    void* block;
};

class RefTarget
{
public:
    virtual void Release(int mode);
    RefHolder holder;
};

// Stand-in layout: only the target pointer at 0x20 is used by this function.
class Wrapper
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    RefTarget* target;
};

void FUN_1401393d0(Wrapper* self)
{
    if (!self->target)
        return;
    if (FUN_141b42170(&self->target->holder) != 0)
        return;
    if (self->target)
        self->target->Release(1);
    self->target = 0;
}
}   // namespace f4m_1401393d0

// @f4 0x140139450
namespace f4m_140139450 {
class BSFixedString {
public:
    ~BSFixedString() throw();
    void* data;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

class Releasable {
public:
    virtual void Destroy(uint32_t flags);
};

struct Counted {
    virtual void Destroy(uint32_t flags);
    uint8_t unk08[0x28];
    int32_t refCount;
};

struct Node {
    uint8_t unk00[0x20];
    Releasable* owner;
    BSFixedString name;
};

class NodeTable_FUN_140139450 {
public:
    void FUN_140139450();
    uint8_t unk00[4];
    uint8_t count;
    uint8_t unk05[3];
    Node** nodes;
    uint8_t unk10[0x10];
    Counted* shared;
};

void NodeTable_FUN_140139450::FUN_140139450()
{
    for (uint32_t i = 0; i < count; ++i) {
        Node* node = nodes[i];
        if (node) {
            if (node->owner)
                node->owner->Destroy(1);
            node->name.~BSFixedString();
            HeapFree(node);
        }
    }
    HeapFree(nodes);
    Counted* old = shared;
    if (old) {
        uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
        if (remaining == 0)
            old->Destroy(1);
    }
}
}   // namespace f4m_140139450

// @f4 0x140139540
namespace f4m_140139540 {
class PointerMap
{
public:
	void RemoveAll();
};
PointerMap* FUN_14013d650();

void FUN_140139540()
{
	FUN_14013d650()->RemoveAll();
}
}   // namespace f4m_140139540

// @f4 0x140139560
namespace f4m_140139560 {
struct BGSDestructibleObjectForm
{
    virtual void unknown000();
    uint64_t unknown008;

    BGSDestructibleObjectForm()
    {
        unknown008 = 0;
    }
};

BGSDestructibleObjectForm* FUN_140139560(BGSDestructibleObjectForm* object)
{
    object->BGSDestructibleObjectForm::BGSDestructibleObjectForm();
    return object;
}
}   // namespace f4m_140139560

// @f4 0x140139580
namespace f4m_140139580 {
// BGSDestructibleObjectForm destructor: 40 bytes.
// Class and base names are the game's own (src: RTTI): the destructor
// installs this class's vtable, runs its cleanup call, and the base
// destructor then installs BaseFormComponent's vtable. The shared
// headers do not define either class yet, so only what this function
// needs is declared here.

struct BGSDestructibleObjectForm;

void FUN_1401395d0(BGSDestructibleObjectForm* self) throw();

struct BaseFormComponent
{
    virtual ~BaseFormComponent() {}
};

struct BGSDestructibleObjectForm : BaseFormComponent
{
    ~BGSDestructibleObjectForm();
};

BGSDestructibleObjectForm::~BGSDestructibleObjectForm()
{
    FUN_1401395d0(this);
}
}   // namespace f4m_140139580

// @f4 0x1401395b0
namespace f4m_1401395b0 {
// Does nothing (an empty override or callback).
void FUN_1401395b0()
{
}
}   // namespace f4m_1401395b0

// @f4 0x1401395c0
namespace f4m_1401395c0 {
struct Self1401395c0 {
    long long unk00;
    long long field08;
};

// src: reasoned — clear a qword field at offset 8
void FUN_1401395c0(Self1401395c0* self)
{
    self->field08 = 0;
}
}   // namespace f4m_1401395c0

// @f4 0x1401395d0
namespace f4m_1401395d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_140139450(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_1401395d0(void** self) {
    uint8_t* ptr = static_cast<uint8_t*>(self[1]);
    if (ptr != nullptr) {
        FUN_140139450(ptr);
        HeapFree(ptr);
        self[1] = nullptr;
        return;
    }
    self[1] = nullptr;
}
}   // namespace f4m_1401395d0

// @f4 0x140139950
namespace f4m_140139950 {
// MemoryManager bootstrap state and the shared allocator buffer.  src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void FUN_141b0f450(void* pBuffer, unsigned int* pFence);                       // MemoryManager::UpdateInitState
void* FUN_141b0efd0(void* pBuffer, size_t uiSize, unsigned int uiAlign, bool bZeroed); // MemoryManager::Allocate
void FUN_141b0f2e0(void* pBuffer, void* pBlock, bool bAligned);                // MemoryManager::Deallocate
void FUN_141b41e60(void* pSelf);                                              // BSFixedString::~BSFixedString
void FUN_140139450(void* pSelf);                                              // DestructibleObjectData::~DestructibleObjectData
void** FUN_140139e60(void* pSelf, unsigned __int8 ucCount);                   // BGSDestructibleObjectForm::AllocateStages
void FUN_1401392e0(void* pDest, void* pSource);                                // DestructibleObjectStage::Copy
void FUN_1401553b0(void** ppDest, void* pSource);                              // BSTArray copy of damage types
void FUN_140155450(void* pDest);                                              // BSTArray clear of damage types

// src: PDB 1.10.155
class BGSModelMaterialSwap
{
public:
    virtual ~BGSModelMaterialSwap();
};

// src: PDB 1.10.155
class DestructibleObjectStage
{
public:
    unsigned __int8 cModelDamageStage;
    unsigned __int8 cHealthPercentage;
    unsigned __int8 cFlags;
    unsigned int iSelfDamagePerSecond;
    void* pExplosion;
    void* pDebris;
    unsigned int iDebrisCount;
    BGSModelMaterialSwap* pReplacementModel;
    BSFixedString cSequenceName;
};

// src: PDB 1.10.155
struct DestructibleObjectData
{
    unsigned int iHealth;
    unsigned __int8 cNumStages;
    unsigned __int8 cFlags;
    DestructibleObjectStage** pStagesArray;
    void* pDamageTypesA;
    int iReplacementModelRefCount;
    void* spPreloadedReplacementModels;
};

// src: PC_PDB_2019 0x140139950
class BaseFormComponent
{
public:
    virtual void FUN_140046dc0(BaseFormComponent* apFetch);
};

class BGSDestructibleObjectForm;

// src: PC_PDB_2019 0x140139950
class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);

    DestructibleObjectData* pData;
};

// src: PC_PDB_2019 0x140139950
void BGSDestructibleObjectForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    BGSDestructibleObjectForm* pCopy = dynamic_cast<BGSDestructibleObjectForm*>(apCopyFC);
    if (pCopy == nullptr)
        return;

    DestructibleObjectData* pCopyData = pCopy->pData;
    if (pCopyData != nullptr)
    {
        if (this->pData == nullptr)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            DestructibleObjectData* pData = (DestructibleObjectData*)FUN_141b0efd0(DAT_1438cc980, 0x28, 0, false);
            if (pData != nullptr)
            {
                pData->iHealth = 0;
                pData->cNumStages = 0;
                pData->cFlags = 0;
                pData->pStagesArray = nullptr;
                pData->pDamageTypesA = nullptr;
                pData->iReplacementModelRefCount = 0;
                pData->spPreloadedReplacementModels = nullptr;
            }
            else
            {
                pData = nullptr;
            }
            this->pData = pData;
        }
        else
        {
            for (unsigned int i = 0; i < this->pData->cNumStages; ++i)
            {
                DestructibleObjectStage* pStage = this->pData->pStagesArray[i];
                if (pStage != nullptr)
                {
                    if (pStage->pReplacementModel != nullptr)
                        delete pStage->pReplacementModel;
                    FUN_141b41e60(&pStage->cSequenceName);
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(DAT_1438cc980, pStage, false);
                }
            }
            DestructibleObjectStage** ppStages = this->pData->pStagesArray;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, ppStages, false);
            this->pData->pStagesArray = nullptr;
        }

        this->pData->cFlags = pCopyData->cFlags;
        this->pData->iHealth = pCopyData->iHealth;
        this->pData->cNumStages = pCopyData->cNumStages;
        if (this->pData->cNumStages != 0)
        {
            this->pData->pStagesArray = (DestructibleObjectStage**)FUN_140139e60(this, this->pData->cNumStages);
            for (unsigned int i = 0; i < this->pData->cNumStages; ++i)
                FUN_1401392e0(this->pData->pStagesArray[i], pCopyData->pStagesArray[i]);
        }

        if (pCopyData->pDamageTypesA != nullptr)
            FUN_1401553b0(&this->pData->pDamageTypesA, pCopyData->pDamageTypesA);
        else
            FUN_140155450(&this->pData->pDamageTypesA);
    }
    else
    {
        DestructibleObjectData* pOldData = this->pData;
        if (pOldData != nullptr)
        {
            FUN_140139450(pOldData);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, pOldData, false);
        }
        this->pData = nullptr;
    }
}
}   // namespace f4m_140139950

// @f4 0x140139e00
namespace f4m_140139e00 {
extern "C" void* FUN_14006b1f0();

struct Cls_140139e00 {
    uint8_t unk00[8];
    int* ptr08;
};

struct Cls_140139e00_arg {
    uint8_t unk00[0x1a];
    uint8_t b1a;
};

struct Cls_140139e00_vt {
    uint8_t unk00[8];
    float (*fn08)(void*, void*);
};

struct Cls_140139e00_130 {
    Cls_140139e00_vt* vt;
};

extern "C" void FUN_140139e00(Cls_140139e00* self, Cls_140139e00_arg* arg)
{
    if (self->ptr08 == nullptr) {
        return;
    }
    if (arg == nullptr) {
        return;
    }
    if (arg->b1a != 0x2d) {
        return;
    }
    void* rax = FUN_14006b1f0();
    Cls_140139e00_130* p130 = reinterpret_cast<Cls_140139e00_130*>(reinterpret_cast<uint8_t*>(arg) + 0x130);
    Cls_140139e00_vt* vt = p130->vt;
    void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xd8);
    float result = vt->fn08(p130, rdx);
    int* out = self->ptr08;
    *out = static_cast<int>(result);
}
}   // namespace f4m_140139e00

// @f4 0x140139f90
namespace f4m_140139f90 {
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class DestructionStageData
{
public:
    uint8_t cHealthPercent;   // 0x00
    uint8_t cIndex;           // 0x01
};

class DestructibleObjectData
{
public:
    uint32_t uiHealth;                  // 0x00
    uint8_t cNumStages;                 // 0x04
    DestructionStageData** ppStages;    // 0x08
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    void SortStages();

    DestructibleObjectData* pData;   // 0x08
};

// Orders the destruction stages by their stage index.
// src: PC_PDB_2019 0x140139f90
void BGSDestructibleObjectForm::SortStages()
{
    if (pData && pData->cNumStages)
    {
        for (uint32_t i = 0; i < pData->cNumStages - 1u; ++i)
        {
            uint32_t uiFound = i;
            for (uint32_t j = i + 1; j < pData->cNumStages; ++j)
            {
                if (pData->ppStages[j]->cIndex > pData->ppStages[uiFound]->cIndex)
                    uiFound = j;
            }
            DestructionStageData* pStage = pData->ppStages[uiFound];
            for (uint32_t k = uiFound; k > i; --k)
                pData->ppStages[k] = pData->ppStages[k - 1];
            pData->ppStages[i] = pStage;
        }
    }
}
}   // namespace f4m_140139f90
