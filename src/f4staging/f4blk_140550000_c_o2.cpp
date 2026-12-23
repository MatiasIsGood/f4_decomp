// src/f4staging/f4blk_140550000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"

// @f4 0x14055c1b0
namespace f4m_14055c1b0 {
// src: RTTI
struct BSFixedString {
    ~BSFixedString();
    uint64_t unk00;                      
};

void FUN_14015fd60(void* obj);
void FUN_141b427e0(void* obj);

struct Sub_14055c1b0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    uint64_t data08;                     
    uint64_t data10;                     
    uint64_t data18;                     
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
    uint64_t unkb0;                      
    uint64_t unkb8;                      
    uint64_t unkc0;                      
    uint64_t unkc8;                      
    uint64_t unkd0;                      
    uint64_t unkd8;                      
    uint64_t unke0;                      
    uint64_t unke8;                      
    uint64_t unkf0;                      
    uint64_t unkf8;                      
};

struct Owner_14055c1b0 {
    BSFixedString str00;                 
    BSFixedString str08;                 
    BSFixedString str10;                 
    BSFixedString str18;                 
    BSFixedString str20;                 
    BSFixedString str28;                 
    BSFixedString str30;                 
    BSFixedString str38;                 
    uint64_t unk40;                      
    BSFixedString str48;                 
    Sub_14055c1b0 sub;                   
};

void FUN_14055c1b0(Owner_14055c1b0* self)
{
    self->sub.unk18();
    self->sub.unkf0 = 0;
    self->sub.unkf8 = 0;
    FUN_14015fd60(&self->sub);
    self->str48.~BSFixedString();
    FUN_141b427e0(&self->unk40);
    self->str38.~BSFixedString();
    self->str30.~BSFixedString();
    self->str28.~BSFixedString();
    self->str20.~BSFixedString();
    self->str18.~BSFixedString();
    self->str10.~BSFixedString();
    self->str08.~BSFixedString();
    self->str00.~BSFixedString();
}
}   // namespace f4m_14055c1b0

// @f4 0x14055c250
namespace f4m_14055c250 {
struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct Object
{
    uint8_t unknown000[0x50];
    SubObject unknown050;
    uint8_t unknown058[0xd0];
    void* unknown128;
    void* unknown130;
    void* unknown138;
    void* unknown140;
    void* unknown148;
};

void FUN_14055c250(Object* object)
{
    object->unknown050.unknown010();
    object->unknown130 = nullptr;
    object->unknown138 = nullptr;
    object->unknown128 = nullptr;
    object->unknown140 = nullptr;
    object->unknown148 = nullptr;
}
}   // namespace f4m_14055c250

// @f4 0x14055c2a0
namespace f4m_14055c2a0 {
// The sub-object's vtable; slot 3 is called here.  src: reasoned name
struct SubVtbl
{
    void* m_pad00[3];
    void (*slot3)(void* self);   // +0x18
};

// The polymorphic sub-object at +0x50.  src: reasoned name
struct Sub
{
    SubVtbl* m_pVtable;   // +0x00
};

// The object holding the sub-object and two pointers.  src: reasoned name
struct Object
{
    uint8_t pad000[0x50];
    Sub     sub;        // +0x50
    uint8_t pad058[0xe8];
    uint64_t field140;  // +0x140
    uint64_t field148;  // +0x148
};

// Calls the sub-object's slot and clears two pointers.  src: reasoned name
void FUN_14055c2a0(Object* self)
{
    self->sub.m_pVtable->slot3(&self->sub);
    self->field140 = 0;
    self->field148 = 0;
}
}   // namespace f4m_14055c2a0

// @f4 0x14055cae0
namespace f4m_14055cae0 {
class BGSExplosion : public TESForm {};
class BGSDebris : public TESForm {};
class BGSImpactDataSet : public TESForm {};
class BGSMaterialType : public TESForm {};
class BGSArtObject : public TESForm {};
class BGSTextureSet : public TESForm {};
class ActorValueInfo : public TESForm {};

struct PluginFile;
struct FormSource {
    void* formTable;
    void* files;
    uint32_t flags;
    bool IsDeleted() const { return ((flags >> 3) & 1) != 0; }
};

PluginFile* FUN_140153690(FormSource* source, int32_t index);
void FUN_1401549f0(uint32_t* id, const PluginFile* file);
TESForm* FUN_140152c90(uint32_t id);

// Before the record is linked, each reference holds a file-local form ID.
template<class Form>
union FormReference {
    uint32_t id;
    Form* form;

    void Resolve(FormSource* source, uint32_t& formID) {
        formID = id;
        if (formID) {
            FUN_1401549f0(&formID, FUN_140153690(source, -1));
            form = dynamic_cast<Form*>(FUN_140152c90(formID));
        }
    }
};

struct DestructionEffect {
    FormReference<BGSDebris> debris;
    FormReference<BGSExplosion> explosion;
    uint64_t settings;
};

struct BodyPart {
    unsigned char modelAndNodes[0x88];
    DestructionEffect effects[3];
    unsigned char damageSettings[0x18];
    FormReference<BGSImpactDataSet> impactSets[3];
    FormReference<ActorValueInfo> healthValue;
    FormReference<BGSArtObject> hitArt;
    unsigned char artSettings[0x18];
    FormReference<BGSArtObject> replacementArt;
    FormReference<BGSMaterialType> materials[2];
    FormReference<BGSTextureSet> textures[2];
};

void FUN_14055cae0(BodyPart* part, FormSource* source)
{
    if (!source || source->IsDeleted())
        return;
    uint32_t formID;
    part->effects[0].explosion.Resolve(source, formID);
    part->effects[0].debris.Resolve(source, formID);
    part->effects[1].explosion.Resolve(source, formID);
    part->effects[2].explosion.Resolve(source, formID);
    part->effects[1].debris.Resolve(source, formID);
    part->impactSets[0].Resolve(source, formID);
    part->effects[2].debris.Resolve(source, formID);
    part->impactSets[2].Resolve(source, formID);
    part->impactSets[1].Resolve(source, formID);
    part->materials[0].Resolve(source, formID);
    part->materials[1].Resolve(source, formID);
    part->replacementArt.Resolve(source, formID);
    part->textures[0].Resolve(source, formID);
    part->textures[1].Resolve(source, formID);
    part->healthValue.Resolve(source, formID);
    part->hitArt.Resolve(source, formID);
}
}   // namespace f4m_14055cae0
