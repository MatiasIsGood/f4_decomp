// src/f4staging/f4blk_142260000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142262130
namespace f4m_142262130 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142262000(void*, Object*);

void* FUN_142262130(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142262000(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142262130

// @f4 0x142262150
namespace f4m_142262150 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_142262000();

void FUN_142262150(void)
{
    FUN_142262000();
    return;
}
}   // namespace f4m_142262150

// @f4 0x142262160
namespace f4m_142262160 {
struct Provider_142262160 {
    virtual void unk00() = 0;                  
    virtual void unk08() = 0;                  
    virtual void unk10() = 0;                  
    virtual void unk18() = 0;                  
    virtual void unk20() = 0;                  
    virtual void* unk28() = 0;                 
};

struct Worker_142262160 {
    virtual void unk00() = 0;                  
    virtual void unk08(int code, void* data) = 0; 
};

struct Table_142262160 {
    uint32_t slots[0x1b];                      
    uint8_t unk6c;                             
    uint8_t index;                             
    uint16_t unk6e;                            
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
    int32_t count;                             
};

struct ManagerChild_142262160 {
    uint64_t unk00;                            
    uint64_t unk08;                            
    uint64_t unk10;                            
    uint64_t unk18;                            
    Worker_142262160* worker;                  
};

struct Manager_142262160 {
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
    ManagerChild_142262160* child;             
};

struct Context_142262160 {
    uint64_t unk00;                            
    uint64_t unk08;                            
    uint64_t unk10;                            
    uint64_t unk18;                            
    uint64_t unk20;                            
    Manager_142262160* manager;                
    uint64_t unk30;                            
    uint64_t unk38;                            
    uint64_t unk40;                            
    uint64_t unk48;                            
    uint64_t unk50;                            
    uint64_t unk58;                            
    Table_142262160* table;                    
};

struct AllocatedItem_142262160 {
    uint64_t unk00;                            
    uint64_t unk08;                            
    uint64_t unk10;                            
    uint64_t unk18;                            
    uint64_t unk20;                            
    uint64_t unk28;                            
    uint64_t unk30;                            
    uint64_t unk38;                            
    uint64_t unk40;                            
};

struct ErrorRef_142262160 {
    uint64_t unk00;                            
    uint64_t unk08;                            
    uint64_t unk10;                            
    uint32_t refCount;                         
};

struct ErrorHolder_142262160 {
    void* unk00;                               
    ErrorRef_142262160* ref;                   
};

extern "C" {
extern char DAT_142edc950;
void FUN_1420c7320(void* handler, int position);
void* FUN_14205fb80(ErrorHolder_142262160* holder, int code, ManagerChild_142262160* child);
void FUN_1420d87c0(ManagerChild_142262160* child, void* error);
void FUN_1421aca00(ErrorRef_142262160* ref);
}

void FUN_142262160(Context_142262160* self, void* unused, int start, int end)
{
    Table_142262160* table = self->table;
    int count = table->count;

    if (start >= 0 && start < count && end >= 0) {
        Provider_142262160* provider = (Provider_142262160*)&table->slots[table->index];
        void* allocated = provider->unk28();
        AllocatedItem_142262160* item = (AllocatedItem_142262160*)allocated;
        void* handler = allocated ? (void*)(item - 1) : 0;

        for (int i = start; i < end && i < count; ++i)
            FUN_1420c7320(handler, start);

        self->manager->child->worker->unk08(2, &DAT_142edc950);
    } else {
        ManagerChild_142262160* child = self->manager->child;
        ErrorHolder_142262160 holder;
        void* error = FUN_14205fb80(&holder, 0x7d6, child);
        FUN_1420d87c0(child, error);
        ErrorRef_142262160* ref = holder.ref;
        if (--ref->refCount == 0)
            FUN_1421aca00(ref);
    }
}
}   // namespace f4m_142262160

// @f4 0x142262250
namespace f4m_142262250 {
struct WatchedValue_142262250 {
    uint8_t unk00[0x2d0];     
    uint64_t value;           
};

struct Link_142262250 {
    uint8_t unk00[0x2d0];     
    WatchedValue_142262250* watched;  
};

struct Holder_142262250 {
    uint8_t unk00[0x80];      
    Link_142262250* link;     
};

struct CounterOwner_142262250 {
    uint8_t unk00[0x128];     
    uint32_t counter;         
};

struct Context_142262250 {
    uint8_t unk00[0x28];      
    Holder_142262250* holder; 
    uint8_t unk30[0x30];      
    CounterOwner_142262250* counterOwner; 
};

void FUN_142228750(Context_142262250* context, void* data, uint64_t* observed, void* userData, bool flag);

void FUN_142262250(Context_142262250* context, void* data, uint64_t* observed, void* userData, bool flag)
{
    FUN_142228750(context, data, observed, userData, flag);

    if (*observed == context->holder->link->watched->value)
        --context->counterOwner->counter;
}
}   // namespace f4m_142262250

// @f4 0x1422622b0
namespace f4m_1422622b0 {
namespace Scaleform {
namespace GFx {

class DisplayObject;

namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    char pad00[0x20];
    mutable unsigned int RefCount;

private:
    void ReleaseInternal() const;

public:
    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr<T>& SetPtr(T* p);

    void Clear() {
        if (pObject) {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            } else {
                pObject->Release();
            }
            pObject = 0;
        }
    }
};

namespace Instances {
namespace fl_display {

class DisplayObject : public RefCountBaseGC<328> {};

}
}

class AvmDisplayObj {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d();
    virtual void CreateASInstance(bool b); // +0x70 = 0xE * 8

    Instances::fl_display::DisplayObject* f08;
    Instances::fl_display::DisplayObject* f10;

    GFx::DisplayObject* GetRoot();
};

}

class DisplayObject {
public:
    char pad00[0x6D];
    unsigned char AvmObjOffset;

    AS3::AvmDisplayObj* GetAvmObj() {
        return reinterpret_cast<AS3::AvmDisplayObj*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
    }
};

namespace AS3 {

struct DisplayObjInstance {
    char pad00[0x60];
    GFx::DisplayObject* pDispObj;

    void rootGet(SPtr<Instances::fl_display::DisplayObject>& result);
};

void DisplayObjInstance::rootGet(SPtr<Instances::fl_display::DisplayObject>& result) {
    AvmDisplayObj* avm = !pDispObj ? 0 : pDispObj->GetAvmObj();
    GFx::DisplayObject* root = avm->GetRoot();
    if (root) {
        AvmDisplayObj* rootAvm = root->GetAvmObj();
        if (rootAvm) {
            rootAvm->CreateASInstance(true);
            Instances::fl_display::DisplayObject* obj = rootAvm->f10;
            if (!obj)
                obj = rootAvm->f08;
            if (reinterpret_cast<unsigned __int64>(obj) & 1)
                obj = reinterpret_cast<Instances::fl_display::DisplayObject*>(reinterpret_cast<unsigned __int64>(obj) - 1);
            result.SetPtr(obj);
            return;
        }
    }
    result.Clear();
}

}
}
}
}   // namespace f4m_1422622b0

