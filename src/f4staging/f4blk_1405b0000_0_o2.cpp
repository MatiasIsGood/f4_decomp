// src/f4staging/f4blk_1405b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1405b0ea0
namespace f4m_1405b0ea0 {
// A form component that copies itself from another form's.
class FormComponent30
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void CopyData(const void* data, void* owner);
};

// The component a form returns for a four-character type code.
class TypedFormComponent
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void CopyFrom(const TypedFormComponent* other);
};

class FormComponent220
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void CopyFrom(const FormComponent220* other, void* owner);
};

struct HeapManager_1405b0ea0
{
    void* unk00;
};

// An array of entries this form owns while bit 8 of its flags is set.
struct OwnedEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;                  // 0x10
};

struct ExtraStatRecord;

// The actor-base form whose components and settings are copied.
class ActorBaseForm
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0a();
    virtual void vfn0b();
    virtual void vfn0c();
    virtual void vfn0d();
    virtual void vfn0e();
    virtual void vfn0f();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn1a();
    virtual void vfn1b();
    virtual void vfn1c();
    virtual void vfn1d();
    virtual void vfn1e();
    virtual void vfn1f();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn2a();
    virtual void vfn2b();
    virtual void vfn2c();
    virtual void vfn2d();
    virtual void vfn2e();
    virtual void vfn2f();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn3a();
    virtual void vfn3b();
    virtual void vfn3c();
    virtual void vfn3d();
    virtual void vfn3e();
    virtual void vfn3f();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual const void* GetComponentData68() const;
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn4a();
    virtual void vfn4b();
    virtual void vfn4c();
    virtual void vfn4d();
    virtual void vfn4e();
    virtual void vfn4f();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void vfn57();
    virtual void vfn58();
    virtual void vfn59();
    virtual void vfn5a();
    virtual void vfn5b();
    virtual void vfn5c();
    virtual void vfn5d();
    virtual void vfn5e();
    virtual void vfn5f();
    virtual void vfn60();
    virtual void vfn61();
    virtual void vfn62();
    virtual void vfn63();
    virtual void vfn64();
    virtual void vfn65();
    virtual void vfn66();
    virtual void vfn67();
    virtual void* GetLinkedData();
    virtual void SetLinkedData(void* data);

    uint8_t unk008[0x1a - 0x08];
    uint8_t typeCode;                    // 0x1a
    uint8_t unk01b[0x30 - 0x1b];
    FormComponent30 component30;         // 0x30
    uint8_t unk038[0x68 - 0x38];
    uint64_t component68;                // 0x68
    uint32_t flags;                      // 0x70
    uint8_t unk074[0xe8 - 0x74];
    uint8_t componentE8[0x10];           // 0xe8
    uint8_t componentF8[0x28];           // 0xf8
    uint8_t component120[0x18];          // 0x120
    uint8_t component138[0x10];          // 0x138
    uint8_t component148[0x10];          // 0x148
    uint8_t component158[0x20];          // 0x158
    uint8_t component178[0x10];          // 0x178
    uint8_t component188[0x18];          // 0x188
    uint8_t component1A0[0x10];          // 0x1a0
    uint8_t component1B0[0x10];          // 0x1b0
    uint8_t component1C0[0x38];          // 0x1c0
    uint8_t component1F8[0x10];          // 0x1f8
    uint8_t component208[0x18];          // 0x208
    FormComponent220 component220;       // 0x220
    uint8_t unk228[0x238 - 0x228];
    void* unk238;                        // 0x238
    void* unk240;                        // 0x240
    uint8_t unk248[0x250 - 0x248];
    void* unk250;                        // 0x250
    uint8_t unk258[0x278 - 0x258];
    uint32_t unk278;                     // 0x278
    uint32_t unk27c;                     // 0x27c
    uint32_t unk280;                     // 0x280
    uint32_t unk284;                     // 0x284
    uint32_t unk288;                     // 0x288
    uint8_t unk28c[0x290 - 0x28c];
    void* entries;                       // 0x290, an OwnedEntryArray* while bit 8 of flags is set
    uint8_t name298[0x08];               // 0x298
    void* unk2a0;                        // 0x2a0
    void* unk2a8;                        // 0x2a8
    void* unk2b0;                        // 0x2b0
    void* unk2b8;                        // 0x2b8
    void* unk2c0;                        // 0x2c0
    void* unk2c8;                        // 0x2c8
    uint8_t unk2d0[0x2d8 - 0x2d0];
    ExtraStatRecord* statRecord;         // 0x2d8
    uint8_t unk2e0[0x2e9 - 0x2e0];
    bool unk2e9;                         // 0x2e9

    bool OwnsEntries() const
    {
        return (flags >> 8) & 1;
    }

    OwnedEntryArray* OwnedEntries() const
    {
        return OwnsEntries() ? static_cast<OwnedEntryArray*>(entries) : NULL;
    }

    void* SharedEntries() const
    {
        return OwnsEntries() ? NULL : entries;
    }
};

extern HeapManager_1405b0ea0 DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);
void FUN_141b0f450(HeapManager_1405b0ea0* manager, int* state);
void FUN_141b0f2e0(HeapManager_1405b0ea0* manager, void* object, bool aligned);
void* FUN_141b0efd0(HeapManager_1405b0ea0* manager, size_t size, uint32_t alignment, bool aligned);