// @f4 0x142262370
namespace f4m_142262370 {
struct Inner_142262370 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual double unk110();
};

struct Outer_142262370 {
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
    Inner_142262370* inner;
};

void FUN_142262370(Outer_142262370* self, double* out)
{
    Inner_142262370* inner = self->inner;
    *out = inner->unk110();
}
}   // namespace f4m_142262370

// @f4 0x142262390
namespace f4m_142262390 {
struct Object_142262390;
struct Operations_142262390
{
    void* preceding[33];
    void (*set)(Object_142262390*, double);
};
struct Object_142262390 { Operations_142262390* operations; };
struct Binding_142262390 { unsigned char unknown[0x60]; Object_142262390* target; };

void FUN_142262390(Binding_142262390* self, void*, double value)
{
    Object_142262390* target = self->target;
    target->operations->set(target, value);
}
}   // namespace f4m_142262390

// @f4 0x1422623b0
namespace f4m_1422623b0 {
namespace Scaleform { namespace GFx {
class DisplayObject {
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
    virtual double GetXRotation() const;
};
namespace AS3 { namespace Instances { namespace fl_display {
class DisplayObject {
public:
    void rotationXGet(double& result);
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
    GFx::DisplayObject* pDispObj;   // 60
};
}}}
}}

// src: PC_PDB_2019 0x1422623b0
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::rotationXGet(double& result) {
    result = pDispObj->GetXRotation();
}
}   // namespace f4m_1422623b0

// @f4 0x1422623d0
namespace f4m_1422623d0 {
struct Object_1422623d0;
struct Operations_1422623d0
{
    void* preceding[35];
    void (*set)(Object_1422623d0*, double);
};
struct Object_1422623d0 { Operations_1422623d0* operations; };
struct Binding_1422623d0 { unsigned char unknown[0x60]; Object_1422623d0* target; };

void FUN_1422623d0(Binding_1422623d0* self, void*, double value)
{
    Object_1422623d0* target = self->target;
    target->operations->set(target, value);
}
}   // namespace f4m_1422623d0

// @f4 0x1422623f0
namespace f4m_1422623f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class DisplayObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual double unknown130();
};

}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {

class DisplayObject
{
    uint8_t unknown000[0x60];
    Scaleform::GFx::DisplayObject* pDispObj;
    uint8_t unknown068[0x8];

public:
    void FUN_1422623f0(double& result);
};

}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::FUN_1422623f0(double& result)
{
    result = pDispObj->unknown130();
}
}   // namespace f4m_1422623f0

// @f4 0x142262410
namespace f4m_142262410 {
struct Object_142262410;
struct Operations_142262410
{
    void* preceding[37];
    void (*set)(Object_142262410*, double);
};
struct Object_142262410 { Operations_142262410* operations; };
struct Binding_142262410 { unsigned char unknown[0x60]; Object_142262410* target; };

void FUN_142262410(Binding_142262410* self, void*, double value)
{
    Object_142262410* target = self->target;
    target->operations->set(target, value);
}
}   // namespace f4m_142262410

// @f4 0x142262430
namespace f4m_142262430 {
struct Inner_142262430 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual double getValue();
};

struct Outer_142262430 {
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
    Inner_142262430* inner;
};

void FUN_142262430(Outer_142262430* self, double* out)
{
    Inner_142262430* inner = self->inner;
    *out = inner->getValue();
}
}   // namespace f4m_142262430

// @f4 0x142262450
namespace f4m_142262450 {
struct Object_142262450;
struct Operations_142262450
{
    void* preceding[33];
    void (*set)(Object_142262450*, double);
};
struct Object_142262450 { Operations_142262450* operations; };
struct Binding_142262450 { unsigned char unknown[0x60]; Object_142262450* target; };

void FUN_142262450(Binding_142262450* self, void*, double value)
{
    Object_142262450* target = self->target;
    target->operations->set(target, value);
}
}   // namespace f4m_142262450