void FUN_14014c9a0(void* component, const void* source);
void FUN_140166900(void* component, const void* source);
void FUN_140164d20(void* component, const void* source);
void FUN_140148280(void* component, const void* source);
void FUN_140159780(void* component, const void* source);
TypedFormComponent* FUN_140154b60(ActorBaseForm* form, uint32_t type);
void FUN_140139950(void* component, const void* source);
void FUN_140140fd0(void* component, const void* source);
void FUN_140138190(void* component, const void* source);
void FUN_140145ab0(void* component, const void* source);
void FUN_140146450(void* component, const void* source);
void FUN_140054dc0(void* component, const void* source, ActorBaseForm* owner);
void FUN_140054590(void* component, const void* source);
void FUN_140147210(void* component, const void* source);
void FUN_140049e30(void* component, const void* source, ActorBaseForm* owner);
void FUN_141b42850(void* name, const void* source);
void FUN_1405b12f0(ActorBaseForm* form, ActorBaseForm* source, bool copyAll);
void* FUN_1405c0fc0(ActorBaseForm* form);
void FUN_1405a1a90(void* entries, OwnedEntryArray* source);
void FUN_1405c0ef0(ActorBaseForm* form, void* entries);
ExtraStatRecord* FUN_1405caa30(void* memory, uint32_t count);
void FUN_1400b1140(ExtraStatRecord* record, const float* value, uint32_t count);
void FUN_1405c5110(const ExtraStatRecord* source, ExtraStatRecord* record);
void FUN_1405cd7b0(ExtraStatRecord* record, uint32_t flags);
float FUN_1405b4da0(ActorBaseForm* form);
void FUN_1405b4c30(ActorBaseForm* form, float value);

// Copies another actor-base form's components and settings into this one.
void FUN_1405b0ea0(ActorBaseForm* form, ActorBaseForm* source)
{
    if (source->typeCode != 0x2d)
        return;

    if (OwnedEntryArray* owned = form->OwnedEntries())
    {
        if (owned->data != NULL)
        {
            owned->Deallocate();
            owned->items.size = 0;
        }
        FUN_141b10fc0(&owned->items);
        FUN_141b11250(owned);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, owned, false);
    }
    form->entries = NULL;

    FUN_14014c9a0(form->componentF8, source->componentF8);
    FUN_140166900(form->componentE8, source->componentE8);
    FUN_140164d20(form->component1B0, source->component1B0);
    FUN_140148280(&form->component68, &source->component68);
    FUN_140159780(form->component120, source->component120);
    TypedFormComponent* target = FUN_140154b60(form, 'TNCC');
    const TypedFormComponent* from = FUN_140154b60(source, 'TNCC');
    target->CopyFrom(from);
    FUN_140139950(form->component138, source->component138);
    FUN_140140fd0(form->component158, source->component158);
    FUN_140138190(form->component178, source->component178);
    FUN_140145ab0(form->component1C0, source->component1C0);
    FUN_140146450(form->component188, source->component188);
    FUN_140054dc0(form->component1A0, source->component1A0, form);
    FUN_140054590(form->component208, source->component208);
    FUN_140147210(form->component148, source->component148);
    form->component30.CopyData(source->GetComponentData68(), form);
    form->component220.CopyFrom(&source->component220, form);
    FUN_140049e30(form->component1F8, source->component1F8, form);
    form->unk238 = source->unk238;
    FUN_141b42850(form->name298, source->name298);
    form->unk240 = source->unk240;
    form->unk2b0 = source->unk2b0;
    form->unk2b8 = source->unk2b8;
    form->unk2c0 = source->unk2c0;
    form->SetLinkedData(source->GetLinkedData());
    form->unk2c8 = source->unk2c8;
    FUN_1405b12f0(form, source, true);
    form->unk2a8 = source->unk2a8;
    form->unk284 = source->unk284;
    form->unk288 = source->unk288;
    form->unk278 = source->unk278;
    form->unk27c = source->unk27c;
    form->unk280 = source->unk280;

    if (source->OwnedEntries() != NULL)
    {
        void* entries = FUN_1405c0fc0(form);
        FUN_1405a1a90(entries, source->OwnedEntries());
    }
    else
        FUN_1405c0ef0(form, source->SharedEntries());

    form->unk2e9 = source->unk2e9;
    form->unk250 = source->unk250;
    form->unk2a0 = source->unk2a0;

    if (source->statRecord != NULL)
    {
        if (form->statRecord == NULL)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false);
            ExtraStatRecord* record = memory != NULL ? FUN_1405caa30(memory, 5) : NULL;
            form->statRecord = record;
            const float zero = 0.0f;
            FUN_1400b1140(record, &zero, 5);
        }
        FUN_1405c5110(source->statRecord, form->statRecord);
    }
    else if (form->statRecord != NULL)
    {
        FUN_1405cd7b0(form->statRecord, 1);
        form->statRecord = NULL;
    }

    FUN_1405b4c30(form, FUN_1405b4da0(source));
}
}   // namespace f4m_1405b0ea0