// @f4 0x142262470
namespace f4m_142262470 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class LoaderInfo
{
public:
    void sameDomainGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::sameDomainGet() is not implemented"
void LoaderInfo::sameDomainGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::sameDomainGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142262470

// @f4 0x1422624a0
namespace f4m_1422624a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1422624c0(void*, Object*);

void* FUN_1422624a0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_1422624c0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1422624a0

// @f4 0x142262750
namespace f4m_142262750 {
struct RefCounted_142264f20;

struct CreatedObject_142262750 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint32_t refCount; 
};

struct ScaleInterface_142262750 {
    virtual void unk00(); 
    virtual void unk08(); 
    virtual void unk10(); 
    virtual void unk18(); 
    virtual void unk20(); 
    virtual void unk28(); 
    virtual void unk30(); 
    virtual void unk38(); 
    virtual void unk40(); 
    virtual void unk48(); 
    virtual void unk50(); 
    virtual void unk58(); 
    virtual void unk60(); 
    virtual void unk68(); 
    virtual void unk70(); 
    virtual int unk78(); 
};

struct LinkedObject_142262750 {
    uint64_t unk00; 
    uint64_t unk08; 
    ScaleInterface_142262750* interface; 
};

struct EObject_142262750 {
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
    uint64_t unk1F0; 
    uint64_t unk1F8; 
    uint64_t unk200; 
    void* factory; 
};

struct Resource_142262750 {
    uint64_t unk00; 
    uint64_t unk08; 
    EObject_142262750* loader; 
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
    uint64_t unk1F0; 
    uint64_t unk1F8; 
    uint64_t unk200; 
    uint64_t unk208; 
    uint64_t unk210; 
    uint64_t unk218; 
    uint64_t unk220; 
    uint64_t unk228; 
    uint64_t unk230; 
    uint64_t unk238; 
    uint64_t unk240; 
    uint64_t unk248; 
    uint64_t unk250; 
    uint64_t unk258; 
    uint64_t unk260; 
    uint64_t unk268; 
    uint64_t unk270; 
    uint64_t unk278; 
    uint64_t unk280; 
    uint64_t unk288; 
    uint64_t unk290; 
    uint64_t unk298; 
    uint64_t unk2A0; 
    uint64_t unk2A8; 
    uint64_t unk2B0; 
    uint64_t unk2B8; 
    uint64_t unk2C0; 
    uint64_t unk2C8; 
    LinkedObject_142262750* linked; 
};

struct Container_142262750 {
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
    Resource_142262750* resource; 
};

struct MainObject_142262750 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    Container_142262750* container; 
};

CreatedObject_142262750* FUN_1421abe60(void* factory, const char* name, size_t length, int flags);
void FUN_1421abb80(void* target, CreatedObject_142262750** object);
void FUN_1421aca00(RefCounted_142264f20*);

static inline void ReleaseIfUnused_142262750(CreatedObject_142262750* object)
{
    if (--object->refCount == 0)
        FUN_1421aca00((RefCounted_142264f20*)object);
}

void FUN_142262750(MainObject_142262750* obj, void* target)
{
    int mode = obj->container->resource->linked->interface->unk78();
    const char* name;
    switch (mode) {
    case 0:
        name = "noScale";
        break;
    case 2:
        name = "exactFit";
        break;
    case 3:
        name = "noBorder";
        break;
    default:
        name = "showAll";
        break;
    }

    void* factory = obj->container->resource->loader->factory;
    size_t length = strlen(name);
    CreatedObject_142262750* created = FUN_1421abe60(factory, name, length, 0);
    created->refCount++;
    FUN_1421abb80(target, &created);
    ReleaseIfUnused_142262750(created);
}
}   // namespace f4m_142262750

// @f4 0x142262810
namespace f4m_142262810 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    int m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x80];
    Object5* m80; // +0x80
};

struct Object5
{
    uint8_t pad0[0x2d0];
    Object6* m2d0; // +0x2d0
};

struct Object6
{
    uint8_t pad0[0x10];
    Object7* m10; // +0x10
};

struct Object7
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(int);
};

int FUN_1421246d0(void*, const char*);
void FUN_1421aca00(void*);

void FUN_142262810(Object3* apArg1, void* apArg2, Object* apArg3)
{
    Object2* value = apArg3->m0;
    ++apArg3->m0->m18;
    Object7* value2 = apArg1->m28->m80->m2d0->m10;
    int result = FUN_1421246d0(value->m0, "noScale");
    int value9;
    if (result == 0)
    {
        value9 = 0;
    }
    else
    {
        int result2 = FUN_1421246d0(value->m0, "exactFit");
        int value6;
        int value7;
        if (result2 == 0)
        {
            value6 = result2;
            value7 = result2 + 2;
        }
        else
        {
            int result3 = FUN_1421246d0(value->m0, "noBorder");
            value6 = result3;
            value7 = (result3 == 0 ? 3 : 1);
        }
        value9 = value7;
    }
    if (value2 != 0)
    {
        value2->vf14(value9);
    }
    if (--value->m18 == 0)
    {
        FUN_1421aca00(value);
    }
}
}   // namespace f4m_142262810

// @f4 0x1422628b0
namespace f4m_1422628b0 {
namespace Scaleform
{
	namespace GFx
	{
		class DisplayObjectBase
		{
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
			virtual double GetXScale() const;  // E0
		};

		namespace AS3
		{
			namespace Instances
			{
				namespace fl_display
				{
					class DisplayObject
					{
					public:
						void scaleXGet(double& result);

						uint8_t unk00[0x60];
						DisplayObjectBase* pDispObj;  // 60
					};

					// src: PC_PDB_2019 0x1422628b0
					void DisplayObject::scaleXGet(double& result)
					{
						result = pDispObj->GetXScale() / 100.0;
					}
				}
			}
		}
	}
}
}   // namespace f4m_1422628b0

// @f4 0x1422628e0
namespace f4m_1422628e0 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual void unkSlot10(); virtual void unkSlot11(); virtual void unkSlot12(); virtual void unkSlot13();
    virtual void unkSlot14(); virtual void unkSlot15(); virtual void unkSlot16(); virtual void unkSlot17();
    virtual void unkSlot18(); virtual void unkSlot19(); virtual void unkSlot1A();
    virtual void SetScaleX(double percent);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void scaleXSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "scaleX" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::scaleXSet(const Value&, double value)
{
    pDispObj->SetScaleX(value * 100.0);
}

}
}
}
}
}
}   // namespace f4m_1422628e0

// @f4 0x142262900
namespace f4m_142262900 {
extern double DAT_142c68008;

class ScaleformGFxAS3InstancesFlDisplayDisplayObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual double unknown0f0();
};

struct DisplayObjectHolder
{
    uint8_t unknown000[0x60];
    ScaleformGFxAS3InstancesFlDisplayDisplayObject* object;
};

void FUN_142262900(DisplayObjectHolder* holder, double& result)
{
    ScaleformGFxAS3InstancesFlDisplayDisplayObject* object = holder->object;
    result = object->unknown0f0() / DAT_142c68008;
}
}   // namespace f4m_142262900

// @f4 0x142262930
namespace f4m_142262930 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual void unkSlot10(); virtual void unkSlot11(); virtual void unkSlot12(); virtual void unkSlot13();
    virtual void unkSlot14(); virtual void unkSlot15(); virtual void unkSlot16(); virtual void unkSlot17();
    virtual void unkSlot18(); virtual void unkSlot19(); virtual void unkSlot1A(); virtual void unkSlot1B();
    virtual void unkSlot1C();
    virtual void SetScaleY(double percent);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void scaleYSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "scaleY" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::scaleYSet(const Value&, double value)
{
    pDispObj->SetScaleY(value * 100.0);
}

}
}
}
}
}
}   // namespace f4m_142262930

// @f4 0x142262950
namespace f4m_142262950 {
extern double DAT_142c68008;

// Inner Scaleform display object; the getter is vtable slot 32 (byte 0x100).
class InnerDisplayObject {
public:
    virtual double v00();
    virtual double v01();
    virtual double v02();
    virtual double v03();
    virtual double v04();
    virtual double v05();
    virtual double v06();
    virtual double v07();
    virtual double v08();
    virtual double v09();
    virtual double v10();
    virtual double v11();
    virtual double v12();
    virtual double v13();
    virtual double v14();
    virtual double v15();
    virtual double v16();
    virtual double v17();
    virtual double v18();
    virtual double v19();
    virtual double v20();
    virtual double v21();
    virtual double v22();
    virtual double v23();
    virtual double v24();
    virtual double v25();
    virtual double v26();
    virtual double v27();
    virtual double v28();
    virtual double v29();
    virtual double v30();
    virtual double v31();
    virtual double v32();
};

struct DisplayObject {
    unsigned char pad00[0x60];   // +0x00 .. +0x5f
    InnerDisplayObject* m_pDispObj;  // +0x60
};

// src: PC_PDB_2019 0x142262950
void FUN_142262950(const DisplayObject* self, double* result)
{
    *result = self->m_pDispObj->v32() / DAT_142c68008;
}
}   // namespace f4m_142262950

// @f4 0x142262980
namespace f4m_142262980 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual void unkSlot10(); virtual void unkSlot11(); virtual void unkSlot12(); virtual void unkSlot13();
    virtual void unkSlot14(); virtual void unkSlot15(); virtual void unkSlot16(); virtual void unkSlot17();
    virtual void unkSlot18(); virtual void unkSlot19(); virtual void unkSlot1A(); virtual void unkSlot1B();
    virtual void unkSlot1C(); virtual void unkSlot1D(); virtual void unkSlot1E();
    virtual void SetScaleZ(double percent);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void scaleZSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "scaleZ" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::scaleZSet(const Value&, double value)
{
    pDispObj->SetScaleZ(value * 100.0);
}

}
}
}
}
}
}   // namespace f4m_142262980

// @f4 0x1422629a0
namespace f4m_1422629a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1422629c0(void*, Object*);

void* FUN_1422629a0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_1422629c0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1422629a0

// @f4 0x142262ce0
namespace f4m_142262ce0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142262d00(void*, Object*);

void* FUN_142262ce0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142262d00(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142262ce0

// @f4 0x142262fb0
namespace f4m_142262fb0 {
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

class DisplayObjectBase
{
public:
    char pad00[0x60];
};

class DisplayObject : public DisplayObjectBase
{
};

class DisplayObjContainer : public DisplayObject
{
public:
    char pad60[0xd];                    // 0x60
    unsigned char AvmOffset;            // 0x6d
    char pad6e[0xe0 - 0x6e];
    int NumChildren;                    // 0xe0
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eRangeError = 2006, eNullError = 2007 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw()
        {
            ASStringNode* node = Message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        int ID;
        ASStringNode* Message;   // 0x08
    };

    void ThrowSecurityError(const Error& err) throw();
    void ThrowUninitializedError(const Error& err) throw();
};

class AvmDisplayObjBase
{
public:
    virtual void v0();
    char pad08[0x40];
};

class AvmInterface
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual AvmInterface* GetAvmObj();     // 0x28
};

class AvmDisplayObjContainer : public AvmDisplayObjBase, public AvmInterface
{
public:
    bool SetChildIndex(DisplayObjectBase* child, unsigned int index) throw();
};

class Value;

struct Traits_
{
    char pad00[0x80];
    VM* pVM;                // 0x80
};

namespace Instances { namespace fl_display {

class DisplayObject
{
public:
    char pad00[0x60];
    GFx::DisplayObject* pDispObj;   // 0x60
};

class DisplayObjectContainer
{
public:
    void setChildIndex(const Value& result, DisplayObject* child, long index);

    char pad00[0x28];
    Traits_* pTraits;                   // 0x28
    char pad30[0x30];
    GFx::DisplayObjContainer* pDispObj; // 0x60
};

// src: PC_PDB_2019 0x142262fb0
void DisplayObjectContainer::setChildIndex(const Value& result, DisplayObject* child, long index)
{
    if (!child)
    {
        VM& vm = *pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eNullError, vm));
    }
    else
    {
        GFx::DisplayObjContainer* container = pDispObj;
        if (index < 0 || index >= container->NumChildren)
        {
            VM& vm = *pTraits->pVM;
            vm.ThrowSecurityError(VM::Error(VM::eRangeError, vm));
        }
        else if (child->pDispObj)
        {
            AvmInterface* iface = reinterpret_cast<AvmInterface*>(reinterpret_cast<char*>(container) + (size_t)container->AvmOffset * 4)->GetAvmObj();
            AvmDisplayObjContainer* avm = static_cast<AvmDisplayObjContainer*>(iface);
            avm->SetChildIndex(child->pDispObj, index);
        }
    }
}

}}

} } }
}   // namespace f4m_142262fb0
